# The program's words that hold its own addresses: places only, nothing of what is in them.
# RELOC_REF: a checkout of ALBW-PC-Recomp (GPL-3), whose lists of where the functions begin are used (rl.py).
import os,sys
from rl import *
import builtins
from a3 import cstr,header
from a4 import JT
exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'a6.py')).read().split("print('=====')")[0].replace('print(','(lambda *a:0)('))
def small(v): h,l=v>>16,v&0xffff; return h<0x100 and l<0x100
from pc import pcrel
P=set()
for t in lit: # what the ARM code loads
    v=W(t); k=kind(v)
    if t&3 or not k or pcrel(t) or thumb(t): continue
    fl=any((W(a)>>24&15)==13 or (W(a)>>25&7)==2 and W(a)>>22&1 for a in lit[t])
    if fl and k=='text': continue
    if fl: P.add(t); continue
    if k!='text': P.add(t); continue
    jump=any(W(a)>>12==0xe51ff and W(a)&0xfff==4 for a in lit[t])
    if header(t) and v not in(0x273aa4,): continue
    if v in FUN or jump or v&1 and thumb(v-1) or v&3==0 and push(v) or cstr(v) or v in(0x688d9c,0x602144,0x363d80,0x363dc4,0x202bf8,0x115bf8,0x460fe8,0x300be4): P.add(t)
P|=JT; P.add(0x100108)
Q=set(); NOT={0x6b2284,0x698c0c,0x69b390,0x69b3f0,0x69b400,0x69b4c4,0x69bcac,0x69e3e4,0x6b4704,0x6a6a64,0x6fd074,0x7111e8,0x71dc28,0x71dc50,0x722bf8,0x722c18,0x6fcfc0, 0x6b2b60,0x6c3a00,0x69e680,0x6a0438,0x6a0448,0x6b0ce0,0x6bf350,0x711238}
OK=lambda a,v: 0x707000<=a<0x710000 and k!='text' and v&3==0 or 0x716348<=a<=0x7163f0 or a in(0x6de858,0x6f1a5c,0x722a3c,0x694510,0x694514,0x6ef84c,0x6ef860)
for (sec,k,s),l in D.items():
    for a,v in l:
        if a in NOT or 0x6fc390<=a<0x6fd180: continue
        if OK(a,v): Q.add(a)
        elif k=='text':
            if s=='F' and (a<0x716600 or a>=0x725700): Q.add(a)
        elif asc(v) or small(v) or (sec=='data' and 0x716600<=a and not (k=='data' and s=='P')): continue
        elif sec=='ro' and k=='bss' and s=='P?' or sec=='ro' and k=='data' and s=='P?': continue
        else: Q.add(a)
A=sorted(P|Q); out=bytearray(); last=B-4
for a in A:
    d=(a-last)//4; last=a
    if d<255: out.append(d)
    else:
        while d>=65535: out+=bytes([255,255,255]); d-=65535
        out+=bytes([255,d&255,d>>8])
fix=[]
def F_(name,*a): fix.extend((x,name) for x in a)
F_('LINEAR_LESS',0x1139fc,0x3df534,0x3dfaf0,0x504f10); F_('LINEAR_SIZE',0x113a00,0x3df538,0x3dfaf4); F_('LINEAR_FROM',0x3db734,0x3dbc88,0x3df5dc,0x3dfb7c,0x466770); F_('LINEAR_TO',0x3db740,0x3dbc94,0x3df5e4,0x3dfb84)
F_('LINEAR_PHYS',0x113a08,0x3db754,0x3dbca8,0x3dc194,0x3dc1b4,0x3dc1dc,0x3dc1fc,0x3dc228,0x3df5ec,0x3dfb90); F_('LINEAR_NOT_TO',0x4667ac); F_('PHYS_LINEAR',0x4667e4); F_('PHYS_VRAM',0x466894)
F_('VRAM_LESS',0x113a10,0x504ed8,0x2ffa64,0x3e3300); F_('VRAM_END',0x113a1c); F_('VRAM_PHYS',0x113a28); F_('VRAM',0x103d8c,0x10a5dc,0x10a6ac,0x133afc,0x133bc8,0x466810,0x60069c)
from sgn import signed
n_,u_=signed(); F_('NOTHING',*n_); F_('UNSIGNED',*u_) # addresses rounded as numbers with a sign
F_('HEAP',0x100dd0,0x100e0c,0x100e34,0x100fa8); F_('SHARED',0x1013ec)
F_('VRAM_WORD',0x103e98,0x10a640,0x10a710,0x10bb48,0x10bb4c,0x133c74,0x466af4,0x6006a4,0x6006a8,0x6006ac)
for t in lit:
    if t&3==0 and 0x1ff80000<=W(t)<0x1ff81100: F_('CONFIG_WORD',t)
with open(os.environ.get('OUT','/home/claude/albw/port/src/table.inc'),'w') as f:
    f.write('// Places in the American program: made by tools/mktab.py. No byte of the program is here.\n')
    f.write('static const Fix kFixes[] = {%s};\n'%', '.join('{0x%06x, %s}'%x for x in sorted(fix)))
    f.write('static const u32 kPlaces = %d;\nstatic const u8 kTable[] = {\n'%len(A))
    for i in range(0,len(out),64): f.write(','.join(map(str,out[i:i+64]))+',\n')
    f.write('};\n')
print(len(A),collections.Counter(kind(a) for a in A),len(out),len(fix))
