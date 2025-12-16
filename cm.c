#include "cm.h"

int adv(D *d, W w, C *x) { // advertise selection
    A pri=XIntern("PRIMARY"), clp=XIntern("CLIPBOARD"), ts=XIntern("TARGETS"), utf8=XIntern("UTF8_STRING"); U m=0; XAcquireSelection(pri,clp);
    Xe(C(SelectionClear, m|=2*(e.xselection.selection==pri)+(e.xselection.selection==clp); $(m==3,Xclean();R 1))
       C(SelectionRequest,
         XSR req=e.xselectionrequest; XS res; res.type=SelectionNotify; res.requestor=req.requestor; res.selection=req.selection; res.target=req.target; res.time=req.time; res.property=req.property;
         $(req.target==ts, _(A sup[]={ts,utf8,XA_STRING}; XChangeProperty(d,req.requestor,req.property,XA_ATOM,32,PropModeReplace,(UC*)sup,3)))
         $(req.target==utf8||req.target==XA_STRING, XChangeProperty(d,req.requestor,req.property,req.target,8,PropModeReplace,(UC*)x,strlen(x)))
         {res.property=None;}
         XSendEvent(d,req.requestor,False,0,(X*)&res)));
}

C* sel(D *d, W w) { // return selection
    T n,t; clock_gettime(CLOCK_MONOTONIC,&n); t=n; t.tv_sec+=5; // now, timeout (5s)
    A sd = XIntern("XSEL_DATA"); XConvertSelection(d,XIntern("PRIMARY"),XIntern("UTF8_STRING"),sd,w,CurrentTime); XFlush(d);
    Xe(C(SelectionNotify, clock_gettime(CLOCK_MONOTONIC,&n);
         $(n.tv_sec>t.tv_sec || e.xselection.property==None,R NULL){ // else
             A t; I fmt; U n,b; UC *data=NULL; XGetWindowProperty(d,w,sd,0,~0L,False,AnyPropertyType,&t,&fmt,&n,&b,&data);
             C *r=strdup((C*)data); XFree(data); XDeleteProperty(d,w,sd); R r;
         }));
}

#define HR(adjust) /* Read file; adjust has access to the current char as x  */                                                         \
    f=fopen(hf,"r"); fseek(f,0,SEEK_END); n=ftell(f); buf=M(n+1); $(buf,fseek(f,0,SEEK_SET); fread(buf,1,n,f); buf[n]='\0'); fclose(f); \
    nh=0; i=0; p=buf; h=M(sz*sizeof(S));                                                                                                \
    W(*p, hn=strtol(p,&p,10); p++; hs=M(hn+1); DOj(hn, _(C x=pj;hj=adjust)); hs[hn]='\0'; p+=hn+1; $(++i>=sz,break));                   \
    nh=i; free(buf);

I is_ws(C c) { return c == ' ' || c == '\n'; }
C* strip(C *s) { W(is_ws(*s),s++); $(*s==0,R NULL); C *e=s+strlen(s)-1; W(e>s&&is_ws(*e),e--); e[1]='\0'; R s; }

I main(I argc, C* argv[]) {
    F *f; C *buf,*p,*cs; U nh,i,n; S *h; // file, buf, p-to-buf, selection, #hist, i, #selection, #(bytes)file, history
    D *d=XOpenDisplay(NULL); $(!d, fprintf(stderr,"Cannot open X display\n"); R 1); W w=XCreateSimpleWindow(d,DefaultRootWindow(d),0,0,1,1,0,0,0);
    $(argc<=1, HR(SER(x)); DO(nh,P("%s\n",hs);free(hs));free(h);Xclean())   // print hist file (most recent first)
    $(!strcmp(argv[1],"--help") || !strcmp(argv[1],"-h"), HELP)             // print help
    $(!strcmp(argv[1],"daemon"),                                            // start daemon
      W(1, HR(x=='\0'?'0':x); C *s;
           $((cs=sel(d,w)) && (s=strip(cs)), f=fopen(hf,"w"); HP(strlen(s),s); DO(nh,$(strcmp(s,hs)!=0,HP(hn,hs))); free(cs); fclose(f));
           DO(nh,free(hs));free(h); usleep(1e6));
       Xclean())
    {C* s=strdup(argv[1]);DO(strlen(s),s[i]=DES(s[i])); FORK(adv(d,w,s)); free(s);} // advertise primary selection/clipboard
}
