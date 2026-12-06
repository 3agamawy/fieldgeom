---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Community 160"
location: "L142"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_160
---

# Criterion 23 passes: the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › Part 2b: fields without STEP, the shape file › Pass criteria
> **Criterion 23.** Save, load and save again gives the same bytes for both example shapes, and the
> stored files are byte for byte what both compilers write. The graph read back probes like the one
> built in code: 20,000 seeded points each, 0 samples differ in any bit (19,622 of them certified for
> the block, 10,876 for the shape with every kind). 200,000 random float64 numbers written and read
> come back with the same bits, and minus zero keeps its sign. 29 kinds of damaged or unknown input
> (not JSON, wrong version, wrong units, an unknown member or kind, a missing member, an id used
> twice, an input or parameter that is not there, a root that is not there, a shape the graph's own
> rules refuse) are each refused with the diagnostic that names the problem.

Open in VS Code: [docs/reports/P2.md:142](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:142)
<!-- context:end -->

## Connections
- [[P2 criterion 23 a saved shape reads back as the same shape]] - `references` [EXTRACTED]
- [[shape_test.cpp]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_160