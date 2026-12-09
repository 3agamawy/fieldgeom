---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L806"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .origin()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:806](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:806)

```cpp
  // The piece that a face comes from: the first one with a face there, as a tie in the formula
  // goes to the first.
  compile::FaceFrom origin(const Face& face) const {
    for (std::uint32_t i = 0; i < pieces_.size(); ++i) {
      for (const std::vector<Side>& group : pieces_[i].any) {
        for (const Side& s : group) {
          if (s.carrier != face.carrier || !s.shows || !on_face(group, s, face.probe)) continue;
          return {design_.leaves[i].source, s.face, design_.leaves[i].instance};
        }
      }
    }
    return {};
  }
```
<!-- context:end -->

## Connections
- [[dot-finish()_2]] - `calls` [EXTRACTED]
- [[dot-on_face()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Face_1]] - `references` [EXTRACTED]
- [[FaceFrom]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20