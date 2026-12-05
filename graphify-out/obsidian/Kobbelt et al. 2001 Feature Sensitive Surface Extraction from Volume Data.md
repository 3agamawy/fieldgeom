---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reference Rules and Papers"
location: "L1083"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# Kobbelt et al. 2001: Feature Sensitive Surface Extraction from Volume Data

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Added by Claude
> **Kobbelt, Botsch, Schwanecke, Seidel. Feature Sensitive Surface Extraction from Volume Data**
>
> - **Venue / year:** SIGGRAPH 2001.
> - **Link:** https://www.graphics.rwth-aachen.de/media/papers/feature1.pdf
> - **File:** `Kobbelt-2001-FeatureSensitiveSurfaceExtraction.pdf`
> - **Status:** Skimmed (abstract and conclusion).
> - **Phase it matters for:** Phase 1: P4 (meshes for the viewer). Phase 3: M7.
> - **Summary:** Extends marching cubes to detect cells that contain a sharp feature from the
>   spread of surface normals and to insert an extra vertex on the feature.
> - **What it means for our design:** The alternative to dual contouring for M7. Both need normals
>   and a feature test. With patch identity the feature test is exact, not a threshold on normals.
>

Open in VS Code: [docs/refs/READING_LIST.md:1083](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1083)
<!-- context:end -->

## Connections
- [[Added by Claude (first pass)]] - `references` [EXTRACTED]
- [[Ju et al. 2002 Dual Contouring of Hermite Data]] - `semantically_similar_to` [INFERRED]
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Reference documents and reading rules (brief section 11)]] - `cites` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reference_Rules_and_Papers