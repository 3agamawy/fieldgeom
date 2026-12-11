---
source_file: "docs/specs/SHAPE_FORMAT.md"
type: "document"
community: "Community 84"
location: "L60"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# What the writer does

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[SHAPE_FORMAT|docs/specs/SHAPE_FORMAT.md]] › The shape file, version 1
> **What the writer does**
>
> One shape has one text: the members in a fixed order, `schema_version` first, two spaces of
> indent, one node per line, every number written with the fewest digits that read back as the same
> float64. Reading a file the engine wrote and writing it again gives the same bytes. So two
> versions of a design can be compared line by line, and a file can be checked into version control.
>

Open in VS Code: [docs/specs/SHAPE_FORMAT.md:60](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/SHAPE_FORMAT.md:60)
<!-- context:end -->

## Connections
- [[The shape file, version 1]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84