#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sstream>
#include "graphics.h"

#define W 1920
#define H 1080
#define FLAKES 110
#define LOGS 8

struct Snow { int x, y, speed, size; };
static Snow snow[FLAKES];
static char logs[LOGS][88];
static int logCount = 0;
static int frameId = 0;
std::stringstream debugLogStream;

static Color rgb(unsigned char r, unsigned char g, unsigned char b) { Color c = {r,g,b}; return c; }
static void logLine(const char *s) {
    for (int i=LOGS-1;i>0;--i) memcpy(logs[i],logs[i-1],sizeof(logs[i]));
    snprintf(logs[0],sizeof(logs[0]),"%s",s);
    if (logCount<LOGS) ++logCount;
    printf("[FROST] %s\n",s);
}
static void box(Scene2D *s,int x,int y,int w,int h,unsigned char v) {
    s->DrawRectangle(x,y,w,h,rgb(v,v,v));
}
static void glyph(Scene2D *s,int x,int y,char ch,int scale) {
    static const unsigned char f[36][5]={
    {0x3e,0x51,0x49,0x45,0x3e},{0x00,0x42,0x7f,0x40,0x00},{0x42,0x61,0x51,0x49,0x46},{0x21,0x41,0x45,0x4b,0x31},
    {0x18,0x14,0x12,0x7f,0x10},{0x27,0x45,0x45,0x45,0x39},{0x3c,0x4a,0x49,0x49,0x30},{0x01,0x71,0x09,0x05,0x03},
    {0x36,0x49,0x49,0x49,0x36},{0x06,0x49,0x49,0x29,0x1e},{0x7e,0x11,0x11,0x11,0x7e},{0x7f,0x49,0x49,0x49,0x36},
    {0x3e,0x41,0x41,0x41,0x22},{0x7f,0x41,0x41,0x22,0x1c},{0x7f,0x49,0x49,0x49,0x41},{0x7f,0x09,0x09,0x09,0x01},
    {0x3e,0x41,0x49,0x49,0x7a},{0x7f,0x08,0x08,0x08,0x7f},{0x00,0x41,0x7f,0x41,0x00},{0x20,0x40,0x41,0x3f,0x01},
    {0x7f,0x08,0x14,0x22,0x41},{0x7f,0x40,0x40,0x40,0x40},{0x7f,0x02,0x0c,0x02,0x7f},{0x7f,0x04,0x08,0x10,0x7f},
    {0x3e,0x41,0x41,0x41,0x3e},{0x7f,0x09,0x09,0x09,0x06},{0x3e,0x41,0x51,0x21,0x5e},{0x7f,0x09,0x19,0x29,0x46},
    {0x46,0x49,0x49,0x49,0x31},{0x01,0x01,0x7f,0x01,0x01},{0x3f,0x40,0x40,0x40,0x3f},{0x1f,0x20,0x40,0x20,0x1f},
    {0x3f,0x40,0x38,0x40,0x3f},{0x63,0x14,0x08,0x14,0x63},{0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43}};
    int idx=-1;
    if(ch>='0'&&ch<='9') idx=ch-'0';
    else if(ch>='A'&&ch<='Z') idx=10+ch-'A';
    else if(ch>='a'&&ch<='z') idx=10+ch-'a';
    if(idx<0) return;
    for(int col=0;col<5;col++) for(int row=0;row<7;row++)
        if(f[idx][col]&(1<<row)) box(s,x+col*scale,y+row*scale,scale,scale,235);
}
static void drawText(Scene2D *s,int x,int y,const char *str,int scale) {
    for(;*str;str++,x+=6*scale) glyph(s,x,y,*str,scale);
}
static void render(Scene2D *s) {
    s->FrameBufferFill(rgb(5,7,12));
    for(int i=0;i<FLAKES;i++) {
        box(s,snow[i].x,snow[i].y, snow[i].size, snow[i].size*3, 155);
        snow[i].y+=snow[i].speed;
        if(snow[i].y>H) { snow[i].y=-8; snow[i].x=rand()%W; }
    }
    drawText(s,100,78,"FROST LOADER",7);
    drawText(s,104,145,"PAYLOAD CONTROL CENTER",3);
    box(s,90,220,1740,3,180);
    box(s,100,275,820,330,35);
    drawText(s,140,315,"PAYLOAD STAGER",4);
    drawText(s,140,385,"SOURCE URL CONFIGURED IN CONFIG FILE",2);
    drawText(s,140,430,"DOWNLOAD AND VERIFY MODULE PENDING",2);
    drawText(s,140,490,"KERNEL HANDOFF NEEDS A COMPATIBLE LOADER",2);
    box(s,960,275,850,330,35);
    drawText(s,1000,315,"CONSOLE STATUS",4);
    drawText(s,1000,385,"APP RUNNING",3);
    drawText(s,1000,435,"GOLDHEN INDEPENDENT UI",2);
    drawText(s,1000,485,"NO EXPLOIT OR INJECTION INCLUDED",2);
    box(s,100,655,1710,310,40);
    drawText(s,135,685,"LIVE EVENT LOG",4);
    for(int i=0;i<logCount;i++) drawText(s,140,750+i*23,logs[i],2);
    drawText(s,100,1005,"CLOSE WITH THE PS BUTTON MENU",2);
}
int main() {
    setvbuf(stdout,NULL,_IONBF,0);
    srand((unsigned)time(NULL));
    Scene2D *scene = new Scene2D(W,H,4);
    logLine("FROST LOADER STARTED");
    logLine("NATIVE SCEVIDEOOUT RENDERER");
    logLine("PAYLOAD HANDOFF REQUIRES EXTERNAL LOADER");
    if(!scene->Init(0xC000000,2)) {
        logLine("VIDEO OUTPUT INITIALIZATION FAILED");
        for(;;) usleep(1000000);
    }
    for(int i=0;i<FLAKES;i++) {
        snow[i].x=rand()%W; snow[i].y=rand()%H;
        snow[i].speed=1+(rand()%4); snow[i].size=1+(rand()%2);
    }
    for(;;) {
        render(scene);
        scene->SubmitFlip(frameId);
        scene->FrameWait(frameId);
        scene->FrameBufferSwap();
        ++frameId;
    }
    return 0;
}
