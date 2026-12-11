---
source_file: "docs/specs/SHAPE_FORMAT.md"
type: "document"
community: "Community 84"
location: "L46"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# What the reader does

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[SHAPE_FORMAT|docs/specs/SHAPE_FORMAT.md]] › The shape file, version 1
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

Open in VS Code: [docs/specs/SHAPE_FORMAT.md:46](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/SHAPE_FORMAT.md:46)
<!-- context:end -->

## Connections
- [[The shape file, version 1]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84