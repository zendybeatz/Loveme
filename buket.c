// Yildiz tozundan buket: 3B sahneyi ham RGB kare olarak stdout'a yazar.
// Kullanim: ./buket 0-450  veya  ./buket 90 210
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
#define W 1080
#define H 1920
#define SH 1420
#define SS 2
#define SW (W*SS)
#define SHH (SH*SS)
#define SM 1400
#define PI 3.14159265f
static inline float spow(float a,float b){return a<=1e-9f?0:exp2f(b*log2f(a));}
#define powf spow
typedef struct{float x,y,z;}V;
static inline V v(float x,float y,float z){V a={x,y,z};return a;}
static inline V add(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);}
static inline V sub(V a,V b){return v(a.x-b.x,a.y-b.y,a.z-b.z);}
static inline V mul(V a,float s){return v(a.x*s,a.y*s,a.z*s);}
static inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline V cross(V a,V b){return v(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static inline V nrm(V a){return mul(a,1/sqrtf(dot(a,a)+1e-12f));}
static inline float cl(float x){return x<0?0:x>1?1:x;}
static inline float ss(float a,float b,float x){x=cl((x-a)/(b-a));return x*x*(3-2*x);}
static inline float mix(float a,float b,float t){return a+(b-a)*t;}
static inline V mixv(V a,V b,float t){return add(a,mul(sub(b,a),t));}
static inline float eo(float x){x=1-cl(x);return 1-x*x*x;}
static unsigned rs=12345;
static float rnd(){rs^=rs<<13;rs^=rs>>17;rs^=rs<<5;return (rs&0xffffff)/16777216.f;}
static inline float hsh(unsigned n){n=(n<<13)^n;n=n*(n*n*15731u+789221u)+1376312589u;return (n&0xffffff)/16777216.f;}
#define MV 2600000
static V *P,*N,*A,*C; static float *AO,*G,*F; static unsigned char *M; // M:0 cloth/paper 1 petal 2 satin 3 leaf 4 tiny white
static float *sx,*sy,*sz,*D,*shz; static V *CB; static float *Z1; static V *HB;
static int nv;
typedef struct{int o,a,b;}Gd; static Gd g[4000];static int ng;
static int grid(int a,int b){g[ng].o=nv;g[ng].a=a;g[ng].b=b;ng++;int o=nv;nv+=a*b;if(nv>MV){fprintf(stderr,"mv\n");exit(1);}return o;}
#define NR 37
#define RT 860
#define RX 15
static V rd[NR],rc[NR];static float rr[NR],rs0[NR],rrot[NR],rsd[NR];static float rlift[NR];
static float tX[RT],tE[RT],tS[RT],tC[RT],tT[RT];
#define NL 46
static V ld[NL];static float lr[NL],ls[NL];
#define NC 46
#define NF 10
static V cd[NC];static V cf[NC][NF];static float cs0[NC];
#define NP 26
static float pp[NP][8];
static const float ER=1.42f,EY=1.12f;
static V KEY,RIM,FILL;
static void frame(V d,V*a,V*b){V u=fabsf(d.y)<.95f?v(0,1,0):v(1,0,0);*a=nrm(cross(u,d));*b=cross(d,*a);}
static void init(){
  P=malloc(MV*sizeof(V));N=malloc(MV*sizeof(V));A=malloc(MV*sizeof(V));C=malloc(MV*sizeof(V));
  AO=malloc(MV*4);G=malloc(MV*4);F=malloc(MV*4);M=malloc(MV);sx=malloc(MV*4);sy=malloc(MV*4);sz=malloc(MV*4);
  D=malloc(SW*SHH*4);CB=malloc(SW*SHH*sizeof(V));Z1=malloc(W*H*4);HB=malloc(W*H*sizeof(V));shz=malloc(SM*SM*4);
  for(int i=0;i<RT;i++){float th=-2*PI+18*PI*i/(RT-1);tT[i]=th;float m=fmodf(2.7f*th+40*PI,2*PI);float q=1-m/PI;q=1.25f*q*q-.25f;tX[i]=1-mix(.40f,.10f,ss(.05,.55,i/(float)RT))*q*q;tE[i]=1.32f*expf(-th/(5.6f*PI));tS[i]=sinf(th);tC[i]=cosf(th);}
  V pal[6]={{.40,.003,.014},{.54,.006,.018},{.46,.004,.045},{.62,.014,.018},{.30,.002,.012},{.80,.27,.27}};
  for(int i=0;i<NR;i++){float y=1-(i+.45f)/NR*1.0f;float r=sqrtf(fmaxf(0,1-y*y));float a=i*2.399963f+.4f;
    rd[i]=nrm(v(r*cosf(a),y+.02f*(rnd()-.5f),r*sinf(a)));rr[i]=.49f+.075f*rnd();rrot[i]=rnd()*6.28f;rsd[i]=rnd()*50;rlift[i]=(rnd()-.5f)*.12f;
    rs0[i]=2.3f+2.5f*((float)((i*7)%NR)/NR);
    int k=(i%6==3)?5:(int)(rnd()*4.99f);rc[i]=pal[k];}
  for(int i=0;i<NL;i++){float a=i*2.399963f+1.1f;float y=-.10f+.22f*rnd();float r=sqrtf(1-y*y);ld[i]=v(r*cosf(a),y,r*sinf(a));lr[i]=rnd()*2-1;ls[i]=.46f+.18f*rnd();}
  for(int i=0;i<NC;i++){float best=-1;V b=v(0,1,0);for(int k=0;k<300;k++){float y=.16f+rnd()*.82f,a=rnd()*6.2832f,r=sqrtf(1-y*y);V d=v(r*cosf(a),y,r*sinf(a));float m=9;for(int j=0;j<NR;j++){V e=sub(d,rd[j]);m=fminf(m,sqrtf(dot(e,e)));}for(int j=0;j<i;j++){V e=sub(d,cd[j]);m=fminf(m,.9f*sqrtf(dot(e,e)));}if(m>best){best=m;b=d;}}
    cd[i]=b;cs0[i]=4.9f+1.6f*rnd();for(int k=0;k<NF;k++)cf[i][k]=v((rnd()-.5f)*.30f,(rnd()-.5f)*.30f,rnd()*.20f);}
  for(int i=0;i<NP;i++)for(int k=0;k<8;k++)pp[i][k]=rnd();
  KEY=nrm(v(-.55,.72,.62));RIM=nrm(v(.75,.25,-.6));FILL=nrm(v(.6,.1,.75));
}
static void put(int i,V p,V a,float ao,float gl,int m,float f){P[i]=p;A[i]=a;AO[i]=ao;G[i]=gl;M[i]=m;F[i]=f;}
static void build(float t){
  nv=ng=0;
  // filler
  {float k=ss(2.7,4.3,t);int o=grid(240,120);for(int i=0;i<240;i++)for(int j=0;j<120;j++){float a=2*PI*i/239,b=PI*j/119;float R=(.98f+.05f*sinf(9*a+5*b))*k+.01f;put(o+i*120+j,v(R*1.28f*sinf(b)*cosf(a),R*.95f*cosf(b)-.25f,R*1.28f*sinf(b)*sinf(a)),v(.006,.022,.010),.5f,0,3,k);}}
  // wraps
  for(int L=0;L<2;L++){int na=1300,nb=170;int o=grid(na,nb);float st=L?.55f:1.0f;
   for(int i=0;i<na;i++){float u=i/(float)(na-1);float a=(L?PI*.5f+.55f:PI*.5f-2.3f)+u*(2*PI+.75f);
    float rimh= L? -.42f+.24f*powf(fabsf(sinf(a*2.5f+.6f)),1.6f)+.10f*sinf(a*3+1) : -.20f+.27f*powf(fabsf(sinf(a*3.f+1.9f)),1.4f)+.06f*sinf(a*5);
    if(L){float e=ss(.86,1,u);rimh-=.55f*e;}
    for(int j=0;j<nb;j++){float w=j/(float)(nb-1);float y,R;float nk=.24f;
     if(w<nk){float q=w/nk;y=mix(-3.12f+.05f*sinf(a*7),-2.36f,q);R=mix(.66f,.33f,ss(0,1,q));}
     else{float q=(w-nk)/(1-nk);y=mix(-2.36f,rimh,q);R=.33f+1.24f*powf(q,.80f)+.17f*q*q*q*q;}
     float dn=expf(-(y+2.36f)*(y+2.36f)*2.6f);float up=ss(-2.3,0,y);
     float pl=.13f*dn*sinf(a*13+.7f*sinf(a*3))+.035f*up*sinf(a*7+1.3f*sinf(2*a)+y)+.022f*sinf(a*17+y*2.2f)*(.4f+up*.6f)+.012f*sinf(a*31-3*y);
     R*=1+pl;R+=L?.035f+.05f*u*ss(-2.3,-1,y):0; if(!L)R*=.985f;
     float edge=ss(.984,.990,w);
     V c=L?v(.60,.44,.34):v(.64,.49,.43);c=mixv(c,v(.95,.52,.16),edge);
     float in=0; float f=cl((t-st)/1.5f*1.6f-.6f*w);
     put(o+i*nb+j,v(R*cosf(a),y,R*sinf(a)),c,.62f+.38f*ss(.15,.6,w)-.25f*dn*(.5f-.5f*sinf(a*13+.7f*sinf(a*3))),.25f+.9f*edge,0,f);}}}
  // leaves
  for(int l=0;l<NL;l++){float k=eo((t-2.0f-.02f*l)/1.4f);int na=18,nb=9,o=grid(na,nb);V d=ld[l],a,b;frame(d,&a,&b);V side=nrm(add(mul(a,cosf(lr[l])),mul(b,sinf(lr[l])*.5f)));V tip=nrm(add(mul(d,.95f),add(mul(b,.30f),mul(a,lr[l]*.5f))));V nn=cross(side,tip);V base=v(d.x*1.40f*k,d.y*.98f*k-.12f,d.z*1.40f*k);
   for(int i=0;i<na;i++)for(int j=0;j<nb;j++){float s=i/(float)(na-1),q=j/(float)(nb-1)*2-1;float wd=.27f*powf(sinf(PI*powf(s,.75f)),.9f)*(1+.05f*sinf(s*46));V p=add(base,mul(add(add(mul(tip,s),mul(side,q*wd)),mul(nn,.12f*fabsf(q)*sinf(PI*s)-.28f*s*s+.012f*sinf(s*30-fabsf(q)*7))),ls[l]*k));
     float vein=expf(-q*q*60);put(o+i*nb+j,p,mixv(v(.018,.085,.032),v(.10,.20,.08),vein*.6f+.15f*s),.35f+.65f*s,.45f,3,k>0.01f?1:0);}}
  // roses
  for(int r=0;r<NR;r++){int o=grid(RT,RX);float q=(t-rs0[r])/2.7f;float rise=eo((t-rs0[r]+.7f)/1.1f),op=ss(0,1,q);op=op*(1+.0f);
   float vis=t>rs0[r]-.7f;V d=nrm(add(rd[r],v(0,.12f,0))),a,b;frame(d,&a,&b);float cr=cosf(rrot[r]),sr=sinf(rrot[r]);V a2=add(mul(a,cr),mul(b,sr)),b2=sub(mul(b,cr),mul(a,sr));
   float S=rr[r]*mix(.62f,1,op)*rise*(1+.012f*sinf(t*1.7f+rsd[r]));
   float dep=mix(.25f,1,rise)*(1-.09f*ss(.3,0,rd[r].y));V base=v(rd[r].x*(ER-.32f+rlift[r])*dep,(rd[r].y*(EY-.30f+rlift[r]))*dep+.06f,rd[r].z*(ER-.32f+rlift[r])*dep);
   int blush=rc[r].y>.2f;
   for(int i=0;i<RT;i++){float th=tT[i],tn=i/(float)(RT-1);float ol=ss(0,1,cl(op*1.7f-.7f*tn));float ph=tE[i]*mix(.17f,1,ol);
     float sp=sinf(ph),cp=cosf(ph);float X=tX[i];
     for(int j=0;j<RX;j++){float x=j/(float)(RX-1);x=1-(1-x)*(1-x)*.55f-(1-x)*.45f;float yy=1.27689f*x-1;yy=1.95653f*x*x*yy*yy*sinf(ph);
      float rad=X*(x*sp+yy*cp),h=X*(x*cp-yy*sp);float x4=x*x*x*x;
      rad*=1-(1-ol)*.45f*x*x; float cu=x4*x4*ol*(1-tn*.7f);rad+=.055f*cu;h-=.05f*cu;
      h*=1-.16f*ss(.35,1,tn)*ol;h+=x4*ol*.022f*sinf(th*9.3f+rsd[r])+x4*.012f*sinf(th*23+rsd[r]*3);
      V p=add(base,mul(add(add(mul(a2,rad*tS[i]),mul(b2,rad*tC[i])),mul(d,h)),S));
      float lip=ss(.90,1,x);V c=rc[r];
      V deep=blush?v(.62,.10,.13):mul(c,.20f);V li=blush?v(.98,.62,.58):add(mul(c,1.35f),v(.05,.012,.016));
      c=mixv(deep,c,ss(.50,.97,x));c=mixv(c,li,lip*.75f);
      float ao=.08f+.92f*ss(.45,1.0,x);ao*=mix(1,.72f,ss(.3,1,tn));
      put(o+i*RX+j,p,c,ao,.35f,1,vis);}}}
  // gypsophila
  for(int c=0;c<NC;c++){float k=eo((t-cs0[c])/.8f);if(k<=0)continue;V d=cd[c],a,b;frame(d,&a,&b);V ce=v(d.x*(ER+.20f),d.y*(EY+.24f)+.06f,d.z*(ER+.20f));
   for(int f=0;f<NF;f++){int na=11,nb=6,o=grid(na,nb);V q=cf[c][f];V p=add(ce,add(add(mul(a,q.x),mul(b,q.y)),mul(d,q.z-.06f)));float R=(.013f+.011f*hsh(c*31+f))*k*(1+.25f*(1-k));
    for(int i=0;i<na;i++)for(int j=0;j<nb;j++){float u=2*PI*i/(na-1),w=PI*j/(nb-1);float RR=R*(1+.28f*sinf(5*u)*sinf(w));put(o+i*nb+j,add(p,mul(add(add(mul(a,cosf(u)*sinf(w)),mul(b,sinf(u)*sinf(w))),mul(d,cosf(w)*.7f)),RR)),v(.62,.57,.52),1,.1f,4,1);}
    int o2=grid(5,3);V s0=v(d.x*1.15f,d.y*.95f,d.z*1.15f);for(int i=0;i<5;i++)for(int j=0;j<3;j++){V m=mixv(s0,p,i/4.f*k);put(o2+i*3+j,add(m,mul(a,(j-1)*.0035f)),v(.10,.20,.09),.8f,0,3,1);}}}
  // ribbon band + bow
  V rb=v(.50,.008,.030);float br=.47f;
  {float k=cl((t-2.3f)/.9f);int na=120,nb=9,o=grid(na,nb);for(int i=0;i<na;i++)for(int j=0;j<nb;j++){float u=i/(float)(na-1),a=PI/2+u*2*PI,q=j/(float)(nb-1)-.5f;float R=br+.018f*cosf(q*PI)+.012f*sinf(a*13);put(o+i*nb+j,v(R*cosf(a),-2.36f+q*.24f+.012f*sinf(a*9+q*8),R*sinf(a)),rb,.9f,1,2,u<k+.001f&&k>0);}}
  float bk=eo((t-2.9f)/1.0f);float wob=.03f*sinf(t*1.5f);
  for(int s=-1;s<=1;s+=2)for(int L=0;L<2;L++){int na=70,nb=13,o=grid(na,nb);float sc=L?.78f:1;for(int i=0;i<na;i++)for(int j=0;j<nb;j++){float u=i/(float)(na-1),q=j/(float)(nb-1)*2-1;float su=sinf(PI*u);
     float x=(powf(su,.8f)*.80f-.13f*q*q*su*su)*sc,z=.20f*sinf(2*PI*u)*sc+.10f*su;float w=(.055f+.205f*powf(su,.8f)*(1-.25f*su*su*su*su))*sc;float lift=(L?-.16f:.26f)*su*su+wob*su;
     float y=lift+q*w; z+=q*.10f*su; float pin=(1-su);y+=.012f*pin*sinf(q*9);z+=.02f*pin*cosf(q*9);
     put(o+i*nb+j,v(s*x*bk,-2.36f+y*bk,br+.07f+z*bk),mul(rb,u>.5f?1:.8f),.35f+.65f*ss(0,.35,su),1,2,bk>.01f);}}
  for(int s=-1;s<=1;s+=2){int na=80,nb=11,o=grid(na,nb);for(int i=0;i<na;i++)for(int j=0;j<nb;j++){float u=i/(float)(na-1)*bk,q=j/(float)(nb-1)*2-1;float sw=.05f*sinf(t*1.3f+u*3+s);float w=.045f+.085f*ss(0,.3,u);float tw=.7f*sinf(u*5.5f+s*.8f+t*.5f);
     float cut=(i==na-1)?.10f*(1-fabsf(q)):0;
     put(o+i*nb+j,v(s*(.06f+.42f*u+.09f*sinf(u*6))+sw*u+q*w*cosf(tw),-2.40f-1.02f*u*(s>0?1:.86f)+cut+q*w*.25f*s,br+.10f+.16f*sinf(u*4)+q*w*sinf(tw)),rb,1,1,2,bk>.01f);}}
  {int na=24,nb=14,o=grid(na,nb);for(int i=0;i<na;i++)for(int j=0;j<nb;j++){float a=2*PI*i/(na-1),b=PI*j/(nb-1);put(o+i*nb+j,v(.105f*sinf(b)*cosf(a)*(1+.08f*sinf(a*5))*bk,-2.36f+.13f*cosf(b)*bk,br+.10f+.075f*sinf(b)*sinf(a)*bk),rb,1,1,2,bk>.01f);}}
}
static int petal0;
static void petals(float t){petal0=nv;
  for(int k=0;k<NP;k++){float*h=pp[k];float st=6.0f+h[0]*5;float per=5.2f+2*h[1];float a=t-st;if(a<0)continue;a=fmodf(a,per);int na=12,nb=9,o=grid(na,nb);
   float ang=h[2]*6.28f+.35f*t*(h[3]>.5f?1:1);float R=2.1f+.6f*h[4]+.25f*sinf(a*1.6f+h[5]*6);float y=2.9f-a*(6.6f/per)+.15f*sinf(a*2.3f+h[6]*6);
   V c=v(R*cosf(ang),y,R*sinf(ang));V d=nrm(v(sinf(a*1.9f+h[5]*6),cosf(a*1.5f+h[6]*6),sinf(a*1.2f+h[7]*6))),e,f;frame(d,&e,&f);float S=.105f+.05f*h[7];
   for(int i=0;i<na;i++)for(int j=0;j<nb;j++){float u=i/(float)(na-1),q=j/(float)(nb-1)*2-1;float w=.85f*powf(sinf(PI*(.02f+.93f*u)),.65f);put(o+i*nb+j,add(c,mul(add(add(mul(e,(u-.5f)*1.7f-.12f*q*q*u),mul(f,q*w)),mul(d,.38f*q*q+.45f*(u-.5f)*(u-.5f))),S)),mixv(v(.42,.006,.02),v(.85,.12,.13),u*u),1,.4f,1,1);}}
}
static V LX,LY;
static inline void tri_z(float*b,int w,int h,float x0,float y0,float z0,float x1,float y1,float z1,float x2,float y2,float z2){
  float ar=(x1-x0)*(y2-y0)-(x2-x0)*(y1-y0);if(fabsf(ar)<1e-6f)return;float ia=1/ar;
  int a=ceilf(fminf(x0,fminf(x1,x2))),c=floorf(fmaxf(x0,fmaxf(x1,x2))),d=ceilf(fminf(y0,fminf(y1,y2))),e=floorf(fmaxf(y0,fmaxf(y1,y2)));
  if(a<0)a=0;if(d<0)d=0;if(c>=w)c=w-1;if(e>=h)e=h-1;
  for(int y=d;y<=e;y++)for(int x=a;x<=c;x++){float w1=((x-x0)*(y2-y0)-(x2-x0)*(y-y0))*ia,w2=((x1-x0)*(y-y0)-(x-x0)*(y1-y0))*ia,w0=1-w1-w2;if(w0<0||w1<0||w2<0)continue;float z=w0*z0+w1*z1+w2*z2;float*p=b+y*w+x;if(z<*p)*p=z;}}
static inline void tri(int i,int j,int k){
  float x0=sx[i],y0=sy[i],x1=sx[j],y1=sy[j],x2=sx[k],y2=sy[k];float ar=(x1-x0)*(y2-y0)-(x2-x0)*(y1-y0);if(fabsf(ar)<1e-6f)return;float ia=1/ar;
  int a=ceilf(fminf(x0,fminf(x1,x2))),c=floorf(fmaxf(x0,fmaxf(x1,x2))),d=ceilf(fminf(y0,fminf(y1,y2))),e=floorf(fmaxf(y0,fmaxf(y1,y2)));
  if(a<0)a=0;if(d<0)d=0;if(c>=SW)c=SW-1;if(e>=SHH)e=SHH-1;
  for(int y=d;y<=e;y++)for(int x=a;x<=c;x++){float w1=((x-x0)*(y2-y0)-(x2-x0)*(y-y0))*ia,w2=((x1-x0)*(y-y0)-(x-x0)*(y1-y0))*ia,w0=1-w1-w2;if(w0<0||w1<0||w2<0)continue;float z=w0*sz[i]+w1*sz[j]+w2*sz[k];int p=y*SW+x;if(z<D[p]){D[p]=z;CB[p]=v(w0*C[i].x+w1*C[j].x+w2*C[k].x,w0*C[i].y+w1*C[j].y+w2*C[k].y,w0*C[i].z+w1*C[j].z+w2*C[k].z);}}}
#define DIST 11.f
static float ca,sa,cpi,spi,foc,cyy;
static inline V world(V p){return v(p.x*ca+p.z*sa,p.y,-p.x*sa+p.z*ca);}
static inline V cam(V p){p.y+=.78f;return v(p.x,p.y*cpi-p.z*spi,DIST-(p.y*spi+p.z*cpi));}
static inline void proj(V c,float*x,float*y){*x=W/2+foc*c.x/c.z;*y=cyy-foc*c.y/c.z;}
static void splat(float x,float y,float r,V c){ // soft additive
  int a=floorf(x-r*2.5f),b=ceilf(x+r*2.5f),d=floorf(y-r*2.5f),e=ceilf(y+r*2.5f);if(a<0)a=0;if(d<0)d=0;if(b>=W)b=W-1;if(e>=H)e=H-1;float k=1/(r*r);
  for(int j=d;j<=e;j++)for(int i=a;i<=b;i++){float q=((i-x)*(i-x)+(j-y)*(j-y))*k;if(q<6){float g_=expf(-q*1.4f);V*h=HB+j*W+i;h->x+=c.x*g_;h->y+=c.y*g_;h->z+=c.z*g_;}}}
static void flare(float x,float y,float L,V c){int n=L;for(int s=0;s<2;s++)for(int i=-n;i<=n;i++){float f=1-fabsf(i)/(n+1.f);f=f*f*f;for(int q=-1;q<=1;q++){float w=q?.28f:1;int X=x+(s?q:i),Y=y+(s?i:q);if(X<0||Y<0||X>=W||Y>=H)continue;V*h=HB+Y*W+X;h->x+=c.x*f*w;h->y+=c.y*f*w;h->z+=c.z*f*w;}}splat(x,y,1.8f+L*.03f,mul(c,1.2f));}
static int occl(float x,float y,float z){int X=x,Y=y;if(X<0||Y<0||X>=W||Y>=H)return 1;return z>Z1[Y*W+X]+.035f;}
#define NG 52000
static int gv[NG];static float gh[NG][5];
static void blur(float*s,float*tmp,int w,int h,int r){ // box x3, 3ch
  for(int it=0;it<3;it++){
   for(int y=0;y<h;y++)for(int c=0;c<3;c++){float a=0;float*q=s+(y*w)*3+c;for(int i=-r;i<=r;i++)a+=q[3*(i<0?0:i>=w?w-1:i)];for(int x=0;x<w;x++){tmp[(y*w+x)*3+c]=a/(2*r+1);int o=x-r,n=x+r+1;a+=q[3*(n>=w?w-1:n)]-q[3*(o<0?0:o)];}}
   for(int x=0;x<w*3;x++){float a=0;for(int i=-r;i<=r;i++)a+=tmp[(i<0?0:i>=h?h-1:i)*w*3+x];for(int y=0;y<h;y++){s[y*w*3+x]=a/(2*r+1);int o=y-r,n=y+r+1;a+=tmp[(n>=h?h-1:n)*w*3+x]-tmp[(o<0?0:o)*w*3+x];}}}}
static inline float aces(float x){x*=.82f;return cl((x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f));}
static float angle(float t){const float T=15.5f;float w=2*PI*1.25f; float te=2.2f;float full=T-te+te/2;float s=t<T-te?t:(T-te)+(t-(T-te))-(t-(T-te))*(t-(T-te))/(2*te);return .10f*0-w*(1-s/full);}
static void render(float t,unsigned char*out){
  float an=angle(t);ca=cosf(an);sa=sinf(an);float pit=.20f+.05f*sinf(t*.42f);cpi=cosf(pit);spi=sinf(pit);
  float zoom=mix(.90f,1.0f,ss(0,6,t))+.045f*ss(6,15,t);foc=238*DIST*zoom;cyy=655;
  build(t);int nb=nv;petals(t);
  for(int i=0;i<nb;i++)P[i]=world(P[i]);
  // normals
  for(int q=0;q<ng;q++){int a=g[q].a,b=g[q].b,o=g[q].o;for(int i=0;i<a;i++)for(int j=0;j<b;j++){int i0=i?i-1:i,i1=i<a-1?i+1:i,j0=j?j-1:j,j1=j<b-1?j+1:j;N[o+i*b+j]=nrm(cross(sub(P[o+i1*b+j],P[o+i0*b+j]),sub(P[o+i*b+j1],P[o+i*b+j0])));}}
  // shadow
  LX=nrm(cross(v(0,1,0),KEY));LY=cross(KEY,LX);float sc=SM/6.4f;for(int i=0;i<SM*SM;i++)shz[i]=1e9f;
  #define SXX(p) (dot(p,LX)*sc+SM/2)
  #define SYY(p) ((dot(p,LY)+.55f)*sc+SM/2)
  for(int i=0;i<nv;i++){sx[i]=SXX(P[i]);sy[i]=SYY(P[i]);sz[i]=-dot(P[i],KEY);}
  for(int q=0;q<ng;q++){int a=g[q].a,b=g[q].b,o=g[q].o;if(F[o]<=0&&F[o+a*b-1]<=0)continue;for(int i=0;i<a-1;i++)for(int j=0;j<b-1;j++){int p=o+i*b+j;if(hsh(p)>=F[p])continue;int p1=p+1,p2=p+b,p3=p+b+1;tri_z(shz,SM,SM,sx[p],sy[p],sz[p],sx[p1],sy[p1],sz[p1],sx[p2],sy[p2],sz[p2]);tri_z(shz,SM,SM,sx[p3],sy[p3],sz[p3],sx[p1],sy[p1],sz[p1],sx[p2],sy[p2],sz[p2]);}}
  // shade
  V eye;{V e=v(0,DIST*spi-.78f,DIST*cpi);eye=e;}
  float sweep=-3.4f+(t-10.6f)*3.2f; // shimmer band
  for(int i=0;i<nv;i++){if(F[i]<=0)continue;V n=N[i],p=P[i];V vw=nrm(sub(eye,p));if(dot(n,vw)<0)n=mul(n,-1);
    float X=sx[i],Y=sy[i],z=sz[i]-.022f;float lit=0;for(int a=-2;a<=2;a+=2)for(int b=-2;b<=2;b+=2){int xx=X+a*1.6f,yy=Y+b*1.6f;if(xx<0||yy<0||xx>=SM||yy>=SM){lit+=1;continue;}float d=z-shz[yy*SM+xx];lit+=cl(1-d/.07f);}lit/=9;
    float nl=dot(n,KEY),df=fmaxf(nl,0),tr=0;int m=M[i];if(m==1||m==3)tr=.30f*fmaxf(-nl,0)+.10f;if(m==0)tr=.12f;if(m==4)tr=.4f;
    float am=.5f+.5f*n.y;V L=v(.10f+.13f*am,.085f+.11f*am,.115f+.13f*am);if(m==1)L=mul(L,.6f);float ao=AO[i];
    float k=(df+tr)*(.10f+.90f*lit)*1.9f;L=add(L,v(k*1.0f,k*.90f,k*.78f));float fl=fmaxf(dot(n,FILL),0)*.42f;L=add(L,v(fl*.95f,fl*.80f,fl*1.0f));
    float rm=powf(fmaxf(dot(n,RIM),0),1.5f)*1.15f;L=add(L,v(rm*1.0f,rm*.62f,rm*.80f));
    if(m==1)L=mul(L,.72f);V c=v(A[i].x*L.x*ao,A[i].y*L.y*ao,A[i].z*L.z*ao);
    float fr=powf(1-fmaxf(dot(n,vw),0),3);V hv=nrm(add(KEY,vw));float nh=fmaxf(dot(n,hv),0);
    if(m==1){float s=fr*.07f*ao;c=add(c,v(s*1.0f,s*.30f,s*.38f));float sp=powf(nh,22)*.06f*lit*ao;c=add(c,v(sp,sp*.7f,sp*.7f));}
    else if(m==2){float sp=(powf(nh,34)*1.1f+powf(nh,7)*.16f)*(.25f+.75f*lit);c=add(c,v(sp,sp*.45f,sp*.45f));c=add(c,mul(v(.5,.05,.09),fr*.5f));}
    else{float sp=powf(nh,26)*.55f*G[i]*(.2f+.8f*lit);c=add(c,v(sp,sp*.88f,sp*.7f));}
    if(i<nb){float bd=(p.y+.35f*p.x-sweep)/.32f;float w=expf(-bd*bd)*.75f;c=add(c,v(c.x*w*1.4f+w*.05f,c.y*w*1.4f+w*.035f,c.z*w*1.4f+w*.03f));}
    C[i]=c;}
  for(int i=0;i<nv;i++){V c=cam(P[i]);float x,y;proj(c,&x,&y);sx[i]=x*SS;sy[i]=y*SS;sz[i]=c.z;}
  for(int i=0;i<SW*SHH;i++)D[i]=1e9f;
  for(int q=0;q<ng;q++){int a=g[q].a,b=g[q].b,o=g[q].o;if(F[o]<=0&&F[o+a*b-1]<=0)continue;for(int i=0;i<a-1;i++)for(int j=0;j<b-1;j++){int p=o+i*b+j;if(hsh(p)>=F[p])continue;tri(p,p+1,p+b);tri(p+b+1,p+1,p+b);}}
  // background
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){float dx=(x-540)/620.f,dy=(y-640)/760.f;float r=dx*dx+dy*dy;float gl=expf(-r*1.5f)*ss(0,4,t);HB[y*W+x]=v(.0022f+.021f*gl,.0018f+.0045f*gl,.004f+.0125f*gl);Z1[y*W+x]=1e9f;}
  rs=777;
  for(int i=0;i<1500;i++){float x=rnd()*1200-60,y=rnd()*H,b=rnd(),f=rnd()*6.28f,s=rnd(),dp=.3f+rnd();float tw=.55f+.45f*sinf(t*(1+3*s)+f);b=b*b*b;x+=-dp*9*(t-7);x=fmodf(x+2400,1200)-60;float I=(.05f+.8f*b)*tw;V c=s<.3f?v(1,.8,.7):s<.6f?v(.8,.87,1):v(1,1,1);if(i<46)flare(x,y,7+22*tw*b+6*s,mul(c,.35f+.5f*tw));else splat(x,y,.75f+.7f*b,mul(c,I));}
  // resolve
  for(int y=0;y<SH;y++)for(int x=0;x<W;x++){V s=v(0,0,0);int n=0;float z=1e9f;for(int a=0;a<SS;a++)for(int b=0;b<SS;b++){int p=(y*SS+a)*SW+x*SS+b;if(D[p]<1e8f){V c=CB[p];c.x=c.x/(1+c.x);c.y=c.y/(1+c.y);c.z=c.z/(1+c.z);s=add(s,c);n++;if(D[p]<z)z=D[p];}}
    if(n){s=mul(s,1.f/n);s=v(s.x/(1-s.x+1e-4f),s.y/(1-s.y+1e-4f),s.z/(1-s.z+1e-4f));V*h=HB+y*W+x;float k=n/(float)(SS*SS);*h=mixv(*h,s,k);Z1[y*W+x]=z;}}
  // surface dust: flies in from a spiral, settles as glitter
  for(int i=0;i<NG;i++){float*h=gh[i];int q=gv[i];if(q>=nb)continue;float dly=h[4];float st=dly+h[0]*.9f-.9f;float k=(t-st)/1.5f;k=k<0?0:k>1?1:k*k*(3-2*k);
    V tg=P[q];float g1=h[1]+h[3]-1;float a=(i%3)*2.0944f+g1*fabsf(g1)*2.6f+t*1.5f;float R=.12f+2.2f*powf(h[2],.7f);float yy=-.75f+(h[0]-.5f)*(.10f+.30f*(1-h[2]))+R*(-.50f*sinf(a+R*1.7f)+.22f*cosf(a+R*1.7f));
    V sp=v(R*cosf(a+R*1.7f),yy,R*sinf(a+R*1.7f));V p;float I;
    if(k<1){float z=k;p=mixv(sp,tg,z);p.y+=sinf(PI*z)*.35f*(h[0]-.3f);I=(.24f+.9f*h[0]*h[0]*h[0])*ss(-.6,.5,t+.35f);if(k>.85f)I*=1;}
    else{p=tg;if(F[q]<=0)continue;float since=t-st-1.5f;float tw=powf(fmaxf(0,sinf(t*(1.6f+2.2f*h[2])+h[1]*40)),14);I=.05f+.50f*tw*(.35f+h[0])+.45f*expf(-since*1.6f);if(M[q]==0)I*=.5f;float bd=(p.y+.35f*p.x-sweep)/.25f;I+=.7f*expf(-bd*bd)*h[2];}
    V c=cam(p);float x,y;proj(c,&x,&y);if(occl(x,y,c.z-.02f))continue;V col=k<1?mixv(v(1,.62,.42),v(1,.40,.52),h[2]):mixv(v(1,.86,.74),mul(A[q],2),.35f);
    if(k>=1&&i<170&&I>.30f)flare(x,y,14+34*(I-.3f)*2,mul(v(1,.9,.8),I*1.5f));else splat(x,y,.85f+.5f*h[3],mul(col,I));}
  // orbiting ring
  float rk=ss(4.5,8,t);rs=991;if(rk>0)for(int i=0;i<11000;i++){float a0=rnd(),b0=rnd(),c0=rnd(),d0=rnd();if(i>11000*rk)break;float R=2.05f+.95f*b0;float a=a0*6.2832f*.62f+(i%2)*PI+R*1.15f-t*(.95f-.12f*R);float th=(c0+d0-1)*.16f;V p=v(R*cosf(a),-.95f+.30f*R*.5f*sinf(a+.7f)+th,R*sinf(a));V c=cam(p);float x,y;proj(c,&x,&y);if(occl(x,y,c.z))continue;float tw=.5f+.5f*sinf(t*4*(1+c0)+a0*90);float I=(.05f+.55f*d0*d0*d0)*(.35f+.65f*tw)*rk;if(i<34)flare(x,y,12+22*tw,mul(v(1,.85,.7),.35f+.5f*tw));else splat(x,y,.8f+.8f*d0*d0,mul(mixv(v(1,.72,.42),v(1,.5,.62),b0),I));}
  // bloom
  static float *B,*T,*B2;int w=W/4,hh=H/4;if(!B){B=malloc(w*hh*12);T=malloc(w*hh*12);B2=malloc(w*hh*12);}
  for(int y=0;y<hh;y++)for(int x=0;x<w;x++){float s[3]={0,0,0};for(int a=0;a<4;a++)for(int b=0;b<4;b++){V c=HB[(y*4+a)*W+x*4+b];float l=fmaxf(c.x,fmaxf(c.y,c.z));float k=fmaxf(l-.62f,0)/(l+.001f);if(l>5)k*=5/l;s[0]+=c.x*k;s[1]+=c.y*k;s[2]+=c.z*k;}for(int c=0;c<3;c++)B[(y*w+x)*3+c]=s[c]/16;}
  memcpy(B2,B,w*hh*12);blur(B,T,w,hh,2);blur(B2,T,w,hh,11);
  float fade=ss(0,.35,t+.12f);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){float fx=(x+.5f)/4-.5f,fy=(y+.5f)/4-.5f;int X=fx<0?0:fx,Y=fy<0?0:fy;if(X>w-2)X=w-2;if(Y>hh-2)Y=hh-2;fx-=X;fy-=Y;V c=HB[y*W+x];float r[3]={c.x,c.y,c.z};float dt=(hsh(x*7919+y*104729+(int)(t*30)*31)-.5f)*1.6f;
    for(int k=0;k<3;k++){float s=0;for(int L=0;L<2;L++){float*b=(L?B2:B)+(Y*w+X)*3+k;float q=mix(mix(b[0],b[3],fx),mix(b[w*3],b[w*3+3],fx),fy);s+=q*(L?.30f:.36f);}
      float o=powf(aces((r[k]+s)*fade),1/2.2f)*255+dt;out[(y*W+x)*3+k]=o<0?0:o>255?255:o;}}
}
int main(int c,char**a){
#ifdef _WIN32
  _setmode(_fileno(stdout),_O_BINARY);
#endif
  init();build(20);rs=4242;
  // weights: pick grids so that all parts get dust
  for(int i=0;i<NG;i++){int q=rnd()*rnd()*0;float r=rnd();int gi;if(r<.42f)gi=1+(rnd()<.6f);else gi=3+NL+(int)(rnd()*NR);q=g[gi].o+(int)(rnd()*g[gi].a*g[gi].b);if(M[q]==1&&rnd()<.6f){int j=(q-g[gi].o)%RX;q+=RX-1-j-(int)(rnd()*3);}gv[i]=q;for(int k=0;k<4;k++)gh[i][k]=rnd();
    gh[i][4]=M[q]==1?rs0[gi-3-NL]-.1f:(.5f+1.3f*cl((P[q].y+3.1f)/3.4f));}
  unsigned char*o=malloc(W*H*3);for(int i=1;i<c;i++){int f0,f1;if(sscanf(a[i],"%d-%d",&f0,&f1)!=2){f0=atoi(a[i]);f1=f0+1;}for(int f=f0;f<f1;f++){render(f/30.f+.5f,o);fwrite(o,1,W*H*3,stdout);}}}
