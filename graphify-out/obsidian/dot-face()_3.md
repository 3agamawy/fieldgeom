---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:49)

```cpp
  // All that says where a face is, the same whatever way it was written.
  void face(const Face& f, const Frame3& frame, Numbers& out) {
    frame_ = &frame;
    to_ = &out;
    out.clear();
    if (f.surface < m_.surfaces.size()) {
      surface(m_.surfaces[f.surface], f.same_sense ? 1.0 : -1.0);
    } else {
      put(-1);
    }
    std::size_t count = 0;
    for (const Loop& loop : f.loops) {
      for (const CoEdge& c : loop.coedges) {
        if (c.edge >= m_.edges.size() || seam_[c.edge] != 0) continue;
        if (count == edges_.size()) edges_.emplace_back();
        to_ = &edges_[count++];
        to_->clear();
        edge(m_.edges[c.edge], c.reversed);
      }
    }
    std::sort(edges_.begin(), edges_.begin() + static_cast<std::ptrdiff_t>(count));
    for (std::size_t i = 0; i < count; ++i) {
      out.push_back(static_cast<std::int64_t>(edges_[i].size()));
      out.insert(out.end(), edges_[i].begin(), edges_[i].end());
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-edge()_2]] - `calls` [EXTRACTED]
- [[dot-put()_1]] - `calls` [EXTRACTED]
- [[dot-surface()_3]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Face_18]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Numbers_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_41