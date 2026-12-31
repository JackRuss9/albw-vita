from rl import *
def cstr(v):
    i=v-B; n=0
    while c[i+n]:
        if not(32<=c[i+n]<127 or c[i+n] in(9,10)): return False
        n+=1
        if n>200: return False
    return n>=3
def header(t):
    for a in lit[t]:
        r=W(a)>>12&15
        for k in range(1,30):
            w=W(a+4*k)
            if (w>>26&3)==1 and not w>>20&1 and (w>>12&15)==r and (w&0xfff)==0x80 : return True
            if (w>>26&3)==1 and w>>20&1 and (w>>12&15)==r: break
    return False
def dis(a,n=6): return ' ; '.join(i.mnemonic+' '+i.op_str for i in md.disasm(c[a-B:a+4*n-B],a))
if __name__=='__main__':
    print('fun but header',[(hex(t),hex(W(t))) for t in lit if W(t) in FUN and header(t)])
    print('low fun',sorted({(hex(W(t)),dis(lit[t][0],4)) for t in lit if W(t) in FUN and W(t)&0xfff<0x10 and not push(W(t))}))
    print('ro/data header',[(hex(t),hex(W(t))) for t in lit if kind(W(t)) not in(None,'text') and header(t)])
    for t in lit:
        if W(t) in(0x202bf8,0x740074,0x740080): print(hex(W(t)),dis(lit[t][0],8))
    print(dis(0x53a554,14))
    # literal used as a value: compared, multiplied, or operated on, not as a base
    # jump tables
    n=0;bad=[]
    for a in range(B,TE,4):
        w=W(a)
        if (w&0x0ffff000)==0x079ff000 and w>>28<15: n+=1
    print('ldr pc tables',n)
    ad=0
    for a in range(B,TE,4):
        w=W(a)
        if w&0x0fffff00==0x008ff100 and (w>>28)<15: ad+=1
    print('add pc tables (relative)',ad)
    # words in text not reached as literal, not code: hold function addresses
    r=[a for a in range(B,TE,4) if a not in lit and (W(a) in FUN or kind(W(a)) in('ro','data','bss'))]
    g=[]
    for a in r:
        if g and a-g[-1][-1]<=8: g[-1].append(a)
        else: g.append([a])
    print('unreferenced',len(r),len(g)); 
    for x in g: print(hex(x[0]),len(x),[hex(W(q)) for q in x[:4]], 'thumb' if any(thumb(q) or thumb(q-8) or thumb(q-40) for q in x) else '')
