/*
    File: chords.h
    Version: 1.0

    GUITAR CHORD ANALYSER
    Chord correlation data
    
    Author: Ashley Piper
*/

#pragma once
#include "notes.h"

#define MAXTITLELENGTH 4

// Format: note1, note2, note3, then title characters, 254 to end title (except last entry which uses 255)
// Each chord uses its 3 correct fundamental pitch classes within guitar range (E2 to E6)
// Chord intervals:
//   Major:      R  +  M3(+4 semitones)  +  P5(+7 semitones)
//   Minor:      R  +  m3(+3)            +  P5(+7)
//   Dom 7th:    R  +  M3(+4)            +  m7(+10)
//   Major 7th:  R  +  M3(+4)            +  M7(+11)
//   Minor 7th:  R  +  m3(+3)            +  m7(+10)
//   sus2:       R  +  M2(+2)            +  P5(+7)
//   sus4:       R  +  P4(+5)            +  P5(+7)
//   Diminished: R  +  m3(+3)            +  d5(+6)
//   Augmented:  R  +  M3(+4)            +  A5(+8)

const unsigned char chords[] = {

// E  major: E  G# B
NOTE_B4, NOTE_D5, NOTE_Gs4, NOTE_E4, NOTE_Gs3, NOTE_Fs5,   'E', 254,
// Em7:  G  A# D
NOTE_B3, NOTE_D4, NOTE_A4, NOTE_E5, NOTE_Fs5, NOTE_G4,     'E', 'm', '7', 254,
// F  major: F  A  C
NOTE_F3, NOTE_C4, NOTE_F4, NOTE_A4, NOTE_C5,  NOTE_A4,     'F', 254,
// G  major: G  B  D
NOTE_B3, NOTE_D4, NOTE_G3, NOTE_G4, NOTE_A4, NOTE_B4,      'G', 254,
// Gsus2:  G  A  D
NOTE_G4, NOTE_C4, NOTE_A4, NOTE_D5, NOTE_E4, NOTE_G5,      'G', 's', '2', 254,
// G# major: G# C  D#
NOTE_Gs4, NOTE_C5, NOTE_Ds5, NOTE_Gs4, NOTE_C5, NOTE_Ds5,  'G', '#', 254,
// A  major: A  C# E
NOTE_Cs4, NOTE_A3, NOTE_E4, NOTE_A4, NOTE_Cs4, NOTE_B4,    'A', 254, 
// A# major: A# D  F
NOTE_D5, NOTE_As4, NOTE_As3, NOTE_F4, NOTE_D5, NOTE_C5,    'A', '#', 254,
// B  major: B  D# F#
NOTE_Cs5, NOTE_B4, NOTE_B3, NOTE_Fs5, NOTE_Ds4, NOTE_Fs4,  'B', 254,
// C  major: C  E  G
NOTE_C4, NOTE_G3, NOTE_E3, NOTE_E4, NOTE_G4, NOTE_B4,      'C', 254,
// C# major: C# F  G#
NOTE_Gs3, NOTE_G3, NOTE_Gs4, NOTE_Cs4, NOTE_Cs3, NOTE_Cs5, 'C', '#', 254,
// D  major: D  F# A
NOTE_A4, NOTE_A3, NOTE_E4, NOTE_Fs4, NOTE_Cs5, NOTE_D5,    'D', 254,
// D# major: D# G  A#
NOTE_G4, NOTE_As3, NOTE_Ds3, NOTE_Ds3, NOTE_F5, NOTE_G5,   'D', '#', 254,
// F# major: F# A# C#
NOTE_Fs3, NOTE_As3, NOTE_Cs3, NOTE_Gs4, NOTE_Gs4, NOTE_Cs3,  'F', '#', 254,

255 // end of chords[]
};