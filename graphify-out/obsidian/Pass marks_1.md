---
source_file: "docs/specs/C2.md"
type: "document"
community: "Community 84"
location: "L46"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# Pass marks

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[C2|docs/specs/C2.md]] › C2 specification: guaranteed interval culling for tool sweeps
> **Pass marks**
>
> | Mark | What is measured | Pass |
> |---|---|---|
> | 168 | The same bits with and without culling | On randomised scenes (level, slanted and upright moves, plunges, crossing cuts): value, bound, gradient, record and status are the same bits with the index and with every move asked. 0 differ |
> | 169 | No false cull | On a seeded sample of 10,000 points of the large workload, every move is asked as well. Moves left out that would have changed the answer: 0 |
> | 170 | No missed contact | For seeded placements of a tool against the stock, the answer "touches" or "stays clear by at least this much" is the same with and without culling, and every "stays clear" is proven by its bound. 0 differ |
> | 171 | The workload | At least 500,000 cutter locations over a shallow dome. Reported: the time to build the index, the time for each point, the moves asked for each point, and the most memory taken. It runs within 16 GB |
> | 172 | The GPU against the reference | At seeded points every GPU answer lies within its stated bound of the reference. Answers certified on the GPU where the reference says bound-only: 0 |
> | 173 | The cusp on the GPU | The height of the cusp of C1 from the float32 path: the closed form lies in the enclosure and the half-width is at most 50 nm (the mark held over from C1) |
> | 174 | Limits | Under a forced small limit of memory the workload is tiled and gives the bits of the run that was not tiled. A planted fault is reported and no wrong answer leaves |
> | 175 | Both compilers | The reference gives the same bits from MSVC and from clang-cl |
>

Open in VS Code: [docs/specs/C2.md:46](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C2.md:46)
<!-- context:end -->

## Connections
- [[C2 specification guaranteed interval culling for tool sweeps]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84