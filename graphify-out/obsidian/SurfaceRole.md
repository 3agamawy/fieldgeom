---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 100"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_100
---

# SurfaceRole

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::SurfaceRole` · in [[patch_id.h]] · [include/fieldgeom/core/patch_id.h:29](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h:29)

```cpp
enum class SurfaceRole : std::uint8_t {
  None = 0,
  // In answers today.
  ImportedFace = 1,   // a face of an imported solid (a STEP face), in one occurrence
  PrimitiveFace = 2,  // a face of a shape designed here: a box has six, a cylinder three
  // Reserved for the feature layer (step 2c): a named face of a design feature, op_id the feature.
  // The evaluator never gives it out: it does not read features.
  FeatureFace = 3,
  // Reserved for Phase 2: a surface that a tool move cut.
  SweptCut = 16,
  // Reserved for the zones of a tool assembly (step #13).
  CuttingFlute = 17,
  NonCenterCore = 18,
  NeckRelief = 19,
  Shank = 20,
  HolderTaper = 21,
  // Reserved for M7: a blend between two faces.
  Blend = 32,
};
```
<!-- context:end -->

## Connections
- [[dot-PatchId()]] - `references` [EXTRACTED]
- [[dot-role()_1]] - `references` [EXTRACTED]
- [[Blend]] - `case_of` [EXTRACTED]
- [[CuttingFlute]] - `case_of` [EXTRACTED]
- [[FeatureFace]] - `case_of` [EXTRACTED]
- [[HolderTaper]] - `case_of` [EXTRACTED]
- [[ImportedFace]] - `case_of` [EXTRACTED]
- [[NeckRelief]] - `case_of` [EXTRACTED]
- [[NonCenterCore]] - `case_of` [EXTRACTED]
- [[None_1]] - `case_of` [EXTRACTED]
- [[Pinned]] - `references` [EXTRACTED]
- [[PrimitiveFace]] - `case_of` [EXTRACTED]
- [[Shank]] - `case_of` [EXTRACTED]
- [[Stage]] - `references` [EXTRACTED]
- [[Stockzone_of()]] - `references` [EXTRACTED]
- [[SweptCut]] - `case_of` [EXTRACTED]
- [[patch_id.h]] - `contains` [EXTRACTED]
- [[role_name()]] - `references` [EXTRACTED]
- [[with_stage()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_100