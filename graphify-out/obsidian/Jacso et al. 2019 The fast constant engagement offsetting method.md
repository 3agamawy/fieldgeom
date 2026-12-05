---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L646"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Jacso et al. 2019: The fast constant engagement offsetting method

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Constant engagement
> **Jacso, Matyasi, Szalay. The fast constant engagement offsetting method for generating milling tool paths**
>
> - **Venue / year:** International Journal of Advanced Manufacturing Technology 103 (2019). Open
>   access.
> - **Link:** https://link.springer.com/article/10.1007/s00170-019-03834-8
> - **File:** `Jacso-2019-FastConstantEngagementOffsetting.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 3: M5.
> - **Summary:** Generates each new pass as a non-equidistant offset of the current workpiece
>   contour so that the cutter engagement angle stays constant, using simple plane geometry in
>   place of the pixel simulation that earlier general methods needed.
> - **What it means for our design:** The 2.5D baseline for M5. It defines the quantity to hold
>   constant (the engagement angle) and gives a method to compare against on planar contours.
> - **Brief section 4, verified:** "Constant-engagement toolpaths are demonstrated in 2D/2.5D
>   only": **confirmed for this paper.** It treats planar contours in 2.5D milling. It mentions a
>   3D surface-finishing path built from a vector field by another group as related work, which I
>   have not read and which should be checked before M5.
>

Open in VS Code: [docs/refs/READING_LIST.md:646](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:646)
<!-- context:end -->

## Connections
- [[Ibaraki et al. 2004 Constant Engagement Tool Path Generation for 2D End Milling]] - `semantically_similar_to` [INFERRED]
- [[Literature context, as verified against the papers (brief section 4)]] - `cites` [EXTRACTED]
- [[M5 curve tracing and 3D constant engagement (research risk)]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers