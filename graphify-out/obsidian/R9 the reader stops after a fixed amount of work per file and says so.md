---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 133"
location: "L135"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_133
---

# R9: the reader stops after a fixed amount of work per file and says so

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A small hostile file can otherwise ask for unbounded work

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Process
> | # | Decision | Why |
> |---|---|---|
> | P9 | **Public sample files in use, all in `samples/` and none committed: 33 files of the NIST PMI test cases (the NIST page states they "can be used without any restrictions"), and 4 single files plus one multi-file assembly from the implementor forum's test rounds as found in the STEPcode repository (no terms stated for them: used for local reading tests only)** | Real exporter output from at l …

Open in VS Code: [docs/DECISIONS.md:135](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:135)
<!-- context:end -->

## Connections
- [[ImportOptions]] - `rationale_for` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[The file is untrusted input diagnostics, never a crash, a hang or unbounded memory]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_133