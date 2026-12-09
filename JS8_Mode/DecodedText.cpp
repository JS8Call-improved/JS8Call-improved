/**
 * @file DecodedText.cpp
 * @brief Implementation of DecodedText class
 */

#include "DecodedText.h"
#include "JS8_Include/commons.h"
#include <JS8_Main/Varicode.h>

#include <QStringBuilder>

/******************************************************************************/
// Constants
/******************************************************************************/

namespace {
// Quality level below which we'll consider a decode to be suspect;
// the UI will generally enclose the decode within [] characters to
// denote it as being sketchy.

constexpr auto QUALITY_THRESHOLD = 0.17f;
} // namespace

/******************************************************************************/
// Local Routines
/******************************************************************************/

namespace {
// Translation of standard submode IDs to their character equivalents.
// this is only used when writing out to ALL.TXT, so we've defined it
// here, but arguably it should be part of JS8::Submode or Varicode.

QChar submodeChar(int const submode) {
    switch (submode) {
    case Varicode::SubmodeType::JS8CallNormal:
        return 'A';
    case Varicode::SubmodeType::JS8CallFast:
        return 'B';
    case Varicode::SubmodeType::JS8CallTurbo:
        return 'C';
    case Varicode::SubmodeType::JS8CallSlow:
        return 'E';
    case Varicode::SubmodeType::JS8CallUltra:
        return 'I';
    default:
        return '~';
    }
}

// Create and return a potentially compound call from the provided
// parts; the parts are at this point guaranteed to be at least of
// size 2, but any part might be empty.

// Format signed tenths of an arc-minute as DD°MM.m'H (or DDD for longitude).
QString textStation(QString const &id) {
    if (id == QLatin1String("@S000"))
        return QStringLiteral("ALL SECTORS");
    if (id == QLatin1String("00000"))
        return QStringLiteral("ALL CUTTERS");
    return id;
}

QString formatDm(int const minutes, int const degWidth, QChar const pos,
                 QChar const neg) {
    int const mag = qAbs(minutes);

    return QStringLiteral("%1%2%3'%4")
        .arg(mag / 60, degWidth, 10, QChar('0'))
        .arg(QChar(0x00B0))
        .arg(mag % 60, 2, 10, QChar('0'))
        .arg(minutes < 0 ? neg : pos);
}
// Values at the ends of a range mean "this or beyond".
QString wxRange(int const v, int const lo, int const hi) {
    if (v <= lo)
        return QStringLiteral("<=%1").arg(lo);
    if (v >= hi)
        return QStringLiteral(">=%1").arg(hi);
    return QString::number(v);
}

QString wxHigh(int const v, int const hi) {
    return v >= hi ? QStringLiteral(">=%1").arg(hi) : QString::number(v);
}

QString wxVis(int const v) {
    if (v <= 0)
        return QStringLiteral("<1");
    return wxHigh(v, 10);
}

QString wxDir(int const d) {
    return QStringLiteral("%1").arg(d, 3, 10, QChar('0'));
}

} // namespace

/******************************************************************************/
// Private Implementation
/******************************************************************************/

// Core constructor, called by the two public constructors.
// Attempts to unpack, using the unpack strategies defined
// in the order of the unpack strategies array, until one
// of them works or all of them have failed.

/**
 * @private
 * @brief Construct a new Decoded Text:: Decoded Text object (private)
 *
 * @param frame
 * @param bits
 * @param submode
 * @param isLowConfidence
 * @param time
 * @param frequencyOffset
 * @param snr
 * @param dt
 */
DecodedText::DecodedText(QString const &frame, int bits, int submode,
                         bool isLowConfidence, int time, int frequencyOffset,
                         float snr, float dt)
    : frameType_(Varicode::FrameUnknown), frame_(frame), isAlt_(false),
      isHeartbeat_(false), isLowConfidence_(isLowConfidence), message_(frame_),
      bits_(bits), submode_(submode), time_(time),
      frequencyOffset_(frequencyOffset), snr_(snr), dt_(dt) {
    auto const m = message().trimmed();

    if (m.length() < 12 || m.contains(' '))
        return;

    for (auto unpack : unpackStrategies) {
        if ((this->*unpack)(m))
            break;
    }
}

