---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 185"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# cell()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_math.h]] · [src/brep/patch_math.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:30)

```cpp
// The stretch between two cuts that holds t, and where in it t is, from 0 to 1.
inline std::size_t cell(const std::vector<double>& cuts, double t, double& in) {
  const auto at = std::upper_bound(cuts.begin() + 1, cuts.end() - 1, t);
  const auto i = static_cast<std::size_t>(at - cuts.begin()) - 1;
  in = std::clamp((t - cuts[i]) / (cuts[i + 1] - cuts[i]), 0.0, 1.0);
  return i;
}
```
<!-- context:end -->

## Connections
- [[patch_math.h]] - `contains` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]
- [[vector_44]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185