from rl import *; from a3 import cstr
print('0x100108 used by',[ (hex(a),next(mt.disasm(c[a-B:a-B+4],a)).op_str) for a in range(0x1000bc,0x100114,2) if 0x4800<=(c[a-B]|c[a-B+1]<<8)<0x5000], c[0x1000f0-B:0x100118-B].hex())
def lib(v): return v&1 and thumb(v-1)
n=collections.Counter(); D=collections.defaultdict(list)
def asc(v): return all(32<=(v>>s&255)<127 for s in(0,8,16))
def ucs(v): h,l=v>>16,v&0xffff; return h<0x100 and l<0x100
for lo,hi in((RO,ROE),(DA,DE)):
    sec='ro' if lo==RO else 'data'
    for a in range(lo,hi,4):
        v=W(a); k=kind(v)
        if not k: continue
        if k=='text': s='F' if v in FUN or lib(v) else 'str' if cstr(v) and c[v-1-B]==0 else 'x'
        else:
            s='P' if v&3==0 else 'P?'
            if v<DE and cstr(v) and c[v-1-B]==0: s='S'
        n[sec,k,s]+=1; D[sec,k,s].append((a,v))
for x in sorted(n.items()): print(x)
for key in(('ro','text','x'),('data','text','x'),('ro','text','str'),('data','text','str')):
    print(key,' '.join('%x:%x'%x for x in D[key][:150]))
lowF=[(hex(a),hex(v)) for sec in('ro','data') for a,v in D[sec,'text','F'] if v&0xffff<0x100 and not push(v)]; print('low F',lowF[:80])
print('=====')
allp={a for k in D for a,v in D[k]}
iso=[(a,v) for sec in('ro','data') for a,v in D[sec,'text','F'] if not any(W(a+4*i) in FUN for i in(-3,-2,-1,1,2,3) if B<=a+4*i<DE)]
print('isolated F',len(iso),' '.join('%x:%x'%x for x in iso if W(x[0]-4)>>16 or 1))
for key in(('ro','data','P'),('ro','ro','P'),('ro','bss','P'),('data','bss','P'),('data','bss','P?'),('data','data','P?'),('data','ro','P'),('data','ro','P?')):
    print(key,' '.join('%x:%x'%x for x in D[key]))