/**
 * @private
 * @brief Try to unpack fast data message (private)
 *
 * @param m
 * @return true
 * @return false
 */
bool DecodedText::tryUnpackFastData(QString const &m) {
    if ((bits_ & Varicode::JS8CallData) != Varicode::JS8CallData)
        return false;

    if (auto const data = Varicode::unpackFastDataMessage(m); data.isEmpty()) {
        return false;
    } else {
        message_ = data;
        frameType_ = Varicode::FrameData;

        return true;
    }
}

/**
 * @private
 * @brief Try to unpack data message (private)
 *
 * @param m
 * @return true
 * @return false
 */
bool DecodedText::tryUnpackData(QString const &m) {
    if ((bits_ & Varicode::JS8CallData) == Varicode::JS8CallData)
        return false;

    if (auto const data = Varicode::unpackDataMessage(m); data.isEmpty()) {
        return false;
    } else {
        message_ = data;
        frameType_ = Varicode::FrameData;

        return true;
    }
}

/**
 * @private
 * @brief Try to unpack heartbeat message (private)
 *
 * @param m
 * @return true
 * @return false
 */
/**
 * @private
 * @brief Try to unpack OPS message (private)
 */
bool DecodedText::tryUnpackOps(QString const &m) {
    if ((bits_ & Varicode::JS8CallData) == Varicode::JS8CallData)
        return false;

    quint32 from = 0, to = 0;
    bool underway = false;
    int lat = 0, lon = 0, course = -1, speed = 0;

    if (!Varicode::unpackOpsFrame(m, &from, &to, &underway, &lat, &lon, &course,
                                  &speed))
        return false;

    frameType_ = Varicode::FrameOps;
    opsFrom_ = from;
    opsTo_ = to;

    message_ =
        QStringLiteral("FROM %1 | TO %2 | %3 %4 | CRS %5 | SPD %6 kt | %7 ")
            .arg(from, 5, 10, QChar('0'))
            .arg(to == 0 ? QStringLiteral("ALL")
                         : QStringLiteral("%1").arg(to, 3, 10, QChar('0')))
            .arg(formatDm(lat, 2, QChar('N'), QChar('S')))
            .arg(formatDm(lon, 3, QChar('E'), QChar('W')))
            .arg(course < 0 ? QStringLiteral("---")
                            : QStringLiteral("%1").arg(course, 3, 10,
                                                       QChar('0')))
            .arg(speed)
            .arg(underway ? QStringLiteral("UNDERWAY")
                          : QStringLiteral("ANCHORED"));

    return true;
}

bool DecodedText::tryUnpackAck(QString const &m) {
    if ((bits_ & Varicode::JS8CallData) == Varicode::JS8CallData)
        return false;

    QString to, from;
    bool over = false;
    int type = 0, frames = 0, msgNum = 0;

    if (!Varicode::unpackAckFrame(m, &to, &from, &over, &type, &frames,
                                  &msgNum))
        return false;

    frameType_ = Varicode::FrameAck;
    ackTo_ = to;
    ackFrom_ = from;
    ackOver_ = over;
    ackType_ = type;
    ackFrames_ = frames;
    ackMsgNum_ = msgNum;

    QString what = QStringLiteral("OPS");
    if (type == 1) {
        what = frames == 1   ? QStringLiteral("WTR FRAME 1")
               : frames == 2 ? QStringLiteral("WTR FRAME 2")
                             : QStringLiteral("WTR FRAMES 1+2");
    } else if (type == 2) {
        what = QStringLiteral("TEXT #%1").arg(msgNum);
    }

    message_ = QStringLiteral("ACK TO %1 FROM %2 %3 %4 ")
                   .arg(to, from, what,
                        over ? QStringLiteral("OVER") : QStringLiteral("OUT"));

    return true;
}

/**
 * @private
 * @brief Try to unpack weather message, frame 1 or 2 (private)
 */
