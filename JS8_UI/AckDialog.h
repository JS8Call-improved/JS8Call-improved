#ifndef ACKDIALOG_H
#define ACKDIALOG_H

#include <QDialog>

class QComboBox;
class QDialogButtonBox;
class QLabel;
class QLineEdit;
class QSpinBox;

// Builds: ACK <to> OPS <OVER|OUT>  or  ACK <to> WTR <1|2|BOTH> <OVER|OUT>
// (FROM is always this station's id)
class AckDialog final : public QDialog {
    Q_OBJECT

  public:
    // type: 0 = OPS report, 1 = weather report; frames: 1, 2 or 3 (both)
    // type: 0 = OPS, 1 = weather, 2 = TEXT; frames: 1, 2 or 3 (both);
    // msgNum: the TEXT message number (0-63)
    AckDialog(QString const &to, QString const &from, int type, int frames,
              int msgNum, QWidget *parent = nullptr);
    QString commandText() const;

  private:
    void updateState();

    QLineEdit *to_;
    QComboBox *type_;
    QComboBox *frames_;
    QSpinBox *msgNum_;
    QComboBox *over_;
    QLabel *preview_;
    QDialogButtonBox *buttons_;
};

#endif // ACKDIALOG_H
