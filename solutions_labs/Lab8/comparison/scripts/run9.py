import sys,os
ARGS=list(sys.argv)
sys.path.insert(0,os.environ['HOME']+'/l8tools')
import depth9 as d
H=d.H; L6=d.L6; GR=d.GR
parsers=[('bison, lab 6',lambda: ([L6+'/parser','-pif','/tmp/deep.pif','/tmp/big/o_b'],L6)),
         ('bison, bigger stack',lambda: (['/tmp/l8bin/bison_O2','-pif','/tmp/deep.pif','/tmp/big/o_b'],L6)),
         ('lab 7, as delivered',lambda: (['/tmp/l8bin/ll1_O2',GR,'-pif','/tmp/deep.pif','/tmp/big/o_l'],'/tmp')),
         ('lab 7, fixed',lambda: (['/tmp/l8bin/ll1f_O2',GR,'-pif','/tmp/deep.pif','/tmp/big/o_l'],'/tmp')),
         ('generated rdparser',lambda: (['/tmp/l8bin/rd_O2','/tmp/deep.pif','/tmp/big/o_r'],H+'/l8build/v2'))]
cases=[c.split(':') for c in ARGS[1].split(',')]
limit=int(ARGS[2])
names={'stmts':'statements in a row','ors':"'or' in a row",'ifs':'nested if','parens':'nested parentheses'}
for kind,n in cases:
    n=int(n)
    open('/tmp/deep.pif','w').write(d.pif(d.kinds[kind](n)))
    row=[d.status(*p(),limit) for _,p in parsers]
    print('| %s %d | '%(names[kind],n)+' | '.join(row)+' |',flush=True)
