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
> | P7 | **The exchange-file syntax follows the grammar of the format's third edition as found in a publicly hosted committee draft (ISO TC 184/SC 4/WG 11 N304). Facts were taken, no text.** Two consequences that are easy to get wrong: line breaks are not significant anywhere, even inside a token, and print-control directives may sit inside strings | The draft is not the published standard. Differen …

Open in VS Code: [docs/DECISIONS.md:134](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:134)
<!-- context:end -->

## Connections
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]] - `semantically_similar_to` [INFERRED]
- [[The page of fg view is embedded in the tool as bytes at build time]] - `references` [INFERRED]
- [[view_page()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_144