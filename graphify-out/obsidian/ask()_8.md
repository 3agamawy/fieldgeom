---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 82"
location: "L435"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_82
---

# ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:435](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:435)

```text
// The first run, kAgain false, takes `count` points. The second takes those on the list, from
// `from` on.
// kPatches: with the code for freeform faces. Solids without any go a good deal faster without it.
template <bool kAlone, bool kAgain, bool kPatches>
__global__ void ask(Solids solids, const double* points, Answer* out, Again again, unsigned from,
                    unsigned count) {
  const unsigned k = blockIdx.x * blockDim.x + threadIdx.x;
  if (k >= count) {
    return;
  }
  const unsigned i = kAgain ? again.list[from + k] : k;
  const double* p = points + 3 * i;
  Answer a;
  if constexpr (kAlone) {
    const Placed one = only(solids);
    a = brep::brick::lookup<kAgain, kPatches>(&one, 1, p[0], p[1], p[2]);
  } else {
    a = brep::brick::lookup<kAgain, kPatches>(solids.list, solids.count, p[0], p[1], p[2]);
  }
  out[i] = a;
  if (!kAgain && (kAlone ? may_look_again(solids.alone, a) : a.state == brep::brick::kAskReference)) {
    again.add(i);
  }
}
```
<!-- context:end -->

## Connections
- [[dot-add()_19]] - `calls` [INFERRED]
- [[Again]] - `references` [EXTRACTED]
- [[Answer_13]] - `references` [EXTRACTED]
- [[Solids]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[may_look_again()]] - `calls` [INFERRED]
- [[only()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_82