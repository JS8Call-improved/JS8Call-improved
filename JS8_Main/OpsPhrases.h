#ifndef OPSPHRASES_H
#define OPSPHRASES_H

// Operational phrase table for TEXT messages.
//
// The encoder, the decoder and the TEXT dialog all read this one table.
// Codes are 1-127 (0 means "no more phrases"). Every unit must run the SAME
// table: a code means whatever this table says it means. Bump
// kOpsPhraseTableVersion whenever you change a code or its text.
//
// *** PLACEHOLDERS - replace with your approved phrase list. ***

constexpr int kOpsPhraseTableVersion = 1;

struct OpsPhrase {
    int code;         // 1-127
    char const *text; // upper case
};

inline constexpr OpsPhrase kOpsPhrases[] = {
    {1, "ROGER"},
    {2, "WILCO"},
    {3, "AFFIRMATIVE"},
    {4, "NEGATIVE"},
    {5, "STAND BY"},
    {6, "SAY AGAIN"},
    {7, "UNDERWAY"},
    {8, "ANCHORED"},
    {9, "ARRIVED ON SCENE"},
    {10, "DEPARTING SCENE"},
    {11, "POSITION UNCHANGED"},
    {12, "ETA DELAYED"},
    {13, "RETURNING TO PORT"},
    {14, "REQUEST FUEL"},
    {15, "REQUEST ASSISTANCE"},
    {16, "REQUEST MEDEVAC"},
    {17, "REQUEST WEATHER UPDATE"},
    {18, "MECHANICAL PROBLEM"},
    {19, "ALL PERSONNEL ACCOUNTED FOR"},
    {20, "SEARCH COMPLETE NEGATIVE CONTACT"},
    {21, "CONTACT SIGHTED"},
    {22, "COMMS CHECK"},
};

inline constexpr int kOpsPhraseCount =
    sizeof(kOpsPhrases) / sizeof(kOpsPhrases[0]);

#endif // OPSPHRASES_H
