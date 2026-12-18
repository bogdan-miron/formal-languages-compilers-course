# scratch: big programs, same output and timing, rd (generated) against bison with a bigger stack
import sys,os,random,subprocess,resource,time,statistics,io,contextlib
sys.path.insert(0,os.environ['HOME']+'/l6tools')
with contextlib.redirect_stdout(io.StringIO()):
    import verify as v
H=os.environ['HOME']; B='/tmp/l8bin'; L6=H+'/l6build'; RDDIR=H+'/l8build/v2'
TOK={t:int(c) for c,t in [l.split(' ',1) for l in open(L6+'/tokens.txt').read().split('\n') if l.strip()]}
CL={'identifier':0,'number':1,'string':2,'address':3}
def item(s):
    return (v.concrete(s),CL[s[1]]) if s[0]=='c' else (s[1],TOK[s[1]])
def write_pif(path,items):
    with open(path,'w') as f:
        f.write('token                        code  ST position\n')
        for t,c in items: f.write('%s  %d  -\n'%(t,c))
def k(t): return (t,TOK[t])
ID=('x',0); NUM=('7',1)
def random_program(ntok,seed):
    random.seed(seed); items=[]
    while len(items)<ntok:
        toks=v.gen('statement',0)
        items+= [item(s) for s in toks]
    return items
shapes={
 'postfix chain': lambda n: [ID,k('=')]+[ID]+[k('.'),k('src'),k('['),NUM,k(']')]*n,
 'not chain':     lambda n: [ID,k('=')]+[k('not')]*n+[ID],
 'and chain':     lambda n: [ID,k('=')]+[ID]+[k('and'),ID]*n,
 'sum chain':     lambda n: [ID,k('=')]+[NUM]+[k('+'),NUM,k('*'),NUM]*n,
 'print list':    lambda n: [k('print'),NUM]+[k(','),NUM]*n,
 'call args':     lambda n: [ID,k('='),ID,k('(')]+[NUM,k(',')]*n+[NUM,k(')')],
 'list literal':  lambda n: [ID,k('='),k('[')]+[NUM,k(',')]*n+[NUM,k(']')],
 'statements':    lambda n: [ID,k('='),NUM]*n,
}
def cpu():
    r=resource.getrusage(resource.RUSAGE_CHILDREN); return r.ru_utime+r.ru_stime
def timed(cmd,cwd):
    c0=cpu(); t0=time.perf_counter()
    r=subprocess.run(cmd,capture_output=True,text=True,cwd=cwd)
    return r.returncode,time.perf_counter()-t0,cpu()-c0
def run_pair(pif,opt,reps,null=False):
    res={}
    if null:
        for f in ('/tmp/big/o_b_productions.out','/tmp/big/o_r_productions.out'):
            if os.path.lexists(f): os.remove(f)
            os.symlink('/dev/null',f)
    for name,cmd,cwd,out in (('bison',[B+'/bison_'+opt,'-pif',pif,'/tmp/big/o_b'],L6,'/tmp/big/o_b_productions.out'),
                             ('rd',[B+'/rd_'+opt,pif,'/tmp/big/o_r'],RDDIR,'/tmp/big/o_r_productions.out')):
        ts=[];cs=[]
        for _ in range(reps):
            rc,t,c=timed(cmd,cwd); ts.append(t); cs.append(c)
        res[name]=(rc,statistics.median(ts),statistics.median(cs))
    if null:
        for f in ('/tmp/big/o_b_productions.out','/tmp/big/o_r_productions.out'): os.remove(f)
        return res,True,0
    same=subprocess.run(['cmp','-s','/tmp/big/o_b_productions.out','/tmp/big/o_r_productions.out']).returncode==0
    size=os.path.getsize('/tmp/big/o_r_productions.out')
    for f in ('/tmp/big/o_b_productions.out','/tmp/big/o_r_productions.out'): os.remove(f)
    return res,same,size
if __name__=='__main__':
    reps=int(sys.argv[1]); opts=sys.argv[2].split(','); NULL=len(sys.argv)>3 and sys.argv[3]=='null'
    cases=[]
    for n in [int(x) for x in os.environ.get('SIZES','20000,100000,400000').split(',')]:
        cases.append(('random %d tokens'%n,random_program(n,n)))
    for name,f in (shapes.items() if not os.environ.get('NOSHAPES') else []):
        n=100000 if name!='statements' else 100000
        cases.append((name+' x%d'%n,f(n)))
    print('%-28s %-4s %9s %8s | %-26s | %-26s | %s'%('input','opt','tokens','prods MB','bison rc wall cpu','rd rc wall cpu','same output'))
    for name,items in cases:
        p='/tmp/big/in.pif'; write_pif(p,items)
        for opt in opts:
            res,same,size=run_pair(p,opt,reps,NULL)
            b=res['bison'];r=res['rd']
            print('%-28s %-4s %9d %8.1f | %d %8.3fs %8.3fs | %d %8.3fs %8.3fs | %s  (rd/bison wall %.2f)'%(name,opt,len(items),size/1e6,b[0],b[1],b[2],r[0],r[1],r[2],'yes' if same else 'NO',r[1]/b[1]))
