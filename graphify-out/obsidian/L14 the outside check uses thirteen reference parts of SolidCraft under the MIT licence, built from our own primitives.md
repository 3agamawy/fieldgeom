---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 31"
location: "L196"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_31
---

# L14: the outside check uses thirteen reference parts of SolidCraft under the MIT licence, built from our own primitives

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions
> **The shape file, as built in step 2b**
>
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | H1 | **A shape file is the graph's own JSON in one fixed form** (`include/fieldgeom/graph/shape.h`): version, units, root, parameters, then the nodes one per line by increasing id. Writing leaves out what is empty | The same shape always gives the same bytes, so two files compare as text and a change shows as changed lines. There is no second format | Medium: files exist once people save them. T …
> | H2 | **A number is written in the shortest form that reads back to the same float64, and minus zero as `-0`** | Saving and loading must not move a single bit of a result (P2 criterion 23). A number that is not finite cannot be written or read | Cheap |
> | H3 | **The reader refuses everything it does not know**: an unknown member, kind, version or unit, a missing or wrongly typed member, a name used twice, an id that points at nothing. Each has its own diagnostic code (`shape.*`), all faults that can be named are reported together, and nothing of a refused file is used | Never fail silently. A file from a later version must not be read as somethin …
> | H4 | **The JSON reader is our own** (`core/json_value`), limited to 64 MiB and 64 levels of nesting | No dependency for a small, fixed job. The limits keep a hostile upload from exhausting memory or the stack | Cheap |
> | H5 | **A shape file is told by its content** (its first character that is not white space is `{`), not by its name | An upload can have any name. A STEP file never starts that way | Cheap |
> | H6 | **Ids are never given out twice, across a save and a load.** The file holds `next_ids` when an id was used and its node or parameter is gone | Persistent identity: a feature or a pick that names node 7 must never find another node under that number | Medium |
> | H7 | **An imported solid is named in a shape file by its content id, and its data is not stored yet.** Loading such a file gives no field and says which solid is missing | The architecture stores imported data beside the file. That store is not needed before parts are saved with their imports (P6) | Cheap |
> | H8 | **There is no checksum.** A changed digit gives another valid shape | The file is meant to be read, edited and compared by people. Measured: of 20,000 copies with one random damage, 19,645 were refused, 355 read as a whole shape, 211 of them a different one | Cheap to add later as an optional member |
> | H9 | **A shape file that cannot be read loads as a scene without a field**, as a damaged STEP file does. `fg probe` then ends with code 2, and `fg view` calls it failed and writes no page | One rule for every kind of file: the load succeeds and the diagnostics say what is wrong | Cheap |
> | H10 | **`fg view` shows a shape file as slices only, and the page's model tables stay empty** | Agreed in `specs/P2.md` (2b): a shaded picture needs meshing (P4). The tree of the shape comes with the feature layer (2c) | Cheap |
>

Open in VS Code: [docs/DECISIONS.md:197](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:197)
<!-- context:end -->

## Connections
- [[SolidCraft is licensed MIT OR Apache-2.0 and is used here under the MIT licence; its name and artwork are not covered]] - `references` [EXTRACTED]
- [[The thirteen reference parts and their expected volumes and boxes come from SolidCraft's testsoracle at commit 7acdfad (cases 01, 02, 03, 10 to 15, 18, 38, 40 and 43), every one marked analytic there]] - `references` [EXTRACTED]
- [[U21 pass criteria 23 to 29 confirmed on 2026-12-05]] - `references` [EXTRACTED]
- [[oracle_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31