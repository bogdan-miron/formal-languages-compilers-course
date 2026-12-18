# scratch: big programs, the lab 7 parser (fixed) gives the same tree as bison
import sys,os,subprocess
sys.argv=['x']
sys.path.insert(0,os.environ['HOME']+'/l8tools')
import big8,time7
v=big8.v; H=os.environ['HOME']
NCH={i+1:sum(1 for s in a if v.isnt(s)) for i,(l,a) in enumerate(v.order)}
def post(pre):
    out=[];st=[]
    for p in pre:
        st.append([p,NCH[p]])
        while st and st[-1][1]==0:
            q=st.pop()[0]; out.append(q)
            if st: st[-1][1]-=1
    return out if not st else None
def prods(path):
    t=open(path).read(); return [int(x) for x in t.split('\n\n')[1].split()]
def check(name,items):
    big8.write_pif('/tmp/big/in.pif',items)
    time7.devnull_l()
    for suf in ('productions',):
        os.remove('/tmp/big/o_l_%s.out'%suf)
    r1=subprocess.run(['/tmp/l8bin/ll1f_O2',time7.GR,'-pif','/tmp/big/in.pif','/tmp/big/o_l'],capture_output=True,text=True)
    r2=subprocess.run(['/tmp/l8bin/bison_O2','-pif','/tmp/big/in.pif','/tmp/big/o_b'],capture_output=True,text=True,cwd=H+'/l6build')
    if r1.returncode!=0 or r2.returncode!=0: print(name,'rc',r1.returncode,r2.returncode); return
    a=post(prods('/tmp/big/o_l_productions.out')); b=prods('/tmp/big/o_b_productions.out')
    print('%-24s %8d tokens %9d productions  same tree: %s'%(name,len(items),len(b),a==b),flush=True)
    os.remove('/tmp/big/o_b_productions.out'); os.remove('/tmp/big/o_l_productions.out')
for n in (100000,400000): check('random',big8.random_program(n,n+1))
for name,f in big8.shapes.items(): check(name+' x50000',f(50000))
