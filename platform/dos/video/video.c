#include "vidlib/vidlib.h"
#define BOOL_DEFINED

#include "../../../hal/hal_vid.h"
#include "../../../core/settings/settings.h"
#include "../../../core/draw/draw.h"
#include "../../../core/editor/editor.h"

/* textmemptr is defined by vidlib */
unsigned short *backbuffer = NULL;
int v_currentMode = HAL_VID_80X25;

char tempBuffer[HAL_VIDEO_BUFFER_SIZE];

static int _setMode(unsigned char mode){
    if(!setVideoMode((VideoMode)(mode - HAL_VID_80X25), true)) return 0;

    VIDEO_COLS = video_cols;
    VIDEO_ROWS = video_rows;

    return 1;
}

void hal_vid_init(void){
    getVBEInfo();

    /* Default mode could be a VESA one, not always available... */
    if(!hal_vid_setVideoMode(0, HAL_NO_MSG)){
        v_currentMode = HAL_VID_80X25;
        hal_vid_setVideoMode(HAL_VID_80X25, HAL_NO_MSG);
    }

    backbuffer = (unsigned short *)malloc(HAL_VIDEO_BUFFER_SIZE * sizeof(unsigned short));
    dw_cls(textmemptr);
}

/* Returns the mode set 0 if it is not supported. */
unsigned char hal_vid_setVideoMode(unsigned char mode, unsigned char show_msg){
    /* 0 or whatever, use default...settings already validates its range */
    if(mode < HAL_VID_80X25 || mode > HAL_VID_132X60)
        mode = settings.DEFAULT_TEXT_MODE;

    if(!_setMode(mode)){
        if(show_msg == HAL_SHOW_MSG)
            ed_statusBarMessage("Video mode %s not supported (%d)", mode_dict[mode - HAL_VID_80X25], mode);
        return 0;
    }

    if(show_msg == HAL_SHOW_MSG)
        ed_statusBarMessage("Set %s video mode (%d)", mode_dict[mode - HAL_VID_80X25], mode);

    if(settings.MOUSE && hal_check_mouse()){
        hal_enable_mouse();
    }

    /* 
        TODO: THIS SHOULD REARANGE ACCORING TO A 
        METADATA STORED SOMEWRHER
        probably as workspace attribtute 
    */
    f_arrangeWindowsVTile(currentWorkspace);
    return mode;
}

void hal_vid_close(void){
    _setMode(HAL_VID_80X25);

    if(backbuffer){
        free(backbuffer);
        backbuffer = NULL;
    }
}

void hal_vid_clearBuffer(unsigned short *buffer){
    clearBuffer(buffer);
}

void hal_vid_cycleVideoModes(void){
    v_currentMode++;

    if(v_currentMode > HAL_VID_132X60) v_currentMode = HAL_VID_80X25;

    hal_vid_setVideoMode((unsigned char)v_currentMode, HAL_SHOW_MSG);

    dw_renderEvent = true;
    dw_renderEventType = DW_RENDER_ALL;
}

void hal_vid_refresh(void){
    /* DOS writing to textmemptr is direct, no-op needed */
}

void hal_vid_putCursor(unsigned char x, unsigned char y){
    currentCursorX = x;
    currentCursorY = y;
    putCursor(x, y);
}

unsigned short hal_vid_getVideoBufferSize(void){
    return getBufferSize();
}
