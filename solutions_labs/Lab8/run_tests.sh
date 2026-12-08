#!/bin/bash
# builds rdparser and compares it with the bison parser from lab 6.
# tests/expected has what the bison parser gave for each PIF in tests/.
# for a correct program the productions file must be the same, byte for byte.
# for a wrong program the exit code and the number of the token with the error must be the same.
gcc -Wall -Wextra -std=gnu99 -o rdparser rdparser.c || exit 1
mkdir -p out
bad=0
for pif in tests/*_PIF.out; do
    name=$(basename "$pif" _PIF.out)
    ./rdparser "$pif" "out/$name" > /dev/null 2> /dev/null
    rc=$?
    want_rc=$(cat "tests/expected/$name.rc")
    if [ "$rc" != "$want_rc" ]; then
        echo "$name: exit code $rc, bison gave $want_rc"
        bad=1
    elif [ "$rc" = 0 ]; then
        if cmp -s "out/${name}_productions.out" "tests/expected/${name}_productions.out"; then
            echo "$name: same string of productions as bison"
        else
            echo "$name: DIFFERENT string of productions"
            bad=1
        fi
    else
        got=$(grep -o 'PIF token [0-9]*' "out/${name}_errors.out")
        want=$(grep -o 'PIF token [0-9]*' "tests/expected/${name}_errors.out")
        if [ "$got" = "$want" ]; then
            echo "$name: syntax error at the same place as bison ($got)"
        else
            echo "$name: error at '$got', bison at '$want'"
            bad=1
        fi
    fi
done
exit $bad
