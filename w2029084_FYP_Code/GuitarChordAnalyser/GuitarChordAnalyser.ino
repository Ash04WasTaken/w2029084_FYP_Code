/*
    File: GuitarChordAnalyser.ino
    Version: 14

    GUITAR CHORD ANALYSER
    
    
    Author: Ashley Piper
*/

#include <CustomLVGLConfig.h>
#include "Arduino_H7_Video.h"
#include "Arduino_GigaDisplayTouch.h"
#include "lvgl.h"
#include "src\GUI.h" 
#include "src\chords.h"
#include "src\notes.h"

#include <PDM.h>
#include <arduinoFFT.h> 
#include <math.h>


//
// Compile options
//

//#define DCHORD //use a presampled chord for testing purposes
#ifdef DCHORD
#include "src\DCHORD.h"
#endif

//#define MYSERIAL // enable the serial output for debugging. Will require a connection to Serial Monitor to run
#ifdef MYSERIAL
//#define DEBUGMATCHCHORDS
//#define DEBUGFINDFUN
//#define DEBUGFINDPEAKS
//#define DEBUGPROCESSFFT
//#define PRINTSAMPLES
  #define OUTPUTNOTEBIN // use to output note indexes for producing chord table
//#define TESTSAMPLE // use generated waveform not microphone data
#endif


//
// Definitions
//

#define SAMPLES 2048  // Number of samples (must be a power of 2) 
// Sampling frequency 4000 and samples 2048 therefore approximately 0.5 second update rate

#define FFTSAMPLES 8192  // Number of FFT samples (must be a power of 2)
// 8192 FFT samples will produce 4096 frequency output from the FFT which at a sampling rate of 4000 will give a resolution of approximately 1Hz.

#define SAMPLING_FREQ 4000  // Sampling frequency in Hz// not sure what the filtering of this signal will be like. If reduce the sampling rate will aliasing be an issue
// Need to be able to differentiate between signals separated by ~4Hz at 80Hz so need a resolution of ~2Hz. 


// resolution = SAMPLING_FREQ / FFTSAMPLES
// frequency range = DC to SAMPLING_FREQ / 2 - SAMPLING_FREQ / FFTSAMPLES 

#define TWOPI 6.28318530718
#define HIGHESTNOTEINDEX 70 // As5
#define LOWESTNOTEINDEX 21 // A1

void addSamplesAndPad(void);
void addSlidingSamples(void);
void fillvRealWithSamples(void);
void processFFT(void);
void match2Chord(float);
short generateArtificialNotes(void);
void thresholdFiltering(float);
float noteWindow(void);
float frequencyFromIndex(unsigned char);
unsigned char calcNeedlePosition(unsigned char, float);
float findPlayedFrequency(unsigned char);
unsigned char noteIndexFromFrequency(float);
int FFTBinFromFrequency(float);
float sinePoint(unsigned char);
unsigned char findPeakCloseToTarget(unsigned char);

short audioSampleArray[FFTSAMPLES];

// Arrays to hold all the data for passing to the FFT
float vReal[FFTSAMPLES];
float vImag[FFTSAMPLES];

// Buffer to read samples into, each sample is 16-bits 
short sampleBuffer[SAMPLES];

float allNotesArray[HIGHESTNOTEINDEX];

// Number of audio samples read
volatile int samplesRead;

unsigned long int timePoint = 0;
unsigned char lastChord = 0;
unsigned char lastMode = 255;

ArduinoFFT<float> FFT = ArduinoFFT<float>(vReal, vImag, FFTSAMPLES, SAMPLING_FREQ);
Arduino_H7_Video          Display(800, 480, GigaDisplayShield);
Arduino_GigaDisplayTouch  TouchDetector;


