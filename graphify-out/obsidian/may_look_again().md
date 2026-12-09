---
source_file: "include/fieldgeom/brep/brick_fine.h"
type: "code"
community: "Community 223"
location: "L82"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_223
---

# may_look_again()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_fine.h]] · [include/fieldgeom/brep/brick_fine.h:82](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_fine.h:82)

```cpp
// Is it one of those points?
FG_HD bool may_look_again(const View& view, const Answer& a) {
  return a.state == kAskReference && a.face == kTrimUnsure && view.fine != nullptr;
}
```
<!-- context:end -->

## Connections
- [[Answer_5]] - `references` [EXTRACTED]
- [[FG_HD_3]] - `references` [EXTRACTED]
- [[TEST()_28]] - `calls` [INFERRED]
- [[View_11]] - `references` [EXTRACTED]
- [[ask()_5]] - `calls` [INFERRED]
- [[brick_fine.h]] - `contains` [EXTRACTED]
- [[lookup()]] - `calls` [INFERRED]
- [[score_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_223