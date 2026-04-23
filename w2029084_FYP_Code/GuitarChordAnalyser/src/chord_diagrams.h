/*
    File: chord_diagrams.h
    Version: 2.0

    GUITAR CHORD ANALYSER
    Definitions and data for chord diagrams
    
    Author: Ashley Piper
*/

// chordData[][x] index definitions
#define STRINGS_TO_PLAY 0
#define FRET_1          1
#define FRET_2          2
#define FRET_3          3
#define FRET_4          4
#define FRET_INDEX      5
#define FINGER_1        6
#define FINGER_2        7
#define FINGER_3        8
#define FINGER_4        9
#define FINGER_5        10
#define FINGER_6        11

// Mask values for bit value extraction
#define STRING_1_MASK  1
#define STRING_2_MASK  2
#define STRING_3_MASK  4
#define STRING_4_MASK  8
#define STRING_5_MASK  16
#define STRING_6_MASK  32

const char chordList[] = {

// ===================== MAJOR CHORDS =====================
"E major\n" // E  major
"F major\n" // F  major
"F# major\n" // F# major
"G major\n" // G major
"G# major\n" // G# major
"A major\n" // A  major
"A# major\n" // A# major
"B major\n" // B  major
"C major\n"// C  major
"C# major\n" // C# major
"D major\n" // D  major
"D# major\n" // D# major

// ===================== MINOR CHORDS =====================
"E minor\n" // E minor
"F minor\n" // F minor
"F# minor\n" // F# minor
"G minor\n" // G minor
"G# minor\n" // G# minor
"A minor\n" // A minor
"A# minor\n" // A# minor
"B minor\n" // B minor
"C minor\n" // C minor
"C# minor\n" // C# minor
"D minor\n" // D minor
"D# minor" // D # minor
};

/*
// ===================== DOMINANT 7th CHORDS =====================
"E7\n" // E7
"F7\n" // F7
"F#7\n" // F#7
"G7\n" // G7
"G#7\n" // G#7
"A7\n" // A7
"A#7\n" // A#7
"B7\n" // B7
"C7\n" // C7
"C#7\n" // C#7
"D7\n" // D7
"D#7\n" // D#7

// ===================== MAJOR 7th CHORDS =====================
"EM7\n"
"FM7\n"
"F#M7\n"
"GM7\n"
"G#M7\n"
"AM7\n"
"A#M7\n"
"BM7\n"
"CM7\n"
"C#M7\n"
"DM7\n"
"D#M7\n"

// ===================== MINOR 7th CHORDS =====================
"Em7\n"
"Fm7\n"
"F#m7\n"
"Gm7\n"
"G#m7\n"
"Am7\n"
"A#m7\n"
"Bm7\n"
"Cm7\n"
"C#m7\n"
"Dm7\n"
"D#m7\n"

// ===================== SUSPENDED 2nd CHORDS =====================
"Es2\n"
"Fs2\n"
"F#s2\n"
"Gs2\n"
"G#s2\n"
"As2\n"
"A#s2\n"
"Bs2\n"
"Cs2\n"
"C#s2\n"
"Ds2\n"
"D#s2\n"

// ===================== SUSPENDED 4th CHORDS =====================
"Es4\n"
"Fs4\n"
"F#s4\n"
"Gs4\n"
"G#s4\n"
"As4\n"
"A#s4\n"
"Bs4\n"
"Cs4\n"
"C#s4\n"
"Ds4\n"
"D#s4\n"

// ===================== DIMINISHED CHORDS =====================
"Edm\n"
"Fdm\n"
"F#dm\n"
"Gdm\n"
"G#dm\n"
"Adm\n"
"A#dm\n"
"Bdm\n"
"Cdm\n"
"C#dm\n"
"Ddm\n"
"D#dm\n"

// ===================== AUGMENTED CHORDS (R + M3 + A5) =====================
"Eag\n"
"Fag\n"
"F#ag\n"
"Gag\n"
"G#ag\n"
"Aag\n"
"A#ag\n"
"Bag\n"
"Cag\n"
"C#ag\n"
"Dag\n"
"D#ag"
};
*/

// Data for chord representation on a chord diagram
//
// Chords are in the order defined above
//
// strings, fret1, fret2, fret3, fret4, fret_index, finger1, finger2, finger3, finger4, finger5, finger6
//
// strings - binary representation of strings to be strummed where least significant bit is string 1 (high E)
// fret1 - binary representation of 1st fret from index fret for each string where least significant bit is string 1 (high E)
// fret2 - binary representation of 2nd fret from index fret for each string where least significant bit is string 1 (high E)
// fret3 - binary representation of 3rd fret from index fret for each string where least significant bit is string 1 (high E)
// fret4 - binary representation of 4th fret from index fret for each string where least significant bit is string 1 (high E)
// fret_index - index fret number
// finger1 - identification of finger to fret with on string 1 (high E)
// finger2 - identification of finger to fret with on string 2 (B)
// finger3 - identification of finger to fret with on string 3 (G)
// finger4 - identification of finger to fret with on string 4 (D)
// finger5 - identification of finger to fret with on string 5 (A)
// finger6 - identification of finger to fret with on string 6 (low E)