void setup() {
    
  #ifdef MYSERIAL
  Serial.begin(115200);
  while (!Serial);
  Serial.println("SERIAL defined!");
  #endif

  Display.begin();
  TouchDetector.begin();

  initDisplay();
  
  // Configure the data receive callback
  PDM.onReceive(onPDMdata);
  PDM.setBufferSize(SAMPLES);

  // Initialize PDM with:
  // - one channel (mono mode)
  // 4 kHz
  if (!PDM.begin(1, SAMPLING_FREQ)) {
    #ifdef MYSERIAL
    Serial.println("Failed to start PDM!");
    #endif
    while (1);    
  }
      
  // Clear audioSampleArray before using
  for (int scan = 0; scan < FFTSAMPLES; scan ++){
    audioSampleArray[scan] = 0;
  }
}


void loop() {
  
  lv_timer_handler(); // Service LVGL display engine
  delay(10); // Short delay to prevent lv_timer_handler() being called too often

  if (lastMode != getMode()) {
    lastMode = getMode();
    
    switch(getMode()) {
      case DETECT_MODE:

      //Set gain        
      PDM.setGain(6); 
      break;
        
      case TUNER_MODE:
      default: 

      //Set gain        
      PDM.setGain(1);
    }
  }
 
  // Wait for samples to be read
  if (samplesRead) {
    // This should happen every samplesRead / SAMPLING_FREQ
    float arrayMean;
        
    switch(getMode()) {
      case DETECT_MODE:
        addSamplesAndPad();
        break;
      
      case TUNER_MODE:
      default: 
        addSlidingSamples();
        break; 
    }
    
    // Copy audioSampleArray to vReal before FFTing
    fillvRealWithSamples();

    // Do FFT of samples
    // Using samplesRead or half FFTSAMPLES instead of SAMPLES to window only the section of the array that is populated with waveform.
    processFFT();
    
    // Populate allNotesArray with peaks from vReal and find the mean value of the values in allNotesArray 
    arrayMean = noteWindow();
    
    // Now have populated notes so now need to remove all the low level stuff that is caused by noise
    thresholdFiltering(arrayMean);
                  
    switch(getMode()) {
      case DETECT_MODE:
        match2Chord(arrayMean);
        break;
      
      case TUNER_MODE: {
        float playedFrequency;
        unsigned char biggestNoteIndex;
        unsigned char playedNoteIndex, needlePosition;
        
        biggestNoteIndex = findPeakCloseToTarget(getTargetNote());
        
        playedFrequency = findPlayedFrequency(biggestNoteIndex);
          
        needlePosition = calcNeedlePosition(getTargetNote(), playedFrequency);
        
        playedNoteIndex = noteIndexFromFrequency(playedFrequency);
                  
        if (playedNoteIndex < HIGHESTNOTEINDEX) {
          setTuningMeter(needlePosition);
          setCurrentNote(playedNoteIndex);
        }
        else {
          setTuningMeter(255);
          setCurrentNote(255);              
        }
        break;
      }

      case DIAGRAM_MODE:
      default:
        // Handled by GUI so no need to do anything here
        break;
    }
    
    // Clear the read count
    samplesRead = 0;
  }
}


//
// Callback function to process the data from the PDM microphone
// NOTE: This callback is executed as part of an ISR
// 
void onPDMdata() {
  
  // Query the number of available bytes
  int bytesAvailable = PDM.available();
  
  // Read into the sample buffer
  int bytesRead = PDM.read(sampleBuffer, bytesAvailable); // Data in sampleBuffer is 16 bit
  
  // 16-bit, 2 bytes per sample
  samplesRead = bytesRead / 2;
}


