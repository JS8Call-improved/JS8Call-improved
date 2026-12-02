#ifndef WEATHERDIALOG_H
#define WEATHERDIALOG_H

#include <QDialog>

class QComboBox;
class QLabel;
class QSpinBox;

// Builds: WTR <to> <latDeg> <latMin> <N|S> <lonDeg> <lonMin> <E|W> <air> <sea>
//             <ice> <windDir> <windKt> <vis> <cloud> <cloudType> <waveDir>
//             <waveFt> <swellDir> <swellFt> <baro>
// Values outside a field's range are sent as "or beyond" by the encoder.
class WeatherDialog final : public QDialog {
    Q_OBJECT

  public:
    explicit WeatherDialog(QWidget *parent = nullptr);
    QString commandText() const;

  private:
    void updatePreview();

    QSpinBox *to_, *latDeg_, *latMin_, *lonDeg_, *lonMin_, *air_, *sea_,
        *windDir_, *windKt_, *vis_, *cloud_, *waveDir_, *waveFt_, *swellDir_,
        *swellFt_, *baro_;
    QComboBox *latDir_, *lonDir_, *ice_, *cloudType_;
    QLabel *preview_;
};

#endif // WEATHERDIALOG_H
