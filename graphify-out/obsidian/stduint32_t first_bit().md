---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 211"
location: "L657"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# std::uint32_t first_bit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::std::uint32_t first_bit` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:657](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:657)

```cpp
// Every value changes by no more than the way from one point to another. So where one of two values
// is larger by more than twice the radius in the middle, it is larger everywhere in the ball. The
// gap is a little wider, so that both ends of it are, and leaving out the rest changes no bit.
FG_HOT std::uint32_t first_bit(std::uint64_t bits) {
#ifdef __CUDA_ARCH__
  return static_cast<std::uint32_t>(__ffsll(static_cast<long long>(bits))) - 1U;
#else
  return static_cast<std::uint32_t>(std::countr_zero(bits));
#endif
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[uint64_t_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211