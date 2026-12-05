---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Format Sources and Process"
location: "L118"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Format_Sources_and_Process
---

# Process P7: the exchange-file syntax follows a publicly hosted committee draft of the format's third edition

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Line breaks are not significant anywhere, and print-control directives may sit inside strings

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Process
> | # | Decision | Why |
> |---|---|---|
> | P7 | **The exchange-file syntax follows the grammar of the format's third edition as found in a publicly hosted committee draft (ISO TC 184/SC 4/WG 11 N304). Facts were taken, no text.** Two consequences that are easy to get wrong: line breaks are not significant anywhere, even inside a token, and print-control directives may sit inside strings | The draft is not the published standard. Differen …

Open in VS Code: [docs/DECISIONS.md:118](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:118)
<!-- context:end -->

## Connections
- [[D1 the text of the ISO STEP standards was not obtained; what could not be verified]] - `references` [EXTRACTED]
- [[Parser]] - `rationale_for` [INFERRED]
- [[Process decisions (P1 to P9)]] - `references` [EXTRACTED]
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - `references` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Format_Sources_and_Process