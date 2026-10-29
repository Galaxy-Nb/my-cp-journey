#!/usr/bin/env bash
# 1) Pastes EACH snippet alone under the template and compiles it (with its "Requires:" deps).
# 2) Pastes ALL snippets together under the template (proves they never clash) + runs stress tests.
# 3) Checks fast I/O on real input.
# Usage: bash tools/run_tests.sh
set -euo pipefail
cd "$(dirname "$0")/.."
OUT="${TMPDIR:-/tmp}/cp_library_test"
mkdir -p "$OUT"
CXX="${CXX:-g++}"
FLAGS="-std=c++17 -O2 -Wall -Wextra -Wshadow"

PRE="$OUT/preamble.cpp"
sed '/^\/\/ =* PASTE LIBRARY/q' 00_setup/template/template.cpp > "$PRE"

# Dependency order: a snippet only uses snippets listed before it.
ORDER=(
  00_setup/fast_io/fast_io.cpp
  01_basics/binary_search/binary_search.cpp
  01_basics/ternary_search/ternary_search.cpp
  01_basics/prefix_sums/prefix_sums.cpp
  01_basics/two_pointers/two_pointers.cpp
  01_basics/coordinate_compression/coordinate_compression.cpp
  01_basics/merge_sort/merge_sort.cpp
  01_basics/bit_manipulation/bit_manipulation.cpp
  02_data_structures/monotonic_stack_queue/monotonic_stack_queue.cpp
  02_data_structures/dsu/dsu.cpp
  02_data_structures/dsu_rollback/dsu_rollback.cpp
  02_data_structures/fenwick/fenwick.cpp
  02_data_structures/sparse_table/sparse_table.cpp
  02_data_structures/segment_tree/segment_tree.cpp
  02_data_structures/lazy_segment_tree/lazy_segment_tree.cpp
  02_data_structures/persistent_segment_tree/persistent_segment_tree.cpp
  02_data_structures/li_chao_tree/li_chao_tree.cpp
  02_data_structures/ordered_set/ordered_set.cpp
  02_data_structures/trie/trie.cpp
  02_data_structures/binary_trie/binary_trie.cpp
  02_data_structures/treap/treap.cpp
  02_data_structures/mo_algorithm/mo_algorithm.cpp
  03_trees/euler_tour/euler_tour.cpp
  03_trees/lca/lca.cpp
  03_trees/hld/hld.cpp
  03_trees/centroid_decomposition/centroid_decomposition.cpp
  03_trees/dsu_on_tree/dsu_on_tree.cpp
  03_trees/link_cut_tree/link_cut_tree.cpp
  03_trees/rerooting/rerooting.cpp
  04_graphs/bfs_dfs/bfs_dfs.cpp
  04_graphs/dijkstra/dijkstra.cpp
  04_graphs/bellman_ford/bellman_ford.cpp
  04_graphs/floyd_warshall/floyd_warshall.cpp
  04_graphs/topological_sort/topological_sort.cpp
  04_graphs/scc/scc.cpp
  04_graphs/bridges_articulation/bridges_articulation.cpp
  04_graphs/mst/mst.cpp
  04_graphs/dinic/dinic.cpp
  04_graphs/min_cost_flow/min_cost_flow.cpp
  04_graphs/hopcroft_karp/hopcroft_karp.cpp
  04_graphs/two_sat/two_sat.cpp
  04_graphs/euler_path/euler_path.cpp
  05_math/modint/modint.cpp
  05_math/combinatorics/combinatorics.cpp
  05_math/number_theory/number_theory.cpp
  05_math/sieve/sieve.cpp
  05_math/miller_rabin_pollard/miller_rabin_pollard.cpp
  05_math/matrix/matrix.cpp
  05_math/fft_ntt/fft_ntt.cpp
  05_math/xor_basis/xor_basis.cpp
  05_math/gaussian_elimination/gaussian_elimination.cpp
  05_math/fwht/fwht.cpp
  06_strings/string_hashing/string_hashing.cpp
  06_strings/prefix_function/prefix_function.cpp
  06_strings/z_function/z_function.cpp
  06_strings/manacher/manacher.cpp
  06_strings/aho_corasick/aho_corasick.cpp
  06_strings/suffix_array/suffix_array.cpp
  06_strings/suffix_automaton/suffix_automaton.cpp
  06_strings/palindromic_tree/palindromic_tree.cpp
  07_dp/lis/lis.cpp
  07_dp/knapsack/knapsack.cpp
  07_dp/digit_dp/digit_dp.cpp
  07_dp/bitmask_dp/bitmask_dp.cpp
  07_dp/sos_dp/sos_dp.cpp
  07_dp/dp_optimizations/dp_optimizations.cpp
  08_geometry/point/point.cpp
  08_geometry/convex_hull/convex_hull.cpp
)

