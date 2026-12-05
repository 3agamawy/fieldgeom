---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L703"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Qu et al. 2025: INF-3DP, Implicit Neural Fields for Collision-Free Multi-Axis 3D Printing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Field-based toolpath and process planning
> **Qu, Huang, Guo, Sun, Lyu, Dai, Yam, Fang. INF-3DP: Implicit Neural Fields for Collision-Free Multi-Axis 3D Printing**
>
> - **Venue / year:** ACM Transactions on Graphics 44(6), 2025. arXiv 2509.05345.
> - **Link:** https://arxiv.org/abs/2509.05345
> - **File:** `Qu-2025-INF3DP.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 3: M5 and M6.
> - **Summary:** Uses neural fields for the whole multi-axis printing pipeline: a distance field for
>   the part, a guidance field whose level sets give toolpaths, and a distance field of the growing
>   part that depends on time, used for collision-free motion planning.
> - **What it means for our design:** The time-dependent field of the in-process part is the
>   additive mirror of our stock field indexed by move number. It supports keeping "first move
>   that cut this cell" as a first-class quantity. Collision is again sampled, with no bound.
> - **Brief section 4:** No claim concerns it directly. It is additive, not subtractive.
>

Open in VS Code: [docs/refs/READING_LIST.md:703](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:703)
<!-- context:end -->

## Connections
- [[M5 curve tracing and 3D constant engagement (research risk)]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]
- [[Stock update and provenance (Phase 2) first_cut_move is recorded at insertion time]] - `conceptually_related_to` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers