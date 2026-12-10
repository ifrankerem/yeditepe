#!/usr/bin/env bash
# Usage: ./grade.sh ex00        grade one exercise (prefix is enough)
#        ./grade.sh ex00 gdb    build with debug info and open it in gdb instead of grading
#        ./grade.sh all         grade every exercise, in order
#        ./grade.sh lab1        grade one official lab (official_labs/lab1, lab2, lab3)
cd "$(dirname "$0")" || exit 1
ulimit -c 0   # no vgcore.* / core dump files when a test crashes

EXERCISES=(
    ex00_sum_list
    ex01_nth_from_end
    ex02_delete_all
    ex03_stack
    ex04_balanced
    ex05_circular_queue
    ex06_merge_sorted
    ex07_dlist
    official_labs/lab1/ex08_insert_after_max
    official_labs/lab1/ex09_remove_not_in
    official_labs/lab1/ex10_new_minimums
    ex11_stack_reverse
    ex12_queue_move_to_front
    ex13_reverse_queue
    ex14_queue_remove_all
    official_labs/lab2/ex15_sorted_insert
    official_labs/lab2/ex16_count_unique
    official_labs/lab2/ex17_stack_palindrome
    ex18_queue_rotate
    ex19_interleave
    ex20_reverse_first_k
    ex21_circular_list_queue
    ex22_same_halves
    ex28_queue_insert_sorted
    ex29_remove_every_kth
    ex30_queue_palindrome
    ex31_ticket_time
    ex32_find_winner
    ex33_lunch_line
    ex34_binary_numbers
    ex35_senate
    official_labs/lab3/ex36_queue_union
    official_labs/lab3/ex37_fill_gaps
    ex23_graph_degree
    ex24_graph_bfs
    ex25_graph_dfs
    ex26_graph_components
    ex27_topo_sort
    ex38_count_paths
    ex39_count_at_level
    ex40_max_width
    ex41_is_complete
    ex42_same_tree
    ex43_symmetric
    ex44_one_child
    ex45_kth_smallest
    ex46_count_in_range
    ex47_delete_node
    ex48_is_avl
    ex49_rotate
    ex50_avl_insert
)
FORBIDDEN='#include *<(stack|queue|list|forward_list|vector|deque|array|algorithm|set|map)>'

# An entry is a name (files in subjects/, rendu/, tests/ here) or official_labs/labN/name
# (the same three folders inside that lab).
grade() {
    local ex=${1##*/} dir=.
    [[ $1 == */* ]] && dir=${1%/*}
    local src="$dir/rendu/$ex.cpp" forbidden=$FORBIDDEN
    [ "$ex" = ex10_new_minimums ] && forbidden=${FORBIDDEN/|vector/}   # this one returns a vector
    if [ ! -f "$src" ]; then
        echo "$ex: KO (missing $src)"; return 1
    fi
    if grep -nE "$forbidden" "$src"; then
        echo "$ex: KO (forbidden include)"; return 1
    fi
    case $ex in ex28_*|ex30_*)   # lab rule: public operations only
        if grep -nE 'frontPtr|backPtr' "$src"; then
            echo "$ex: KO (use only enqueue/dequeue/getFront/isEmpty, not frontPtr/backPtr)"; return 1
        fi ;;
    esac
    case $ex in ex3[1-5]_*)   # these must be solved with the given Queue
        if ! grep -q 'Queue<' "$src"; then
            echo "$ex: KO (solve it with Queue<...> from include/tqueue.h)"; return 1
        fi ;;
    esac
    case $ex in ex38_*)   # must be recursive: no Queue/Stack, and countPaths calls itself
        if grep -nE 'Queue|Stack' "$src"; then
            echo "$ex: KO (solve it with recursion, no Queue or Stack)"; return 1
        fi
        if [ "$(sed 's://.*::' "$src" | grep -o 'countPaths *(' | wc -l)" -lt 2 ]; then
            echo "$ex: KO (countPaths must call itself)"; return 1
        fi ;;
    esac
    local maxQueues=-1   # lab rule (3 November): no other container or pointer
    [ "$ex" = ex36_queue_union ] && maxQueues=1   # only the result queue
    [ "$ex" = ex37_fill_gaps ] && maxQueues=0     # only the given queue
    if [ "$maxQueues" -ge 0 ]; then
        local code
        code=$(sed 's://.*::' "$src")
        if grep -nE 'Stack|\[|\*|\bnew\b|frontPtr|backPtr' <<< "$code"; then
            echo "$ex: KO (no Stack, array, pointer, new, frontPtr/backPtr)"; return 1
        fi
        # count queue objects created inside functions (indented), not & parameters
        if [ "$(grep -cE '^\s+(static\s+)?Queue<[^>]*>\s+\w+\s*[;({=]' <<< "$code")" -gt "$maxQueues" ]; then
            echo "$ex: KO (you may create at most $maxQueues Queue here)"; return 1
        fi
    fi
    if grep -nE '\bmain *\(' "$src"; then
        echo "$ex: KO (do not write main, the grader has its own)"; return 1
    fi

    local bin
    bin=$(mktemp)
    if ! g++ -std=c++17 -Wall -Wextra -Werror -g -O0 -I tests -o "$bin" "$dir/tests/$ex.cpp" 2> "$bin.log"; then
        echo "$ex: KO (compile error)"; head -20 "$bin.log"
        rm -f "$bin" "$bin.log"; return 1
    fi
    if [ "$2" = gdb ]; then
        gdb -q -x tests/gdbinit "$bin"; rm -f "$bin" "$bin.log"; return 0
    fi

    local run=()
    command -v valgrind > /dev/null && run=(valgrind -q --leak-check=full --errors-for-leak-kinds=definite,indirect --error-exitcode=42)
    timeout 10 "${run[@]}" "$bin"
    local rc=$?
    rm -f "$bin" "$bin.log"
    case $rc in
        0)   echo "$ex: OK"; return 0 ;;
        124) echo "$ex: KO (timeout: infinite loop?)" ;;
        42)  echo "$ex: KO (memory error or leak, see valgrind output above)" ;;
        1)   echo "$ex: KO" ;;  # the test printed what failed above
        *)   echo "$ex: KO (crashed, exit code $rc)" ;;
    esac
    return 1
}

if [ "$1" = "all" ] || [[ $1 == lab[0-9]* ]]; then
    passed=0 total=0
    for ex in "${EXERCISES[@]}"; do
        [ "$1" != all ] && [[ $ex != official_labs/$1/* ]] && continue
        total=$((total + 1))
        grade "$ex" && passed=$((passed + 1))
    done
    echo "----"
    echo "Score: $passed / $total"
    exit 0
fi

for ex in "${EXERCISES[@]}"; do
    if [ -n "$1" ] && [[ ${ex##*/} == "$1"* ]]; then
        grade "$ex" "$2"; exit $?
    fi
done
echo "usage: ./grade.sh <exercise|all|lab1|lab2|lab3> [gdb]   e.g. ./grade.sh ex00 gdb"
printf '  %s\n' "${EXERCISES[@]}"
exit 2
