---
source_file: "apps/fg/cli.cpp"
type: "code"
community: "Community 280"
location: "L104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_280
---

# Viewed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli.cpp]] · [apps/fg/cli.cpp:104](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.cpp:104)

```cpp
// One line of the index of a `fg view` run.
struct Viewed {
  std::string file;    // as given
  std::string page;    // the page's file name, empty when none was written
  std::string status;  // "loaded", "partly", "no solid", "failed" (could not be read or written)
  std::string note;    // what was left out, or why it failed
  std::uint64_t parts = 0, solids = 0, faces = 0, edges = 0, not_drawn = 0;
  std::uint64_t spline_edges = 0, faces_not_exact = 0, errors = 0, warnings = 0;
};
```
<!-- context:end -->

## Connections
- [[cli.cpp]] - `contains` [EXTRACTED]
- [[edges_4]] - `defines` [EXTRACTED]
- [[errors]] - `defines` [EXTRACTED]
- [[faces_11]] - `defines` [EXTRACTED]
- [[faces_not_exact_1]] - `defines` [EXTRACTED]
- [[file_1]] - `defines` [EXTRACTED]
- [[index_page()]] - `references` [EXTRACTED]
- [[not_drawn]] - `defines` [EXTRACTED]
- [[note_2]] - `defines` [EXTRACTED]
- [[page]] - `defines` [EXTRACTED]
- [[parts_4]] - `defines` [EXTRACTED]
- [[solids_7]] - `defines` [EXTRACTED]
- [[spline_edges]] - `defines` [EXTRACTED]
- [[status_8]] - `defines` [EXTRACTED]
- [[string_106]] - `references` [EXTRACTED]
- [[uint64_t_24]] - `references` [EXTRACTED]
- [[warnings]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_280