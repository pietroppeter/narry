# Stills and short clips of the film without Bloodshot, on any machine, to look at a change before the real render. In Python because it needs Skia.
#   nim c -d:release --mm:arc -d:Damp=0.70 --path:src --path:docs/devlog/data -o:/tmp/film preview.nim
#   python preview.py /tmp/film still-%d.png 1.5 95.3 109.5    (or: clip.mp4 1.3334 88.9:110.4:30)
# It needs skia-python, numpy, fonttools and brotli, and two folders x_inter*, x_mono* with the npm packages @fontsource/inter and
# @fontsource/jetbrains-mono unpacked in them: the typefaces are not those of the film, and there is no motion blur.
import sys,subprocess,struct,numpy as np,skia,glob
exe,out,scale,*ts=sys.argv[1:]; scale=float(scale)
def face(w,mono): 
    g=glob.glob(f'x_*{"mono" if mono else "inter"}*/package/files/*-latin-{w}-normal.woff2')[0]
    import os
    ttf=g.replace('.woff2','.ttf')
    if not os.path.exists(ttf):
        from fontTools.ttLib import TTFont
        f=TTFont(g); f.flavor=None; f.save(ttf)
    return skia.Typeface.MakeFromFile(ttf)
F={0:face(400,0),1:face(500,0),3:face(700,0),4:face(400,1)}
lab=[l.split('\t',3)[1:] for l in subprocess.run([exe,'-'],capture_output=True,text=True).stdout.splitlines() if l.startswith('L\t')]
fonts=[skia.Font(F[int(f)],float(z)) for z,f,_ in lab]
for f in fonts: f.setSubpixel(True)
asc=[-f.getMetrics().fAscent for f in fonts]
open('w.txt','w').write('\n'.join(str(f.measureText(l[2])) for f,l in zip(fonts,lab)))
subprocess.run([exe,'w.txt','f.bin',*ts],check=True,stdout=subprocess.DEVNULL)
dt=np.dtype([(k,'<u4') for k in('kind','key','rgb','label')]+[(k,'<f4') for k in 'xywhra'])
W,H=int(960*scale),int(540*scale); s=skia.Surface(W,H); d=open('f.bin','rb').read(); p=0; n=0; mx=0
vid=None
if out.endswith('.mp4'): vid=subprocess.Popen(['ffmpeg','-y','-v','error','-f','rawvideo','-pix_fmt','rgba','-s',f'{W}x{H}','-r','30','-i','-','-c:v','libx264','-crf','21','-pix_fmt','yuv420p','-movflags','+faststart',out],stdin=subprocess.PIPE)
while p<len(d):
    m=struct.unpack_from('<i',d,p)[0]; c=np.frombuffer(d,dt,m,p+4); p+=4+40*m; mx=max(mx,m)
    with s as cv:
        cv.clear(0xFF15161A); cv.save(); cv.scale(scale,scale)
        for k,key,rgb,l,x,y,w,h,r,a in c.tolist():
            q=skia.Paint(AntiAlias=True,Color=(min(255,int(a*255+.5))<<24)|rgb)
            if k==0: cv.drawRoundRect(skia.Rect.MakeXYWH(x,y,w,h),r,r,q)
            elif k==1: cv.drawString(lab[l][2],x,y+asc[l],fonts[l],q)
            else:
                e=r*h*.25; X=x+w; Y=y+h; M=x+w/2
                P=skia.Path(); P.addPoly([skia.Point(*z) for z in [(M,y),(X,y+e),(X,Y-e),(M,Y),(x,Y-e),(x,y+e)]],True); cv.drawPath(P,q)
        cv.restore()
    im=s.makeImageSnapshot()
    if vid: vid.stdin.write(im.toarray(colorType=skia.kRGBA_8888_ColorType).tobytes())
    else: im.save(out%n)
    n+=1
if vid: vid.stdin.close(); vid.wait()
print(n,'frames, most shapes',mx)
