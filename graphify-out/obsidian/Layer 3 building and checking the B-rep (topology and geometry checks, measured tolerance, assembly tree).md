---
source_file: "docs/specs/P1.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L67"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# Layer 3: building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP1|docs/specs/P1.md]] › P1 specification: STEP reader › 2. What gets built
> **2.3 Layer 3: building and checking the B-rep**
>
> - Resolve references and build one `brep::Model` per part, in mm, in the part's own frame.
> - Compute each edge's range on its curve from its two vertices, including closed edges.
> - Apply the orientation flags of faces, edges and shells.
> - **Topology checks per shell:** every loop closes; every edge is used exactly twice, once in each
>   direction; the Euler characteristic gives a whole, non-negative number of handles (genus).
> - **Geometry checks:** radii are positive, directions are non-zero, placements can be made
>   orthogonal, and how far they were from orthogonal.
> - **Measured tolerance per solid:** the largest gap between a vertex and the ends of its edge
>   curves, and between each edge curve and each of its two surfaces. Reported next to the
>   uncertainty the file states.
> - Build the assembly tree with the transform of every occurrence from the root.
>

Open in VS Code: [docs/specs/P1.md:67](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md:67)

Groups it belongs to:

- The three layers of the STEP reader: exchange file, entity meaning, B-rep building and checking: with [[Layer 1 the exchange file (ISO 10303-21) read into a table of instances]], [[Layer 2 what the entities mean, a table of entity types and attribute orders]]
<!-- context:end -->

## Connections
- [[Reader]] - `implements` [INFERRED]
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - `references` [INFERRED]
- [[check()_2]] - `implements` [INFERRED]
- [[specsP1]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Assembly_Representation_Mapping