declare -A DEPS=(
  [04_graphs/mst/mst.cpp]="02_data_structures/dsu/dsu.cpp"
  [04_graphs/two_sat/two_sat.cpp]="04_graphs/scc/scc.cpp"
  [05_math/combinatorics/combinatorics.cpp]="05_math/modint/modint.cpp"
  [05_math/fft_ntt/fft_ntt.cpp]="05_math/modint/modint.cpp"
  [06_strings/suffix_array/suffix_array.cpp]="02_data_structures/sparse_table/sparse_table.cpp"
  [08_geometry/convex_hull/convex_hull.cpp]="08_geometry/point/point.cpp"
)

echo "== 1. every snippet alone (+ its Requires) =="
fail=0
for f in "${ORDER[@]}"; do
  { cat "$PRE"; for d in ${DEPS[$f]:-}; do cat "$d"; done; cat "$f"; echo "int main() { return 0; }"; } > "$OUT/one.cpp"
  if ! $CXX $FLAGS -fsyntax-only "$OUT/one.cpp" 2> "$OUT/err.txt"; then echo "FAILED: $f"; head -5 "$OUT/err.txt"; fail=1; fi
  if grep -q "warning" "$OUT/err.txt"; then echo "WARNING in $f"; grep warning "$OUT/err.txt" | head -3; fi
done
[ $fail -eq 0 ] && echo "all ${#ORDER[@]} snippets compile on their own"

echo "== 2. all snippets pasted together + stress tests =="
{ cat "$PRE"; for f in "${ORDER[@]}"; do cat "$f"; done; cat tests/stress_tests.cpp; } > "$OUT/all.cpp"
$CXX $FLAGS -fsanitize=address,undefined -g "$OUT/all.cpp" -o "$OUT/all"
"$OUT/all"

echo "== 3. fast I/O round trip =="
cat > "$OUT/fio_main.cpp" <<'EOF'
int main() {
    int n; fio::read(n);
    long long sum = 0;
    for (int i = 0; i < n; i++) { long long x; fio::read(x); sum += x; }
    std::string s; double d = 0; char c = 0;
    fio::read(s, d, c);
    fio::float_precision = 3;
    fio::println(sum, s, d, c);
    fio::println(std::vector<int>{1, 2, 3});
    fio::println((__int128)-170141183460469231LL * 1000);
}
EOF
{ cat "$PRE" 00_setup/fast_io/fast_io.cpp "$OUT/fio_main.cpp"; } > "$OUT/fio.cpp"
$CXX $FLAGS "$OUT/fio.cpp" -o "$OUT/fio"
got=$(printf '3\n-5 10 7\nhello 2.5 z\n' | "$OUT/fio")
expected=$'12 hello 2.500 z\n1 2 3\n-170141183460469231000'
if [ "$got" == "$expected" ]; then echo "fast I/O OK"; else echo "fast I/O MISMATCH:"; echo "$got"; exit 1; fi

echo "== 4. template + STL reference run =="
$CXX $FLAGS 00_setup/template/template.cpp -o "$OUT/tmpl" && printf '1\n3\n1 2 3\n' | "$OUT/tmpl"
$CXX $FLAGS 00_setup/stl/stl_reference.cpp -o "$OUT/stl" && "$OUT/stl" > /dev/null && echo "stl_reference runs"


echo "== 5. worked examples in the guides =="
python3 tools/check_examples.py "$OUT/examples"
