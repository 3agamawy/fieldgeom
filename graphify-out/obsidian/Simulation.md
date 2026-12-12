---
source_file: "include/fieldgeom/api/simulate.h"
type: "code"
community: "Community 388"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_388
---

# Simulation

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Simulation` · in [[apisimulate.h]] · [include/fieldgeom/api/simulate.h:33](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/simulate.h:33)

```cpp
struct Simulation {
  // A design is held by its formula, an import by its faces. May be null.
  std::shared_ptr<const Scene> part;
  // The fixture, and whatever else stands there. It is the same for all versions of the part. A
  // design here is held by its faces, so it needs them (Scene::exact).
  std::vector<PlacedScene> around;
  std::shared_ptr<const Motions> motions;
  // Versions of a designed part: values for these parameters, one row after the other. With no
  // names the part is taken as it is.
  std::vector<std::string> sizes;
  std::vector<double> values;
  // A clearance below -tolerance counts as cutting in.
  float tolerance = 0.01F;
  // Holds a design by its faces, for one version only. They take up to a second to work out, but
  // nothing is unsure, and for very many motions around a design of many shapes it is quicker.
  bool by_faces = false;
};
```
<!-- context:end -->

## Connections
- [[dot-run()_1]] - `references` [EXTRACTED]
- [[dot-simulate()_1]] - `references` [EXTRACTED]
- [[Enginesimulate()]] - `references` [EXTRACTED]
- [[Motions]] - `references` [EXTRACTED]
- [[PlacedScene]] - `references` [EXTRACTED]
- [[Scene_29]] - `references` [EXTRACTED]
- [[SimulateJobImpl]] - `references` [EXTRACTED]
- [[apisimulate.h]] - `contains` [EXTRACTED]
- [[around_2]] - `defines` [EXTRACTED]
- [[by_faces]] - `defines` [EXTRACTED]
- [[make_version()]] - `references` [EXTRACTED]
- [[motions_3]] - `defines` [EXTRACTED]
- [[part_17]] - `defines` [EXTRACTED]
- [[shared_ptr_43]] - `references` [EXTRACTED]
- [[sizes_1]] - `defines` [EXTRACTED]
- [[string_105]] - `references` [EXTRACTED]
- [[tolerance_8]] - `defines` [EXTRACTED]
- [[values_1]] - `defines` [EXTRACTED]
- [[vector_121]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_388