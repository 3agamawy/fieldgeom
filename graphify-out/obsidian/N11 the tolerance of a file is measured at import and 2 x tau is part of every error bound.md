---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L103"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# N11: the tolerance of a file is measured at import and 2 x tau is part of every error bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A STEP file defines its solid only up to the exporter's tolerance

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N10 | **The sign of an imported solid comes from the nearest face, edge or vertex (Bærentzen and Aanæs 2005). Ray crossing parity is the fallback where that rule cannot decide, and the independent check in tests** | Local, exact for a valid shell, and uses the topology STEP states. Winding numbers are global, approximate and slow, and are kept as the replacement fallback if real files need them  …

Open in VS Code: [docs/DECISIONS.md:106](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:106)
<!-- context:end -->

## Connections
- [[Every result carries an error bound]] - `references` [EXTRACTED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[P1 criterion 8 the measured tolerance equals the constructed displacement]] - `references` [INFERRED]
- [[P2 criterion 15 file tolerance, the bound holds on perturbed models]] - `references` [INFERRED]
- [[SolidCheck]] - `implements` [INFERRED]
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - `semantically_similar_to` [INFERRED]
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - `semantically_similar_to` [INFERRED]
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Product_Readiness_and_Identity