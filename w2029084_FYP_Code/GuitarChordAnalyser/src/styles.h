/*
    File: styles.h
		Version: 1.2

    GUITAR CHORD ANALYSER
    Header file for user interface style constants.
    Ensures styles are in program memory (flash) to save RAM.
    
    Author: Ashley Piper
*/

// Text font size 20 style
const lv_style_const_prop_t styleFont20_props[] = {
   LV_STYLE_CONST_TEXT_FONT(&lv_font_montserrat_20),
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleFont20, styleFont20_props);

// Text font size 30 style
const lv_style_const_prop_t styleFont30_props[] = {
   LV_STYLE_CONST_TEXT_FONT(&lv_font_montserrat_30),
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleFont30, styleFont30_props);

// Text font size 48 style
const lv_style_const_prop_t styleFont48_props[] = {
   LV_STYLE_CONST_TEXT_FONT(&lv_font_montserrat_48),
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleFont48, styleFont48_props);

// Line style for chord diagram
const lv_style_const_prop_t styleLine_props[] = {
   LV_STYLE_CONST_LINE_WIDTH(3),
   LV_STYLE_CONST_LINE_COLOR((lv_color_t)LV_COLOR_MAKE(0x60, 0x7D, 0x8B)), // BLUE GREY
   LV_STYLE_CONST_LINE_ROUNDED(false),
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleLine, styleLine_props);

// Text style for X indicating strings not played on chord diagram
const lv_style_const_prop_t styleString_props[] = {
   LV_STYLE_CONST_TEXT_FONT(&lv_font_montserrat_20),
   LV_STYLE_CONST_TEXT_COLOR((lv_color_t)LV_COLOR_MAKE(0xF4, 0x43, 0x36)), // RED
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleString, styleString_props);

// Text style for finger numbers on chord diagram
const lv_style_const_prop_t styleStringFinger_props[] = {
   LV_STYLE_CONST_TEXT_FONT(&lv_font_montserrat_20),
   LV_STYLE_CONST_TEXT_COLOR((lv_color_t)LV_COLOR_MAKE(0x4C, 0xAF, 0x50)), // GREEN
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleStringFinger, styleStringFinger_props);

// Text style for fret number label on chord diagram
const lv_style_const_prop_t styleFret_props[] = {
   LV_STYLE_CONST_TEXT_FONT(&lv_font_montserrat_20),
   LV_STYLE_CONST_TEXT_COLOR((lv_color_t)LV_COLOR_MAKE(0xFF, 0xE0, 0x82)), // YELLOW
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleFret, styleFret_props);

// Style for tuning scale zone 1 items
const lv_style_const_prop_t styleScaleItem1_props[] = {
   LV_STYLE_CONST_LINE_WIDTH(3),
   LV_STYLE_CONST_LINE_COLOR((lv_color_t)LV_COLOR_MAKE(0x21, 0x96, 0xF3)), // BLUE
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleScaleItem1, styleScaleItem1_props);

// Style for tuning scale zone 1 indicators
const lv_style_const_prop_t styleScaleInd1_props[] = {
   LV_STYLE_CONST_LINE_WIDTH(3),
   LV_STYLE_CONST_LINE_COLOR((lv_color_t)LV_COLOR_MAKE(0x21, 0x96, 0xF3)), // BLUE
   LV_STYLE_CONST_TEXT_FONT(&lv_font_montserrat_30),
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleScaleInd1, styleScaleInd1_props);

// Style for tuning scale zone 1 main
const lv_style_const_prop_t styleScaleMain1_props[] = {
   LV_STYLE_CONST_ARC_COLOR((lv_color_t)LV_COLOR_MAKE(0x21, 0x96, 0xF3)), // BLUE
   LV_STYLE_CONST_ARC_WIDTH(0),
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleScaleMain1, styleScaleMain1_props);

// Style for tuning scale zone 2 items
const lv_style_const_prop_t styleScaleItem2_props[] = {
   LV_STYLE_CONST_LINE_WIDTH(3),
   LV_STYLE_CONST_LINE_COLOR((lv_color_t)LV_COLOR_MAKE(0x4C, 0xAF, 0x50)), // GREEN
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleScaleItem2, styleScaleItem2_props);

// Style for tuning scale zone 2 indicators
const lv_style_const_prop_t styleScaleInd2_props[] = {
   LV_STYLE_CONST_LINE_WIDTH(3),
   LV_STYLE_CONST_LINE_COLOR((lv_color_t)LV_COLOR_MAKE(0x4C, 0xAF, 0x50)), // GREEN
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleScaleInd2, styleScaleInd2_props);

// Style for tuning scale zone 2 main
const lv_style_const_prop_t styleScaleMain2_props[] = {
   LV_STYLE_CONST_ARC_COLOR((lv_color_t)LV_COLOR_MAKE(0x4C, 0xAF, 0x50)), // GREEN
   LV_STYLE_CONST_ARC_WIDTH(0),
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleScaleMain2, styleScaleMain2_props);

// Style for tuning scale zone 3 items
const lv_style_const_prop_t styleScaleItem3_props[] = {
   LV_STYLE_CONST_LINE_WIDTH(3),
   LV_STYLE_CONST_LINE_COLOR((lv_color_t)LV_COLOR_MAKE(0xFF, 0x98, 0x00)), // ORANGE
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleScaleItem3, styleScaleItem3_props);

// Style for tuning scale zone 3 indicators
const lv_style_const_prop_t styleScaleInd3_props[] = {
   LV_STYLE_CONST_LINE_WIDTH(3),
   LV_STYLE_CONST_LINE_COLOR((lv_color_t)LV_COLOR_MAKE(0xFF, 0x98, 0x00)), // ORANGE
   LV_STYLE_CONST_TEXT_FONT(&lv_font_montserrat_30),
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleScaleInd3, styleScaleInd3_props);

// Style for tuning scale zone 3 main
const lv_style_const_prop_t styleScaleMain3_props[] = {
   LV_STYLE_CONST_ARC_COLOR((lv_color_t)LV_COLOR_MAKE(0xFF, 0x98, 0x00)), // ORANGE
   LV_STYLE_CONST_ARC_WIDTH(0),
   LV_STYLE_CONST_PROPS_END
};
LV_STYLE_CONST_INIT(styleScaleMain3, styleScaleMain3_props);

