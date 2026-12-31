from rl import *; from a3 import dis
def tgt(a):
    w=W(a); o=w&0xffffff; o=o-(1<<24) if o>>23 else o; return a+8+4*o
def signed():
    N=[];U=[]
    for i,w in enumerate(T):
        a=B+4*i
        if w>>24!=0xba: continue            # blt
        if not any((W(a-4*k)&0xfff0ffff)==0xe3500000 for k in(1,2,3)): continue
        x=tgt(a)
        if not a<x<a+0x100: continue
        # there: sub r0, rN, rA ; add r0, r0, #1
        if (W(x)&0xfff0fff0)==0xe0400000 and W(x+4)==0xe2800001 or W(x)&0xfff0ffff==0xe240007f:
            N.append(a)
            for b in range(a+4,x,4):
                if W(b)>>24==0xeb:
                    if tgt(b)==0x1104e4 and b not in U: U.append(b)
                    break
    return N,U
