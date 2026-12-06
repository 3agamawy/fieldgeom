---
source_file: "docs/PROJECT_BRIEF.md"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L23"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Persistent identity (patch_id): each surface patch maps back to its face and assembly instance

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> - Persistent identity from day one: each surface patch maps back to the face (and assembly instance) that created it, later also the feature or tool move. Identity survives edits.

Open in VS Code: [docs/PROJECT_BRIEF.md:23](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:23)
<!-- context:end -->

## Connections
- [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]] - `references` [INFERRED]
- [[Decisions already made (brief section 2)]] - `references` [EXTRACTED]
- [[Design principles]] - `references` [INFERRED]
- [[Differentiator analytic fields + certified bounds + provenance, not GPU alone]] - `references` [INFERRED]
- [[Evaluation API value, gradient, error_bound, patch_id and status (certified, bound-only, unknown)]] - `references` [EXTRACTED]
- [[Every answer names the STEP face that produced it]] - `references` [INFERRED]
- [[Every record refers to geometry by node id or PatchId, never by a copy]] - `references` [EXTRACTED]
- [[Field throughout view, machining and inspection all query the one field graph, which keeps face ids and the error bound]] - `references` [INFERRED]
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - `references` [EXTRACTED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [INFERRED]
- [[P2 criterion 12 face and instance identity equals the brute-force nearest face]] - `references` [INFERRED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[Product-ready from day one the engine and the app are separate]] - `references` [EXTRACTED]
- [[Q1.3 Features extrude, revolve, hole, pattern, shell, blends]] - `references` [EXTRACTED]
- [[Q4.2 Dimensions and annotations]] - `references` [EXTRACTED]
- [[Q5.1 Inspection plan]] - `references` [EXTRACTED]
- [[What stays fixed from Phase 1 to Phase 4 seven properties of the engine]] - `references` [EXTRACTED]
- [[Zhang et al. 2025 B-Rep Distance Functions (BR-DF)]] - `semantically_similar_to` [INFERRED]
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - `references` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Assembly_Representation_Mapping