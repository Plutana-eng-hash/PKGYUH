#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define W 1920
#define H 1080
#define LOGS 8

typedef struct { float x,y,v; } Snow;
static Snow flakes[150];
static char logline[LOGS][96];
static int log_count=0;

static void log_add(const char *s){
  if(log_count<LOGS) log_count++;
  for(int i=LOGS-1;i>0;i--) memcpy(logline[i],logline[i-1],96);
  snprintf(logline[0],96,"%s",s);
  printf("[FROST] %s\n",s);
}
static void rect(SDL_Renderer*r,int x,int y,int w,int h,Uint8 a){
  SDL_SetRenderDrawColor(r,255,255,255,a); SDL_Rect q={x,y,w,h}; SDL_RenderFillRect(r,&q);
}
static void glyph(SDL_Renderer*r,int x,int y,char c,int scale){
  static const unsigned char font[36][5]={
  {0x3e,0x51,0x49,0x45,0x3e},{0x00,0x42,0x7f,0x40,0x00},{0x42,0x61,0x51,0x49,0x46},{0x21,0x41,0x45,0x4b,0x31},
  {0x18,0x14,0x12,0x7f,0x10},{0x27,0x45,0x45,0x45,0x39},{0x3c,0x4a,0x49,0x49,0x30},{0x01,0x71,0x09,0x05,0x03},
  {0x36,0x49,0x49,0x49,0x36},{0x06,0x49,0x49,0x29,0x1e},{0x7e,0x11,0x11,0x11,0x7e},{0x7f,0x49,0x49,0x49,0x36},
  {0x3e,0x41,0x41,0x41,0x22},{0x7f,0x41,0x41,0x22,0x1c},{0x7f,0x49,0x49,0x49,0x41},{0x7f,0x09,0x09,0x09,0x01},
  {0x3e,0x41,0x49,0x49,0x7a},{0x7f,0x08,0x08,0x08,0x7f},{0x00,0x41,0x7f,0x41,0x00},{0x20,0x40,0x41,0x3f,0x01},
  {0x7f,0x08,0x14,0x22,0x41},{0x7f,0x40,0x40,0x40,0x40},{0x7f,0x02,0x0c,0x02,0x7f},{0x7f,0x04,0x08,0x10,0x7f},
  {0x3e,0x41,0x41,0x41,0x3e},{0x7f,0x09,0x09,0x09,0x06},{0x3e,0x41,0x51,0x21,0x5e},{0x7f,0x09,0x19,0x29,0x46},
  {0x46,0x49,0x49,0x49,0x31},{0x01,0x01,0x7f,0x01,0x01},{0x3f,0x40,0x40,0x40,0x3f},{0x1f,0x20,0x40,0x20,0x1f},
  {0x3f,0x40,0x38,0x40,0x3f},{0x63,0x14,0x08,0x14,0x63},{0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43}};
  int idx=-1; if(c>='0'&&c<='9')idx=c-'0'; else if(c>='A'&&c<='Z')idx=10+c-'A'; else if(c>='a'&&c<='z')idx=10+c-'a';
  if(idx<0){ if(c=='.') rect(r,x,y+6*scale,scale,scale,255); return; }
  for(int col=0;col<5;col++)for(int row=0;row<7;row++)if(font[idx][col]&(1<<row))rect(r,x+col*scale,y+row*scale,scale,scale,230);
}
static void text(SDL_Renderer*r,int x,int y,const char*s,int scale){for(;*s;s++,x+=6*scale)glyph(r,x,y,*s,scale);}
int main(int argc,char**argv){
  if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)!=0){printf("SDL init failed: %s\n",SDL_GetError());return 1;}
  SDL_Window*w=SDL_CreateWindow("FROST LOADER",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,W,H,SDL_WINDOW_FULLSCREEN);
  SDL_Renderer*r=SDL_CreateRenderer(w,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
  if(!w||!r){printf("Renderer init failed\n");return 2;}
  srand((unsigned)time(NULL)); for(int i=0;i<150;i++){flakes[i].x=rand()%W;flakes[i].y=rand()%H;flakes[i].v=1.0f+(rand()%40)/10.0f;}
  log_add("FROST LOADER STARTED"); log_add("NON-GOLDHEN HOMEbrew UI"); log_add("PAYLOAD HANDOFF REQUIRES EXTERNAL LOADER");
  int running=1; SDL_Event e;
  while(running){while(SDL_PollEvent(&e)){if(e.type==SDL_QUIT)running=0;if(e.type==SDL_KEYDOWN&&e.key.keysym.sym==SDLK_ESCAPE)running=0;if(e.type==SDL_CONTROLLERBUTTONDOWN&&e.cbutton.button==SDL_CONTROLLER_BUTTON_B)running=0;}
    SDL_SetRenderDrawColor(r,5,7,12,255);SDL_RenderClear(r);
    for(int i=0;i<150;i++){rect(r,(int)flakes[i].x,(int)flakes[i].y,2,7,190);flakes[i].y+=flakes[i].v;if(flakes[i].y>H){flakes[i].y=-8;flakes[i].x=rand()%W;}}
    text(r,100,80,"FROST LOADER",7); text(r,104,150,"PAYLOAD CONTROL CENTER",3);
    rect(r,90,230,1740,3,180);
    rect(r,100,285,820,330,32); text(r,140,325,"PAYLOAD STAGER",4); text(r,140,390,"SOURCE URL CONFIGURED IN CONFIG FILE",2); text(r,140,440,"DOWNLOAD AND VERIFY MODULE PENDING",2); text(r,140,510,"KERNEL HANDOFF NEEDS A COMPATIBLE LOADER",2);
    rect(r,960,285,850,330,32); text(r,1000,325,"CONSOLE STATUS",4); text(r,1000,390,"APP RUNNING",3); text(r,1000,440,"GOLDHEN INDEPENDENT UI",2); text(r,1000,490,"NO EXPLOIT OR INJECTION INCLUDED",2);
    rect(r,100,670,1710,300,38); text(r,135,700,"LIVE EVENT LOG",4);
    for(int i=0;i<log_count;i++)text(r,140,770+i*22,logline[i],2);
    text(r,100,1010,"ESC OR CONTROLLER CIRCLE TO EXIT",2);
    SDL_RenderPresent(r);
  }
  log_add("APPLICATION EXITED"); SDL_DestroyRenderer(r);SDL_DestroyWindow(w);SDL_Quit();return 0;
}
