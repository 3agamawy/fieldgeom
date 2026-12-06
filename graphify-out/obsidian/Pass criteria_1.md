---
source_file: "docs/reports/P2.md"
type: "document"
community: "Web Stack Licences"
location: "L135"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# Pass criteria

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › Part 2b: fields without STEP, the shape file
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

Open in VS Code: [docs/reports/P2.md:135](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:135)
<!-- context:end -->

## Connections
- [[Part 2b fields without STEP, the shape file]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Web_Stack_Licences