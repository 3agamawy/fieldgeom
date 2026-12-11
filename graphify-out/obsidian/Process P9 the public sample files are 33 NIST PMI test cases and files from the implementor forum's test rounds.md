---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 173"
location: "L121"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_173
---

# Process P9: the public sample files are 33 NIST PMI test cases and files from the implementor forum's test rounds

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N10 | **The sign of an imported solid comes from the nearest face, edge or vertex (Bærentzen and Aanæs 2005). Ray crossing parity is the fallback where that rule cannot decide, and the independent check in tests** | Local, exact for a valid shell, and uses the topology STEP states. Winding numbers are global, approximate and slow, and are kept as the replacement fallback if real files need them  …

Open in VS Code: [docs/DECISIONS.md:121](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:121)
<!-- context:end -->

## Connections
- [[D1 the text of the ISO STEP standards was not obtained; what could not be verified]] - `references` [EXTRACTED]
- [[P1 criterion 12 every real file under samples loads]] - `references` [INFERRED]
- [[Process decisions (P1 to P9)]] - `references` [EXTRACTED]
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - `references` [INFERRED]
- [[The public files (33 NIST, 4 STEPcode) 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn]] - `references` [INFERRED]
- [[real_files_test.cpp]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_173