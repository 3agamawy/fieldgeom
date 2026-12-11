---
source_file: "docs/specs/STEPS_1_TO_7.md"
type: "document"
community: "Community 143"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_143
---

# Steps #1 to #7 and the first part of #20: pass marks

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsSTEPS_1_TO_7|docs/specs/STEPS_1_TO_7.md]]
> **Steps #1 to #7 and the first part of #20: pass marks**
>
> The last steps of Phase 1 before GATE 1 ([[ROADMAP|ROADMAP.md]]; `DECISIONS.md`, U36 and
> U40). The owner gave the go for all of them on 2026-12-10, with the instruction to write the pass
> marks here before each step starts (`DECISIONS.md`, U42). Results: `reports/STEPS_1_TO_7.md`.
>
> Rules for every step:
>
> - The float64 reference on the processor comes first. An answer of the GPU must lie within its
>   stated bound of it.
> - The way the surface is formed is not altered (`DECISIONS.md`, U41). `src/mesh/surface.cpp`,
>   `apps/service` and `apps/web` change only as far as step #1 needs for the type of the record.
> - After each step the whole suite runs with MSVC and with clang-cl, and the format check runs.
>
> **#1. The provenance record**
>
> **What changes.** `PatchId` was three numbers in 16 bytes: `node` (64 bits), `face` (32) and
> `instance` (32). It becomes one record of 64 bits, the tuple
> `(surface_role, op_id, parent_a, parent_b)`, defined once in `include/fieldgeom/core/patch_id.h`.
>
> | Field | Bits | Largest value | For a face of today |
> |---|---|---|---|
> | `surface_role` | 63 to 56 (8) | 255 | what kind of surface it is, see below |
> | `op_id` | 55 to 36 (20) | 1,048,575 | the node that owns the surface (`node` before) |
> | `parent_a` | 35 to 18 (18) | 262,143 | the node's own face number (`face` before), up to 262,142. The largest value says that the answer names no face, as 4,294,967,295 did before |
> | `parent_b` | 17 to 0 (18) | 262,143 | the placement, an index into the program's instances (`instance` before) |
>
> All bits zero means "no surface". Read as one whole number, records sort by role, then `op_id`,
> then `parent_a`, then `parent_b`. In text and in JSON a record is 16 hexadecimal digits, because
> a JSON number cannot hold 64 bits in every reader.
>
> **Roles.** Values are fixed from now on. A value that is not listed is refused when read.
>
> | Value | Name | State |
> |---|---|---|
> | 0 | `None` | no surface |
> | 1 | `ImportedFace` | **in answers today:** a face of an imported STEP solid, in one occurrence |
> | 2 | `PrimitiveFace` | **in answers today:** a face of a shape designed here (box, cylinder and so on) |
> | 3 | `FeatureFace` | reserved for the feature layer of step 2c: a named face of a feature, `op_id` the feature. Not given out by the evaluator, which does not read features (step #6). A face of a feature is found from the leaf's record by name, as before |
> | 16 | `SweptCut` | reserved, Phase 2 |
> | 17 to 21 | `CuttingFlute`, `NonCenterCore`, `NeckRelief`, `Shank`, `HolderTaper` | reserved, the zones of a tool assembly (step #13) |
> | 32 | `Blend` | reserved, M7 |
>
> What the three numbers mean for a reserved role is fixed in that role's own step. The widths are
> fixed now.
>
> **The limits are new, and they are checked.** Before, a node id could be any 64-bit number and a
> face or an occurrence any 32-bit number. Now a shape whose surfaces cannot all be named is refused
> when it is compiled, with the diagnostic `identity.limit` that says which number is too large. It
> is never cut short silently. The largest use in the tests is 37,391 occurrences, a seventh of the
> limit.
>
> **Where the record is formed.** In one function, `compile::patch_of`, from the leaf and its face
> number. The reference, the GPU path, the formula path and the simulator all call it. On the GPU
> itself the identity stays the compact pair it was (`solid`, `face`, 8 bytes in `brick::Answer`):
> the device structures and the bricks are not changed, and the pair is turned into the record on
> the host.
>
> | # | Mark | Pass |
> |---|---|---|
>
> *… 83 more lines in the source.*

Open in VS Code: [docs/specs/STEPS_1_TO_7.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/STEPS_1_TO_7.md:1)
<!-- context:end -->

## Connections
- [[1. The provenance record]] - `contains` [EXTRACTED]
- [[2. Float32 and a part far from the origin]] - `contains` [EXTRACTED]
- [[20, first part. Shapes written in Python]] - `contains` [EXTRACTED]
- [[3. Directed rounding behind one trait, and a Linux build]] - `contains` [EXTRACTED]
- [[4. Primitives without a seam]] - `contains` [EXTRACTED]
- [[5. `.shape.json`, version 1, frozen]] - `contains` [EXTRACTED]
- [[6. The field apart from process data and motion]] - `contains` [EXTRACTED]
- [[7. Onboarding]] - `contains` [EXTRACTED]
- [[specsSTEPS_1_TO_7]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_143