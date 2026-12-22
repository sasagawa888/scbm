#!/bin/sh
# Exercise math without importing stdlib.
set -eu
cd "$(dirname "$0")/.."
export SCBM_HOME="$PWD"
result=$(./scbm -r <<'PL'
use_module(math).
injection([a:1,b:2,c:3],[1,2,3],_),write(injection_ok),nl.
findall(ok,injection([a:1,a:2,c:3],[1,2,3],_),[]),write(duplicate_rejected),nl.
topology([[],[a]],[a]),write(topology_ok),nl.
findall(ok,topology([[],[a],[b],[a,b,c]],[a,b,c]),[]),write(missing_union_rejected),nl.
powerset([a,b],[[],[b],[a],[a,b]]),!,write(powerset_ok),nl.
findall(P,permutation([a,b],P),[[a,b],[b,a]]),write(permutation_ok),nl.
union([a,b],[b,c],[a,b,c]),intersection([a,b],[b,c],[b]),difference([a,b],[b,c],[a]),write(sets_ok),nl.
findall(X,perm_expt([2,3,1],2,X),[[3,1,2]]),perm_expt([2,3,1],3,[1,2,3]),[1,2,3] isq [2,3,1]^0,write(power_pass),nl.
findall(X,map_set([a:1,b:2],[1,2],X),[[a,b]]),[b] ism set([a:1,b:2],[2]),map_set([a:1,a:2],[1,2],[a]),map_set([a:1],[],[]),write(image_pass),nl.
surjection([a:1,b:2],[1,2],[a,b]),findall(ok,surjection([a:1,b:2],[1,2],[a]),[]),write(onto_pass),nl.
map_prod([a:1,b:2,c:3],[2:1,3:2,1:3],[b:1,c:2,a:3]),[b:x] ism [a:1,b:2]*[2:x],write(product_pass),nl.
list_map([a,b],[a:1,b:2]),map_list([a:1,b:2],[a,b]),perm_inv([2,3,1],[3,1,2]),perm_div([2,3,1],[2,3,1],[1,2,3]),write(list_pass),nl.
findall(ok,topology([[],[1],[1,2]],[1]),[]),topology([[],[1],[1,2]],[1,2]),topology_space([1,2],[[],[2],[1],[1,2]]),write(topology_pass),nl.
halt.
PL
)
for marker in injection_ok duplicate_rejected topology_ok missing_union_rejected powerset_ok permutation_ok sets_ok power_pass image_pass onto_pass product_pass list_pass topology_pass; do
    printf '%s\n' "$result" | grep -q "$marker" || {
        printf '%s\n' "$result"
        exit 1
    }
done
echo 'Standalone math regression test passed'
