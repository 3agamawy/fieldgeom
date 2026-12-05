---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Face-Set Leaf and Numerics"
location: "L103"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Face-Set_Leaf_and_Numerics
---

# N11: the tolerance of a file is measured at import and 2 x tau is part of every error bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A STEP file defines its solid only up to the exporter's tolerance

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N11 | **The tolerance of a file is measured at import and `2 x tau` is part of every error bound** | A STEP file defines its solid only up to the exporter's tolerance. Reporting less would be a false claim | Cheap |

Open in VS Code: [docs/DECISIONS.md:103](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:103)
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

#graphify/rationale #graphify/INFERRED #community/Face-Set_Leaf_and_Numerics