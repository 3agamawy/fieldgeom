---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 293"
location: "L90"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_293
---

# Numerics decisions (N1 to N14)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions
> **Structure**
>
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S1 | **The project lives in its own folder, `fieldgeom`, with namespace `fg`** | The session started in your home folder. A repository there would have captured unrelated files. You confirmed the names (U2) | Cheap now, grows with every file |
> | S2 | **Modules and dependency order as in `ARCHITECTURE.md` section 2** | Keeps the model (graph) free of evaluation code and keeps the cache, sweep method and backend replaceable, as the brief requires | Expensive once M2 exists |
> | S3 | **The graph is an immutable value. An edit returns a new version** | No hidden state, safe to share across threads, old versions stay valid for diff and undo | Moderate |
> | S4 | **Line endings are LF in the repository, enforced by `.gitattributes`** | Byte-identical files across machines, which deterministic serialization will rely on | Cheap |
> | S5 | **The engine and the applications are separate. One facade (`fg::api`) has three faces: C++, Python and an HTTP service. Clients contain no geometry code** | Required by the brief. It keeps the Phase 1 viewer and the Phase 4 applications replaceable front ends of one engine | Expensive once clients exist |
> | S6 | **Every change to a project is a command that produces a new immutable revision. Undo and redo move between revisions** | No inverse operations to write and get wrong. The history is also a script and a recovery journal | Expensive once commands exist |
> | S7 | **The STEP reader produces neutral B-rep data (`fg::brep`) and knows nothing about fields. The kernel knows nothing about STEP** | A second CAD format is a second importer. The reader can be tested without the kernel | Moderate |
> | S8 | **An importer cannot skip an entity silently: every instance is used, ignored by a stated rule, or reported, and the three counts must add up** | The brief's "never fail silently", enforced by a test instead of by care | Cheap |
> | S9 | **Imported data is stored beside the project by content hash, not inside the graph** | The model file stays small and comparable as text, and revisions share data | Moderate |
>

Open in VS Code: [docs/DECISIONS.md:91](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:91)
<!-- context:end -->

## Connections
- [[N10 the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback]] - `references` [EXTRACTED]
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `references` [EXTRACTED]
- [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]] - `references` [EXTRACTED]
- [[N13 the in-trim test is three-valued (inside, outside, undecided), computed on intervals]] - `references` [EXTRACTED]
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - `references` [EXTRACTED]
- [[N1 the distance class is tracked per side (outside, inside), with a Lipschitz bound]] - `references` [EXTRACTED]
- [[N2 tape instructions are whole primitives, not arithmetic operations]] - `references` [EXTRACTED]
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - `references` [EXTRACTED]
- [[N4 the CPU reference evaluates points as degenerate intervals]] - `references` [EXTRACTED]
- [[N5 kernels use only correctly rounded operations]] - `references` [EXTRACTED]
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - `references` [EXTRACTED]
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - `references` [EXTRACTED]
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - `references` [EXTRACTED]
- [[N9 an imported solid is one leaf whose value is the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_293