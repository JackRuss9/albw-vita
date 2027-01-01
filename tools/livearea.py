# The LiveArea's pictures: two worlds and the crack between them. Our own drawing.
from PIL import Image, ImageDraw, ImageFont, ImageFilter
import random, os
D=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','livearea')
def make(w,h,title,size,out,k=3):
    W,H=w*k,h*k; a=Image.new('RGB',(W,H)); b=Image.new('RGB',(W,H)); A,B=ImageDraw.Draw(a),ImageDraw.Draw(b)
    for y in range(H):
        t=y/H; A.line((0,y,W,y),fill=(int(150-90*t),int(205-75*t),int(120-60*t))); B.line((0,y,W,y),fill=(int(44+46*t),int(22+10*t),int(74+20*t)))
    r=random.Random(3)
    for _ in range(90):
        x,y=r.random()*W,r.random()*H; s=r.uniform(.006,.016)*H
        A.ellipse((x-s,y-s*.6,x+s,y+s*.6),fill=(176,222,130)); B.polygon((x,y-s*1.3,x+s*.5,y,x,y+s*1.3,x-s*.5,y),fill=(120,70,150))
    n=9; P=[(W*(.62-.24*i/n)+(0 if i in(0,n) else r.uniform(-.035,.035)*W)*(1 if i%2 else -1),H*i/n) for i in range(n+1)]
    m=Image.new('L',(W,H),0); ImageDraw.Draw(m).polygon(P+[(W,H),(W,0)],fill=255); o=Image.composite(b,a,m)
    for z,c,f in((.05,(255,214,120),.03),(.022,(255,240,190),.008)):
        g=Image.new('L',(W,H),0); ImageDraw.Draw(g).line(P,fill=230,width=max(2,int(z*H)),joint='curve'); g=g.filter(ImageFilter.GaussianBlur(f*H)); o.paste(Image.new('RGB',(W,H),c),(0,0),g)
    q=ImageDraw.Draw(o); F=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSerif-Bold.ttf',int(size*k)); T=title.split('\n'); y=H*.5-len(T)*size*k*.6
    for t in T:
        x=(W-q.textlength(t,font=F))/2; q.text((x+size*k*.05,y+size*k*.05),t,font=F,fill=(20,12,30),stroke_width=int(size*k*.07),stroke_fill=(20,12,30)); q.text((x,y),t,font=F,fill=(255,236,180)); y+=size*k*1.2
    o.resize((w,h),Image.LANCZOS).quantize(255).save(os.path.join(D,out))
make(840,500,'A Link\nBetween Worlds',74,'bg.png'); make(280,158,'A Link\nBetween Worlds',27,'startup.png'); make(128,128,'ALBW',36,'icon0.png')
make(960,544,'A Link\nBetween Worlds',82,'pic0.png',2)
