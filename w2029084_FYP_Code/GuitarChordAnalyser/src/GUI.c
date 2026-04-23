/*
    File: GUI.c
    Version: 3.4

    GUITAR CHORD ANALYSER
    Functions for handling the user interface.
    
    Author: Ashley Piper
*/

#include "GUI.h"
#include "notes.h"
#include "styles.h"
#include "chord_diagrams.h"
#include <math.h>

static void initChordDisplay(void);
static void initChordSelectDropdown(void);
static void initChordDiagram(void);
static void updateChordDiagram(void);
static void chordSelectCallback(lv_event_t *);
static void initTuningMeter(void);
static void initTuningSelect(void);
static void updateTuning(void);
static void updateTargetNote(void);
static void tuningSelectCallback(lv_event_t *);
static void tuningStringCallback(lv_event_t *);
static void tabEventCallback(lv_event_t *);
static char * note2Text(unsigned char);

struct GUIobjects_t { // Widget objects
  lv_obj_t *chordDisplay;
  lv_obj_t *string[6];
  lv_obj_t *listChordSelect;
  lv_obj_t *chordDetTab;
  lv_obj_t *tunerTab;
  lv_obj_t *chordDiagTab;
  lv_obj_t *chordLabel;
  lv_obj_t *stringFinger[6];
  lv_obj_t *fretLabel;
  lv_obj_t *fretDown[6][4];
  lv_obj_t *scale;
  lv_obj_t *tunerNeedle;
  lv_obj_t *currentNote;
  lv_obj_t *listTuningSelect;
  lv_obj_t *stringButtonMatrix;
  lv_obj_t *tabview;
};

const char tuningList[] = { // List of tuning options
  "Standard\n"  
  "Eb\n"  
  "Drop D"
};

const char *stringButtonMap[][12] = { // Button map definitions for each tuning option
  {"E4", "\n", "B3", "\n", "G3", "\n", "D3", "\n", "A2", "\n", "E2", ""},
  {"Eb4", "\n", "Bb3", "\n", "Gb3", "\n", "Db3", "\n", "Ab2", "\n", "Eb2", ""},
  {"E4", "\n", "B3", "\n", "G3", "\n", "D3", "\n", "A2", "\n", "D1", ""}
};

const char tuningNotes[][6] = { // List of tuning option string notes - array index 0 is string 1 (thinnest string)
  {NOTE_E4, NOTE_B3, NOTE_G3, NOTE_D3, NOTE_A2, NOTE_E2}, 
  {NOTE_Ds4, NOTE_As3, NOTE_Fs3, NOTE_Cs3, NOTE_Gs1, NOTE_Ds2}, 
  {NOTE_E4, NOTE_B3, NOTE_G3, NOTE_D3, NOTE_A2, NOTE_D1}
};

static struct GUIobjects_t GUIobj;
static unsigned char targetNote;
static unsigned char mode;


//
// Initialise the display
//

void initDisplay (void) {
  
  // Create a tab view object
  lv_obj_t *tabview;
  tabview = lv_tabview_create(lv_screen_active());
  lv_tabview_set_tab_bar_position(tabview, LV_DIR_RIGHT);
  lv_obj_clear_flag(lv_tabview_get_content(tabview), LV_OBJ_FLAG_SCROLLABLE); // Prevent tabs scrolling

  // Add the tabs
  GUIobj.chordDetTab = lv_tabview_add_tab(tabview, "Chord\nDetector");
  GUIobj.tunerTab = lv_tabview_add_tab(tabview, "Tuner");
  GUIobj.chordDiagTab = lv_tabview_add_tab(tabview, "Chord\nDiagram");

  // Initialise Chord Detector content
  lv_obj_t * label = lv_label_create(GUIobj.chordDetTab);
  lv_label_set_text(label, "Chord Detector");
  lv_obj_add_style(label, &styleFont20, 0);
  initChordDisplay();

  // Initialise Tuner content
  label = lv_label_create(GUIobj.tunerTab);
  lv_label_set_text(label, "Tuner");
  lv_obj_add_style(label, &styleFont20, 0);
  initTuningMeter();
  initTuningSelect();
  setTuningMeter(-1); // default to out of range
  targetNote = tuningNotes[0][0]; // default target note is 1st tuning type, string 1
  
  // Initialise Chord Diagram content
  label = lv_label_create(GUIobj.chordDiagTab);
  lv_label_set_text(label, "Chord Diagram");
  lv_obj_add_style(label, &styleFont20, 0);
  initChordDiagram();
  initChordSelectDropdown();
  updateChordDiagram();

  lv_obj_add_event_cb(tabview, tabEventCallback, LV_EVENT_VALUE_CHANGED, NULL);
}


//
// Initialise the Chord Display tab
//
static void initChordDisplay(void)
{
  
  // Create the chord label
  GUIobj.chordDisplay = lv_label_create(GUIobj.chordDetTab);
  lv_label_set_text(GUIobj.chordDisplay, "----");
  lv_obj_add_style(GUIobj.chordDisplay, &styleFont48, 0);
  lv_obj_center(GUIobj.chordDisplay);
}


//
// Display the chord name on the Chord Display tab
//
void setChordDisplay(char *chord) {
  
  lv_label_set_text(GUIobj.chordDisplay, chord);
}


//
// Initialise the Chord Diagram tab
//
static void initChordDiagram(void) {
  
  // Create a parent object for the chord diagram
  lv_obj_t *chordDiagram = lv_canvas_create(GUIobj.chordDiagTab);
  lv_obj_set_pos(chordDiagram, 40, 80); /* Set position relative to the tab coordinates */
  lv_obj_set_size(chordDiagram, 290, 305);

  // Create an array for the points of the box outline
  static lv_point_precise_t linePoints[] = { {20,0}, {270, 0}, {270, 300}, {20, 300}, {20,0} };

  // Create line and apply the style
  lv_obj_t *line;
  line = lv_line_create(chordDiagram);
  lv_line_set_points(line, linePoints, 5);
  lv_obj_add_style(line, &styleLine, 0);
  
  static lv_point_precise_t linePoints2[] = { {70, 0}, {70, 300} };
  line = lv_line_create(chordDiagram);
  lv_line_set_points(line, linePoints2, 2);
  lv_obj_add_style(line, &styleLine, 0);
  
  static lv_point_precise_t linePoints3[] = { {120, 0}, {120, 300} };
  line = lv_line_create(chordDiagram);
  lv_line_set_points(line, linePoints3, 2);
  lv_obj_add_style(line, &styleLine, 0);
  
  static lv_point_precise_t linePoints4[] = { {170, 0}, {170, 300} };
  line = lv_line_create(chordDiagram);
  lv_line_set_points(line, linePoints4, 2);
  lv_obj_add_style(line, &styleLine, 0);
  
  static lv_point_precise_t linePoints5[] = { {220, 0}, {220, 300} };
  line = lv_line_create(chordDiagram);
  lv_line_set_points(line, linePoints5, 2);
  lv_obj_add_style(line, &styleLine, 0);

  static lv_point_precise_t linePoints6[] = { {20, 75}, {270, 75} };
  line = lv_line_create(chordDiagram);
  lv_line_set_points(line, linePoints6, 2);
  lv_obj_add_style(line, &styleLine, 0);

  static lv_point_precise_t linePoints7[] = { {20, 150}, {270, 150} };
  line = lv_line_create(chordDiagram);
  lv_line_set_points(line, linePoints7, 2);
  lv_obj_add_style(line, &styleLine, 0);

  static lv_point_precise_t linePoints8[] = { {20, 225}, {270, 225} };
  line = lv_line_create(chordDiagram);
  lv_line_set_points(line, linePoints8, 2);
  lv_obj_add_style(line, &styleLine, 0); 

  // Create the string labels
  for (unsigned char s=0; s<6; s++){
    GUIobj.string[s] = lv_label_create(GUIobj.chordDiagTab);
    lv_label_set_text(GUIobj.string[s], "X");
    lv_obj_set_style_text_align(GUIobj.string[s], LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_add_style(GUIobj.string[s], &styleString, 0);
    lv_obj_align_to(GUIobj.string[s], chordDiagram, LV_ALIGN_OUT_TOP_MID, 125-(s*50), -7);
  }
  
  // Create the string finger labels
  for (unsigned char s=0; s<6; s++){
    GUIobj.stringFinger[s] = lv_label_create(GUIobj.chordDiagTab);
    lv_label_set_text(GUIobj.stringFinger[s], "1");
    lv_obj_set_style_text_align(GUIobj.stringFinger[s], LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_add_style(GUIobj.stringFinger[s], &styleStringFinger, 0);
    lv_obj_align_to(GUIobj.stringFinger[s], chordDiagram, LV_ALIGN_OUT_BOTTOM_LEFT, 270-(s*50), 7);
  }

  // Create the fret number label
  GUIobj.fretLabel = lv_label_create(GUIobj.chordDiagTab);
  lv_label_set_text(GUIobj.fretLabel, "0");
  lv_obj_add_style(GUIobj.fretLabel, &styleFret, 0);
  lv_obj_align_to(GUIobj.fretLabel, chordDiagram, LV_ALIGN_OUT_LEFT_TOP, 0, -5);
  
  // Create the fret position dots
  for (unsigned char s=0; s<6; s++){
    for (unsigned char f=0; f<4; f++){
      GUIobj.fretDown[s][f] = lv_obj_create(chordDiagram);
      lv_obj_set_scrollbar_mode(GUIobj.fretDown[s][f] , LV_SCROLLBAR_MODE_OFF);
      lv_obj_set_size(GUIobj.fretDown[s][f] , 37, 37);
      lv_obj_set_pos(GUIobj.fretDown[s][f] , 250-(s*50), (f*75)+25);
      lv_obj_set_style_bg_color(GUIobj.fretDown[s][f] , lv_palette_main(LV_PALETTE_TEAL), 0);
      lv_obj_set_style_radius(GUIobj.fretDown[s][f] , LV_RADIUS_CIRCLE, 0);
    }
  }
}


//
// Initialise the chord selection dropdown on the Chord Display tab
//
static void initChordSelectDropdown(void) {
  
  // Create the chord select dropdown
  GUIobj.listChordSelect = lv_dropdown_create(GUIobj.chordDiagTab);
  lv_dropdown_set_options(GUIobj.listChordSelect, chordList);
  lv_obj_add_style(GUIobj.listChordSelect, &styleFont30, 0);
  lv_obj_set_size(GUIobj.listChordSelect, 200, 40);
  lv_obj_set_pos(GUIobj.listChordSelect, 400, 80);
  lv_obj_t *list = lv_dropdown_get_list(GUIobj.listChordSelect);
  lv_obj_set_style_text_font(list, &lv_font_montserrat_30, LV_PART_MAIN);
  lv_obj_set_style_text_font(list, &lv_font_montserrat_30, LV_PART_SELECTED);
    
  // Set the callback function
  lv_obj_add_event_cb(GUIobj.listChordSelect, chordSelectCallback, LV_EVENT_VALUE_CHANGED, NULL);
}


//
// Set the chord diagram on the Chord Diagram tab to display the selected chord
//
static void updateChordDiagram(void) {
  
  char labelText[2] = {'\0', '\0'};  // character array for updating labels
  
  // Get selected chord
  uint16_t selected = lv_dropdown_get_selected(GUIobj.listChordSelect);
  
  // Update the string muting X labels
  for (unsigned char s=0; s<6; s++){
    lv_obj_clear_flag(GUIobj.string[s], LV_OBJ_FLAG_HIDDEN);
  }
  if (chordData[selected][STRINGS_TO_PLAY] & STRING_1_MASK) {
    lv_obj_add_flag(GUIobj.string[0], LV_OBJ_FLAG_HIDDEN);
  }
  if (chordData[selected][STRINGS_TO_PLAY] & STRING_2_MASK) {
    lv_obj_add_flag(GUIobj.string[1], LV_OBJ_FLAG_HIDDEN);
  }
  if (chordData[selected][STRINGS_TO_PLAY] & STRING_3_MASK) {
    lv_obj_add_flag(GUIobj.string[2], LV_OBJ_FLAG_HIDDEN);
  }
  if (chordData[selected][STRINGS_TO_PLAY] & STRING_4_MASK) {
    lv_obj_add_flag(GUIobj.string[3], LV_OBJ_FLAG_HIDDEN);
  }
  if (chordData[selected][STRINGS_TO_PLAY] & STRING_5_MASK) {
    lv_obj_add_flag(GUIobj.string[4], LV_OBJ_FLAG_HIDDEN);
  }
  if (chordData[selected][STRINGS_TO_PLAY] & STRING_6_MASK) {
    lv_obj_add_flag(GUIobj.string[5], LV_OBJ_FLAG_HIDDEN);
  }
  
  // Update the string finger labels
  labelText[0] = chordData[selected][FINGER_1];
  lv_label_set_text(GUIobj.stringFinger[0], labelText);
  labelText[0] = chordData[selected][FINGER_2];
  lv_label_set_text(GUIobj.stringFinger[1], labelText);
  labelText[0] = chordData[selected][FINGER_3];
  lv_label_set_text(GUIobj.stringFinger[2], labelText);
  labelText[0] = chordData[selected][FINGER_4];
  lv_label_set_text(GUIobj.stringFinger[3], labelText);
  labelText[0] = chordData[selected][FINGER_5];
  lv_label_set_text(GUIobj.stringFinger[4], labelText);
  labelText[0] = chordData[selected][FINGER_6];
  lv_label_set_text(GUIobj.stringFinger[5], labelText);
  
  // Update the fret number label
  labelText[0] = chordData[selected][FRET_INDEX];
  lv_label_set_text(GUIobj.fretLabel, labelText);
  
  // Update fret position dots
  for (unsigned char f=0; f<4; f++){ // fret loop
    for (unsigned char s=0; s<6; s++){ // string loop
      lv_obj_add_flag(GUIobj.fretDown[s][f], LV_OBJ_FLAG_HIDDEN);
    }
    if (chordData[selected][FRET_1 + f] & STRING_1_MASK) {
      lv_obj_clear_flag(GUIobj.fretDown[0][f], LV_OBJ_FLAG_HIDDEN);
    }
    if (chordData[selected][FRET_1 + f] & STRING_2_MASK) {
      lv_obj_clear_flag(GUIobj.fretDown[1][f], LV_OBJ_FLAG_HIDDEN);
    }
    if (chordData[selected][FRET_1 + f] & STRING_3_MASK) {
      lv_obj_clear_flag(GUIobj.fretDown[2][f], LV_OBJ_FLAG_HIDDEN);
    }
    if (chordData[selected][FRET_1 + f] & STRING_4_MASK) {
      lv_obj_clear_flag(GUIobj.fretDown[3][f], LV_OBJ_FLAG_HIDDEN);
    }
    if (chordData[selected][FRET_1 + f] & STRING_5_MASK) {
      lv_obj_clear_flag(GUIobj.fretDown[4][f], LV_OBJ_FLAG_HIDDEN);
    }
    if (chordData[selected][FRET_1 + f] & STRING_6_MASK) {
      lv_obj_clear_flag(GUIobj.fretDown[5][f], LV_OBJ_FLAG_HIDDEN);
    }
  }
}


static void chordSelectCallback(lv_event_t * e)
{
     // Update the chord diagram
     updateChordDiagram();
}


//
// Initialise the scale on the Tuning tab
//
static void initTuningMeter(void)
{
  
  static const char *customLabels[4] = {"b", "", "#", NULL};
  
  // Create tuner scale
  GUIobj.scale = lv_scale_create(GUIobj.tunerTab);
  lv_obj_set_pos(GUIobj.scale, 70, 100);
  lv_obj_set_size(GUIobj.scale, 400, 400);

  lv_scale_set_mode(GUIobj.scale, LV_SCALE_MODE_ROUND_OUTER);
  lv_scale_set_range(GUIobj.scale, 0, 100);
  lv_scale_set_total_tick_count(GUIobj.scale, 51);
  lv_scale_set_major_tick_every(GUIobj.scale, 25);
  lv_scale_set_angle_range(GUIobj.scale, 180);
  lv_scale_set_rotation(GUIobj.scale, 180);
  lv_scale_set_label_show(GUIobj.scale, true);
  lv_scale_set_text_src(GUIobj.scale, customLabels);
  lv_obj_clear_flag(GUIobj.tunerTab, LV_OBJ_FLAG_SCROLLABLE); // Prevent scrolling

  lv_obj_set_style_arc_width(GUIobj.scale, 0, LV_PART_MAIN);
  lv_obj_set_style_line_width(GUIobj.scale, 3, LV_PART_MAIN);

  lv_obj_set_style_length(GUIobj.scale, 15, LV_PART_ITEMS);
  lv_obj_set_style_length(GUIobj.scale, 30, LV_PART_INDICATOR);

  // Create zone 2: (Green)
  lv_scale_section_t *scaleZone2 = lv_scale_add_section(GUIobj.scale);
  lv_scale_set_section_range(GUIobj.scale, scaleZone2, 40, 60);
  lv_scale_set_section_style_items(GUIobj.scale, scaleZone2, &styleScaleItem2);
  lv_scale_set_section_style_indicator(GUIobj.scale, scaleZone2, &styleScaleInd2);
  lv_scale_set_section_style_main(GUIobj.scale, scaleZone2, &styleScaleMain2);

  // Create zone 1: (Blue)
  lv_scale_section_t *scaleZone1 = lv_scale_add_section(GUIobj.scale);
  lv_scale_set_section_range(GUIobj.scale, scaleZone1, 0, 40);
  lv_scale_set_section_style_items(GUIobj.scale, scaleZone1, &styleScaleItem1);
  lv_scale_set_section_style_indicator(GUIobj.scale, scaleZone1, &styleScaleInd1);
  lv_scale_set_section_style_main(GUIobj.scale, scaleZone1, &styleScaleMain1);
 
  // Create zone 3: (Orange)
  lv_scale_section_t *scaleZone3 = lv_scale_add_section(GUIobj.scale);
  lv_scale_set_section_range(GUIobj.scale, scaleZone3, 60, 100);
  lv_scale_set_section_style_items(GUIobj.scale, scaleZone3, &styleScaleItem3);
  lv_scale_set_section_style_indicator(GUIobj.scale, scaleZone3, &styleScaleInd3);
  lv_scale_set_section_style_main(GUIobj.scale, scaleZone3, &styleScaleMain3);
    
   // Create object for the needle
  GUIobj.tunerNeedle = lv_line_create(GUIobj.scale); 
  lv_obj_set_style_line_color(GUIobj.tunerNeedle, lv_palette_main(LV_PALETTE_GREY), LV_PART_MAIN);
  lv_obj_set_style_line_width(GUIobj.tunerNeedle, 6, LV_PART_MAIN);
  lv_obj_set_style_line_rounded(GUIobj.tunerNeedle, true, LV_PART_MAIN);
  lv_obj_set_style_pad_left(GUIobj.tunerNeedle, 50, LV_PART_MAIN);
  lv_scale_set_line_needle_value(GUIobj.scale, GUIobj.tunerNeedle, 200, 0); // Set needle to default position
  
  // Create a filled circle to hide the inner radius of the needle
  lv_obj_t *circle = lv_obj_create(GUIobj.tunerTab);
  lv_obj_set_size(circle, 250, 250);
  lv_obj_align_to(circle, GUIobj.scale, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_radius(circle, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_color(circle, lv_obj_get_style_bg_color(lv_screen_active(), LV_PART_MAIN), 0);
  lv_obj_set_style_bg_opa(circle, LV_OPA_COVER, 0);
  lv_obj_set_style_border_width(circle, 0, LV_PART_MAIN);

  // Create the current note label
  GUIobj.currentNote = lv_label_create(GUIobj.tunerTab);
  lv_label_set_text(GUIobj.currentNote, "--");
  lv_obj_add_style(GUIobj.currentNote, &styleFont30, 0);
  lv_obj_align_to(GUIobj.currentNote, GUIobj.scale, LV_ALIGN_CENTER, -10, 50);

  // Set the needle to default position
  lv_scale_set_line_needle_value(GUIobj.scale, GUIobj.tunerNeedle, 200, 25);
}


//
// Initialise the tuning type selection dropdown and string buttons on the Tuning tab
//
static void initTuningSelect(void) {
       
  // Create the string button matrix
  GUIobj.stringButtonMatrix = lv_buttonmatrix_create(GUIobj.tunerTab);
  lv_obj_add_style(GUIobj.stringButtonMatrix, &styleFont30, 0);
  lv_obj_set_size(GUIobj.stringButtonMatrix, 120, 300);
  lv_buttonmatrix_set_map(GUIobj.stringButtonMatrix, stringButtonMap[0]);
  lv_buttonmatrix_set_button_ctrl_all(GUIobj.stringButtonMatrix, LV_BUTTONMATRIX_CTRL_CHECKABLE);
  lv_buttonmatrix_set_one_checked(GUIobj.stringButtonMatrix, true);
  lv_buttonmatrix_set_button_ctrl(GUIobj.stringButtonMatrix, 0, LV_BUTTONMATRIX_CTRL_CHECKED);
  lv_obj_set_pos(GUIobj.stringButtonMatrix, 570, 100);
  
  // Set the string button callback function
  lv_obj_add_event_cb(GUIobj.stringButtonMatrix, tuningStringCallback, LV_EVENT_VALUE_CHANGED, NULL);
  
  // Create the tuning select dropdown
  GUIobj.listTuningSelect = lv_dropdown_create(GUIobj.tunerTab);
  lv_dropdown_set_options(GUIobj.listTuningSelect, tuningList);
  lv_obj_add_style(GUIobj.listTuningSelect, &styleFont30, 0);
  lv_obj_set_pos(GUIobj.listTuningSelect, 490, 40);
  lv_obj_set_size(GUIobj.listTuningSelect, 200, 40);
  lv_obj_t *list = lv_dropdown_get_list(GUIobj.listTuningSelect);
  lv_obj_set_style_text_font(list, &lv_font_montserrat_30, LV_PART_MAIN);
  lv_obj_set_style_text_font(list, &lv_font_montserrat_30, LV_PART_SELECTED);
    
  // Set the tuning select callback
  lv_obj_add_event_cb(GUIobj.listTuningSelect, tuningSelectCallback, LV_EVENT_VALUE_CHANGED, NULL);
}

//
// Callback for the tuning selection dropdown
// For change event only
// Updates the tuning needle and target note variable
//
static void tuningSelectCallback(lv_event_t * e)
{
    
    updateTuning(); // Update the string select button names
    updateTargetNote(); // Update the target note variable
}


//
// Callback for the tuning string select buttons
// For change event only
// Updates the target note variable
//
static void tuningStringCallback(lv_event_t * e)
{
    
    updateTargetNote(); // Update the target note variable
}


//
// Update the labels on the string select buttons based on the selected tuning type
//
static void updateTuning(void) {
  
  // Get the selected tuning index
  uint16_t selected = lv_dropdown_get_selected(GUIobj.listTuningSelect);
    
  // Update the button labels
  lv_buttonmatrix_set_map(GUIobj.stringButtonMatrix, stringButtonMap[selected]);
}


//
// Update the target note based on the selected tuning type and selected string
//
static void updateTargetNote(void) {
  
  uint16_t selectedTuning = lv_dropdown_get_selected(GUIobj.listTuningSelect);
  uint16_t selectedString = lv_buttonmatrix_get_selected_button(GUIobj.stringButtonMatrix);
  targetNote = tuningNotes[selectedTuning][selectedString]; 
}


//
// Set the value of the needle on the tuning tab scale
//
void setTuningMeter(int32_t value) {
  
  if ((value>=NOTE_INDEX_MIN) && (value<=NOTE_INDEX_MAX)) { // valid value
    lv_obj_clear_flag(GUIobj.tunerNeedle, LV_OBJ_FLAG_HIDDEN);
    // Set the needle value
    lv_scale_set_line_needle_value(GUIobj.scale, GUIobj.tunerNeedle, 200, value);

    // Set the needle colour to match the scale zone
    if((value >= 40) & (value <= 60)) {  // Zone 2 
      lv_obj_set_style_line_color(GUIobj.tunerNeedle, lv_palette_main(LV_PALETTE_GREEN), LV_PART_MAIN);
    } 
    else if (value < 40) {  // Zone 1 
      lv_obj_set_style_line_color(GUIobj.tunerNeedle, lv_palette_main(LV_PALETTE_BLUE), LV_PART_MAIN);
    } 
    else {  // Zone 3 
      lv_obj_set_style_line_color(GUIobj.tunerNeedle, lv_palette_main(LV_PALETTE_ORANGE), LV_PART_MAIN);
    } 
  }
  else {  // invalid value so out of scale
    lv_obj_add_flag(GUIobj.tunerNeedle, LV_OBJ_FLAG_HIDDEN);
  }
}


//
// Set the current measured note label on the Tuning tab
//
void setCurrentNote(unsigned char noteIndex) {
  
  // Set the note label
  if (noteIndex<=NOTE_INDEX_MAX) { // valid value
    lv_label_set_text(GUIobj.currentNote, note2Text(noteIndex));
  }
  else {
    lv_label_set_text(GUIobj.currentNote, "--");
  }
}


//
// Get the note index value of the tuner target note
//
unsigned char getTargetNote(void) {
  
  return targetNote;
}


//
// Get the mode (selected tab)
//
unsigned char getMode(void) {
  
  return mode;
}


//
// Callback for the tab selection
// For change event only
// Updates the mode variable
//
static void tabEventCallback(lv_event_t * e) {
  
  // Get the tab object
  lv_obj_t *obj = lv_event_get_current_target_obj(e);
  
  // Update the mode variable
  mode = lv_tabview_get_tab_act(obj);
}


//
// Convert a note index value to text
// Returns the note in musician text format e.g. "C#"
//
static char * note2Text(unsigned char noteIndex) {
  
  float note, octave;
  static char noteText[5]; // returned so must be static
  unsigned char i = 1; // char index for building text

  note = roundf((modff((float)noteIndex / 12, &octave) * 12)); // find octave and specific note
  
  // Build the note text
  switch ((int) note) {
    case 0: 
      noteText[0] = 'C';
      break;
    case 1: 
      noteText[0] = 'C';
      noteText[1] = '#';
      i = 2;
      break;
    case 2: 
      noteText[0] = 'D';
      break;
    case 3: 
      noteText[0] = 'D';
      noteText[1] = '#';
      i = 2;
      break;
    case 4: 
      noteText[0] = 'E';
      break;
    case 5: 
      noteText[0] = 'F';
      break;
    case 6: 
      noteText[0] = 'F';
      noteText[1] = '#';
      i = 2;
      break;
    case 7: 
      noteText[0] = 'G';
      break;
    case 8: 
      noteText[0] = 'G';
      noteText[1] = '#';
      i = 2;
      break;
    case 9: 
      noteText[0] = 'A';
      break;
    case 10: 
      noteText[0] = 'A';
      noteText[1] = '#';
      i = 2;
      break;
    case 11: 
      noteText[0] = 'B';
      break;
    default:
      noteText[0] = 'X'; // should never get here
      break;
  }
  
  noteText[i] = (char)roundf(octave) + 48;
  noteText[i+1] = '\0';
  return noteText;
} 


