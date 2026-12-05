---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L391"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Wang et al. 2025: Swept Volume Computation with Enhanced Geometric Detail Preservation

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Swept volumes
> **Wang, Yang, Chen, Xin, Tu, Wang. Swept Volume Computation with Enhanced Geometric Detail Preservation**
>
> - **Venue / year:** arXiv 2509.09325, 2025 (typeset for Computer Graphics Forum).
> - **Link:** https://arxiv.org/abs/2509.09325
> - **File:** `Wang-2025-SweptVolumeDetailPreservation.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 3: M4.
> - **Summary:** Keeps the moving object still and follows each point of space backward along the
>   motion, then stores several distance fields in each tetrahedral cell so that the sharp detail
>   created where different instants of the motion meet is not rounded off.
> - **What it means for our design:** Independent support for making the inverted trajectory the
>   first sweep method in M4. Their "several fields per cell" is the same remedy as Sullivan's
>   per-cell reference list and our per-region expression. Output is a mesh with no certified
>   bound, so it is a comparison point and not something to adopt.
> - **Brief section 4:** No claim concerns it.
>

Open in VS Code: [docs/refs/READING_LIST.md:391](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:391)
<!-- context:end -->

## Connections
- [[Inverted trajectory the swept field is the smallest tool distance over the motion]] - `cites` [EXTRACTED]
- [[M4 continuous 5-axis swept volumes]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers