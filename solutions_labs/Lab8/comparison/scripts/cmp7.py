# scratch: the lab 7 parser (ll1) against the lab 6 bison parser on PIF files
import sys,os,random,subprocess,collections,re,io,contextlib
sys.path.insert(0,os.environ['HOME']+'/l6tools')
with contextlib.redirect_stdout(io.StringIO()):
    import verify as v
H=os.environ['HOME']; L6=H+'/l6build'
LL1=sys.argv[1]                      # the ll1 binary to test
GR=H+'/l8build/ll1_orig/grammars/miniwall_grammar.txt'
TOK={t:int(c) for c,t in [l.split(' ',1) for l in open(L6+'/tokens.txt').read().split('\n') if l.strip()]}
CL={'identifier':0,'number':1,'string':2,'address':3}
def build(toks):
    return [(v.concrete(s),CL[s[1]]) if s[0]=='c' else (s[1],TOK[s[1]]) for s in toks]
def pif_text(items):
    return 'token  code  ST position\n'+''.join('%s  %d  -\n'%(t,c) for t,c in items)
def tree_left(prods):
    it=iter(prods)
    def node():
        p=next(it); lhs,alt=v.order[p-1]
        return (p,[node() for s in alt if v.isnt(s)])
    t=node()
    try: next(it); return None
    except StopIteration: return t
def tree_reduce(prods):
    st=[]
    for p in prods:
        lhs,alt=v.order[p-1]; m=sum(1 for s in alt if v.isnt(s))
        ch=st[len(st)-m:] if m else []
        del st[len(st)-m:]
        st.append((p,ch))
    return st[0] if len(st)==1 else None
def prods_of(path):
    t=open(path).read()
    return [int(x) for x in t.split('\n\n')[1].split()]
def run_bison(pif):
    r=subprocess.run([L6+'/parser','-pif',pif,'/tmp/c7_b'],capture_output=True,text=True,cwd=L6); return r.returncode,r.stderr
def run_ll1(pif):
    r=subprocess.run([LL1,GR,'-pif',pif,'/tmp/c7_l'],capture_output=True,text=True); return r.returncode,r.stderr
def errpos(err,ntok):
    m=re.search(r'PIF token (\d+)',err) or re.search(r'at token (\d+)',err)
    if m: return int(m.group(1))
    if 'end of the input' in err: return ntok       # ll1 says the end, bison counts the last token it read
    return None
stats=collections.Counter()
def compare(items,label,oracle=None):
    p='/tmp/c7.pif'; open(p,'w').write(pif_text(items))
    rb,eb=run_bison(p); rl,el=run_ll1(p)
    if rb!=rl: stats[label+'_RC_DIFF']+=1; print('rc differs',rb,rl,eb[:80],el[:80]); return
    if rb==0:
        tl=tree_left(prods_of('/tmp/c7_l_productions.out')); tr=tree_reduce(prods_of('/tmp/c7_b_productions.out'))
        if tl is None or tl!=tr: stats[label+'_TREE_DIFF']+=1; print('tree differs',items[:10]); return
        stats[label+'_accept_same_tree']+=1
    else:
        a,b=errpos(eb,len(items)),errpos(el,len(items))
        if a!=b: stats[label+'_ERRPOS_DIFF']+=1; print('error place differs',a,b,eb[:90],el[:90]); return
        stats[label+'_reject_same_place']+=1
    if oracle is not None and v.oracle(oracle)!=(rb==0): stats[label+'_ORACLE_DIFF']+=1; print('oracle differs')
if __name__=='__main__':
    random.seed(int(sys.argv[2])); N=int(sys.argv[3])
    pool=[s for lhs,a in v.order for s in a if not v.isnt(s)]
    for i in range(N):
        toks=[]
        while not toks or len(toks)>400: toks=v.gen(v.START,0)
        compare(build(toks),'valid',toks)
        for m in range(3):
            t=list(toks)
            if len(t)<2: continue
            kind=random.choice(['del','ins','rep','swap','cut']); j=random.randrange(len(t))
            if kind=='del': del t[j]
            elif kind=='ins': t.insert(j,random.choice(pool))
            elif kind=='rep': t[j]=random.choice(pool)
            elif kind=='cut': t=t[:j]
            else:
                k=random.randrange(len(t)); t[j],t[k]=t[k],t[j]
            compare(build(t),'mutant_'+kind,t)
    print(dict(stats))
