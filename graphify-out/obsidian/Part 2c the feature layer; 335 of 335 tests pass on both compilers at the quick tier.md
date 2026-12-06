---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Community 123"
location: "L177"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_123
---

# Part 2c: the feature layer; 335 of 335 tests pass on both compilers at the quick tier

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]]
> **Part 2c: the feature layer**
>
> Date: 2026-12-05. Measured on the same machine, MSVC and clang-cl. 335 of 335 tests pass on both
> compilers at the quick tier. Of the new tests only the outside check grows with the tier, and it
> was also run at the full tier. The decisions are `DECISIONS.md`, L1 to L15.
>
> **What exists**
>
> - **Features** (`include/fieldgeom/graph/feature.h`): a record that says what a piece of the graph
>   is. It has a kind from a fixed catalogue of 27 (hole, counterbored hole, pocket, slot, boss, rib,
>   fillet, chamfer, patterns, and so on), the nodes that make it, named faces ("wall", "floor",
>   "entry"), the faces of other features it was placed on, relations and a note. **Datums** are
>   named points, axes, planes and frames. Both are stored in the shape file. The example
>   `tests/data/shape/block_with_hole_feature.shape.json` is 968 bytes.
> - **Commands and undo** (`graph/history.h`): eleven commands, applied all or none, and a history
>   with undo and redo.
> - **A state for every feature** (`feature/check.h`): ok, changed, broken, not checked, waiting or
>   missing, worked out from the field after every edit, with what failed, where, and what to do.
> - **Coverage**: every surface of a shape is either in a feature or listed as unrecognised.
> - **`fg features <file>`** prints all of it, and **`--set name=value`** on `features` and `probe`
>   tries an edit of a parameter without writing the file. `fg probe` names the feature and the face
>   name of the nearest surface. `fg features` on the example takes 0.7 s.
>
> **Pass criteria**
>
> | # | Criterion | Result |
> |---|---|---|
> | 25 | The hole test: the feature layer survives an edit | pass |
> | 26 | The hole that is too wide is noticed | pass |
> | 27 | Names and status: a reference is never silently moved | pass |
> | 28 | Coverage: every surface leads somewhere | pass |
> | 29 | Outside check: volumes agree with answers that are not mine | pass |
>
> **Criterion 25.** A 40 x 30 x 12 block minus a 10 mm hole, declared as the hole "H1". At 360 points
> on the wall the distance is at most 2.6e-15 mm, inside the bound of each answer (the 20 points on
> the x and y axes are exactly on the wall and are held to the bound alone; the others are placed
> with a sine and a cosine and are allowed 2e-15 mm more for that), and each answer leads to H1 and
> its face "wall". On
> the axis the distance is exactly 5. After the command that sets the diameter to 20, the wall is at
> radius 10 (at most 5.3e-15 mm off), the feature and its face names are unchanged, the state is ok,
> and the old wall is 5 mm from the surface. Of 20,000 seeded points, 17,300 are far from the hole
> (decided from the sizes, not from the answers), and none of them differs in any bit between the
> two versions. Undo gives the first file back byte for byte, and redo the second.
>
> **Criterion 26.** With the diameter set to 35 in the 30 mm wide block, H1 reports **changed**: "its
> face "wall" no longer goes all the way round: it is open on 24 of 72 sides, so it breaks out of
> the part", on "face 0 of cylinder #2 "drill"", with the remedy "Make it smaller or move it into the
> part, or declare it as what it has become." The same holds at 30.5, 31, 39 and 45 mm. At 60 mm
> nothing of the block is left and the state is **broken**. A drill shortened so that it ends inside
> the block reports changed as well: its two ends are declared openings and are closed.
>
> **Criterion 27.** On a plate with two holes and a note that refers to three faces: suppressing the
> maker of the second hole gives **waiting**, deleting it gives **missing**, and in both cases the
> reference to its wall says so and does not move to the other hole. A name that does not exist is
> **not found**. H1 was then rebuilt as a counterbored hole from four new nodes in one history entry:
> "wall" still resolves, now to the new drill, the state is ok, and the field at the new wall, the
> seat and the counterbore wall leads to those face names. One undo takes the whole rebuild back.
> Every reference was counted after every step: 16 resolved, 14 by name, 1 waiting, 1 missing, 0 not
> found, **0 by a guess**. The resolver has no code that could guess.
>
>
> *… 79 more lines in the source.*

Open in VS Code: [docs/reports/P2.md:177](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:177)
<!-- context:end -->

## Connections
- [[Criterion 25 passes on the wall at most 2.6e-15 mm before and 5.3e-15 mm after the edit, 17,300 far points with 0 differing in any bit, undo gives the first file back byte for byte]] - `references` [EXTRACTED]
- [[Criterion 26 passes the 35 mm hole reports changed (open on 24 of 72 sides) with where and remedy; 60 mm reports broken]] - `references` [EXTRACTED]
- [[Criterion 27 passes waiting, missing and not found as stated; wall still resolves after the rebuild as a counterbored hole; 16 references, 0 by a guess]] - `references` [EXTRACTED]
- [[Criterion 28 passes on eight models every face is in a feature or unrecognised, none in both and none in neither]] - `references` [EXTRACTED]
- [[Criterion 29 passes thirteen SolidCraft parts at 1,000,000 points each, all within four standard errors, the worst 2.47]] - `references` [EXTRACTED]
- [[Part 2c is done a shape file says what its geometry is (features, named faces, datums), every feature has a state worked out from the field, edits are commands with undo; criteria 25 to 29 pass]] - `references` [EXTRACTED]
- [[Part 2c, the feature layer records over the graph that say what a piece of geometry is; field-native, no B-rep]] - `references` [EXTRACTED]
- [[Part 2c, weaker than asked and not built no recognition in imports, no JSON commands, no branches, datums are fixed numbers, the view page shows no features, the true box was not measured]] - `references` [EXTRACTED]
- [[Sign on two public cone-band STEP files (local) 102.881 mm3 against the known 102.625, 1.14 standard errors off, every answer certified]] - `references` [EXTRACTED]
- [[What exists after part 2c features and datums in the shape file, eleven commands with undo, a state for every feature, coverage, fg features and --set]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_123