//
// Add sample data to audioSampleArray[] and pad with zeros
//
void addSamplesAndPad(void) {
  
  for (int scan = 0; scan < samplesRead; scan ++) {
    #ifdef TESTSAMPLE
    audioSampleArray[scan] = generateArtificialNotes(); // use generated notes
    #else 
    audioSampleArray[scan] = sampleBuffer[scan];
    #endif
  }

  // Pad rest of array with zeros
  for (int scan = samplesRead; scan < FFTSAMPLES; scan ++) {
    audioSampleArray[scan] = 0; // clear rest of array
  }
}  

        
//
// Add samples into an array overwriting the oldest data in the array 
// Slide the new data into the end of the array and push the old data out of the front
// Scan from beginning + samplesRead and put to scan - samplesRead 
// Do this until SAMPLES - samplesRead then add samplesRead
// Move data in audioSampleArray forward by amount in sampleRead
//        
void addSlidingSamples(void) {
  
  int source = samplesRead;
  int scanEnd = FFTSAMPLES-samplesRead;
  
  for (int scan = 0; scan < scanEnd; scan ++) {
    audioSampleArray[scan] = audioSampleArray[source];
    source ++;
  }
  
  // Fill end of audioSampleArray with newly acquired samples
  for (int scan = 0; scan < samplesRead; scan ++) {
    #ifdef TESTSAMPLE
    audioSampleArray[scanEnd] = generateArtificialNotes(); // use generated notes
    #else
    audioSampleArray[scanEnd] = sampleBuffer[scan];
    #endif
    scanEnd ++;
  }
}


//
// Copy audioSampleData into vReal array for FFT processing
// Clear vImag array
// 
void fillvRealWithSamples(void) {
  
  for (int scan = 0; scan < FFTSAMPLES; scan ++) {
    vImag[scan] = 0; // clear vImag before using
    vReal[scan] = (float)audioSampleArray[scan];
    
    #ifdef PRINTSAMPLES
    Serial.print(scan);
    Serial.print(",");
    Serial.print(vReal[scan]);
    Serial.println(" ");
    #endif
  }
}


//
// Using samplesRead or half FFTSAMPLES insead of SAMPLES to window only the section of the array that is populated with waveform.
//
void processFFT(void) {
  
  if (getMode() == TUNER_MODE)
      FFT.windowing(vReal, FFTSAMPLES, FFTWindow::Hann, FFTDirection::Forward, nullptr, false); // vReal has data so needs to be windowed
  else
    FFT.windowing(vReal, samplesRead, FFTWindow::Hamming, FFTDirection::Forward, nullptr, false); // Only samplesRead of vReal has data so needs to be windowed
 
  FFT.compute(vReal, vImag, FFTSAMPLES, FFT_FORWARD); // Compute FFT
    
  FFT.complexToMagnitude(vReal, vImag, FFTSAMPLES); // Compute magnitudes
    
  #ifdef DCHORD // use a recorded FFT instead of a live one
  for (int scan = 0; scan < FFTSAMPLES / 2; scan ++) {
    // Convert to log10
    vReal[scan] = log10f(sampleDChord[scan]);
  }
  #endif

  for (int scan = 0; scan < FFTSAMPLES / 2; scan ++) {
    // Convert to log10
    vReal[scan] = log10f(vReal[scan]);
  }
}


// Read the chord table one at a time and look to see if all the frequencies in the chord table have a value in allNotesArray.
// Also check that the first note pointed to by the chord table is larger than the second note.
// This is how to differentiate between chords of the same type e.g. E and Em7 which have all the same 
// frequency components but of different amplitudes.
void match2Chord(float arrayMean) {
  
  char chordTitle[MAXTITLELENGTH + 1];

  unsigned char note1Index, note2Index, note3Index, note4Index, note5Index, note6Index;
  unsigned char matches = 0, chordCount = 1;
  
  // Get the six chord notes from chords[] then check if there is a match
  for (int scan = 0; scan < 32000; ) {
    if (chords[scan] == 255) return; // end of chords
    
    // Get the individual chord notes from the chord table
    note1Index = chords[scan];
    scan ++;
    if (chords[scan] == 255) return; // end of chords
    note2Index = chords[scan];
    scan ++;
    if (chords[scan] == 255) return; // end of chords
    note3Index = chords[scan];
    scan ++;
    if (chords[scan] == 255) return; // end of chords
    note4Index = chords[scan];
    scan ++;
    if (chords[scan] == 255) return; // end of chords
    note5Index = chords[scan];
    scan ++;
    if (chords[scan] == 255) return; // end of chords
    note6Index = chords[scan];
    scan ++;
    if (chords[scan] == 255) return; // end of chords
   
    for (int scanTitle = 0; scanTitle < MAXTITLELENGTH; scanTitle ++) {
      if ((chords[scan] == 254) || chords[scan] == 255) {
        chordTitle[scanTitle] = '\0'; // end of title
        break;
      }

      chordTitle[scanTitle] = (char)chords[scan];
      scan ++;
    }
    chordTitle[MAXTITLELENGTH] = '\0'; // ensure chordTitle always ends with '\0'
    
    #ifdef DEBUGMATCHCHORDS
    Serial.print(chordTitle);
    Serial.println("");
    #endif
    
    // See if the current chord matches all six of the notes detected.
    // Check to see if the six chord notes are in Notes[] and that the first note in chord table is bigger than the second note
    matches = 0;
    if (allNotesArray[note1Index] > arrayMean) {
      matches++;
    }
  
    if (allNotesArray[note2Index] > arrayMean && allNotesArray[note1Index] > allNotesArray[note2Index]) {
      matches++;
    }
  
    if (allNotesArray[note3Index] > arrayMean) {
      matches++;
    }
    
    if (allNotesArray[note4Index] > arrayMean) {
      matches++;
    }
  
    if (allNotesArray[note5Index] > arrayMean) {
      matches++;
    }
  
    if (allNotesArray[note6Index] > arrayMean) {
      matches++;
    }
  
    #ifdef DEBUGMATCHCHORDS // Display how many matches and what amplitude was in the expected locations
    Serial.print("Matches:");
    Serial.print(matches);
    Serial.print(" ");
    Serial.print(note1Index);
    Serial.print(" ");
    Serial.print(allNotesArray[note1Index]);
    Serial.print(" ");
    Serial.print(note2Index);
    Serial.print(" ");
    Serial.print(allNotesArray[note2Index]);
    Serial.print(" ");
    Serial.print(note3Index);
    Serial.print(" ");
    Serial.print(allNotesArray[note3Index]);
    Serial.print(" ");
    Serial.print(note4Index);
    Serial.print(" ");
    Serial.print(allNotesArray[note4Index]);
    Serial.print(" ");
    Serial.print(note5Index);
    Serial.print(" ");
    Serial.print(allNotesArray[note5Index]);
    Serial.print(" ");
    Serial.print(note6Index);
    Serial.print(" ");
    Serial.print(allNotesArray[note6Index]);
    Serial.print(" ");
    Serial.println("");
    #endif
    
    // if matches == 6 the notes meet the requirements of the chord!!!!
    if (matches == 6){
      if (chordCount == lastChord && chordCount != 0) {
        #ifdef MYSERIAL
        Serial.print("Chord Number is:");
        Serial.print(chordCount);
        Serial.println();
        #endif

        setChordDisplay(chordTitle);
      }

      lastChord = chordCount;
      // Theoretically there should only be one chord so no point looking for more 
      // Return chordCount so that subsequent chords can be compared easily
      return;
    }
  
    if (chords[scan] == 255) return; // end of chords
    scan ++;
    chordCount ++;

  }

  return; // return 0 when no chords identified
}


