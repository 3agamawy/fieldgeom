---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L806"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# .inner_uses()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:806](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:806)

```cpp
  // Which uses of its edges lie inside a face and bound nothing: those of a seam, and where the
  // surface touches itself along an edge, the uses by this face that go there and back.
  std::vector<char> inner_uses(const std::vector<TrimUse>& uses) const {
    std::vector<char> out(uses.size(), 0);
    std::map<std::uint32_t, std::vector<std::size_t>> open;  // not yet met by one the other way
    for (std::size_t i = 0; i < uses.size(); ++i) {
      const PEdge& e = d.edges[uses[i].edge];
      out[i] = e.seam ? 1 : 0;
      if (e.uses <= 2) {
        continue;
      }
      std::vector<std::size_t>& same = open[uses[i].edge];
      if (!same.empty() && uses[same.back()].along != uses[i].along) {
        out[i] = out[same.back()] = 1;
        same.pop_back();
      } else {
        same.push_back(i);
      }
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_4]] - `calls` [EXTRACTED]
- [[Builder_2]] - `method` [EXTRACTED]
- [[TrimUse]] - `references` [EXTRACTED]
- [[vector_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151