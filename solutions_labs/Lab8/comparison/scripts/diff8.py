# scratch: compares a generated parser with the lab 6 bison parser on PIF files
import sys,os,random,subprocess,collections,re
sys.path.insert(0,os.environ['HOME']+'/l6tools')
import io,contextlib
with contextlib.redirect_stdout(io.StringIO()):
    import verify as v
H=os.environ['HOME']
BISON=H+'/l6build'
RD=sys.argv[1]            # folder with the rdparser binary and productions.txt
TOK=[l.split(' ',1) for l in open(BISON+'/tokens.txt').read().split('\n') if l.strip()]
CODE={t:int(c) for c,t in TOK}
CL={'identifier':0,'number':1,'string':2,'address':3}
def pif_text(syms_text):   # syms_text: list of (text, code)
    out=['token                        code  ST position']
    for t,c in syms_text: out.append('%s  %d  -'%(t,c))
    return '\n'.join(out)+'\n'
def build(toks):
    res=[]
    for s in toks:
        if s[0]=='c': res.append((v.concrete(s),CL[s[1]]))
        else: res.append((s[1],CODE[s[1]]))
    return res
def run_bison(pif,prefix):
    r=subprocess.run([BISON+'/parser','-pif',pif,prefix],capture_output=True,text=True,cwd=BISON)
    return r.returncode,r.stderr
def run_rd(pif,prefix):
    r=subprocess.run([RD+'/rdparser',pif,prefix],capture_output=True,text=True,cwd=RD)
    return r.returncode,r.stderr
def errpos(err):
    m=re.search(r'PIF token (\d+)',err); return int(m.group(1)) if m else None
stats=collections.Counter()
def compare(items,label,oracle_syms=None):
    p='/tmp/d8.pif'
    open(p,'w').write(pif_text(items))
    rb,eb=run_bison(p,'/tmp/d8_b'); rr,er=run_rd(p,'/tmp/d8_r')
    if rb!=rr: stats[label+'_RC_DIFF']+=1; print('rc differs',rb,rr,items[:12],eb,er); return None
    if rb==0:
        if open('/tmp/d8_b_productions.out','rb').read()!=open('/tmp/d8_r_productions.out','rb').read():
            stats[label+'_STRING_DIFF']+=1; print('string differs',items[:12]); return None
        stats[label+'_accept_same']+=1
    else:
        if errpos(eb)!=errpos(er): stats[label+'_ERRPOS_DIFF']+=1; print('error position differs',errpos(eb),errpos(er),eb,er); return None
        stats[label+'_reject_same']+=1
    if oracle_syms is not None:
        exp=v.oracle(oracle_syms)
        if exp!=(rb==0): stats[label+'_ORACLE_DIFF']+=1; print('oracle differs',exp,rb)
    return rb
if __name__=='__main__':
    random.seed(int(sys.argv[2])); N=int(sys.argv[3])
    for i in range(N):
        toks=[]
        while not toks or len(toks)>400: toks=v.gen(v.START,0)
        items=build(toks)
        compare(items,'valid',toks)
        for m in range(3):
            t=list(toks)
            if len(t)<2: continue
            kind=random.choice(['del','ins','rep','swap','cut'])
            j=random.randrange(len(t))
            pool=[s for lhs,a in v.order for s in a if not v.isnt(s)]
            if kind=='del': del t[j]
            elif kind=='ins': t.insert(j,random.choice(pool))
            elif kind=='rep': t[j]=random.choice(pool)
            elif kind=='cut': t=t[:j]
            else:
                k=random.randrange(len(t)); t[j],t[k]=t[k],t[j]
            compare(build(t),'mutant_'+kind,t)
    print(dict(stats))
