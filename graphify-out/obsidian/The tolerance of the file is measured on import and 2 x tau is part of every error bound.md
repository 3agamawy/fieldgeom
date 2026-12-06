---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Exchange-File Records"
location: "L409"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# The tolerance of the file is measured on import and 2 x tau is part of every error bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A STEP file describes each boundary curve three times, and the three agree only to the exporter's tolerance

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 1. The design in one page
> 8. **An imported solid is one leaf, a "face set".** Its value is the exact distance to the nearest
>    point of its faces, found directly on the trimmed analytic surfaces. It is not converted to a
>    Boolean expression and not tessellated (section 4).
> 9. **The sign comes from the nearest face, edge or vertex**, using the topology that STEP states
>    explicitly. A second, independent method checks it in the tests and takes over at the few
>    features where the first cannot decide (section 4.4).
> 10. **The tolerance of the file is measured on import and is part of every error bound**
>     (section 4.5).
> 11. **A face the engine cannot evaluate exactly yet is kept as a "bound-only" face. Nothing is
>     dropped.** Results that could depend on such a face say so (section 4.6).
> 12. **One engine facade with three faces (C++, Python, HTTP service).** Every change to a project
>     is a command, and undo is a walk back through immutable revisions (section 12).
> 13. **Web stack:** a small C++ service in front of the engine, and a browser UI in TypeScript with
>     React and three.js. All proposed dependencies are permissively licensed (section 13).
> 14. **Where the GPU runs for customers stays open.** Four options are laid out and the engine does
>     not depend on the choice (section 13.5).

Open in VS Code: [docs/ARCHITECTURE.md:71](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:71)

Groups it belongs to:

- How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals: with [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]], [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]], [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]], [[What each status promises certified, bound-only, unknown]]
<!-- context:end -->

## Connections
- [[Every result carries an error bound]] - `references` [EXTRACTED]
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - `references` [INFERRED]
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `semantically_similar_to` [INFERRED]
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - `references` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Exchange-File_Records