bool DecodedText::tryUnpackWeather(QString const &m) {
    if ((bits_ & Varicode::JS8CallData) == Varicode::JS8CallData)
        return false;

    Varicode::WxFrame1 f1;
    if (Varicode::unpackWxFrame1(m, &f1)) {
        static QStringList const iceNames = {"NONE", "LIGHT", "MODERATE",
                                             "HEAVY"};

        frameType_ = Varicode::FrameWeather;
        wxFrame_ = 1;
        wx1_ = f1;

        message_ =
            QStringLiteral("WTR 1/2 FROM %1 | TO %2 | %3 %4 | AIR %5C | "
                           "SEA %6C | ICE %7 ")
                .arg(f1.from, 5, 10, QChar('0'))
                .arg(f1.to == 0 ? QStringLiteral("ALL")
                                : QStringLiteral("%1").arg(f1.to, 3, 10,
                                                           QChar('0')))
                .arg(formatDm(f1.latMin, 2, QChar('N'), QChar('S')))
                .arg(formatDm(f1.lonMin, 3, QChar('E'), QChar('W')))
                .arg(wxRange(f1.airC, -63, 63))
                .arg(wxRange(f1.seaC, -14, 49))
                .arg(iceNames.at(f1.ice));

        return true;
    }

    Varicode::WxFrame2 f2;
    if (Varicode::unpackWxFrame2(m, &f2)) {
        frameType_ = Varicode::FrameWeather;
        wxFrame_ = 2;
        wx2_ = f2;

        message_ =
            QStringLiteral("WTR 2/2 ID %1 | WIND %2/%3KT | VIS %4NM | "
                           "CLOUD %5/10 %6 | WAVES %7/%8FT | SWELL %9/%10FT | "
                           "BARO %11MB ")
                .arg(f2.matchId, 4, 10, QChar('0'))
                .arg(wxDir(f2.windDir))
                .arg(wxHigh(f2.windKt, 63))
                .arg(wxVis(f2.visNm))
                .arg(f2.cloudTenths)
                .arg(Varicode::wxCloudTypeName(f2.cloudType))
                .arg(wxDir(f2.waveDir))
                .arg(wxHigh(f2.waveFt, 63))
                .arg(wxDir(f2.swellDir))
                .arg(wxHigh(f2.swellFt, 63))
                .arg(wxRange(f2.baroMb, 970, 1033));

        return true;
    }

    return false;
}

/**
 * @private
 * @brief Try to unpack TEXT message frame (private)
 */
bool DecodedText::tryUnpackText(QString const &m) {
    if ((bits_ & Varicode::JS8CallData) == Varicode::JS8CallData)
        return false;

    Varicode::TextFrame t;
    if (!Varicode::unpackTextFrame(m, &t))
        return false;

    frameType_ = Varicode::FrameText;
    textFrame_ = t;

    if (t.frameNo == 0) {
        message_ = QStringLiteral("TEXT 1/%1 #%2 FROM %3 TO %4: %5")
                       .arg(t.total)
                       .arg(t.msgNum)
                       .arg(t.from, textStation(t.to), t.text);
    } else {
        message_ = QStringLiteral("TEXT %1 #%2: %3")
                       .arg(t.frameNo + 1)
                       .arg(t.msgNum)
                       .arg(t.text);
    }

    return true;
}

