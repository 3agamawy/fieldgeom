---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L407"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# von Dziegielewski, Erbes, Schömer 2010: Conservative Swept Volume Boundary Approximation

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Swept volumes
> **von Dziegielewski, Erbes, Schömer. Conservative Swept Volume Boundary Approximation**
>
> - **Venue / year:** ACM Symposium on Solid and Physical Modeling, 2010.
> - **Link:** https://www.staff.uni-mainz.de/schoemer/publications/SPM10.pdf
> - **File:** `vonDziegielewski-2010-ConservativeSweptVolume.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 3: M4.
> - **Summary:** Renders offset copies of the object's triangles, at every pose of a sampled
>   trajectory, into depth buffers. The result is a voxel set guaranteed to contain the swept
>   volume, from which a simplified mesh with a one-sided distance bound is extracted.
> - **What it means for our design:** It is the "conservative depth-buffer sweep" alternative named
>   in M4. A one-sided guarantee is exactly what collision checking needs and no more. It works on
>   meshes and reports run times of tens to hundreds of minutes, so the recommendation is to stub
>   it behind the sweep interface and not implement it unless a mesh-based tool has to be swept. I
>   did not check in the skim how the gap between trajectory samples is covered.
> - **Brief section 4:** No claim concerns it.
>

Open in VS Code: [docs/refs/READING_LIST.md:407](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:407)
<!-- context:end -->

## Connections
- [[M4 continuous 5-axis swept volumes]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers