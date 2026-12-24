"""Yıldız tozundan gül buketi.

python buket.py                        -> buket.mp4
python buket.py --mesaj "iyi ki varsın"  -> son satırdaki yazı değişir
python buket.py --kare 420             -> tek kare önizleme (kare-420.png)
"""
import argparse,math,os,shutil,subprocess,sys,tempfile
from pathlib import Path
import cv2,numpy as np
from fontTools.ttLib import TTFont
from PIL import Image,ImageDraw,ImageFont

KOK=Path(__file__).resolve().parent
W,H,FPS,KARE=1080,1920,30,450
ap=argparse.ArgumentParser(description="Yıldız tozundan gül buketi videosu")
ap.add_argument('--mesaj',default='senin için',help='son satırdaki yazı (en çok 40 karakter)')
ap.add_argument('--cikti',default='buket.mp4')
ap.add_argument('--kare',type=int,help='video yerine tek kare çiz (0-449)')
ap.add_argument('--is',dest='isci',type=int,default=os.cpu_count() or 2,help='paralel işlem sayısı')
ap.add_argument('--parca',nargs=3,help=argparse.SUPPRESS)
A=ap.parse_args()
MESAJ=A.mesaj.strip()
if len(MESAJ)>40:ap.error('mesaj en çok 40 karakter olabilir')
if A.kare is not None and not 0<=A.kare<KARE:ap.error('kare 0-449 arasında olmalı')

# --- kod penceresi ---
def yazi(alt,w):
    p=str(KOK/f'fonts/{alt}{w}.ttf');return ImageFont.truetype(p,31),set(TTFont(p).getBestCmap())
F={w:[yazi('latin',w),yazi('latin-ext',w)] for w in(500,700)}
def fnt(c,w):
    for f,m in F[w]:
        if ord(c) in m:return f
    return F[w][0][0]
KW=(255,150,170);FN=(255,214,140);TX=(236,226,232);DM=(160,140,152);ST=(170,222,170);NU=(196,170,255)
L=[(1,[("from ",KW),("evren ",TX),("import ",KW),("yıldız_tozu",FN),(", ",DM),("gül",FN)],0.15,1.3),
(2,[],0,0),
(3,[("def ",KW),("buket",FN),("(t):",DM)],1.6,2.4),
(4,[("    kağıt = ",TX),("sar",FN),("(yıldız_tozu, t)",DM)],2.6,3.9),
(5,[("    güller = ",TX),("[gül.",DM),("aç",FN),("(t) ",DM),("for ",KW),("_ ",DM),("in ",KW),("range",FN),("(",DM),("37",NU),(")]",DM)],4.2,6.4),
(6,[("    kurdele = ",TX),("bağla",FN),("(kağıt, ",DM),('"kırmızı"',ST),(")",DM)],6.7,8.3),
(7,[("    return ",KW),("güller + kurdele",TX)],8.6,9.8),
(8,[],0,0),
(9,[("# "+MESAJ+" ",(255,176,190)),("♥",(255,60,90))],10.5,11.5)]
X0,Y0,X1,Y1=50,1388,1030,1838;CW=18.6;LH=38
mask=Image.new('L',(W*2,H*2),0);ImageDraw.Draw(mask).rounded_rectangle([X0*2,Y0*2,X1*2,Y1*2],56,fill=255)
mask=np.asarray(mask.resize((W,H),Image.LANCZOS))[Y0-4:Y1+4]
edge=Image.new('L',(W*2,H*2),0);ImageDraw.Draw(edge).rounded_rectangle([X0*2,Y0*2,X1*2,Y1*2],56,outline=255,width=3)
edge=np.asarray(edge.resize((W,H),Image.LANCZOS))[Y0-4:Y1+4]
def heart(d,cx,cy,s,col):
    p=[]
    for i in range(60):
        a=i/60*2*math.pi;p.append((cx+s*16*math.sin(a)**3/16,cy-s*(13*math.cos(a)-5*math.cos(2*a)-2*math.cos(3*a)-math.cos(4*a))/16))
    d.polygon(p,fill=col)
