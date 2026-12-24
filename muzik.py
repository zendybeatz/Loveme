"""Videonun muzigi: piyano, can ve pad. Tamami numpy ile sentezlenir."""
import sys
import numpy as np,wave
sr=48000;T=15;n=sr*T;rng=np.random.default_rng(3);dry=np.zeros((n+sr*4,2))
f=lambda m:440*2**((m-69)/12)
def put(t,x,g,pan):
    i=int(t*sr);x=x[:len(dry)-i];dry[i:i+len(x),0]+=x*g*np.cos((pan+1)*np.pi/4);dry[i:i+len(x),1]+=x*g*np.sin((pan+1)*np.pi/4)
def piano(m,v=1,d=3.2):
    t=np.arange(int(d*sr))/sr;y=0
    for k in range(1,9):
        fk=f(m)*k*np.sqrt(1+.0003*k*k)
        if fk<9000:y=y+np.sin(2*np.pi*fk*t+k)*np.exp(-t*(1.1+.55*k)*(f(m)/300)**.4)*[1,.55,.28,.16,.09,.05,.03,.02][k-1]*(.6+.4*v)**k
    return y*np.minimum(1,t/.006)*np.minimum(1,(d-t)/.2)*v
def bell(m,d=2.6):
    t=np.arange(int(d*sr))/sr;return sum(a*np.sin(2*np.pi*f(m)*r*t)*np.exp(-t*q) for r,a,q in((1,1,2.2),(2.0,.35,3.5),(3.01,.18,6),(5.4,.06,11)))*np.minimum(1,t/.003)
def pad(ms,d):
    t=np.arange(int(d*sr))/sr;e=np.minimum(1,t/1.1)*np.minimum(1,(d-t)/1.1);y=0
    for m in ms:
        for c in(-.06,.05):y=y+sum(np.sin(2*np.pi*f(m+c)*k*t+m*k)/k**1.9 for k in range(1,6))
    return y*e
# 80 bpm, D major: Dmaj9 | Bm7 | Gmaj9 | A(sus) | D
b=.75;ch=[([38,45,54],[62,66,69,73,76,73,69,66]),([35,42,50],[62,66,69,74,78,74,69,66]),([31,43,50],[59,62,66,69,74,69,66,62]),([33,45,52],[61,64,69,71,76,73,69,64])]
for i,(lo,ar) in enumerate(ch):
    t0=i*4*b
    put(t0,pad([x+12 for x in lo]+[ar[1],ar[2]],4*b+1.1),.020*(1+.25*i),0)
    for x in lo:put(t0+.01*(x%3),piano(x,.8,4),.13,-.15)
    for j,m in enumerate(ar):put(t0+j*b/2+rng.normal(0,.006),piano(m,.55+.25*(j%2==0)+.06*i,2.6),.12,-.3+.08*j)
for t,m,v in[(3,81,.8),(4.5,78,.7),(5.25,76,.65),(6,78,.9),(7.5,74,.75),(8.25,76,.7),(9,81,.95),(9.75,83,.8),(10.5,85,.9),(11.25,81,.7),(12,86,1)]:put(t,piano(m,v,3),.14,.1)
for x in[38,45,50,54,57,62,66,69,74]:put(12+.03*(x-38)/8,piano(x,.85,3),.10,0)
put(11.9,pad([50,57,62,66,69,76],3.1),.028,0)
# blooms
for i in range(37):
    t=2.3+2.5*(((i*7)%37)/37)-.5+.55
    if i%3==0:put(t,bell([86,88,90,93,95,98][i//3%6]),.017,rng.uniform(-.8,.8))
for j in range(16):put(10.15+j*.085,bell([74,78,81,83,86,88,90,93,95,98][j*10//16]+(j%2)*0),.012,-.8+j*.1)
# opening whoosh
t=np.arange(int(1.9*sr))/sr;w=np.fft.rfft(rng.normal(size=len(t)));fr=np.fft.rfftfreq(len(t),1/sr);w*=np.exp(-((np.log(fr+1)-np.log(1400))/.8)**2);w=np.fft.irfft(w,len(t));w/=abs(w).max();put(0,w*np.sin(np.pi*t/1.9)**2,.045,0)
L=int(2.8*sr);tt=np.arange(L)/sr;wet=np.zeros_like(dry)
N=2**int(np.ceil(np.log2(len(dry)+L)))
for c in(0,1):
    ir=rng.normal(size=L)*np.exp(-tt*2.3);I=np.fft.rfft(ir,N);q=np.fft.rfftfreq(N,1/sr);I*=1/(1+(q/3800)**2)*(q/(q+180));y=np.fft.irfft(np.fft.rfft(dry[:,c],N)*I,N)[:len(dry)];wet[:,c]=y
wet*=.42*dry.std()/wet.std();x=(dry+wet)[:n];fd=np.minimum(1,(T-np.arange(n)/sr)/1.1)**1.3;x*=fd[:,None];x=np.tanh(x/abs(x).max()*1.25)*.82
o=wave.open(sys.argv[1] if len(sys.argv)>1 else 'muzik.wav','wb');o.setnchannels(2);o.setsampwidth(2);o.setframerate(sr);o.writeframes((x*32767).astype('<i2').tobytes())
