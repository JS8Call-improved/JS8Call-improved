
#ifndef VARICODE_H
#define VARICODE_H

/**
 * (C) 2018 Jordan Sherer <kn4crd@gmail.com> - All Rights Reserved
 **/

#include <QBitArray>
#include <QList>
#include <QMap>
#include <QPair>
#include <QRegularExpression>
#include <QSet>
#include <QString>
#include <QStringList>
#include <QThread>
#include <QVector>
#include <QtGlobal>

class Varicode {
  public:
    struct MessageInfo {
        QString dirTo;
        QString dirCmd;
        QString dirNum;
    };

    enum SubmodeType {
        JS8CallNormal = 0,
        JS8CallFast = 1,
        JS8CallTurbo = 2,
        JS8CallSlow = 4,
        JS8CallUltra = 8
    };

    enum TransmissionType {
        JS8Call = 0,
        JS8CallFirst = 1,
        JS8CallLast = 2,
        JS8CallData = 4
    };

    /*
      000 = Ops/Position Report
      001 = ACK
      010 = Weather (two frames)
      011 = TEXT (1-8 frames)
      1XX = data, with the X lsb bits dropped
    */
    enum FrameType {
        FrameUnknown = 255,
        FrameOps = 0,
        FrameAck = 1,
        FrameWeather = 2,
        FrameText = 3,
        FrameData = 4,
        FrameDataCompressed = 6
    };

    static const quint8 FrameTypeMax = 6;

    static QString frameTypeString(quint8 type) {
        const char *FrameTypeStrings[] = {
            "FrameOps",
            "FrameAck",
            "FrameWeather",
            "FrameText",
            "FrameData",
            "FrameUnknown",
            "FrameDataCompressed"
        };

        if (type > FrameTypeMax) {
            return "FrameUnknown";
        }

        return FrameTypeStrings[type];
    }

    static SubmodeType intToSubmode(int sm);

    static QString extendedChars();

    static QString escape(const QString &text);
    static QString unescape(const QString &text);

    static QString rstrip(const QString &str);
    static QString lstrip(const QString &str);

    static QMap<QString, QString> defaultHuffTable();
    static QString cqString(int number);
    static QString hbString(int number);
    static bool startsWithCQ(QString text);
    static bool startsWithHB(QString text);
    static QString formatSNR(int snr);
    static QString formatPWR(int dbm);

    static QString checksum16(QString const &input);
    static bool checksum16Valid(QString const &checksum,
                                QString const &input);

    static QString checksum32(QString const &input);
    static bool checksum32Valid(QString const &checksum,
                                QString const &input);

    static QStringList parseCallsigns(QString const &input);
    static QStringList parseGrids(QString const &input);

    static QList<QPair<int, QVector<bool>>>
    huffEncode(const QMap<QString, QString> &huff,
               QString const &text);

    static QString huffDecode(const QMap<QString, QString> &huff,
                              QVector<bool> const &bitvec);

    static QSet<QString> huffValidChars(
        const QMap<QString, QString> &huff);

    static QVector<bool> bytesToBits(char *bitvec, int n);
    static QVector<bool> strToBits(QString const &bitvec);
    static QString bitsToStr(QVector<bool> const &bitvec);

    static QVector<bool> intToBits(quint64 value, int expected = 0);
    static quint64 bitsToInt(QVector<bool> const value);
    static quint64 bitsToInt(QVector<bool>::ConstIterator start, int n);
    static QVector<bool> bitsListToBits(QList<QVector<bool>> &list);

    static quint8 unpack5bits(QString const &value);
    static QString pack5bits(quint8 packed);

    static quint8 unpack6bits(QString const &value);
    static QString pack6bits(quint8 packed);

    static quint16 unpack16bits(QString const &value);
    static QString pack16bits(quint16 packed);

    static quint32 unpack32bits(QString const &value);
    static QString pack32bits(quint32 packed);

