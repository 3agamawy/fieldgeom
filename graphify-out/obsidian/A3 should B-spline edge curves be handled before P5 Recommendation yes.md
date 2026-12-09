---
source_file: "docs/OPEN_QUESTIONS.md"
type: "concept"
community: "Community 204"
location: "L30"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_204
---

# A3: should B-spline edge curves be handled before P5? Recommendation: yes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Edge curves alone would make about five in six of the not-exact faces exact

> [!quote] [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]] › Open questions › A. Affecting Phase 1 results now
> **A3. Should B-spline edge curves be handled before P5?** The brief puts all B-spline geometry in
> P5. Until then a face with a B-spline edge is "bound-only" (architecture section 4.6), even when
> its surface is a plain cylinder. A hole drilled across a cylinder is the usual example.

Open in VS Code: [docs/OPEN_QUESTIONS.md:30](vscode://file/C:/Users/3agamawy/fieldgeom/docs/OPEN_QUESTIONS.md:30)
<!-- context:end -->

## Connections
- [[A8 what is not evaluated yet besides B-splines, measured on 1,588 public files hyperbola and parabola edges (36 files, in no plan item), surfaces of revolution (18, P5), faulty shells (66, P6_31302bce]] - `references` [EXTRACTED]
- [[Decisions inside the P2 spec that the user may change sign method, B-spline edge curves, inside-out shells, contacts]] - `references` [INFERRED]
- [[Deliberately left open (section 16)]] - `references` [EXTRACTED]
- [[F18 the view page draws a distance only between four certified samples; elsewhere the slice is chequered, the legend counts those samples and the read-out calls the number a guess]] - `references` [EXTRACTED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [EXTRACTED]
- [[GATE S1 (hard) step 2 starts only when the user explicitly says so]] - `references` [EXTRACTED]
- [[Measured on the 37 public files 9.2% of the edges are B-splines and 1,478 of 7,987 faces (18.5%) are not exact yet]] - `references` [EXTRACTED]
- [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]] - `conceptually_related_to` [INFERRED]
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - `references` [EXTRACTED]
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - `conceptually_related_to` [INFERRED]
- [[U20 B-spline edge curves are their own step right after step 2, behind its own gate and before step 3]] - `references` [INFERRED]
- [[Waiting on the user GATE S1, A3, A5, real files, CAD systems, CUDA, Node.js]] - `references` [EXTRACTED]
- [[docsOPEN_QUESTIONS]] - `references` [EXTRACTED]
- [[reportsP1]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_204