const char chordData[][12] = {

// ===================== MAJOR CHORDS =====================
{63, 4, 24, 0, 0, '0', ' ', ' ', '1', '3', '2', ' '}, // E  major
{15, 3, 4, 8, 0, '0', '2', '1', '3', '4', ' ', ' '}, // F  major
{63, 0, 35, 4, 24, '0', '1', '1', '2', '4', '3', '1'}, // F# major
{63, 0, 16, 33, 0, '0', '3', ' ', ' ', ' ', '1', '2'}, // G  major
{15, 14, 0, 0, 1, '0', '4', '1', '1', '1', ' ', ' '}, // G# major
{31, 0, 14, 0, 0, '0', ' ', '3', '2', '1', ' ', ' '}, // A  major
{63, 0, 35, 4, 24, '4', '1', '1', '2', '4', '3', '1'}, // A# major
{31, 17, 0, 14, 0, '0', ' ', '4', '3', '2', ' ', ' '}, // B  major
{31, 2, 8, 16, 0, '0', ' ', '1', ' ', '2', '3', ' '}, // C  major
{63, 0, 35, 4, 24, '7', '1', '1', '2', '4', '3', '1'}, // C# major
{15, 0, 5, 2, 0, '0', '2', '3', '1', ' ', ' ', ' '}, // D  major
{63, 0, 35, 4, 24, '9', '1', '1', '2', '4', '3', '1'}, // D# major

// ===================== MINOR CHORDS =====================
{63, 0, 24, 0, 0, '0', ' ', ' ', ' ', '3', '2', ' '}, // E minor
{63, 39, 0, 24, 0, '0', '1', '1', '1', '4', '3', '1'}, // F minor
{63, 39, 0, 24, 0, '1', '1', '1', '1', '4', '3', '1'}, // F# minor
{63, 39, 0, 24, 0, '2', '1', '1', '1', '4', '3', '1'}, // G minor
{63, 39, 0, 24, 0, '3', '1', '1', '1', '4', '3', '1'}, // G# minor
{31, 2, 12, 0, 0, '0', ' ', '1', '3', '2', ' ', ' '}, // A minor
{31, 17, 2, 12, 0, '0', '1', '2', '4', '3', '1', ' '}, // A# minor
{31, 0, 17, 2, 12, '0', '1', '2', '4', '3', '1', ' '}, // B minor
{31, 17, 2, 12, 0, '2', '1', '2', '4', '3', '1', ' '}, // C minor
{31, 17, 2, 12, 0, '3', '1', '2', '4', '3', '1', ' '}, // C# minor
{15, 1, 4, 2, 0, '0', '1', '3', '2', ' ', ' ', ' '}, // D minor
{31, 17, 2, 12, 0, '5', '1', '2', '4', '3', '1', ' '}}; // D# minor

/*
// ===================== DOMINANT 7th CHORDS (R + M3 + m7) =====================
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // E7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // F7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // F#7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // G7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // G#7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // A7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // A#7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // B7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // C7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // C#7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // D7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // D#7

// ===================== MAJOR 7th CHORDS =====================
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Emaj7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Fmaj7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // F#maj7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Gmaj7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // G#maj7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Amaj7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // A#maj7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Bmaj7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Cmaj7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // C#maj7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Dmaj7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // D#maj7

// ===================== MINOR 7th CHORDS (R + m3 + m7) =====================
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Em7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Fm7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // F#m7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Gm7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // G#m7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Am7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // A#m7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Bm7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Cm7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // C#m7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Dm7
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // D#m7

// ===================== SUSPENDED 2nd CHORDS =====================
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Esus2
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Fsus2
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // F#sus2
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Gsus2
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // G#sus2
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Asus2
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // A#sus2
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Bsus2
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Csus2
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // C#sus2
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Dsus2
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // D#sus2

// ===================== SUSPENDED 4th CHORDS =====================
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Esus4
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Fsus4
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // F#sus4
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Gsus4
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // G#sus4
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Asus4
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // A#sus4
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Bsus4
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Csus4
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // C#sus4
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Dsus4
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // D#sus4

// ===================== DIMINISHED CHORDS =====================
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Edim
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Fdim
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // F#dim
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Gdim
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // G#dim
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Adim
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // A#dim
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Bdim
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Cdim
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // C#dim
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Ddim
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // D#dim

// ===================== AUGMENTED CHORDS =====================
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Eaug
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Faug
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // F#aug2
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Gaug
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // G#aug
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Aaug
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // A#aug
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Baug
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Caug
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // C#aug
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}, // Daug
{0, 0, 0, 0, 0, '0', ' ', ' ', ' ', ' ', ' ', ' '}}; // D#aug
*/