dots=Image.new('RGBA',(400,120),(0,0,0,0));dd=ImageDraw.Draw(dots)
for i,c in enumerate([(255,95,87),(254,188,46),(40,200,64)]):dd.ellipse([i*108,0,i*108+76,76],fill=c)
dots=dots.resize((100,30),Image.LANCZOS)
hf=[ImageFont.truetype(str(KOK/'fonts/latin500.ttf'),24),ImageFont.truetype(str(KOK/'fonts/latin500.ttf'),22)]
def panel(img,t):
    r=img[Y0-4:Y1+4]
    b=cv2.GaussianBlur(cv2.resize(r,(270,115)),(0,0),7);b=cv2.resize(b,(W,r.shape[0]))
    g=cv2.addWeighted(b,.42,np.full_like(b,(20,13,19)),.86,0)
    im=Image.fromarray(g);d=ImageDraw.Draw(im,'RGBA');oy=Y0-4
    im.paste(dots,(X0+30,Y0+24-oy),dots)
    d.text((W/2,Y0+34-oy),"buket.py",font=hf[0],fill=(214,200,208),anchor='mm')
    d.line([X0,Y0+66-oy,X1,Y0+66-oy],fill=(255,255,255,26),width=1)
    cur=None
    for n,seg,a,e in L:
        y=Y0+82+(n-1)*LH-oy;tot=sum(len(s) for s,_ in seg)
        started=t>=a if tot else any(t>=q[2] and q[0]>n for q in L if q[1])
        if not started:continue
        d.text((X0+50,y+5),str(n),font=hf[1],fill=(120,100,112),anchor='ra')
        if not tot:continue
        k=min(tot,int((t-a)/(e-a)*tot)+1);i=0
        for s,c in seg:
            for ch in s:
                if i<k and ch!=' ':
                    x=X0+76+i*CW
                    if ch=='♥':hh=Image.new('L',(240,240),0);heart(ImageDraw.Draw(hh),120,120,60*(1+.22*max(0,math.sin((t-a)*5.2))**6),255);hh=hh.resize((60,60),Image.LANCZOS);im.paste(c,(int(x+13-30),int(y+20-30)),hh)
                    else:d.text((x,y),ch,font=fnt(ch,700 if c in(KW,FN) else 500),fill=c)
                i+=1
        cur=(X0+76+k*CW+(10 if k==tot and n==9 else 0),y,k<tot)
    if cur and(cur[2] or (t*1.8)%1<.55):d.rectangle([cur[0]+2,cur[1]+2,cur[0]+5,cur[1]+37],fill=(255,190,200,235))
    g=np.asarray(im).astype(np.uint16);m=mask[...,None].astype(np.uint16)
    o=(g*m+r*(255-m))//255;o=np.minimum(255,o+(edge[...,None].astype(np.uint16)*np.array([62,44,50],np.uint16))//255)
    img[Y0-4:Y1+4]=o.astype(np.uint8);return img

# --- çizim ---
EXE=KOK/('buket.exe' if os.name=='nt' else 'buket')
def derle():
    src=KOK/'buket.c'
    if EXE.exists() and EXE.stat().st_mtime>=src.stat().st_mtime:return
    cc=next((c for c in('gcc','clang','cc') if shutil.which(c)),None)
    if not cc:sys.exit('C derleyicisi bulunamadı: gcc veya clang kur.')
    print('Derleniyor...');subprocess.run([cc,'-O3','-march=native','-ffast-math',str(src),'-o',str(EXE),'-lm'],check=True)
def kareler(arg):
    p=subprocess.Popen([str(EXE),arg],stdout=subprocess.PIPE)
    while True:
        b=p.stdout.read(W*H*3)
        if len(b)<W*H*3:break
        yield np.frombuffer(b,np.uint8).reshape(H,W,3).copy()
    if p.wait():sys.exit('çizim programı hata verdi')
def parca(a,b,out):
    ff=subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s',f'{W}x{H}','-r',str(FPS),'-i','-','-vf','scale=out_color_matrix=bt709:out_range=tv','-c:v','libx264','-crf','20','-maxrate','16M','-bufsize','24M','-preset','medium','-pix_fmt','yuv420p','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709',out],stdin=subprocess.PIPE)
    for k,i in enumerate(kareler(f'{a}-{b}')):ff.stdin.write(panel(i,(a+k)/FPS).tobytes())
    ff.stdin.close();sys.exit(ff.wait())
def main():
    derle()
    if A.kare is not None:
        ad=f'kare-{A.kare}.png';Image.fromarray(panel(next(kareler(str(A.kare))),A.kare/FPS)).save(ad);print(ad);return
    if not shutil.which('ffmpeg'):sys.exit('ffmpeg bulunamadı, önce onu kur.')
    n=max(1,min(A.isci,8));s=[KARE*i//n for i in range(n+1)]
    with tempfile.TemporaryDirectory() as d:
        d=Path(d);print(f'{KARE} kare çiziliyor ({n} işlem), birkaç dakika sürebilir...')
        ps=[subprocess.Popen([sys.executable,__file__,'--mesaj',MESAJ,'--parca',str(s[i]),str(s[i+1]),str(d/f'{i}.mp4')]) for i in range(n)]
        if any([p.wait() for p in ps]):sys.exit('çizim yarıda kaldı')
        subprocess.run([sys.executable,str(KOK/'muzik.py'),str(d/'m.wav')],check=True)
        (d/'l.txt').write_text(''.join(f"file '{i}.mp4'\n" for i in range(n)))
        subprocess.run(['ffmpeg','-v','error','-y','-f','concat','-i',str(d/'l.txt'),'-i',str(d/'m.wav'),'-af','loudnorm=I=-15:TP=-1.2,aresample=48000','-c:v','copy','-c:a','aac','-b:a','192k','-shortest','-movflags','+faststart',A.cikti],check=True)
    print('Hazır:',A.cikti)
if __name__=='__main__':
    if A.parca:parca(int(A.parca[0]),int(A.parca[1]),A.parca[2])
    main()
