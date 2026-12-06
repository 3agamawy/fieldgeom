---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 176"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_176
---

# Found

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Found` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:159](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:159)

```cpp
// How a reference was resolved. There is no "nearest face" and no other guess: a name that is
// not found is reported as not found.
enum class Found : std::uint8_t {
  ByName,    // the feature has the face, and its node is in the graph
  Waiting,   // found, but the feature or the face's node is suppressed
  Missing,   // the feature names the face, and its node was deleted
  NotFound,  // no such feature, or it has no face of that role and number
};
```
<!-- context:end -->

## Connections
- [[ByName]] - `case_of` [EXTRACTED]
- [[Missing_2]] - `case_of` [EXTRACTED]
- [[NotFound]] - `case_of` [EXTRACTED]
- [[Resolved]] - `references` [EXTRACTED]
- [[Waiting_2]] - `case_of` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_176