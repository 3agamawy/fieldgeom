---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "CAM, CMM and Queries"
location: "L756"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/CAM_CMM_and_Queries
---

# Bank, Bugdayci 2026: FusionCut, B-rep cutter-workpiece engagement

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Engagement
> **Bank, Bugdayci. FusionCut: Boundary Representation (B-Rep) Based and Cloud-Ready Cutter Workpiece Engagement (CWE) for Virtual Machining**
>
> - **Venue / year:** arXiv 2603.03504, 2026.
> - **Link:** https://arxiv.org/abs/2603.03504
> - **File:** `Bank-2026-FusionCut.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 2: C3 (engagement).
> - **Summary:** Computes cutter-workpiece engagement with a commercial B-rep kernel through its
>   scripting interface: build the swept volume of each move, subtract it from the in-process
>   workpiece, and extract the contact region. Offered as a reproducible exact-geometry baseline
>   against dexel and mesh methods.
> - **What it means for our design:** Force and stability models consume the engagement region on
>   the cutter surface, not only the removed volume. Our engagement query should therefore return
>   the engaged region of the tool surface (by axial position and angle) as well as the volume.
>   This is recorded in the query interface. The paper is also a possible reference for validating
>   that query.
> - **Brief section 4:** No claim concerns it.
>

Open in VS Code: [docs/refs/READING_LIST.md:756](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:756)
<!-- context:end -->

## Connections
- [[C3 cut playback, 3-axis and 3+2]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `cites` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/CAM_CMM_and_Queries