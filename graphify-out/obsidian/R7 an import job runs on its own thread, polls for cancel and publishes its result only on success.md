---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 169"
location: "L133"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_169
---

# R7: an import job runs on its own thread, polls for cancel and publishes its result only on success

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Process
> | # | Decision | Why |
> |---|---|---|
> | P9 | **Public sample files in use, all in `samples/` and none committed: 33 files of the NIST PMI test cases (the NIST page states they "can be used without any restrictions"), and 4 single files plus one multi-file assembly from the implementor forum's test rounds as found in the STEPcode repository (no terms stated for them: used for local reading tests only)** | Real exporter output from at l …

Open in VS Code: [docs/DECISIONS.md:133](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:133)
<!-- context:end -->

## Connections
- [[ImportJob]] - `rationale_for` [INFERRED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `semantically_similar_to` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Community_169