    static quint64 unpack64bits(QString const &value);
    static QString pack64bits(quint64 packed);

    static quint64 unpack72bits(QString const &value, quint8 *pRem);
    static QString pack72bits(quint64 value, quint8 rem);

    static quint32 packAlphaNumeric22(QString const &value, bool isFlag);
    static QString unpackAlphaNumeric22(quint32 packed, bool *isFlag);

    static quint64 packAlphaNumeric50(QString const &value);
    static QString unpackAlphaNumeric50(quint64 packed);

    static quint32 packCallsign(QString const &value, bool *pPortable);
    static QString unpackCallsign(quint32 value, bool portable);

    static QString deg2grid(float dlong, float dlat);
    static QPair<float, float> grid2deg(QString const &grid);
    static quint16 packGrid(QString const &value);
    static QString unpackGrid(quint16 value);

    static quint8 packNum(QString const &num, bool *ok);
    static quint8 packPwr(QString const &pwr, bool *ok);
    static quint8 packCmd(quint8 cmd, quint8 num, bool *pPackedNum);
    static quint8 unpackCmd(quint8 value, quint8 *pNum);

    static bool isSNRCommand(const QString &cmd);
    static bool isCommandAllowed(const QString &cmd);
    static bool isCommandBuffered(const QString &cmd);
    static int isCommandChecksumed(const QString &cmd);
    static bool isCommandAutoreply(const QString &cmd);

    static bool isValidCallsign(const QString &callsign,
                                bool *pIsCompound);
    static bool isCompoundCallsign(const QString &callsign);
    static bool isGroupAllowed(const QString &group);

     // OPS: [3 prefix][17 from][7 to][1 underway][1+13 lat][1+14 lon]
    //      [9 course][6 speed] = 72. lat/lon: signed whole minutes (N/E +).
    static QString packOpsFrame(quint32 from, quint32 to, bool underway,
                                int latMin, int lonMin, int course, int speed);
    static bool unpackOpsFrame(QString const &text, quint32 *from, quint32 *to,
                               bool *underway, int *latMin, int *lonMin,
                               int *course, int *speed);
    static bool isOpsText(QString const &text);
    static QString packOpsText(QString const &text, QString const &mycall);

    static bool parseStationId(QString const &id, bool *isSector, quint32 *value);
    static QString formatStationId(bool isSector, quint32 value);
    static QString stationIdFromCallsign(QString const &mycall);

    // ACK: [3 prefix=001][1 fromSector][17 from][1 toSector][17 to][1 over][2 type 0=OPS 1=WTR 2=TEXT][2 frames 1/2/3][6 TEXT msg#][22 reserved]
    static QString packAckFrame(QString const &to, QString const &from, bool over,
                                int type = 0, int frames = 0, int msgNum = 0);
    static bool unpackAckFrame(QString const &text, QString *to, QString *from,
                               bool *over, int *type = nullptr,
                               int *frames = nullptr, int *msgNum = nullptr);
    static bool isAckText(QString const &text);
    static QString packAckText(QString const &text, QString const &mycall);

    // WEATHER (prefix 010) - two frames, see Varicode.cpp for the layouts.
    struct WxFrame1 {
        quint32 from = 0; // cutter, 0-99999
        quint32 to = 0;   // sector, 0-127 (0 = everyone)
        int latMin = 0;   // signed whole minutes (N/E +, S/W -)
        int lonMin = 0;
        int airC = 0;     // -63..63 (the ends mean "or beyond")
        int seaC = 0;     // -14..49 (the ends mean "or beyond")
        int ice = 0;      // 0 none, 1 light, 2 moderate, 3 heavy
    };

