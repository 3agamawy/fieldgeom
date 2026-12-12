---
source_file: "docs/specs/PHASE_1_5.md"
type: "document"
community: "Community 211"
location: "L236"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_211
---

# What was built otherwise than written here

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsPHASE_1_5|docs/specs/PHASE_1_5.md]] › Phase 1.5: pass marks for steps #8 to #12 and #23 to #27
> **What was built otherwise than written here**
>
> Written on 2026-12-11, after the ten steps were built. The marks above stand as they were written
> before each step. Where the build differs from the text above, this list says how, so that the
> review sees it. The results are in [[reportsPHASE_1_5|reports/PHASE_1_5.md]].
>
> - **#8, the bench.** It is a program of its own, `fg_surface_paths` (`bench/surface_paths.cpp`),
>   not a mode of `fg_bench`.
> - **#8, how a cell is cleared.** Not by a range over the cell. A cell is cleared when the field's
>   answer at its middle, with its bound, proves that no surface is in the cell: the distance there
>   is larger than half the cell's diagonal. It is a proof of the same kind, and the thin-plate
>   test of mark 97 holds it (`DECISIONS.md`, G69).
> - **#8, mark 96.** Plan A has a third label besides "certified" and "not proven": "open", where
>   the field gives no bound or the steps ran out (G70).
> - **#8, mark 99.** A cell where the field could not be pinned down is listed as open by the
>   cache. A certified ray hit in such a cell does not count against the mark, and the count of
>   them is reported.
> - **#8, mark 100 on an imported part.** After an edit of an imported part the refilled points
>   hold against the edited field, and the cells are those of a new cache, but the points are not
>   the bits of a new cache: the edited field reaches the same faces through another expression.
>   The mark names a design, where the bits are equal. The report gives both.
> - **#8, mark 100 on the GPU, since the pieces have ends.** A kept witness keeps the ends it was
>   given under the design before. The GPU's answers for the same place can differ in their last
>   digits from one design to the next, so on the GPU a kept end can differ from that of a new
>   cache: in the bench by at most 0.000021 mm at 84 points, in three of seven steps, against the
>   0.001 mm the GPU is allowed. The bench reports both counts: points that differ at all, and
>   points that differ by more than the allowance. On the processor the bits are equal, as the
>   mark says.
> - **#8, mark 143.** The bench draws the points both ways, by their pieces and as the round dots
>   of before, so that every picture gives both numbers.
> - **#8, mark 144.** Five parts and four cameras, not two parts and three views. A fourth count
>   was added: pixels where the cut should show and plan A shows the surface behind it.
> - **#8, where the piece of a witness on an edge lies.** Not written in the mark: a witness whose
>   point lies on an edge takes the face and the normal of one of the two faces, and only when its
>   point lies on that face (`DECISIONS.md`, G83). Mark 98 accepts either face for it.
> - **#9, what counts as shown.** A point of the part counts as shown only by a triangle of the scan
>   whose plane is within 60 degrees of the part's surface there (G72). The marks did not name a
>   rule.
> - **#10, where the creases are.** In `mesh/export.h` (`mesh::creases`), next to the mesh that
>   uses them, not in `query`.
> - **#10, where a curvature is answered.** On the surface, or within 0.001 mm of it.
> - **#11, the spacing.** A check takes the longest side of the part over 96 as its spacing when
>   none is given, and states it in its answer (G74). Reach along rays in a cone is in the code and
>   no mark measures it.
> - **#23, the kinds.** `hole`, `countersink`, `seat`, `boss`, `cone` and `round_wall`. A
>   counterbore is read as a recognized narrow hole and an unsupported wide wall. A drilled hole
>   with a conical point is unsupported, hole and point both.
> - **#23, mark 124.** No test part exists for a bore next to a rim and a ring of holes.
> - **#24, the fingerprint.** The fingerprint of the field graph changes with an edit and comes
>   back with an undo (mark 130). The code that `fg fingerprint` gives for an imported part is of
>   the part as the file gives it, and the answer says that edits are left out.

Open in VS Code: [docs/specs/PHASE_1_5.md:236](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/PHASE_1_5.md:236)
<!-- context:end -->

## Connections
- [[Phase 1.5 pass marks for steps 8 to 12 and 23 to 27]] - `contains` [EXTRACTED]
- [[creases()]] - `references` [INFERRED]

#graphify/document #graphify/EXTRACTED #community/Community_211