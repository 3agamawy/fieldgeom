---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Product Readiness and Identity"
location: "L842"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Zhang et al. 2025: B-Rep Distance Functions (BR-DF)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Later CAD import
> **Zhang, Jayaraman, Xu, Furukawa. B-Rep Distance Functions (BR-DF)**
>
> - **Venue / year:** arXiv 2511.14870, 2025.
> - **Link:** https://arxiv.org/abs/2511.14870
> - **File:** `Zhang-2025-BRepDistanceFunctions.pdf`
> - **Status:** Skimmed. Second pass: keyword check only, nothing new.
> - **Phase it matters for:** Phase 1: P2 (context only: it is not a route to exact import).
> - **Summary:** Encodes a B-rep as one signed distance grid for the shape plus one unsigned
>   distance grid per face, and converts back to a watertight faceted model with an extended
>   marching-cubes step. Built for generative models.
> - **What it means for our design:** One distance field per face, with "which face is nearest"
>   carrying the identity, is the same idea as our patch identity. It is sampled and aimed at
>   machine learning, as the brief says, so it is not a route to exact import.
> - **Brief section 4:** No claim concerns it.
>

Open in VS Code: [docs/refs/READING_LIST.md:842](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:842)
<!-- context:end -->

## Connections
- [[Literature context, as verified against the papers (brief section 4)]] - `cites` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[P2 B-rep to field, CPU float64 reference]] - `conceptually_related_to` [EXTRACTED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `semantically_similar_to` [INFERRED]
- [[Priority B papers]] - `references` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Product_Readiness_and_Identity