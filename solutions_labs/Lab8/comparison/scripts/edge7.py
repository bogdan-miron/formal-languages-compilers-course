import subprocess,os,sys
H=os.environ['HOME']; LL1=sys.argv[1]; GR=H+'/l8build/ll1_orig/grammars/miniwall_grammar.txt'
def both(name,text,raw=False):
    open('/tmp/e7.pif','wb').write(text if raw else text.encode())
    out=[]
    for cmd,cwd in (([H+'/l6build/parser','-pif','/tmp/e7.pif','/tmp/e7_b'],H+'/l6build'),([LL1,GR,'-pif','/tmp/e7.pif','/tmp/e7_l'],'/tmp')):
        r=subprocess.run(cmd,capture_output=True,text=True,cwd=cwd)
        out.append((r.returncode,(r.stderr.strip() or r.stdout.strip()).replace('/tmp/e7.pif','F')[:80]))
    print('%-20s %s | bison %s | ll1 %s'%(name,'SAME rc' if out[0][0]==out[1][0] else 'RC DIFFERS',out[0],out[1]))
H1='token  code  ST position\n'
both('header only',H1)
both('crlf',H1.replace('\n','\r\n')+'x  0  -\r\n=  31  -\r\n5  1  -\r\n')
both('no final newline',H1+'x  0  -\n=  31  -\n5  1  -')
both('blank line',H1+'x  0  -\n\n=  31  -\n5  1  -\n')
both('code 99',H1+'x  0  -\n=  31  -\n5  99  -\n')
both('code -1',H1+'x  0  -\n=  31  -\n5  -1  -\n')
both('code text',H1+'x  0  -\n=  abc  -\n')
both('one field',H1+'x\n')
both('only code',H1+'0  -\n')
both('long string token',H1+'x  0  -\n=  31  -\n"'+'a'*3000+'"  2  -\n')
both('string with spaces',H1+'x  0  -\n=  31  -\n"a b  c"  2  -\n')
both('empty file','')
both('binary junk',bytes(range(256)),True)
both('extra tokens',H1+'x  0  -\n=  31  -\n5  1  -\n5  1  -\n')
both('eof in rule',H1+'rule  24  -\nr  0  -\n')
both('unexpected end',H1+'if  15  -\n1  1  -\nthen  27  -\n')
