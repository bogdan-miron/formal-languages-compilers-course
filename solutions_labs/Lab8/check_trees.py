# compares the productions of the lab 7 parser with the ones of the bison parser.
# lab 7 writes them in the order of a leftmost derivation (a node comes before its children).
# bison writes them in the order of the reductions (a node comes after its children).
# so the lab 7 list is turned into the bison order and then the two lists are compared.
# usage: python3 check_trees.py productions.txt lab7_productions.out bison_productions.out
import sys

def read_numbers(path):
    text = open(path).read()
    # the numbers are in the block after the first empty line, the next block lists the productions
    return [int(x) for x in text.split("\n\n")[1].split()]

def read_arities(path):
    rules = []
    for line in open(path):
        line = line.strip()
        if line:
            num, rest = line.split(None, 1)
            left, right = rest.split("->")
            rules.append((left.strip(), right.split()))
    nonterminals = set(left for left, right in rules)
    return [sum(1 for s in right if s in nonterminals) for left, right in rules]

def to_bison_order(pre, arity):
    out = []
    stack = []
    for p in pre:
        stack.append([p, arity[p - 1]])
        while stack and stack[-1][1] == 0:
            done = stack.pop()
            out.append(done[0])
            if stack:
                stack[-1][1] -= 1
    if stack:
        return None
    return out

arity = read_arities(sys.argv[1])
lab7 = to_bison_order(read_numbers(sys.argv[2]), arity)
bison = read_numbers(sys.argv[3])
if lab7 == bison:
    print("same")
else:
    print("different")
    sys.exit(1)
