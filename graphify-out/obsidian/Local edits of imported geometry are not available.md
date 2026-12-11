---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "concept"
community: "Community 9"
location: "L45"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_9
---

# Local edits of imported geometry are not available

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4) › 2. Proposed breakdown of Phase 4 › Q1. CAD application
> - **A design made in Q1 cannot be exported as STEP.** The brief rules out STEP export and a B-rep
>   kernel. It can be exported as a mesh, as drawings and as toolpaths. Customers who must hand an
>   editable model to someone else would need this revisited. **2026-12-10:** step #22 of the plan
>   ([[ROADMAP|ROADMAP.md]]) asks for exactly that revisit, as a selective export of the faces that
>   have an exact analytic form. Until you confirm it (`docs/OPEN_QUESTIONS.md`, C8), this line and
>   brief section 6 stand, and nothing of an export is built.
> - **Local edits of imported geometry are not available** (move this face, delete this fillet).
>   Those are B-rep modeling operations. What works on an imported part is adding and removing
>   material with field features.

Open in VS Code: [docs/PRODUCT_ROADMAP.md:56](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:56)
<!-- context:end -->

## Connections
- [[No B-rep modeling kernel and no OpenCascade; ask before using any external reader]] - `conceptually_related_to` [EXTRACTED]
- [[Q1 CAD application]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_9