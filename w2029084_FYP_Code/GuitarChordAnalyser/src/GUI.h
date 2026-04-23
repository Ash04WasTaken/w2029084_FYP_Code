/*
    File: GUI.h
		Version: 3.4

    GUITAR CHORD ANALYSER
    Header file for functions handling the user interface.
    
    Author: Ashley Piper
*/

#ifndef _GUI_H
	#define _GUI_H

	#ifdef __cplusplus
	extern "C" {
	#endif

	#define DETECT_MODE  0
	#define TUNER_MODE  1
	#define DIAGRAM_MODE  2

	#include "lvgl.h"
	
	void initDisplay(void);
	void setChordDisplay(char *);
	void setCurrentNote(unsigned char);
	void setTuningMeter(int32_t);
	unsigned char getTargetNote(void);
	unsigned char getMode(void);
		
	#ifdef __cplusplus
	} /*extern "C"*/
	#endif

#endif