    struct WxFrame2 {
        int windDir = 0;      // 0-359
        int windKt = 0;       // 0-63 (63 = 63 or more)
        int visNm = 0;        // 0-10 (0 = under 1, 10 = 10 or more)
        int cloudTenths = 0;  // 0-10
        int cloudType = 0;    // 0-15, see wxCloudTypeName()
        int waveDir = 0;      // degrees, 10-degree steps
        int waveFt = 0;       // 0-63 (63 = 63 or more)
        int swellDir = 0;     // degrees, 10-degree steps
        int swellFt = 0;      // 0-63 (63 = 63 or more)
        int baroMb = 1013;    // 970-1033 (the ends mean "or beyond")
        quint32 matchId = 0;  // 11 bits: (|lat| * |lon|) mod 2048
    };

    static quint32 wxMatchId(int latMin, int lonMin);
    static QString wxCloudTypeName(int type);
    static QString packWxFrame1(WxFrame1 const &w);
    static bool unpackWxFrame1(QString const &text, WxFrame1 *w);
    static QString packWxFrame2(WxFrame2 const &w);
    static bool unpackWxFrame2(QString const &text, WxFrame2 *w);
    static bool isWxText(QString const &text);
    static QStringList packWxText(QString const &text, QString const &mycall);

    // TEXT (prefix 011): free text in 1-8 frames, see Varicode.cpp.
    struct TextFrame {
        int frameNo = 0; // 0-7 (0 = first frame)
        int total = 0;   // 1-8 (first frame only)
        int route = 0;   // 0 cutter>sector, 1 sector>cutter, 2 cutter>cutter, 3 sector>sector
        QString from;    // first frame only: "12345" or "@S007"
        QString to;      // first frame only; "@S000" = all sectors, "00000" = all cutters
        int msgNum = 0;  // 0-15, links the frames of one message
        int check = 0;   // first frame of a text message: 8-bit integrity check
        int tableVer = 0; // phrase messages: sender's table version (low 4 bits)
        QString text;    // text carried by this frame
        bool phrases = false; // first frame only: operational phrase message
        QList<int> codes;     // the phrase codes (phrases = true)
    };

    static bool isTextText(QString const &text);
    static QStringList packTextFrames(QString const &to, QString const &from,
                                      QString const &message,
                                      int *needed = nullptr);
    static QStringList packTextText(QString const &text, QString const &mycall);
    static bool unpackTextFrame(QString const &frame, TextFrame *t);
    // 8-bit check over sender, destination and text (sent in the first frame)
    static int textCheck(QString const &from, QString const &to,
                         QString const &text);

    // Operational phrases (flag bit 1 in the first frame): fixed phrases from
    // the shared table in OpsPhrases.h, 7 bits each, one frame only.
    static QString opsPhraseText(int code); // empty if the code is unknown
    static int opsPhraseTableVersion();
    static int textPhraseCapacity(bool fromSector, bool toSector);
    static QStringList packTextPhrases(QString const &to, QString const &from,
                                       QList<int> const &codes);

    static QString packDataMessage(QString const &text, int *n);
    static QString unpackDataMessage(QString const &text);

    static QString packFastDataMessage(QString const &text, int *n);
    static QString unpackFastDataMessage(QString const &text);

    static QList<QPair<QString, int>>
    buildMessageFrames(QString const &mycall,
                       QString const &mygrid,
                       QString const &selectedCall,
                       QString const &text,
                       bool forceIdentify,
                       bool forceData,
                       int submode,
                       MessageInfo *pInfo = nullptr);
};

class BuildMessageFramesThread : public QThread {
    Q_OBJECT

  public:
    BuildMessageFramesThread(QString const &mycall,
                             QString const &mygrid,
                             QString const &selectedCall,
                             QString const &text,
                             bool forceIdentify,
                             bool forceData,
                             int submode,
                             QObject *parent = nullptr);

    void run() override;

  signals:
    void resultReady(int);

  private:
    QString m_mycall;
    QString m_mygrid;
    QString m_selectedCall;
    QString m_text;
    bool m_forceIdentify;
    bool m_forceData;
    int m_submode;
};

#endif // VARICODE_H
