---
source_file: "docs/OPEN_QUESTIONS.md"
type: "concept"
community: "Geometry Reader"
location: "L52"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Geometry_Reader
---

# A5: an independent check against Open CASCADE, in tests only? Recommendation: yes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A reader that only its author has checked is the largest risk left in P1

> [!quote] [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]] › Open questions › A. Affecting Phase 1 results now
> **A5. An independent check against Open CASCADE, in tests only?** Raised again at GATE S1, as
> `COST_PLAN.md` asks. Today nothing but my own generator and my own eyes checks the reader: the
> generated files prove it agrees with my reading of the format, and the views of the real files look
> right, but no second program has confirmed a number in them (`reports/P1.md`).

Open in VS Code: [docs/OPEN_QUESTIONS.md:52](vscode://file/C:/Users/3agamawy/fieldgeom/docs/OPEN_QUESTIONS.md:52)
<!-- context:end -->

## Connections
- [[An honest limit generated files prove agreement with my reading of the format, not with real CAD systems]] - `conceptually_related_to` [INFERRED]
- [[An independent check against Open CASCADE in tests only discussed and deferred]] - `references` [EXTRACTED]
- [[GATE S1 (hard) step 2 starts only when the user explicitly says so]] - `references` [EXTRACTED]
- [[No B-rep modeling kernel and no OpenCascade; ask before using any external reader]] - `conceptually_related_to` [EXTRACTED]
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - `conceptually_related_to` [INFERRED]
- [[The user's wish of 2026-12-06 for A5 once B-splines are read, install CadQuery and score the engine on the BenchCAD edit set (overlap measure of the 748 beforeafter pairs against the recorded_84f50f1a]] - `references` [EXTRACTED]
- [[Waiting on the user GATE S1, A3, A5, real files, CAD systems, CUDA, Node.js]] - `references` [EXTRACTED]
- [[docsOPEN_QUESTIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Geometry_Reader