// One line for the inbox once both weather frames are in hand.
QString DecodedText::weatherSummary(Varicode::WxFrame1 const &f1,
                                    Varicode::WxFrame2 const &f2) {
    static QStringList const iceNames = {"NONE", "LIGHT", "MODERATE", "HEAVY"};

    return QStringLiteral(
               "WTR FROM %1 | TO %2 | %3 %4 | AIR %5C | SEA %6C | ICE %7 | "
               "WIND %8/%9KT | VIS %10NM | CLOUD %11/10 %12 | "
               "WAVES %13/%14FT | SWELL %15/%16FT | BARO %17MB")
        .arg(f1.from, 5, 10, QChar('0'))
        .arg(f1.to == 0 ? QStringLiteral("ALL")
                        : QStringLiteral("%1").arg(f1.to, 3, 10, QChar('0')))
        .arg(formatDm(f1.latMin, 2, QChar('N'), QChar('S')))
        .arg(formatDm(f1.lonMin, 3, QChar('E'), QChar('W')))
        .arg(wxRange(f1.airC, -63, 63))
        .arg(wxRange(f1.seaC, -14, 49))
        .arg(iceNames.at(f1.ice))
        .arg(wxDir(f2.windDir))
        .arg(wxHigh(f2.windKt, 63))
        .arg(wxVis(f2.visNm))
        .arg(f2.cloudTenths)
        .arg(Varicode::wxCloudTypeName(f2.cloudType))
        .arg(wxDir(f2.waveDir))
        .arg(wxHigh(f2.waveFt, 63))
        .arg(wxDir(f2.swellDir))
        .arg(wxHigh(f2.swellFt, 63))
        .arg(wxRange(f2.baroMb, 970, 1033));
}
/******************************************************************************/
// Public Implementation
/******************************************************************************/

// Main constructor, used to interpret Decoded events emitted by the JS8
// decoder. This function used to be handled via parsing strings issued by
// the Fortran decoder.
//
// Of note here is the quality check; that was present in the previous code,
// but did not seem to be looking in the right place for the annotation that
// the Fortran decoded emitted.

/**
 * @brief Construct a new Decoded Text:: Decoded Text object
 *
 * @param decoded
 */
DecodedText::DecodedText(JS8::Event::Decoded const &decoded)
    : DecodedText(QString::fromStdString(decoded.data), decoded.type,
                  decoded.mode, decoded.quality < QUALITY_THRESHOLD,
                  decoded.utc, decoded.frequency, decoded.snr, decoded.xdt) {}

// Constructor used internally; we're basically taking advantage of the ability
// of this class to unpack, and as such this probably doesn't belong here, but
// keeping it aligned with the previous code for now.

/**
 * @brief Construct a new Decoded Text:: Decoded Text object
 *
 * @param frame
 * @param bits
 * @param submode
 */
DecodedText::DecodedText(QString const &frame, int const bits,
                         int const submode)
    : DecodedText(frame, bits, submode, false, 0, 0, 0.0f, 0.0f) {}

// Simple word split for free text messages; preallocate memory for
// efficiency; add whole message as item 0 to mimic regular expression
// capture list.

/**
 * @brief Get the message words
 *
 * @return QStringList
 */
QStringList DecodedText::messageWords() const {
    QStringList words;

    words.reserve(message_.count(' ') + 2);
    words.append(message_);
    words.append(message_.split(' ', Qt::SkipEmptyParts));

    return words;
}

// Format as a string suitable for appending to ALL.TXT. Original
// code has no space between time and SNR; matching that here.

/**
 * @brief Get the string representation suitable for ALL.TXT
 *
 * @return QString
 */
QString DecodedText::string() const {
    struct hour_minute_second hms = decode_time(time_);

    return QStringLiteral("%1:%2:%3%4 %5 %6 %7  %8         %9   ")
        .arg(hms.hour, 2, 10, QChar('0'))   // Right-aligned integer with 2
                                            // characters, padded with zeroes.
        .arg(hms.minute, 2, 10, QChar('0')) // Right-aligned integer with 2
                                            // characters, padded with zeroes.
        .arg(hms.second, 2, 10, QChar('0')) // Right-aligned integer with 2
                                            // characters, padded with zeroes.
        .arg(snr_, 3, 10, QChar(' '))       // Right-aligned integer with 3
                                            // characters, padded with spaces
        .arg(dt_, 4, 'f', 1) // Right-aligned float with 1 decimal point
        .arg(frequencyOffset_, 4, 10,
             QChar(' ')) // Right-aligned integer with 4 characters, passed with
                         // spaces
        .arg(submodeChar(submode_)) // Single character
        .arg(frame_)                // Fixed string, 12 characters
        .arg(bits_);                // Single 3-bit integer
}

/******************************************************************************/
