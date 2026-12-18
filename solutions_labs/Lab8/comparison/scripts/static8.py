# scratch: static check of the generated parser against the grammar
import sys,os,re,io,contextlib,collections
sys.path.insert(0,os.environ['HOME']+'/l6tools')
with contextlib.redirect_stdout(io.StringIO()):
    import verify as v
src=open(sys.argv[1]).read()
funcs={}
for m in re.finditer(r'^static void (\w+)\(void\) \{\n(.*?)^\}',src,re.S|re.M):
    funcs[m.group(1)]=m.group(2)
nts=list(v.G)
bad=0
missing=[n for n in nts if n not in funcs]
print('nonterminals without a function:',missing)
numbers=collections.Counter()
for name,body in funcs.items():
    for n in re.findall(r'(?:emit|chain_push)\((\d+)\)',body):
        n=int(n); numbers[n]+=1
        lhs=v.order[n-1][0]
        if lhs!=name: print('WRONG FUNCTION: production',n,'belongs to',lhs,'but is written in',name); bad+=1
for n in range(1,len(v.order)+1):
    if numbers[n]!=1: print('production',n,'appears',numbers[n],'times in the code'); bad+=1
for lhs in nts:
    want=set(s for a in v.G[lhs] for s in a if v.isnt(s))
    body=funcs.get(lhs,'')
    if 'chain_push' in body: want-={lhs}   # a rule that repeats is a loop, it does not call itself
    got=set(re.findall(r'\b(\w+)\(\);',body))&set(nts)
    if want!=got: print('CALLS DIFFER in',lhs,'grammar',sorted(want),'code',sorted(got)); bad+=1
print('productions in the grammar:',len(v.order),' numbers written in the code:',sum(numbers.values()),' problems:',bad)
