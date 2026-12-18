# scratch: long and deep programs on four parsers
import subprocess,os,sys
H=os.environ['HOME']; L6=H+'/l6build'
sys.argv=['x','stmts','1','x']
exec(open(H+'/l8tools/deep.py').read().split("kind=sys.argv[1]")[0])
def status(r):
    if r.returncode<0: return 'crash (signal %d)'%-r.returncode
    if r.returncode==0: return 'accepted'
    e=r.stderr
    if 'memory exhausted' in e: return 'memory exhausted (syntax error)'
    if 'inside each other' in e: return 'too deep (syntax error)'
    return 'rc %d'%r.returncode
cases=[('stmts',9000),('stmts',12000),('stmts',1000000),('ors',9000),('ors',12000),('ors',1000000),('ifs',1000),('ifs',5000),('ifs',9000),('ifs',20000),('parens',1000),('parens',9000),('parens',20000),('parens',100000)]
names={'stmts':'statements in a row','ors':"'or' in a row",'ifs':'nested if','parens':'nested parentheses'}
print('%-24s %9s | %-32s | %-32s | %-20s | %s'%('program','size','bison (lab 6, as it is)','bison, stack limit raised','rd, first version','rd, fixed version'))
for kind,n in cases:
    open('/tmp/deep.pif','w').write(pif(kinds[kind](n)))
    row=[]
    for cmd,cwd in (([L6+'/parser','-pif','/tmp/deep.pif','/tmp/deep_b'],L6),([ '/tmp/l8bin/bison_O2','-pif','/tmp/deep.pif','/tmp/deep_b2'],L6),(['/tmp/l8bin/rd1','/tmp/deep.pif','/tmp/deep_1'],H+'/l8build/v1'),(['/tmp/l8bin/rd2','/tmp/deep.pif','/tmp/deep_2'],H+'/l8build/v2')):
        row.append(status(subprocess.run(cmd,capture_output=True,text=True,cwd=cwd)))
    print('%-24s %9d | %-32s | %-32s | %-20s | %s'%(names[kind],n,*row))
