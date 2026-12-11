---
source_file: "include/fieldgeom/api/simulate.h"
type: "code"
community: "Community 194"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_194
---

# SimulationResult

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SimulationResult` · in [[apisimulate.h]] · [include/fieldgeom/api/simulate.h:60](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/simulate.h:60)

```cpp
struct SimulationResult {
  std::uint32_t versions = 0;
  std::uint32_t runs = 0;
  // All motions of the first version, then those of the next.
  std::vector<MotionScore> scores;
  // One for each version. Not empty: it cannot be built, and this is why. Its scores then say that
  // nothing is known: at_least is -brick::kFar and every pose is unsure.
  std::vector<std::string> problems;

  std::string device;        // empty: the processor did it
  std::string why;           // and why
  int devices = 0;           // graphics cards that shared the work
  std::size_t solids = 0;    // in `around`, and the part if it is held by its faces
  std::size_t prepared = 0;  // of those, the ones that were not ready from the last call
  bool copied = false;       // the motions had to go to the card
  double preparing = 0.0;    // seconds for the solids
  double building = 0.0;     // for the versions
  double scoring = 0.0;      // for the motions
};
```
<!-- context:end -->

## Connections
- [[dot-prepare()]] - `references` [EXTRACTED]
- [[dot-run()_1]] - `references` [EXTRACTED]
- [[dot-simulate()_1]] - `references` [EXTRACTED]
- [[MotionScore]] - `references` [EXTRACTED]
- [[SimulateJobImpl]] - `references` [EXTRACTED]
- [[SimulateJobresult()]] - `references` [EXTRACTED]
- [[apisimulate.h]] - `contains` [EXTRACTED]
- [[building_1]] - `defines` [EXTRACTED]
- [[copied]] - `defines` [EXTRACTED]
- [[device_1]] - `defines` [EXTRACTED]
- [[devices]] - `defines` [EXTRACTED]
- [[prepared]] - `defines` [EXTRACTED]
- [[preparing_1]] - `defines` [EXTRACTED]
- [[problems]] - `defines` [EXTRACTED]
- [[runs_2]] - `defines` [EXTRACTED]
- [[scores_1]] - `defines` [EXTRACTED]
- [[scoring]] - `defines` [EXTRACTED]
- [[size_t_18]] - `references` [EXTRACTED]
- [[solids_5]] - `defines` [EXTRACTED]
- [[string_38]] - `references` [EXTRACTED]
- [[uint32_t_29]] - `references` [EXTRACTED]
- [[vector_43]] - `references` [EXTRACTED]
- [[versions]] - `defines` [EXTRACTED]
- [[why_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_194