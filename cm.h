#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <X11/Xatom.h>
#include <X11/Xlib.h>

typedef int I; typedef char C; typedef unsigned long U; typedef unsigned char UC; typedef void V; typedef struct { U n; C *s; } S;
typedef FILE F; typedef Window W; typedef Display D; typedef Atom A; typedef XEvent X;  typedef XSelectionEvent XS; typedef XSelectionRequestEvent XSR; typedef struct timespec T;

#define hf         "/home/slot/repos/cm/test.hist"
#define sz         500           // Max history size
#define M(x)       malloc(x)
#define P          printf
#define R          return
#define _(e...)    ({e;})
#define $(x,e)     if(x){e;}else // Dangling else
#define W(x,e)     while(x){e;}
#define DO(n,x)    {I $n=(n),i=0;for(;i<$n;++i){x;}}
#define OD(n,x)    {I $n=(n),i=$n-1;for(;i>=0;--i){x;}}
#define DOj(n,x)   {I $n=(n),j=0;for(;j<$n;++j){x;}}
#define S(x,a...)  switch(x){a}
#define C(x,a...)  case x:{a;}break;

#define SER(x)  ((x)=='\n'?'\1':(x)=='\0'?'0':(x)) // Serialise
#define DES(x)  ((x)=='\1'?'\n':(x))               // Deserialise
#define FORK(e) $(fork()==0, close(STDIN_FILENO); close(STDOUT_FILENO); close(STDERR_FILENO); e);
#define HP(x,y) fprintf(f,"%lu:%s\n",x,y)
#define HELP    P("Usage:\n");                                                                  \
                P("  cm			Print history file\n");                                 \
                P("  cm daemon		Run as daemon (listen to PRIMARY)\n");                  \
                P("  cm INPUT		Advertise INPUT to clipboard and primary selection\n"); \
                P("  cm [--help|-h]	Print this help\n");

#define hn h[i].n
#define hs h[i].s
#define pj p[j]
#define hj hs[j]

// X… macros have access to the display d and window w.
#define XIntern(s)             XInternAtom(d,s,False)
#define Xclean()               {$(d,XDestroyWindow(d,w); XCloseDisplay(d));}
#define XAcquireSelection(p,c) {XSetSelectionOwner(d,p,w,CurrentTime); $(w!=XGetSelectionOwner(d,p), Xclean(); R 1); \
                                XSetSelectionOwner(d,c,w,CurrentTime); $(w!=XGetSelectionOwner(d,c), Xclean(); R 1);}
#define Xe(x)                  {X e; W(1,XNextEvent(d,&e);S(e.type,x;))}  // Wait for a certain event type
