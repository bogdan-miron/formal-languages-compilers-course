# scratch: independent checks of the lab 6 parser
import re,sys,os,random,subprocess,collections
H=os.environ['HOME']; B=H+'/l6build'
BNF=H+'/mnt/compilers/solutions_labs/Lab2/firewall_dsl_bnf.txt'
text=re.sub(r'\(\*.*?\*\)','',open(BNF,encoding='utf-8').read(),flags=re.S)
text=text[:text.index('<comment> ::=')]
CLASSES={'identifier','number','string','address'}
rules=collections.OrderedDict(); order=[]
cur=None
for line in text.split('\n'):
    if not line.strip(): continue
    m=re.match(r'^<(\w+)>\s*::=\s*(.*)$',line)
    if m: cur=m.group(1); rules[cur]=m.group(2)
    else: rules[cur]+=' '+line.strip()
G={}   # lhs -> list of rhs (list of symbols); nonterminal = str, terminal = ('t',text) or ('c',class)
for lhs,b in rules.items():
    alts=[[]]
    for tok in re.findall(r'"[^"]*"|<\w+>|\||epsilon',b):
        if tok=='|': alts.append([])
        elif tok=='epsilon': pass
        elif tok.startswith('<'):
            n=tok[1:-1]; alts[-1].append(('c',n) if n in CLASSES else n)
        else: alts[-1].append(('t',tok[1:-1]))
    G[lhs]=alts
    for a in alts: order.append((lhs,a))
START='program'
isnt=lambda s: isinstance(s,str)
# productions.txt must be the same list in the same order
def show(lhs,a):
    return lhs+' -> '+(' '.join(('"%s"'%s[1] if s[0]=='t' else s[1]) if not isnt(s) else s for s in a) if a else 'epsilon')
lines=[l.rstrip('\n') for l in open(B+'/productions.txt')]
assert len(lines)==len(order),(len(lines),len(order))
for i,(l,(lhs,a)) in enumerate(zip(lines,order),1):
    assert l==f'{i}  '+show(lhs,a),(l,show(lhs,a))
print('productions.txt matches the BNF:',len(order),'productions')
# FIRST / FOLLOW / LL(1) table
nts=list(G)
first={n:set() for n in nts}; nullable=set()
changed=True
def first_seq(seq):
    out=set();nl=True
    for s in seq:
        if isnt(s):
            out|=first[s]
            if s not in nullable: nl=False;break
        else: out.add(s); nl=False;break
    return out,nl
while changed:
    changed=False
    for n in nts:
        for a in G[n]:
            f,nl=first_seq(a)
            if not f<=first[n]: first[n]|=f;changed=True
            if nl and n not in nullable: nullable.add(n);changed=True
follow={n:set() for n in nts}; follow[START].add('$')
changed=True
while changed:
    changed=False
    for n in nts:
        for a in G[n]:
            for i,s in enumerate(a):
                if not isnt(s): continue
                f,nl=first_seq(a[i+1:])
                new=set(f)|(follow[n] if nl else set())
                if not new<=follow[s]: follow[s]|=new;changed=True
table={}
conf=0
for n in nts:
    for idx,a in enumerate(G[n]):
        f,nl=first_seq(a)
        for t in (f|(follow[n] if nl else set())):
            if (n,t) in table: conf+=1
            table[(n,t)]=idx
print('LL(1) conflicts:',conf)
def oracle(toks):   # toks: list of terminal symbols ('t',x)/('c',x)
    stack=['$',START]; i=0; toks=toks+['$']
    while stack:
        top=stack.pop()
        if top=='$': return toks[i]=='$'
        if isnt(top):
            idx=table.get((top,toks[i]))
            if idx is None: return False
            stack.extend(reversed(G[top][idx]))
        else:
            if toks[i]!=top: return False
            i+=1
    return False
def pif_symbols(path):
    out=[]
    for l in open(path,encoding='utf-8').read().split('\n')[1:]:
        if not l.strip(): continue
        parts=l.rstrip().rsplit(None,2)
        code=int(parts[1]); txt=parts[0]
        out.append(('c',['identifier','number','string','address'][code]) if code<4 else ('t',txt))
    return out
