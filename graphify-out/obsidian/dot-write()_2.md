---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 362"
location: "L896"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_362
---

# .write()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:896](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:896)

```cpp
  // The result: a corner for every surface that meets at it, with that surface's normal there.
  void write(Surface& out, std::vector<Triangle>& triangles) const {
    std::stable_partition(triangles.begin(), triangles.end(),
                          [](const Triangle& t) { return !t.suspect; });
    using Key = std::tuple<std::uint64_t, std::uint32_t, std::uint32_t>;
    std::map<Key, std::uint32_t> patches;
    std::map<std::pair<std::uint32_t, std::uint32_t>, std::uint32_t> written;
    for (const Triangle& t : triangles) {
      const eval::PatchId& id = crossings_[t.crossing].patch;
      const auto [patch, fresh] = patches.try_emplace(
          Key{id.node(), id.face(), id.instance()}, static_cast<std::uint32_t>(out.patches.size()));
      if (fresh) out.patches.push_back(id);
      for (const std::uint32_t c : t.c) {
        const auto [at, added] =
            written.try_emplace({c, patch->second}, static_cast<std::uint32_t>(out.points.size()));
        if (added) {
          Vec3 n = crossings_[t.crossing].n;
          for (const Sheet& s : sheets_[c]) {
            if (s.patch == id) n = s.n;
          }
          out.points.push_back(corners_[c]);
          out.normals.push_back(n);
          out.patch.push_back(patch->second);
        }
        out.triangles.push_back(at->second);
      }
      out.suspect += t.suspect ? 1 : 0;
    }
    if (out.triangles.empty()) out.note = "no surface was found in the field";
  }
```
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-instance()]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[dot-picture()_2]] - `calls` [EXTRACTED]
- [[dot-run()_5]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[Surface_21]] - `references` [EXTRACTED]
- [[Triangle_1]] - `references` [EXTRACTED]
- [[vector_107]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_362