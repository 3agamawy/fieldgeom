---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 133"
location: "L119"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_133
---

# Process P7: the exchange-file syntax follows a publicly hosted committee draft of the format's third edition

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Line breaks are not significant anywhere, and print-control directives may sit inside strings

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N11 | **The tolerance of a file is measured at import and `2 x tau` is part of every error bound** | A STEP file defines its solid only up to the exporter's tolerance. Reporting less would be a false claim | Cheap |

Open in VS Code: [docs/DECISIONS.md:119](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:119)
<!-- context:end -->

## Connections
- [[D1 the text of the ISO STEP standards was not obtained; what could not be verified]] - `references` [EXTRACTED]
- [[Parser_1]] - `rationale_for` [INFERRED]
- [[Process decisions (P1 to P9)]] - `references` [EXTRACTED]
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - `references` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_133