#!/bin/bash
# builds the lab 7 parser (the fixed copy in lab7_parser) and the generated rdparser,
# and compares both with what the bison parser from lab 6 gave (tests/expected).
# correct program: same tree as bison (lab 7 writes the productions in another order, check_trees.py fixes that).
# wrong program: same exit code and the error at the same token.
dir=$(mktemp -d)
gcc -Wall -Wextra -std=gnu99 -o "$dir/ll1" lab7_parser/grammar.c lab7_parser/parse.c lab7_parser/main.c || exit 1
gcc -Wall -Wextra -std=gnu99 -o "$dir/rdparser" rdparser.c || exit 1
mkdir -p out
bad=0
for pif in tests/*_PIF.out; do
    name=$(basename "$pif" _PIF.out)
    ntok=$(( $(wc -l < "$pif") - 1 ))
    want_rc=$(cat "tests/expected/$name.rc")
    "$dir/ll1" lab7_parser/grammars/miniwall_grammar.txt -pif "$pif" "out/ll1_$name" > /dev/null 2> /dev/null
    rc1=$?
    "$dir/rdparser" "$pif" "out/rd_$name" > /dev/null 2> /dev/null
    rc2=$?
    for who in ll1 rdparser; do
        if [ $who = ll1 ]; then rc=$rc1; prefix="out/ll1_$name"; else rc=$rc2; prefix="out/rd_$name"; fi
        if [ "$rc" != "$want_rc" ]; then
            echo "$name, $who: exit code $rc, bison gave $want_rc"
            bad=1
        elif [ "$rc" = 0 ]; then
            if [ $who = ll1 ]; then
                same=$(python3 check_trees.py productions.txt "${prefix}_productions.out" "tests/expected/${name}_productions.out")
            elif cmp -s "${prefix}_productions.out" "tests/expected/${name}_productions.out"; then
                same=same
            else
                same=different
            fi
            echo "$name, $who: $same tree as bison"
            [ "$same" = same ] || bad=1
        else
            want=$(grep -o 'PIF token [0-9]*' "tests/expected/${name}_errors.out" | grep -o '[0-9]*$')
            if [ $who = ll1 ]; then
                got=$(grep -o 'at token [0-9]*' "${prefix}_errors.out" | grep -o '[0-9]*$')
                # lab 7 says "the end of the input", bison counts the last token it read
                if grep -q 'end of the input' "${prefix}_errors.out"; then got=$ntok; fi
            else
                got=$(grep -o 'PIF token [0-9]*' "${prefix}_errors.out" | grep -o '[0-9]*$')
            fi
            if [ "$got" = "$want" ]; then
                echo "$name, $who: syntax error at the same token as bison ($got)"
            else
                echo "$name, $who: error at token '$got', bison at '$want'"
                bad=1
            fi
        fi
    done
done
rm -rf "$dir"
exit $bad
