#ifndef TEXTDIALOG_H
#define TEXTDIALOG_H

#include <QDialog>
#include <QList>

class QComboBox;
class QDialogButtonBox;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QValidator;

// Builds: TEXT <to> <message>   or   TEXT <to> PHRASES <code> [<code> ...]
// <to> is 12345, @S007, ALLSECTORS or ALLCUTTERS. FROM is always this
// station's id.
class TextDialog final : public QDialog {
    Q_OBJECT

  public:
    // to: station to prefill (may be empty or not an id); from: "12345" or
    // "@S007"
    TextDialog(QString const &to, QString const &from, QWidget *parent = nullptr);
    QString commandText() const;

  private:
    QString toId() const;      // "12345", "@S007", "@S000", "00000"; empty if incomplete
    QString toKeyword() const; // what the typed command carries
    QList<int> phraseCodes() const;
    // false if a visible phrase box holds text that is not exactly a phrase
    bool resolvePhrases(QList<int> *codes) const;
    void updateState();

    bool fromSector_ = false;
    QString from_;
    QComboBox *toKind_;
    QLineEdit *toValue_;
    QComboBox *mode_;
    QList<QComboBox *> phrases_;
    QPlainTextEdit *text_;
    QLabel *capacity_;
    QLabel *status_;
    QLabel *preview_;
    QDialogButtonBox *buttons_;
    QValidator *cutterValidator_;
    QValidator *sectorValidator_;
};

#endif // TEXTDIALOG_H
