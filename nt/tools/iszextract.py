#!/usr/bin/env python3
"""InstallShield 3 .Z extractor (PKWARE DCL implode)."""
import sys,os,struct
LITLEN=[11,124,8,7,28,7,188,13,76,4,10,8,12,10,12,10,8,23,8,9,7,6,7,8,7,6,55,8,23,24,12,11,7,9,11,12,6,7,22,5,7,24,6,11,9,6,7,22,7,11,38,7,9,8,25,11,8,11,9,12,8,12,5,38,5,38,5,11,7,5,6,21,6,10,53,8,7,24,10,27,44,253,253,253,252,252,252,13,12,45,12,45,12,61,12,45,44,173]
LENLEN=[2,35,36,53,38,23]; DISTLEN=[2,20,53,230,247,151,248]
BASE=[3,2,4,5,6,7,8,9,10,12,16,24,40,72,136,264]; EXTRA=[0,0,0,0,0,0,0,0,1,2,3,4,5,6,7,8]
def cons(rep):
    L=[]
    for r in rep: L+= [r&15]*((r>>4)+1)
    cnt=[0]*16
    for l in L: cnt[l]+=1
    offs=[0]*16
    for i in range(1,15): offs[i+1]=offs[i]+cnt[i]
    sym=[0]*len(L)
    for s,l in enumerate(L):
        if l: sym[offs[l]]=s; offs[l]+=1
    return cnt,sym
LIT,LEN,DIST=cons(LITLEN),cons(LENLEN),cons(DISTLEN)
def explode(d):
    pos=[0,0,0]
    def bits(n):
        while pos[2]<n: pos[1]|=d[pos[0]]<<pos[2]; pos[0]+=1; pos[2]+=8
        v=pos[1]&((1<<n)-1); pos[1]>>=n; pos[2]-=n; return v
    def dec(h):
        code=first=idx=0
        for l in range(1,16):
            code|=bits(1)^1; c=h[0][l]
            if code<first+c: return h[1][idx+code-first]
            idx+=c; first=(first+c)<<1; code<<=1
        raise ValueError
    lit=bits(8); dic=bits(8); out=bytearray()
    while 1:
        if bits(1):
            s=dec(LEN); n=BASE[s]+bits(EXTRA[s])
            if n==519: return bytes(out)
            k=2 if n==2 else dic
            dist=(dec(DIST)<<k)+bits(k)+1
            for _ in range(n): out.append(out[-dist])
        else: out.append(dec(LIT) if lit else bits(8))
def main(z,o):
    d=open(z,'rb').read(); assert d[:4]==bytes.fromhex('135d658c')
    toc=struct.unpack_from('<I',d,0x29)[0]; ndir=struct.unpack_from('<H',d,0x31)[0]
    p=toc; dirs=[]
    for _ in range(ndir):
        n,sz,nl=struct.unpack_from('<HHH',d,p); dirs.append((d[p+6:p+6+nl].decode(),n)); p+=sz
    for dn,n in dirs:
        for _ in range(n):
            us,cs,off,dt=struct.unpack_from('<IIII',d,p+3); sz=struct.unpack_from('<H',d,p+23)[0]
            nl=d[p+29]; name=d[p+30:p+30+nl].decode(); p+=sz
            data=explode(d[off:off+cs]); assert len(data)==us,(name,len(data),us)
            dd,t=dt&0xffff,dt>>16
            print(f"{dn or '.'}/{name} {us} {1980+(dd>>9)}-{dd>>5&15:02}-{dd&31:02} {t>>11:02}:{t>>5&63:02}:{(t&31)*2:02}")
            q=os.path.join(o,dn); os.makedirs(q,exist_ok=True); open(os.path.join(q,name),'wb').write(data)
if __name__=="__main__": main(*sys.argv[1:3])
