---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 110"
location: "L218"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_110
---

# P2 criterion 23: a saved shape reads back as the same shape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 10. Pass criteria for the additions
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 23 | Shape file | a saved shape reads back as the same shape | save, load, save gives the same bytes; the loaded graph probes bit-identical to the one built in code; every damaged or unknown input is refused with a message that names the problem |

Open in VS Code: [docs/specs/P2.md:218](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:218)
<!-- context:end -->

## Connections
- [[Criterion 23 passes the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused]] - `references` [EXTRACTED]
- [[H2 a number is written in the shortest form that reads back to the same float64, and minus zero as -0]] - `references` [INFERRED]
- [[Pass criteria 23 to 29 for the additions, confirmed on 2026-12-05]] - `references` [EXTRACTED]
- [[shape_test.cpp]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_110