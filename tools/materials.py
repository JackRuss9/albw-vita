#!/usr/bin/env python3
"""The ways of making a colour that are in the game's files, for the list of shaders.

    materials.py YOUR_COPY.cci < RECORDED > ALL

RECORDED are lines as the PC's program writes them (-l). A model's material has the commands for the PICA's combiners as
they are sent, so what the walks did not meet can be read. What is not there, how a light is used, is by what was seen
elsewhere. What comes out is only settings of the PICA's registers, none of the game's pictures or models."""
import sys, struct, mmap, collections
f = open(sys.argv[1], 'rb'); m = mmap.mmap(f.fileno(), 0, prot=mmap.PROT_READ)
p = struct.unpack_from('<I', m, 0x120)[0] * 0x200; ivfc = p + struct.unpack_from('<I', m, p + 0x1B0)[0] * 0x200; assert m[ivfc:ivfc + 4] == b'IVFC'
R = next(a for a in range(ivfc + 0x1000, ivfc + 0x4000, 0x10) if struct.unpack_from('<2I', m, a) == (0x28, 0x28)); h = struct.unpack_from('<10I', m, R)
def files():
    t = m[R + h[7]:R + h[7] + h[8]]; o = 0
    while o < len(t): _, _, lo, hi, size, _, _, n = struct.unpack_from('<8I', t, o); yield t[o + 32:o + 32 + n].decode('utf-16le'), R + h[9] + (hi << 32 | lo), size; o += 32 + ((n + 3) & ~3)
def yaz(b):
    if b[:4] != b'Yaz0': return b
    n = struct.unpack_from('>I', b, 4)[0]; o = bytearray(); i = 16
    while len(o) < n:
        k = b[i]; i += 1
        for j in range(8):
            if len(o) >= n: break
            if k & 128 >> j: o.append(b[i]); i += 1
            else:
                x, y = b[i], b[i + 1]; i += 2; d = ((x & 15) << 8 | y) + 1; l = x >> 4
                if l: l += 2
                else: l = b[i] + 18; i += 1
                s = len(o) - d
                if d >= l: o += o[s:s + l]
                else: o += (o[s:] * (l // d + 1))[:l]
    return bytes(o[:n])
TEV = [b + k for b in (0xC0, 0xC8, 0xD0, 0xD8, 0xF0, 0xF8) for k in (0, 1, 2, 4)]
def commands(b, i):
    d = {}
    while i + 8 <= len(b):
        v, c = struct.unpack_from('<2I', b, i); reg = c & 0xFFFF; n = c >> 20 & 0x7FF
        if reg >= 0x300 or not c >> 16 or i + 8 + 4 * n > len(b): break
        for k, x in enumerate((v,) + struct.unpack_from('<%dI' % n, b, i + 8)): d.setdefault(reg + (k if c >> 31 else 0), x)
        i += 8 + 4 * n + (4 if n & 1 else 0)
        if reg == 0x23D: break
    return d, i
def passes(e): return e[0] & 0xF000F == 0xF000F and not e[1] & 0x700F and not e[2] & 0xF000F
def sources(k):
    u = set()
    for i in range(0, 24, 4):
        e = k[i:i + 4]
        if not passes(e): u |= {e[0] >> s & 15 for s in range(0, 28, 4) if s != 12}
    return u
seen = collections.defaultdict(set); lines = set()
for l in sys.stdin:
    l = ' '.join(l.split('#')[0].strip().lstrip('+').split())
    if l[:2] not in ('v ', 'f '): continue
    lines.add(l); q = l.split()
    if q[0] == 'f': seen[tuple(int(x, 16) for x in q[1:25])].add((int(q[25], 16) & 0xFF00, int(q[26], 16), int(q[28], 16)))
mark = struct.pack('<I', 0x804F00C0); M = collections.defaultdict(set)
for name, a, size in files():
    if not name.endswith(('.szs', '.bch')): continue
    b = yaz(m[a:a + size]); i = b.find(mark)
    while i >= 0:
        d, e = commands(b, i - 4); i = b.find(mark, i + 1)
        if not all(x in d for x in TEV): continue
        t = next((v for v, c in (struct.unpack_from('<2I', b, q) for q in range(e, min(e + 96, len(b) - 8), 4)) if c & 0xFFFF == 0x80 and c >> 20 == 0), 0x11001)
        M[tuple(d[x] for x in TEV)].add((d.get(0xE0, 0) & 0xFF00, d.get(0x104, 0) & 0x71, d.get(0x100, 0) >> 8 & 1, d.get(0x101, 0), t))
new = set()
for k, V in M.items():
    src = sources(k)
    for comb, test, blend, how, tex in V:
        look = test & 1 or (blend and any(how >> s & 15 in (6, 7, 14) for s in (16, 20, 24, 28))); flags = tex & 0x2007 | (0 if look else 0x800)
        if (comb, test, flags) in {x for x in seen.get(k, ())}: continue
        if src & {1, 2}: u = [u for u in (2, 1, 0) if tex >> u & 1 and 3 + u not in src]; L = (0x2c000131 | u[0] << 6, 0x2c000133 | u[0] << 6) if u else (0x2c000711, 0x2c000713)
        else: L = (0,)
        for l in L: new.add('f ' + ' '.join('%x' % x for x in k) + ' %x %x %x %x' % (comb, test, l, flags))
print('\n'.join(sorted(lines | new))); print(len(M), 'ways in the files,', sum(k in seen for k in M), 'met;', len(lines), 'lines and', len(new - lines), 'more', file=sys.stderr)
