---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "CAM, CMM and Queries"
location: "L736"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/CAM_CMM_and_Queries
---

# Liu et al. 2020: Optimal Path Planning for Automated Dimensional Inspection

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Inspection
> **Liu, Zhao, Sun, Yue. Optimal Path Planning for Automated Dimensional Inspection of Free-Form Surfaces**
>
> - **Venue / year:** Journal of Manufacturing Systems, 2020 (accepted manuscript). arXiv 2005.07823.
> - **Link:** https://arxiv.org/abs/2005.07823
> - **File:** `Liu-2020-InspectionPathPlanning.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 4: Q5 (CMM).
> - **Summary:** Plans the route of a five-axis touch-trigger measuring machine over a car body:
>   collision detection in a volume around each local path, local paths that include stylus
>   rotations, and a global visiting order found by simulated annealing.
> - **What it means for our design:** It lists what a CMM planner asks of geometry: approach points
>   at a safety distance along the surface normal, a stylus direction within an angle of the
>   normal, and collision checks of the probe along each local move. All three are field queries
>   (offset surface, gradient, swept probe against the part with a clearance bound). Their
>   collision test works on points sampled from the CAD mesh and on bounding volumes.
> - **Brief section 4:** "No distance-field CMM prior work was found": **nothing here contradicts
>   it.** I did not search beyond the listed papers.
>

Open in VS Code: [docs/refs/READING_LIST.md:736](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:736)
<!-- context:end -->

## Connections
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - `conceptually_related_to` [INFERRED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]
- [[Q5 CMM inspection]] - `conceptually_related_to` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/CAM_CMM_and_Queries