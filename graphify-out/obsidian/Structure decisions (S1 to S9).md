---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L75"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Structure decisions (S1 to S9)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> Checked and excluded: Mongoose (an embedded web server), licensed under GPL version 2 or a
> commercial licence.

Open in VS Code: [docs/DECISIONS.md:76](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:76)
<!-- context:end -->

## Connections
- [[S1 the project lives in its own folder fieldgeom with namespace fg]] - `references` [EXTRACTED]
- [[S2 modules and dependency order as in ARCHITECTURE section 2]] - `references` [EXTRACTED]
- [[S3 the graph is an immutable value; an edit returns a new version]] - `references` [EXTRACTED]
- [[S4 line endings are LF, enforced by .gitattributes]] - `references` [EXTRACTED]
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - `references` [EXTRACTED]
- [[S6 every change to a project is a command that produces a new immutable revision]] - `references` [EXTRACTED]
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - `references` [EXTRACTED]
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - `references` [EXTRACTED]
- [[S9 imported data is stored beside the project by content hash, not inside the graph]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity