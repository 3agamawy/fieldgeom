---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Exchange-File Records"
location: "L165"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Part 2b, weaker than asked and not built: no store for imported data, empty model tables in the page, fg inspect takes STEP only, no diff

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › Part 2b: fields without STEP, the shape file
> **Weaker than asked, and not built**
>
> - **A shape file that names an imported solid loads without a field** and says which solid is
>   missing: imported data is not stored beside the file yet (`DECISIONS.md`, H7).
> - **The page for a shape file has empty model tables.** The tree of the shape is part of 2c.
> - **`fg inspect` takes STEP only.**
> - **`diff` of two shapes is not built.** Two files can be compared as text.
>

Open in VS Code: [docs/reports/P2.md:165](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:165)
<!-- context:end -->

## Connections
- [[H7 an imported solid is named in a shape file by its content id, and its data is not stored yet]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Exchange-File_Records