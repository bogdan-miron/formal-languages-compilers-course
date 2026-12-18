import sys,subprocess,os
H=os.environ['HOME']
TOK={t:int(c) for c,t in [l.split(' ',1) for l in open(H+'/l6build/tokens.txt').read().split('\n') if l.strip()]}
def pif(items):
    out=['token  code  ST position']
    for t,c in items: out.append('%s  %d  -'%(t,c))
    return '\n'.join(out)+'\n'
ID=('x',0); NUM=('1',1)
def k(t): return (t,TOK[t])
def stmts(n): return [ID,k('='),NUM]*n
def ors(n): return [ID,k('=')]+[NUM]+[k('or'),NUM]*n
def ifs(n): return [k('if'),NUM,k('then')]*n+[ID,k('='),NUM]+[k('end')]*n
def parens(n): return [ID,k('=')]+[k('(')]*n+[NUM]+[k(')')]*n
kinds={'stmts':stmts,'ors':ors,'ifs':ifs,'parens':parens}
kind=sys.argv[1]; n=int(sys.argv[2]); rd=sys.argv[3]
open('/tmp/deep.pif','w').write(pif(kinds[kind](n)))
for name,cmd,cwd in (('bison',[H+'/l6build/parser','-pif','/tmp/deep.pif','/tmp/deep_b'],H+'/l6build'),('rd',[rd+'/rdparser','/tmp/deep.pif','/tmp/deep_r'],rd)):
    r=subprocess.run(cmd,capture_output=True,text=True,cwd=cwd)
    print(kind,n,name,'rc',r.returncode,(r.stderr.strip()[:100] or r.stdout.strip()[-60:]))
