---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 173"
location: "L109"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_173
---

# Process decisions (P1 to P9)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to undo |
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

Open in VS Code: [docs/DECISIONS.md:109](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:109)
<!-- context:end -->

## Connections
- [[Process P1 reference papers only from the brief's links and legitimate open copies]] - `references` [EXTRACTED]
- [[Process P2 the git author identity is set for this repository only]] - `references` [EXTRACTED]
- [[Process P3 legal and patent observations are reported in chat only]] - `references` [EXTRACTED]
- [[Process P4 sample CAD files from outside our generator stay in samples, which git ignores]] - `references` [EXTRACTED]
- [[Process P5 each plan item gets a spec with pass criteria before it starts and a report with measured numbers when it ends]] - `references` [EXTRACTED]
- [[Process P6 entity names and attribute orders come from the public EXPRESS schema files (AP203, AP203e2, AP214e3, AP242)]] - `references` [EXTRACTED]
- [[Process P7 the exchange-file syntax follows a publicly hosted committee draft of the format's third edition]] - `references` [EXTRACTED]
- [[Process P8 assembly placement follows the PDM Schema Usage Guide, release 4.3]] - `references` [EXTRACTED]
- [[Process P9 the public sample files are 33 NIST PMI test cases and files from the implementor forum's test rounds]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_173