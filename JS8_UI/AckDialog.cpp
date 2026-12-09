#include "AckDialog.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QSpinBox>
#include <QVBoxLayout>

AckDialog::AckDialog(QString const &to, QString const &from, int const type,
                     int const frames, int const msgNum, QWidget *parent)
    : QDialog{parent} {
    setWindowTitle(tr("CGCall ACK"));

    to_ = new QLineEdit(to, this);
    to_->setValidator(new QRegularExpressionValidator(
        QRegularExpression(R"((\d{5}|@S\d{1,3}))",
                           QRegularExpression::CaseInsensitiveOption),
        to_));

    auto *fromLabel = new QLabel(from, this); // read-only: always MyCall

    type_ = new QComboBox(this);
    type_->addItem(tr("OPS report"), QStringLiteral("OPS"));
    type_->addItem(tr("Weather report"), QStringLiteral("WTR"));
    type_->addItem(tr("TEXT message"), QStringLiteral("TEXT"));
    type_->setCurrentIndex(type == 1 ? 1 : (type == 2 ? 2 : 0));

    frames_ = new QComboBox(this);
    frames_->addItem(tr("Frame 1 only"), QStringLiteral("1"));
    frames_->addItem(tr("Frame 2 only"), QStringLiteral("2"));
    frames_->addItem(tr("Both frames"), QStringLiteral("BOTH"));
    frames_->setCurrentIndex(frames == 1 ? 0 : (frames == 2 ? 1 : 2));

    msgNum_ = new QSpinBox(this);
    msgNum_->setRange(0, 63);
    msgNum_->setValue(msgNum);

    over_ = new QComboBox(this);
    over_->addItem(tr("OUT - transmission complete"), QStringLiteral("OUT"));
    over_->addItem(tr("OVER - more to follow"), QStringLiteral("OVER"));

    auto *form = new QFormLayout;
    form->addRow(tr("To"), to_);
    form->addRow(tr("From"), fromLabel);
    form->addRow(tr("Acknowledging"), type_);
    form->addRow(tr("Frames received"), frames_);
    form->addRow(tr("TEXT message number"), msgNum_);
    form->addRow(tr("Status"), over_);

    preview_ = new QLabel(this);
    preview_->setTextInteractionFlags(Qt::TextSelectableByMouse);

    buttons_ = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons_->button(QDialogButtonBox::Ok)->setText(tr("Send"));
    connect(buttons_, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons_, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(preview_);
    layout->addWidget(buttons_);

    connect(to_, &QLineEdit::textChanged, this, &AckDialog::updateState);
    connect(type_, &QComboBox::currentIndexChanged, this,
            &AckDialog::updateState);
    connect(frames_, &QComboBox::currentIndexChanged, this,
            &AckDialog::updateState);
    connect(msgNum_, &QSpinBox::valueChanged, this, &AckDialog::updateState);
    connect(over_, &QComboBox::currentIndexChanged, this,
            &AckDialog::updateState);
    updateState();
}

QString AckDialog::commandText() const {
    QString const to = to_->text().trimmed().toUpper();
    QString const status = over_->currentData().toString();

    if (type_->currentData().toString() == QStringLiteral("TEXT")) {
        return QStringLiteral("ACK %1 TEXT %2 %3")
            .arg(to)
            .arg(msgNum_->value())
            .arg(status);
    }

    if (type_->currentData().toString() == QStringLiteral("WTR")) {
        return QStringLiteral("ACK %1 WTR %2 %3")
            .arg(to, frames_->currentData().toString(), status);
    }

    return QStringLiteral("ACK %1 OPS %2").arg(to, status);
}

void AckDialog::updateState() {
    frames_->setEnabled(type_->currentData().toString() ==
                        QStringLiteral("WTR"));
    msgNum_->setEnabled(type_->currentData().toString() ==
                        QStringLiteral("TEXT"));
    preview_->setText(commandText());
    buttons_->button(QDialogButtonBox::Ok)
        ->setEnabled(to_->hasAcceptableInput());
}
