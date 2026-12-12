---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 24"
location: "L118"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_24
---

# Process P6: entity names and attribute orders come from the public EXPRESS schema files (AP203, AP203e2, AP214e3, AP242)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The ISO text is paywalled; a table that a script can check does not depend on memory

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

Open in VS Code: [docs/DECISIONS.md:118](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:118)
<!-- context:end -->

## Connections
- [[D1 the text of the ISO STEP standards was not obtained; what could not be verified]] - `references` [EXTRACTED]
- [[Layer 2 what the entities mean, a table of entity types and attribute orders]] - `references` [INFERRED]
- [[Process decisions (P1 to P9)]] - `references` [EXTRACTED]
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - `references` [INFERRED]
- [[The ISO STEP standards are paywalled do not copy their text]] - `references` [EXTRACTED]
- [[entity_table.inc]] - `rationale_for` [EXTRACTED]
- [[express_attrs.py]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_24