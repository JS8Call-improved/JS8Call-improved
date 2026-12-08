#include "TextDialog.h"

#include "JS8_Main/OpsPhrases.h"
#include "JS8_Main/Varicode.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QVBoxLayout>

TextDialog::TextDialog(QString const &to, QString const &from, QWidget *parent)
    : QDialog{parent}, from_{from} {
    setWindowTitle(tr("CGCall TEXT"));

    bool isSector = false;
    quint32 fromVal = 0;
    Varicode::parseStationId(from, &isSector, &fromVal);
    fromSector_ = isSector;

    toKind_ = new QComboBox(this);
    toKind_->addItem(tr("A specific cutter (5-digit number)"), 0);
    toKind_->addItem(tr("A specific sector (number 1-127)"), 1);
    toKind_->addItem(tr("ALL SECTORS - broadcast to every sector"), 2);
    toKind_->addItem(tr("ALL CUTTERS - broadcast to every cutter"), 3);

    toValue_ = new QLineEdit(this);
    toValue_->setMaximumWidth(90);
    cutterValidator_ = new QRegularExpressionValidator(
        QRegularExpression(R"(\d{0,5})"), this);
    sectorValidator_ = new QRegularExpressionValidator(
        QRegularExpression(R"(\d{0,3})"), this);

    mode_ = new QComboBox(this);
    mode_->addItem(tr("Free text"));
    mode_->addItem(tr("Operational phrases"));

    for (int i = 0; i < 5; ++i) {
        auto *c = new QComboBox(this);
        c->addItem(tr("(none)"), 0);
        for (int k = 0; k < kOpsPhraseCount; ++k) {
            c->addItem(QString::fromLatin1(kOpsPhrases[k].text),
                       kOpsPhrases[k].code);
        }
        phrases_.append(c);
    }

    // prefill from the selected station
    bool toSector = false;
    quint32 toVal = 0;
    if (Varicode::parseStationId(to, &toSector, &toVal)) {
        toKind_->setCurrentIndex(toSector ? 1 : 0);
        toValue_->setText(toSector ? QString::number(toVal)
                                   : Varicode::formatStationId(false, toVal));
    }

    text_ = new QPlainTextEdit(this);
    text_->setPlaceholderText(tr("Type your message. Letters, numbers and "
                                 "punctuation; up to 8 frames."));
    text_->setMinimumHeight(90);

    auto *toRow = new QHBoxLayout;
    toRow->addWidget(toKind_, 1);
    toRow->addWidget(toValue_);

    auto *fromLabel = new QLabel(
        fromSector_ ? tr("Sector %1").arg(fromVal) : tr("Cutter %1").arg(from),
        this);

    auto *form = new QFormLayout;
    form->addRow(tr("Send to"), toRow);
    form->addRow(tr("From"), fromLabel);
    form->addRow(tr("Message type"), mode_);

    capacity_ = new QLabel(this);
    status_ = new QLabel(this);
    status_->setWordWrap(true);
    preview_ = new QLabel(this);
    preview_->setWordWrap(true);
    preview_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    auto *version = new QLabel(
        tr("Phrase table version %1").arg(Varicode::opsPhraseTableVersion()),
        this);

    buttons_ = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons_->button(QDialogButtonBox::Ok)->setText(tr("Send"));
    connect(buttons_, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons_, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(text_);
    layout->addWidget(capacity_);
    for (auto *c : phrases_) {
        layout->addWidget(c);
    }
    layout->addWidget(status_);
    layout->addWidget(preview_);
    layout->addWidget(version);
    layout->addWidget(buttons_);

    connect(toKind_, &QComboBox::currentIndexChanged, this, &TextDialog::updateState);
    connect(toValue_, &QLineEdit::textChanged, this, &TextDialog::updateState);
    connect(mode_, &QComboBox::currentIndexChanged, this, &TextDialog::updateState);
    connect(text_, &QPlainTextEdit::textChanged, this, &TextDialog::updateState);
    for (auto *c : phrases_) {
        connect(c, &QComboBox::currentIndexChanged, this, &TextDialog::updateState);
    }

    updateState();
}

QString TextDialog::toId() const {
    switch (toKind_->currentData().toInt()) {
    case 0:
        return toValue_->text().length() == 5 ? toValue_->text() : QString{};
    case 1: {
        bool ok = false;
        int const v = toValue_->text().toInt(&ok);
        return (ok && v >= 1 && v <= 127)
                   ? Varicode::formatStationId(true, (quint32)v)
                   : QString{};
    }
    case 2:
        return QStringLiteral("@S000");
    default:
        return QStringLiteral("00000");
    }
}

QString TextDialog::toKeyword() const {
    switch (toKind_->currentData().toInt()) {
    case 2:
        return QStringLiteral("ALLSECTORS");
    case 3:
        return QStringLiteral("ALLCUTTERS");
    default:
        return toId();
    }
}

QList<int> TextDialog::phraseCodes() const {
    int const kind = toKind_->currentData().toInt();
    int const cap = Varicode::textPhraseCapacity(fromSector_, kind == 1 || kind == 2);

    QList<int> codes;
    for (int i = 0; i < phrases_.size() && i < cap; ++i) {
        int const code = phrases_[i]->currentData().toInt();
        if (code != 0) {
            codes << code;
        }
    }
    return codes;
}

QString TextDialog::commandText() const {
    if (mode_->currentIndex() == 1) {
        QStringList codes;
        for (int const code : phraseCodes()) {
            codes << QString::number(code);
        }
        return QStringLiteral("TEXT %1 PHRASES %2")
            .arg(toKeyword(), codes.join(QLatin1Char(' ')));
    }

    return QStringLiteral("TEXT %1 %2")
        .arg(toKeyword(), text_->toPlainText().simplified());
}

void TextDialog::updateState() {
    int const kind = toKind_->currentData().toInt();
    bool const phraseMode = mode_->currentIndex() == 1;
    int const cap = Varicode::textPhraseCapacity(fromSector_, kind == 1 || kind == 2);

    toValue_->setVisible(kind < 2); // broadcasts need no number
    toValue_->setValidator(kind == 0 ? cutterValidator_ : sectorValidator_);
    toValue_->setPlaceholderText(kind == 0 ? tr("12345") : tr("1-127"));
    
    text_->setVisible(!phraseMode);
    capacity_->setVisible(phraseMode);
    capacity_->setText(tr("Choose up to %1 phrases for this destination:").arg(cap));
    for (int i = 0; i < phrases_.size(); ++i) {
        phrases_[i]->setVisible(phraseMode && i < cap);
    }

    bool ok = !toId().isEmpty();
    QString msg;

    if (!ok) {
        msg = kind == 0 ? tr("Enter the cutter's 5-digit number.")
                        : tr("Enter a sector number from 1 to 127.");
    } else if (phraseMode) {
        if (phraseCodes().isEmpty()) {
            ok = false;
            msg = tr("Choose at least one phrase.");
        } else {
            msg = tr("Sends in 1 frame.");
        }
    } else {
        QString const body = text_->toPlainText().simplified();
        if (body.isEmpty()) {
            ok = false;
            msg = tr("Type a message.");
        } else {
            int needed = 0;
            Varicode::packTextFrames(toId(), from_, body, &needed);
            if (needed < 1) {
                ok = false;
                msg = tr("This message contains characters that cannot be sent.");
            } else if (needed > 8) {
                ok = false;
                msg = tr("Too long: it needs more than 8 frames. Shorten it.");
            } else {
                msg = tr("Frames used: %1 of 8").arg(needed);
            }
        }
    }

    status_->setText(msg);
    preview_->setText(ok ? commandText() : QString{});
    buttons_->button(QDialogButtonBox::Ok)->setEnabled(ok);
}
