---
source_file: "src/step/reader_topology.cpp"
type: "code"
community: "Community 11"
location: "L289"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# Reader::missing_face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::missing_face` · in [[reader_topology.cpp]] · [src/step/reader_topology.cpp:289](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_topology.cpp:289)

```cpp
// Stands in for a face the shell refers to and that cannot be read, so that the shell is known
// to be incomplete.
void Reader::missing_face(brep::Shell& shell) {
  brep::Face f;
  f.surface = placeholder_surface(brep::SurfaceKind::Unsupported, kNoInst);
  f.complete = false;
  part_->model.faces.push_back(std::move(f));
  shell.faces.push_back(static_cast<std::uint32_t>(part_->model.faces.size() - 1));
}
```
<!-- context:end -->

## Connections
- [[dot-placeholder_surface()]] - `calls` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Shell]] - `references` [EXTRACTED]
- [[reader_topology.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11