//
// Test function to generate an artificial chord for detection
//
short generateArtificialNotes(void) {
  
  timePoint ++; //doesn't matter if overruns as it will occur so rarely and should not matter anyways
  float val = 
  10 * sinePoint(NOTE_A4) + 
  80 * sinePoint(NOTE_A5) + // 880 harmonic of 440
  400 * sinePoint(NOTE_E6) + 
  80 * sinePoint(NOTE_B2) + 
  56 * sinePoint(NOTE_D6) + 
  3000 * sinePoint(NOTE_C2) + // 2350 harmonic of 1175
  90 * sinePoint(NOTE_G2) + 
  1000 * sinePoint(NOTE_Ds3) +
  900 * sinePoint(NOTE_E3) + //close to Ds3 check how well FFT can separate close notes.
  78 * sinePoint(NOTE_C6) + //783.99 & 1046.50 harmonics of 261.63
  86 * sinePoint(NOTE_B3) + 
  38 * sinePoint(NOTE_E4) + //harmonic of 123.47
  42 * sinePoint(NOTE_B4) + 
  33 * sinePoint(NOTE_Ds5); //493.88 harmonic of 246.94
  
  return val;
}


//
// Return the specific note's amplitude at the point in time timePoint
//
float sinePoint(unsigned char noteIndex) {
 
  return sin(timePoint * TWOPI * frequencyFromIndex(noteIndex) / SAMPLING_FREQ);
}


//
// Put each frequency found in the FFT into a bin that represents a note's frequency band
// Fills allNoteArray with peak amplitude for each nore index window
//
float noteWindow(void) {
  
  float peakAmplitude, runningTotal = 0;
  
  for (unsigned char scan = LOWESTNOTEINDEX; scan < HIGHESTNOTEINDEX; scan ++) {
  
    float upperLimitFrequency = frequencyFromIndex(scan) * 1.0293;
    float lowerLimitFrequency = frequencyFromIndex(scan) * 0.97153;
    
    // freq = (index * SAMPLING_FREQ) / FFTSAMPLES;
    // calculate the lower and upper fft bins
    
    int FFTlowerLimitIndex= FFTBinFromFrequency(lowerLimitFrequency); // index of lower window frequency
    int FFTUpperLimitIndex= FFTBinFromFrequency(upperLimitFrequency); // index of upper window frequency
    
    
    peakAmplitude = 0;
    for (int scan1 = FFTlowerLimitIndex; scan1 <FFTUpperLimitIndex; scan1 ++) {
      if (vReal[scan1] > peakAmplitude) {
        peakAmplitude = vReal[scan1];
      }
    }
    
    // Save in allNotesArray[scan]
    allNotesArray[scan] = peakAmplitude;
    runningTotal += peakAmplitude;
  
  } // Now have the maximum amplitude
  
  // Use for adding further chords to chord table
  #ifdef OUTPUTNOTEBIN
  Serial.print(runningTotal / (HIGHESTNOTEINDEX - LOWESTNOTEINDEX));
  Serial.println();
  #endif

  return runningTotal / (HIGHESTNOTEINDEX - LOWESTNOTEINDEX);
}


//
// Set any value in allNotesArray below the mean to 0
//
void thresholdFiltering(float arrayMean) {
  
  // Set all notes below a level to 0
  for (int scan = LOWESTNOTEINDEX; scan < HIGHESTNOTEINDEX; scan ++){
    if (allNotesArray[scan] < arrayMean) allNotesArray[scan] = 0;
    
    // Use for adding further chords to chord table
    #ifdef OUTPUTNOTEBIN
      Serial.print(scan);
      Serial.print("-");
      Serial.print(allNotesArray[scan]);
      Serial.print(" ");  
    #endif
  }
}


//
// Takes a note index and returns the frequency of that note
//
float frequencyFromIndex(unsigned char noteIndex) {
  
  if (noteIndex > NOTE_INDEX_MAX) return 16.351597831287;
  return 16.351597831287 * pow(1.05946309435939295, (float) noteIndex);
}


