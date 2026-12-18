# scratch: run time of the lab 7 parser (several variants), bison and the generated parser on the same PIF
import sys,os,subprocess,time,statistics
sys.argv=['x']
sys.path.insert(0,os.environ['HOME']+'/l8tools')
import big8
H=os.environ['HOME']; GR=H+'/l8build/ll1_orig/grammars/miniwall_grammar.txt'; B='/tmp/l8bin'
def med(cmd,cwd,reps,pre=None):
    ts=[]
    for _ in range(reps):
        if pre: pre()
        t0=time.perf_counter(); r=subprocess.run(cmd,cwd=cwd,capture_output=True,timeout=170); ts.append(time.perf_counter()-t0)
        if r.returncode!=0: return None
    return statistics.median(ts)
def devnull_l():
    for suf in ('productions','derivation','tree'):
        f='/tmp/big/o_l_%s.out'%suf
        if os.path.lexists(f): os.remove(f)
        os.symlink('/dev/null',f)
def devnull_b():
    for pre in ('b','r'):
        f='/tmp/big/o_%s_productions.out'%pre
        if os.path.lexists(f): os.remove(f)
        os.symlink('/dev/null',f)
def row(name,items,opt,reps,full_ll1=True):
    big8.write_pif('/tmp/big/in.pif',items)
    r={}
    r['lab7 whole']=med([B+'/ll1_'+opt,GR,'-pif','/tmp/big/in.pif','/tmp/big/o_l'],'/tmp',reps,devnull_l) if full_ll1 else None
    r['lab7 fixed whole']=med([B+'/ll1f_'+opt,GR,'-pif','/tmp/big/in.pif','/tmp/big/o_l'],'/tmp',reps,devnull_l)
    r['lab7 parse only']=med([B+'/ll1_po'+opt,GR,'-pif','/tmp/big/in.pif','/tmp/big/o_l'],'/tmp',reps,devnull_l)
    r['lab7 fixed parse only']=med([B+'/ll1_fpo'+opt,GR,'-pif','/tmp/big/in.pif','/tmp/big/o_l'],'/tmp',reps,devnull_l)
    r['bison whole']=med([B+'/bison_'+opt,'-pif','/tmp/big/in.pif','/tmp/big/o_b'],H+'/l6build',reps,devnull_b)
    r['bison parse only']=med([B+'/bison_po'+opt,'-pif','/tmp/big/in.pif','/tmp/big/o_b'],H+'/l6build',reps,devnull_b)
    r['rd parse only']=med([B+'/rd_po'+opt,'/tmp/big/in.pif','/tmp/big/o_r'],H+'/l8build/v2',reps,devnull_b)
    print('%-14s %-3s %8d | '%(name,opt,len(items))+' | '.join('%s %s'%(k,('%.3f'%v if v is not None else '-')) for k,v in r.items()),flush=True)
if __name__=='__main__':
    opt=sys.argv[1] if len(sys.argv)>1 else 'O2'
