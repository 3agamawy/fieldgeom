---
source_file: "docs/specs/SHAPE_FORMAT.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# The shape file, version 1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[SHAPE_FORMAT|docs/specs/SHAPE_FORMAT.md]]
> **The shape file, version 1**
>
> A design as a file: `name.shape.json`. Frozen on 2026-12-10 (step #5 of the plan; `DECISIONS.md`,
> U44). The schema is shape_v1.schema.json (`docs/specs/shape_v1.schema.json`). The reader and the writer are
> `src/graph/shape.cpp`, and Python writes the same bytes (`python/fieldgeom/shapes.py`).
>
> ```json
> {
>   "schema_version": 1,
>   "units": "mm",
>   "root": 3,
>   "params": [
>     {"id": 1, "name": "hole_diameter", "value": 8}
>   ],
>   "nodes": [
>     {"id": 1, "kind": "box", "name": "block", "args": [60, 40, 20]},
>     {"id": 2, "kind": "cylinder", "name": "drill", "args": [{"param": 1}, 30]},
>     {"id": 3, "kind": "difference", "name": "block with hole", "inputs": [1, 2]}
>   ]
> }
> ```
>
> **What version 1 is**
>
> - **One flat list of nodes.** A node has an id, a kind, maybe a name, the ids of its inputs, and
>   its numbers. The kinds and what each takes: `include/fieldgeom/graph/graph.h`. Every round size
>   is a diameter, every other size a full length, in millimetres. Negative is inside.
> - **A number is a number or one named parameter,** `{"param": id}`. Nothing else. There is no
>   formula, no condition, no loop and no script in a shape file, and there never will be in
>   version 1. Those belong in the program that writes the file, as in Python (step #20).
> - **Ids** are whole numbers from 1, listed in increasing order, given out once and never reused.
>   `next_ids` is written only when an id was given out and its record removed.
> - **Optional records:** `datums` and `features` say what groups of nodes are as a design (a hole,
>   a pocket), with names for their faces. A node of kind `face_set` names an imported solid by the
>   hash of its content.
> - **Reserved names.** The members `profiles` and `revolves` and the kinds `profile2d`, `revolve`
>   and `sweep` are names of version 1 that no file may use yet. A file that holds one is refused, by
>   name (`shape.reserved`). They come with their own steps (sketches and revolved shapes with the
>   CAD layer, sweeps with Phase 2), and each will say then whether it fits version 1 or needs
>   version 2.
> - **No status in the file.** How sure an answer is belongs to the answer: every distance comes
>   with its bound and with one of certified, bound-only or unknown. What a node promises about
>   distances follows from its kind and is worked out when the file is read
>   (`ARCHITECTURE.md`, section 3.2). A file cannot claim more than its nodes give.
>
> **What the reader does**
>
> - It reads all of a file or none of it. An unknown member, an unknown kind, a string where a
>   number belongs, a reference that leads nowhere: each is refused with a message that names the
>   place. Nothing is skipped and nothing is guessed. Every node is checked, also one that the
>   shape does not use.
> - `schema_version` must be 1. A larger number is refused with a message that names the version
>   this engine reads. An engine never reads a newer file as if it were an old one.
> - The earlier spelling of the member, `fieldgeom_shape`, is still read, as the same shape. It is
>   never written. A file that holds both spellings is refused.
> - The cases are files: `tests/data/shape_cases` holds good files, files the reader and the schema
>   both refuse, and files only the reader can refuse (a schema cannot follow a reference). The
>   reader's tests and the schema's check (`tools/check_shape_schema.py`) read the same ones.
>
> **What the writer does**
>
> *… 17 more lines in the source.*

Open in VS Code: [docs/specs/SHAPE_FORMAT.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/SHAPE_FORMAT.md:1)
<!-- context:end -->

## Connections
- [[SHAPE_FORMAT]] - `contains` [EXTRACTED]
- [[What may never change inside version 1]] - `contains` [EXTRACTED]
- [[What the reader does]] - `contains` [EXTRACTED]
- [[What the writer does]] - `contains` [EXTRACTED]
- [[What version 1 is]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84