def used_from(path):
    t=open(path).read()
    if t.startswith('not parsed'): return None
    nums=t.split('\n\n')[1].split()
    return [int(x) for x in nums]
def replay(nums,toks):
    sf=[START]
    for n in reversed(nums):
        lhs,a=order[n-1]
        pos=max(i for i,s in enumerate(sf) if isnt(s))
        assert sf[pos]==lhs,('wrong lhs',n,sf[pos],lhs)
        sf[pos:pos+1]=a
    assert sf==toks,'derivation does not give the program'
    return True
def run(args,prefix):
    r=subprocess.run([B+'/parser']+args,capture_output=True,text=True,cwd=B)
    return r.returncode,r.stderr
# random programs from the BNF
kw=[t for lhs,a in order for s in a for t in [s] if not isnt(s) and s[0]=='t']
minlen={}
def ml(n,stack=()):
    if n in minlen: return minlen[n]
    if n in stack: return 10**6
    best=10**6
    for a in G[n]:
        tot=sum(1 if not isnt(s) else ml(s,stack+(n,)) for s in a)
        best=min(best,tot)
    if not stack: minlen[n]=best
    return best
for n in nts: ml(n)
names=['x','y','web','office_net','ssh','p','l','i','r1']
def concrete(sym):
    k,v=sym
    if k=='t': return v
    return {'identifier':lambda:random.choice(names)+random.choice(['','1','_a']),
            'number':lambda:random.choice(['0','7','22','443','1024']),
            'string':lambda:'"'+random.choice(['hi','a b','x.y','ok'])+'"',
            'address':lambda:random.choice(['10.0.0.1','192.168.1.0/24','1.2.3.4'])}[v]()
def gen(sym,depth):
    if not isnt(sym): return [sym]
    alts=G[sym]
    if depth>9: a=min(alts,key=lambda a:sum(1 if not isnt(s) else minlen[s] for s in a))
    else: a=random.choice(alts)
    out=[]
    for s in a: out+=gen(s,depth+1)
    return out
def write(toks,path):
    open(path,'w').write(' '.join(concrete(t) for t in toks)+'\n')
if __name__=='__main__':
    random.seed(int(sys.argv[1])); N=int(sys.argv[2])
    stats=collections.Counter()
    for i in range(N):
        toks=[]
        while not toks or len(toks)>400:
            toks=gen(START,0)
        p='/tmp/v_prog.txt'
        # the concrete text decides the tokens, so build the symbol list from it
        write(toks,p)
        rc,err=run(['tokens.txt',p,'/tmp/v_out'],None)
        syms=pif_symbols('/tmp/v_out_PIF.out')
        if rc!=0: stats['VALID_REJECTED']+=1; print('rejected',open(p).read()[:200],err); continue
        nums=used_from('/tmp/v_out_productions.out')
        try: replay(nums,syms); stats['valid_ok_replay_ok']+=1
        except AssertionError as e: stats['REPLAY_FAIL']+=1; print(e)
        if i<300:
            rc2,_=run(['-pif','/tmp/v_out_PIF.out','/tmp/v_pif'],None)
            same=rc2==0 and open('/tmp/v_pif_productions.out').read()==open('/tmp/v_out_productions.out').read()
            stats['pif_mode_same' if same else 'PIF_MODE_DIFFERENT']+=1
        # mutations
        for m in range(3):
            t=list(toks)
            if len(t)<2: continue
            kind=random.choice(['del','ins','rep','swap'])
            j=random.randrange(len(t))
            others=[('t',x) for x in set(kw_)] if False else None
            pool=[s for lhs,a in order for s in a if not isnt(s)]
            if kind=='del': del t[j]
            elif kind=='ins': t.insert(j,random.choice(pool))
            elif kind=='rep': t[j]=random.choice(pool)
            else:
                k=random.randrange(len(t)); t[j],t[k]=t[k],t[j]
            write(t,p)
            rc,_=run(['tokens.txt',p,'/tmp/v_m'],None)
            exp=oracle([('c',x[1]) if x[0]=='c' else x for x in t])
            if (rc==0)==exp: stats['mutant_agree_accept' if exp else 'mutant_agree_reject']+=1
            else: stats['MUTANT_DISAGREE']+=1; print('disagree',exp,rc,open(p).read()[:200])
    print(dict(stats))
