---
source_file: "docs/PROJECT_BRIEF.md"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L27"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# Deterministic, seeded, no hidden global state

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> - Units: millimetres internally. Convert STEP units on import. Deterministic, seeded, no hidden global state.

Open in VS Code: [docs/PROJECT_BRIEF.md:27](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:27)
<!-- context:end -->

## Connections
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - `references` [INFERRED]
- [[Decisions already made (brief section 2)]] - `references` [EXTRACTED]
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - `references` [INFERRED]
- [[Rule 4 everything random is seeded]] - `references` [INFERRED]
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - `references` [INFERRED]
- [[Ties are broken by the lower leaf index, and inside a face set by the lower face index]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Assembly_Representation_Mapping