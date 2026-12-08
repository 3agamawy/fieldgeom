---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L651"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# all_steps()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:651](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:651)

```cpp
inline constexpr std::uint32_t kMostActive = 64;  // with more steps they are all done
FG_HOT Active all_steps(const View& v) {
  return {v.count >= kMostActive ? ~std::uint64_t{0} : (std::uint64_t{1} << v.count) - 1U, 0U};
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[map_cell()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[run()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163