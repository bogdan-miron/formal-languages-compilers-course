import sys,os,subprocess,time,statistics,io,contextlib,random
sys.path.insert(0,os.environ['HOME']+'/l8tools')
sys.argv=['x']
import big8
H=os.environ['HOME']; GR=H+'/l8build/ll1_orig/grammars/miniwall_grammar.txt'
def run_ll1(binary,pif,null=True):
    for suf in ('productions','derivation','tree'):
        f='/tmp/big/o_l_%s.out'%suf
        if os.path.lexists(f): os.remove(f)
        os.symlink('/dev/null',f)
    t0=time.perf_counter(); r=subprocess.run([binary,GR,'-pif',pif,'/tmp/big/o_l'],capture_output=True,text=True,timeout=170); return r.returncode,time.perf_counter()-t0
if __name__=='__main__':
    n=int(os.environ['N']); binary=os.environ['BIN']
    items=big8.random_program(n,n); big8.write_pif('/tmp/big/in.pif',items)
    print(len(items),'tokens',binary,run_ll1(binary,'/tmp/big/in.pif'))
