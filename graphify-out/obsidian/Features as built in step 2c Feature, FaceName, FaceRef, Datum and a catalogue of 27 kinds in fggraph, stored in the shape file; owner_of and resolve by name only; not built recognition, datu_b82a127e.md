---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 185"
location: "L968"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_185
---

# Features as built in step 2c: Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fg::graph, stored in the shape file; owner_of and resolve by name only; not built: recognition, datums from faces, names for split faces, the feature tree in the view

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache › 7.4 Stock update and provenance (Phase 2)
> **As built in Phase 2, milestone 1 (2026-12-11, `specs/PHASE_2_M1.md`, `DECISIONS.md`, G89 to
> G91 and G93).** The stock is held without a cache: a graph of the starting shape minus one
> `Sweep` leaf for every cut, where a cut is one tool along a row of moves (`process::Stock`). The
> stock after move `i` is state `i`, and a state is compiled from the cuts up to that move. Every
> move has a box, and a move whose box is certainly farther than the best answer so far is not
> asked, which changes no bit. The first move to cut at a point is not recorded: the record of the
> surface names the move the answer comes from. The cells, their pruned lists and
> `first_cut_move` of the paragraphs above are C2. The limits of memory and time (#33) are a layer
> over any evaluator (`eval::evaluate_within`): it is tested with a stand-in and is not under the
> GPU or in the service yet.

Open in VS Code: [docs/ARCHITECTURE.md:968](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:968)
<!-- context:end -->

## Connections
- [[L1 features, face names and datums are records beside the graph and are stored in the shape file; the file version stays 1]] - `references` [EXTRACTED]
- [[feature.h]] - `rationale_for` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_185