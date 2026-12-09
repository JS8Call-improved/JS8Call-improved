#ifndef OPSPHRASES_H
#define OPSPHRASES_H

// Operational phrase table for TEXT messages.
//
// The encoder, the decoder and the TEXT dialog all read this one table.
// Codes are 1-127 (0 means "no more phrases"). Every unit must run the SAME
// table: a code means whatever this table says it means. Bump
// kOpsPhraseTableVersion whenever you change a code or its text, and once
// units are fielded never renumber or reuse a code.
//
// *** DRAFT - have the phrases and the International Code of Signals flag
// *** meanings reviewed against approved USCG sources before fielding.
// *** SOS and MAYDAY here are text messages only; they do not replace
// *** distress procedures or the distress channels.
//
// The category is for a future grouped picker and is never sent.

constexpr int kOpsPhraseTableVersion = 2;

struct OpsPhrase {
    int code;             // 1-127
    char const *text;     // upper case
    char const *category; // display only
};

inline constexpr OpsPhrase kOpsPhrases[] = {
    {1, "ROGER", "RADIO"},
    {2, "WILCO", "RADIO"},
    {3, "AFFIRMATIVE", "RADIO"},
    {4, "NEGATIVE", "RADIO"},
    {5, "STAND BY", "RADIO"},
    {6, "SAY AGAIN", "RADIO"},
    {7, "RADIO CHECK", "RADIO"},
    {8, "LOUD AND CLEAR", "RADIO"},
    {9, "WEAK BUT READABLE", "RADIO"},
    {10, "UNREADABLE", "RADIO"},
    {11, "BREAK BREAK", "RADIO"},
    {12, "CORRECTION", "RADIO"},
    {13, "DISREGARD", "RADIO"},
    {14, "MORE TO FOLLOW", "RADIO"},
    {15, "SOS", "CALLOUT"},
    {16, "MAYDAY", "CALLOUT"},
    {17, "PAN PAN", "CALLOUT"},
    {18, "SECURITE", "CALLOUT"},
    {19, "SEMPER PARATUS", "CREW"},
    {20, "BRAVO ZULU", "CREW"},
    {21, "BELAY", "CREW"},
    {22, "ANCHORS AWEIGH", "CREW"},
    {23, "MUSTER", "CREW"},
    {24, "ALL PERSONNEL ACCOUNTED FOR", "CREW"},
    {25, "UNDERWAY", "STATUS"},
    {26, "ANCHORED", "STATUS"},
    {27, "MOORED", "STATUS"},
    {28, "NOT UNDER COMMAND", "STATUS"},
    {29, "RESTRICTED IN ABILITY TO MANEUVER", "STATUS"},
    {30, "CONSTRAINED BY DRAFT", "STATUS"},
    {31, "ENGAGED IN FISHING", "STATUS"},
    {32, "UNDER TOW", "STATUS"},
    {33, "TOWING", "STATUS"},
    {34, "DEAD IN THE WATER", "STATUS"},
    {35, "ON SCENE", "STATUS"},
    {36, "DEPARTING SCENE", "STATUS"},
    {37, "RETURNING TO PORT", "STATUS"},
    {38, "ETA DELAYED", "STATUS"},
    {39, "POSITION UNCHANGED", "STATUS"},
    {40, "ENGINE FAILURE", "CASUALTY"},
    {41, "LOSS OF PROPULSION", "CASUALTY"},
    {42, "LOSS OF STEERING", "CASUALTY"},
    {43, "MECHANICAL PROBLEM", "CASUALTY"},
    {44, "COLLISION", "CASUALTY"},
    {45, "GROUNDING", "CASUALTY"},
    {46, "CAPSIZING", "CASUALTY"},
    {47, "SINKING", "CASUALTY"},
    {48, "FLOODING", "CASUALTY"},
    {49, "FLOODING CONTROLLED", "CASUALTY"},
    {50, "ENGINE ROOM FIRE", "CASUALTY"},
    {51, "ELECTRICAL FIRE", "CASUALTY"},
    {52, "FUEL FIRE", "CASUALTY"},
    {53, "GALLEY FIRE", "CASUALTY"},
    {54, "CARGO FIRE", "CASUALTY"},
    {55, "FIRE ENGAGED", "CASUALTY"},
    {56, "FIRE CONTAINED", "CASUALTY"},
    {57, "FIRE EXTINGUISHED", "CASUALTY"},
    {58, "EXPLOSION", "CASUALTY"},
    {59, "WHITE SMOKE", "CASUALTY"},
    {60, "BLACK SMOKE", "CASUALTY"},
    {61, "GRAY SMOKE", "CASUALTY"},
    {62, "TOXIC GAS", "CASUALTY"},
    {63, "CARBON MONOXIDE", "CASUALTY"},
    {64, "MAN OVERBOARD", "CASUALTY"},
    {65, "MEDICAL EMERGENCY", "CASUALTY"},
    {66, "ABANDON SHIP", "CASUALTY"},
    {67, "REQUEST OPS STATUS", "REQUEST"},
    {68, "REQUEST POSITION", "REQUEST"},
    {69, "REQUEST WEATHER UPDATE", "REQUEST"},
    {70, "REQUEST ADDITIONAL UNITS", "REQUEST"},
    {71, "REQUEST ASSISTANCE", "REQUEST"},
    {72, "REQUEST MEDICAL ASSISTANCE", "REQUEST"},
    {73, "REQUEST MEDEVAC", "REQUEST"},
    {74, "REQUEST TOW", "REQUEST"},
    {75, "REQUEST FUEL", "REQUEST"},
    {76, "REQUEST FIREFIGHTING ASSISTANCE", "REQUEST"},
    {77, "REQUEST AIR SUPPORT", "REQUEST"},
    {78, "PERFORMING INTERDICTION", "OPS"},
    {79, "BOARDING IN PROGRESS", "OPS"},
    {80, "BOARDING COMPLETE", "OPS"},
    {81, "SUSPECT VESSEL SIGHTED", "OPS"},
    {82, "INCOMING INTELLIGENCE", "OPS"},
    {83, "HOLD POSITION", "OPS"},
    {84, "PROCEED AS DIRECTED", "OPS"},
    {85, "LAW ENFORCEMENT ACTION IN PROGRESS", "OPS"},
    {86, "SEARCH AND RESCUE IN PROGRESS", "SAR"},
    {87, "PERFORMING SECTOR SEARCH (VS)", "SAR"},
    {88, "PERFORMING EXPANDING SQUARE SEARCH (SS)", "SAR"},
    {89, "PERFORMING PARALLEL TRACK SEARCH (PS)", "SAR"},
    {90, "PERFORMING CREEPING LINE SEARCH (CS)", "SAR"},
    {91, "PERFORMING TRACKLINE SEARCH (TS)", "SAR"},
    {92, "PERFORMING BARRIER SEARCH (BS)", "SAR"},
    {93, "SEARCH COMPLETE NEGATIVE CONTACT", "SAR"},
    {94, "SURVIVORS LOCATED", "SAR"},
    {95, "SURVIVORS RECOVERED", "SAR"},
    {96, "DEBRIS FIELD SIGHTED", "SAR"},
    {97, "FLAG ALFA - DIVER BELOW, KEEP WELL CLEAR AT SLOW SPEED", "FLAG"},
    {98, "FLAG BRAVO - DANGEROUS GOODS", "FLAG"},
    {99, "FLAG DELTA - KEEP CLEAR, MANEUVERING WITH DIFFICULTY", "FLAG"},
    {100, "FLAG FOXTROT - I AM DISABLED, COMMUNICATE WITH ME", "FLAG"},
    {101, "FLAG JULIET - ON FIRE WITH DANGEROUS CARGO, KEEP CLEAR", "FLAG"},
    {102, "FLAG KILO - I WISH TO COMMUNICATE WITH YOU", "FLAG"},
    {103, "FLAG LIMA - STOP YOUR VESSEL INSTANTLY", "FLAG"},
    {104, "FLAG MIKE - VESSEL STOPPED, MAKING NO WAY", "FLAG"},
    {105, "FLAG UNIFORM - YOU ARE RUNNING INTO DANGER", "FLAG"},
    {106, "FLAG VICTOR - I REQUIRE ASSISTANCE", "FLAG"},
    {107, "FLAG WHISKEY - I REQUIRE MEDICAL ASSISTANCE", "FLAG"},
    {108, "FLAG YANKEE - I AM DRAGGING MY ANCHOR", "FLAG"},
    {109, "WEATHER DETERIORATING", "WEATHER"},
    {110, "WEATHER IMPROVING", "WEATHER"},
    {111, "GALE WARNING", "WEATHER"},
    {112, "STORM WARNING", "WEATHER"},
    {113, "FOG REPORTED", "WEATHER"},
};

inline constexpr int kOpsPhraseCount =
    sizeof(kOpsPhrases) / sizeof(kOpsPhrases[0]);

#endif // OPSPHRASES_H
