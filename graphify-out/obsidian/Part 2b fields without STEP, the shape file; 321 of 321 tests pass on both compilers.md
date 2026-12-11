---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Community 237"
location: "L120"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_237
---

# Part 2b: fields without STEP, the shape file; 321 of 321 tests pass on both compilers

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]]
> **Part 2b: fields without STEP, the shape file**
>
> Date: 2026-12-05. Measured on the same machine, MSVC and clang-cl, at the quick test tier (the
> shape tests do not grow with the tier). 321 of 321 tests pass on both compilers.
>
> **What exists**
>
> - **The shape file** (`include/fieldgeom/graph/shape.h`): the field graph as JSON in one fixed
>   form. Two examples are stored under `tests/data/shape/`: a 40 x 30 x 12 block with a 10 mm hole
>   (376 bytes, three nodes and one named parameter) and one node of every kind (1,187 bytes).
> - **Our own JSON reader** (`core/json_value`): strict, with the line and column of what it refuses.
> - **Loading** (`fg::api::Engine::load`): a shape file is loaded by the same call as a STEP file.
> - **`fg probe`** on a shape file names the node whose surface is nearest, by kind and name.
> - **`fg view`** on a shape file shows the slices. There are no edges to draw, so the page frames
>   the slices, and the read-out under the pointer names the node.
>
> **Pass criteria**
>
> | # | Criterion | Result |
> |---|---|---|
> | 23 | Shape file: a saved shape reads back as the same shape | pass |
> | 24 | Slices: what the picture shows is what the probe says | pass |
>
> **Criterion 23.** Save, load and save again gives the same bytes for both example shapes, and the
> stored files are byte for byte what both compilers write. The graph read back probes like the one
> built in code: 20,000 seeded points each, 0 samples differ in any bit (19,622 of them certified for
> the block, 10,876 for the shape with every kind). 200,000 random float64 numbers written and read
> come back with the same bits, and minus zero keeps its sign. 29 kinds of damaged or unknown input
> (not JSON, wrong version, wrong units, an unknown member or kind, a missing member, an id used
> twice, an input or parameter that is not there, a root that is not there, a shape the graph's own
> rules refuse) are each refused with the diagnostic that names the problem.
>
> **Criterion 24.** For the two example shapes, every sample of nine slices equals the probe at its
> point in every bit, and the page carries those bits: 9,348 samples for the block and 7,503 for the
> shape with every kind. The STEP models of part 2a are still checked by the same test.
>
> **Reported without a gate**
>
> - **Damage that is not noticed.** Of 20,000 copies of a shape file with one random damage each,
>   19,645 were refused with a reason and none crashed or was read in part. 355 were read as a whole
>   shape, 211 of them as a different shape (a changed digit is another valid number). The file has
>   no checksum, on purpose (`DECISIONS.md`, H8).
> - **By hand:** `fg probe` at (10, 0, 0) of the block gives -5 mm, certified, error bound 4.4e-15
>   mm, nearest surface the cylinder "drill". The page of the block was opened in a headless browser
>   and shows the middle slice with the hole.
>
> **Weaker than asked, and not built**
>
> - **A shape file that names an imported solid loads without a field** and says which solid is
>   missing: imported data is not stored beside the file yet (`DECISIONS.md`, H7).
> - **The page for a shape file has empty model tables.** The tree of the shape is part of 2c.
> - **`fg inspect` takes STEP only.**
> - **`diff` of two shapes is not built.** Two files can be compared as text.
>
> **Seeds**
>
> Numbers `0x5eed2b23`, probe points `0x5eed2b24`, damaged copies `0x5eed2b25`.
>

Open in VS Code: [docs/reports/P2.md:120](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:120)
<!-- context:end -->

## Connections
- [[Part 2b is done a shape can be written as a file without STEP; fg probe and fg view take a shape file]] - `references` [EXTRACTED]
- [[Part 2b, fields without STEP a shape file that fg probe and fg view accept; it is the graph's own canonical JSON]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_237