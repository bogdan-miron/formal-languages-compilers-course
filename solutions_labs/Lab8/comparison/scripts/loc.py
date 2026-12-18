import sys
def count(path):
    total=0;code=0
    for l in open(path,encoding='utf-8',errors='replace'):
        total+=1
        s=l.strip()
        if not s or s.startswith('//'): continue
        code+=1
    return total,code
for p in sys.argv[1:]:
    t,c=count(p); print('%-55s %6d lines %6d code lines'%(p,t,c))