//
// Returns the difference between the target note's frequency and frequencyPlayed in cents
// 100 cents per semitone
// Offset by 50 and limited to range 0 to 100 for meter needle
//
unsigned char calcNeedlePosition(unsigned char targetNoteIndex , float frequencyPlayed) {
  
  float targetNoteFrequency = frequencyFromIndex(targetNoteIndex);
  // 16.351597831287 * pow(1.05946309435939295, (float) targetNoteIndex); // user's note's frequency in Hz
  
  // Calculate how many cents the actual frequency is above the target frequency
  float cents = roundf(logf(frequencyPlayed / targetNoteFrequency)/logf(1.0005777895065548593));
  
  if (cents < -50) {
    cents = -50;
  }
  else {
    if (cents > 50) cents = 50;
  }
  cents += 50;//offset to the scale of the needle 0 to 100
  
  return (unsigned char) cents;
}


//
// Find the frequency of the maximum point in audioSampleArray between a lower and upper bounds relative to targetNoteIndex
//
float findPlayedFrequency(unsigned char targetNoteIndex) {
  //Find the frequency of targetNoteIndex
  float targetNoteFrequency, peakAmplitude = 0;
  int peakPositionIndex = 0;
  float localMeanAmplitude = 0;
  
  targetNoteFrequency = frequencyFromIndex(targetNoteIndex);
  
  // Calculate the lower and upper FFT bins
  int FFTlowerLimitIndex= FFTBinFromFrequency(targetNoteFrequency * 0.94387); // bin of lower window frequency
  int FFTUpperLimitIndex= FFTBinFromFrequency(targetNoteFrequency * 1.05946); // bin of upper window frequency
  
  // Ensure that the accessing of higher bins doesn't go over the array limit
  if (FFTlowerLimitIndex < 100)  FFTlowerLimitIndex = 100;
  if (FFTUpperLimitIndex > FFTSAMPLES / 2)  FFTUpperLimitIndex = FFTSAMPLES / 2;
  
  
  //Find peak within window of targetNoteIndex
  for (int scan1 = FFTlowerLimitIndex; scan1 < FFTUpperLimitIndex; scan1 ++) {
    if (vReal[scan1] > peakAmplitude) {
      peakPositionIndex = scan1;
      peakAmplitude = vReal[scan1];
    }
    localMeanAmplitude += vReal[scan1];
  }
  
  // Quadratic interpolation to find actual peak position based on the peak value and adjacent values
  float interPeak = (vReal[peakPositionIndex - 1] - vReal[peakPositionIndex + 1])/(2 * (vReal[peakPositionIndex - 1] - (2 * vReal[peakPositionIndex]) + vReal[peakPositionIndex + 1])) + (float)peakPositionIndex;
  
  if (peakAmplitude > localMeanAmplitude / (FFTUpperLimitIndex - FFTlowerLimitIndex) * 1.1) {
    return ((float)interPeak * SAMPLING_FREQ) / FFTSAMPLES; // actual note frequency in Hz
  }
  
    return -1;
}


//
// Return the note index that is closest to the frequency
//
unsigned char noteIndexFromFrequency(float frequencyPlayed) {

  return (unsigned char)roundf(logf(frequencyPlayed/16.351597831287)/logf(1.0594630943593)); // Convert frequency to closest note
}


//
// Return the bin index in audioSampleArray that represents the frequency
//
int FFTBinFromFrequency(float frequency) {
  
  return round(frequency * FFTSAMPLES / SAMPLING_FREQ);
}


//
// Returns the index of the largest note close to the target note
//
unsigned char findPeakCloseToTarget(unsigned char targetNoteIndex) {
  
  // Set all notes below a level to 0
  float biggestNoteAmplitude = 0;
  unsigned char index = LOWESTNOTEINDEX; 

  for (unsigned char scan = (targetNoteIndex - 5); scan < (targetNoteIndex + 5); scan ++) {
    if (scan >= LOWESTNOTEINDEX || scan <= HIGHESTNOTEINDEX) {  
      if (allNotesArray[scan] > biggestNoteAmplitude) {
        biggestNoteAmplitude = allNotesArray[scan];
        index = scan;
      }
    }
  }
  
  return index;
}

