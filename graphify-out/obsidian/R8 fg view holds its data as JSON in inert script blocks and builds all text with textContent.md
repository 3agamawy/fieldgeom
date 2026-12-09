---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 144"
location: "L134"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_144
---

# R8: fg view holds its data as JSON in inert script blocks and builds all text with textContent

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A name inside an uploaded file must not be able to run as script

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Process
> | # | Decision | Why |
> |---|---|---|
> | P9 | **Public sample files in use, all in `samples/` and none committed: 33 files of the NIST PMI test cases (the NIST page states they "can be used without any restrictions"), and 4 single files plus one multi-file assembly from the implementor forum's test rounds as found in the STEPcode repository (no terms stated for them: used for local reading tests only)** | Real exporter output from at l …

Open in VS Code: [docs/DECISIONS.md:134](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:134)
<!-- context:end -->

## Connections
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]] - `semantically_similar_to` [INFERRED]
- [[The page of fg view is embedded in the tool as bytes at build time]] - `references` [INFERRED]
- [[view_page()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_144