# scratch: long and deep programs on the parsers (lab 8 table)
import subprocess,os,sys,time
H=os.environ['HOME']; L6=H+'/l6build'; GR=H+'/l8build/ll1_orig/grammars/miniwall_grammar.txt'
sys.argv=['x','stmts','1','x']
exec(open(H+'/l8tools/deep.py').read().split("kind=sys.argv[1]")[0])
def nulls():
    for suf in ('productions','derivation','tree'):
        f='/tmp/big/o_l_%s.out'%suf
        if os.path.lexists(f): os.remove(f)
        os.symlink('/dev/null',f)
    for f in ('/tmp/big/o_b_productions.out','/tmp/big/o_r_productions.out'):
        if os.path.lexists(f): os.remove(f)
        os.symlink('/dev/null',f)
def status(cmd,cwd,limit):
    nulls()
    t0=time.perf_counter()
    try: r=subprocess.run(cmd,capture_output=True,text=True,cwd=cwd,timeout=limit)
    except subprocess.TimeoutExpired: return 'too slow (no answer in %d s)'%limit
    t=time.perf_counter()-t0
    if r.returncode<0: return 'crash (signal %d)'%-r.returncode
    if r.returncode==0: return 'accepted'
    e=r.stderr
    if 'memory exhausted' in e: return 'memory exhausted'
    if 'inside each other' in e: return 'too deep (my limit)'
    return 'rc %d'%r.returncode
cases=[(a.split(':')[0],int(a.split(':')[1])) for a in sys.argv_cases] if hasattr(sys,'argv_cases') else None
