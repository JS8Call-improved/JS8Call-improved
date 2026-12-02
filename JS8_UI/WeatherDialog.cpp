#include "WeatherDialog.h"

#include "JS8_Main/Varicode.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

WeatherDialog::WeatherDialog(QWidget *parent) : QDialog{parent} {
    setWindowTitle(tr("CGCall Weather Report"));

    auto spin = [this](int lo, int hi, QString const &suffix = {}) {
        auto *s = new QSpinBox(this);
        s->setRange(lo, hi);
        s->setSuffix(suffix);
        return s;
    };
    auto dirSpin = [&]() {
        auto *s = spin(0, 359, QString(QChar(0x00B0)));
        s->setWrapping(true);
        return s;
    };
    auto combo = [this](QString const &a, QChar aData, QString const &b,
                        QChar bData) {
        auto *c = new QComboBox(this);
        c->addItem(a, QString(aData));
        c->addItem(b, QString(bData));
        return c;
    };
    auto row = [](QWidget *a, QWidget *b, QWidget *c) {
        auto *h = new QHBoxLayout;
        h->addWidget(a);
        h->addWidget(b);
        h->addWidget(c);
        return h;
    };
    auto pair = [](QWidget *a, QWidget *b) {
        auto *h = new QHBoxLayout;
        h->addWidget(a);
        h->addWidget(b);
        return h;
    };

    QString const deg(QChar(0x00B0));

    to_ = spin(0, 127);
    latDeg_ = spin(0, 90, deg);
    latMin_ = spin(0, 59, QStringLiteral("'"));
    latDir_ = combo(QStringLiteral("N"), 'N', QStringLiteral("S"), 'S');
    lonDeg_ = spin(0, 180, deg);
    lonMin_ = spin(0, 59, QStringLiteral("'"));
    lonDir_ = combo(QStringLiteral("E"), 'E', QStringLiteral("W"), 'W');
    air_ = spin(-99, 99, QStringLiteral(" C"));
    sea_ = spin(-99, 99, QStringLiteral(" C"));

    ice_ = new QComboBox(this);
    ice_->addItem(tr("None"), 0);
    ice_->addItem(tr("Light"), 1);
    ice_->addItem(tr("Moderate"), 2);
    ice_->addItem(tr("Heavy"), 3);

    windDir_ = dirSpin();
    windKt_ = spin(0, 200, QStringLiteral(" kt"));
    vis_ = spin(0, 99, QStringLiteral(" nm"));
    cloud_ = spin(0, 10, QStringLiteral("/10"));

    // alphabetical, codes 0-15; names come from Varicode::wxCloudTypeName
    static char const *const desc[16] = {
        "mid-level white/gray patches or rolls",
        "gray/blue mid-level sheet, sun dimly visible",
        "high small white ripples (mackerel sky)",
        "high thin veil, halo around sun or moon",
        "high wispy ice-crystal streaks",
        "no cloud",
        "towering thunderstorm cloud, anvil top",
        "puffy fair-weather clouds, flat bases",
        "cloud at the surface, visibility under 1 km",
        "dry particles reducing visibility",
        "thick dark layer, steady rain or snow",
        "full cover, type not identifiable",
        "low lumpy gray/white layer",
        "low uniform gray layer, may drizzle",
        "large cumulus, strong vertical growth",
        "cannot determine"};

    cloudType_ = new QComboBox(this);
    for (int i = 0; i < 16; ++i) {
        cloudType_->addItem(QStringLiteral("%1 - %2")
                                .arg(Varicode::wxCloudTypeName(i),
                                     QString::fromLatin1(desc[i])),
                            i);
    }
    cloudType_->setCurrentIndex(5); // clear

    waveDir_ = dirSpin();
    waveFt_ = spin(0, 200, QStringLiteral(" ft"));
    swellDir_ = dirSpin();
    swellFt_ = spin(0, 200, QStringLiteral(" ft"));
    baro_ = spin(800, 1100, QStringLiteral(" mb"));
    baro_->setValue(1013);

    auto *left = new QFormLayout;
    left->addRow(tr("To (sector, 0 = everyone)"), to_);
    left->addRow(tr("Latitude"), row(latDeg_, latMin_, latDir_));
    left->addRow(tr("Longitude"), row(lonDeg_, lonMin_, lonDir_));
    left->addRow(tr("Air temp"), air_);
    left->addRow(tr("Sea temp"), sea_);
    left->addRow(tr("Ice"), ice_);

    auto *right = new QFormLayout;
    right->addRow(tr("Wind (from)"), pair(windDir_, windKt_));
    right->addRow(tr("Visibility"), vis_);
    right->addRow(tr("Cloud cover"), cloud_);
    right->addRow(tr("Cloud type"), cloudType_);
    right->addRow(tr("Waves (from)"), pair(waveDir_, waveFt_));
    right->addRow(tr("Swells (from)"), pair(swellDir_, swellFt_));
    right->addRow(tr("Barometer"), baro_);

    auto *columns = new QHBoxLayout;
    columns->addLayout(left);
    columns->addSpacing(16);
    columns->addLayout(right);

    auto *note = new QLabel(
        tr("Values beyond a field's range are sent as \"or beyond\" "
           "(for example 63+ kt)."),
        this);

    preview_ = new QLabel(this);
    preview_->setWordWrap(true);
    preview_->setTextInteractionFlags(Qt::TextSelectableByMouse);

    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Ok)->setText(tr("Send"));
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(columns);
    layout->addWidget(note);
    layout->addWidget(preview_);
    layout->addWidget(buttons);

    // minutes must be 0 at 90 N/S or 180 E/W
    connect(latDeg_, &QSpinBox::valueChanged, this,
            [this](int d) { latMin_->setMaximum(d >= 90 ? 0 : 59); });
    connect(lonDeg_, &QSpinBox::valueChanged, this,
            [this](int d) { lonMin_->setMaximum(d >= 180 ? 0 : 59); });

    for (auto *s : {to_, latDeg_, latMin_, lonDeg_, lonMin_, air_, sea_,
                    windDir_, windKt_, vis_, cloud_, waveDir_, waveFt_,
                    swellDir_, swellFt_, baro_})
        connect(s, &QSpinBox::valueChanged, this, &WeatherDialog::updatePreview);
    for (auto *c : {latDir_, lonDir_, ice_, cloudType_})
        connect(c, &QComboBox::currentIndexChanged, this,
                &WeatherDialog::updatePreview);

    updatePreview();
}

QString WeatherDialog::commandText() const {
    return QStringLiteral(
               "WTR %1 %2 %3 %4 %5 %6 %7 %8 %9 %10 %11 %12 %13 %14 %15 %16 "
               "%17 %18 %19 %20")
        .arg(to_->value())
        .arg(latDeg_->value())
        .arg(latMin_->value())
        .arg(latDir_->currentData().toString())
        .arg(lonDeg_->value())
        .arg(lonMin_->value())
        .arg(lonDir_->currentData().toString())
        .arg(air_->value())
        .arg(sea_->value())
        .arg(ice_->currentData().toInt())
        .arg(windDir_->value())
        .arg(windKt_->value())
        .arg(vis_->value())
        .arg(cloud_->value())
        .arg(cloudType_->currentData().toInt())
        .arg(waveDir_->value())
        .arg(waveFt_->value())
        .arg(swellDir_->value())
        .arg(swellFt_->value())
        .arg(baro_->value());
}

void WeatherDialog::updatePreview() { preview_->setText(commandText()); }
