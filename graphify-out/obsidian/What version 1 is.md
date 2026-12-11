---
source_file: "docs/specs/SHAPE_FORMAT.md"
type: "document"
community: "Community 84"
location: "L23"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# What version 1 is

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[SHAPE_FORMAT|docs/specs/SHAPE_FORMAT.md]] › The shape file, version 1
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

Open in VS Code: [docs/specs/SHAPE_FORMAT.md:23](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/SHAPE_FORMAT.md:23)
<!-- context:end -->

## Connections
- [[The shape file, version 1]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84