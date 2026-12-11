---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 9"
location: "L105"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_9
---

# N12: a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Real files load and are exact where they can be; nothing is dropped or guessed

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions
> **Structure**
>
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
>

Open in VS Code: [docs/DECISIONS.md:106](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:106)

Groups it belongs to:

- Nothing is dropped or guessed: S8, N12 and R1 keep every fault and every unevaluated face visible: with [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]], [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]], [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]]
<!-- context:end -->

## Connections
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `conceptually_related_to` [INFERRED]
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - `references` [INFERRED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `semantically_similar_to` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Community_9