---
source_file: "docs/specs/P1.md"
type: "concept"
community: "Diagnostic Severity"
location: "L167"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Diagnostic_Severity
---

# P1 criterion 7: nothing skipped silently (instances = used + ignored + reported)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP1|docs/specs/P1.md]] › P1 specification: STEP reader › 7. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 7 | Nothing skipped silently | every entity is either used, ignored by a stated rule, or reported | for every test file: instances in the file = used + ignored by design + reported. Each unsupported entity is reported with its id and its effect, and the rest of the file still loads |

Open in VS Code: [docs/specs/P1.md:167](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md:167)
<!-- context:end -->

## Connections
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [INFERRED]
- [[P1 pass criteria (twelve checks)]] - `references` [EXTRACTED]
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - `semantically_similar_to` [INFERRED]
- [[reader_test.cpp]] - `implements` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Diagnostic_Severity