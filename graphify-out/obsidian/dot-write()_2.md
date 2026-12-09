---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L763"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# .write()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:763](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:763)

```cpp
  // The result: a corner for every surface that meets at it, with that surface's normal there.
  void write() {
    std::stable_partition(triangles_.begin(), triangles_.end(),
                          [](const Triangle& t) { return !t.suspect; });
    using Key = std::tuple<std::uint64_t, std::uint32_t, std::uint32_t>;
    std::map<Key, std::uint32_t> patches;
    std::map<std::pair<std::uint32_t, std::uint32_t>, std::uint32_t> written;
    for (const Triangle& t : triangles_) {
      const eval::PatchId& id = crossings_[t.crossing].patch;
      const auto [patch, fresh] = patches.try_emplace(
          Key{id.node, id.face, id.instance}, static_cast<std::uint32_t>(out_.patches.size()));
      if (fresh) out_.patches.push_back(id);
      for (const std::uint32_t c : t.c) {
        const auto [at, added] =
            written.try_emplace({c, patch->second}, static_cast<std::uint32_t>(out_.points.size()));
        if (added) {
          Vec3 n = crossings_[t.crossing].n;
          for (const Sheet& s : sheets_[c]) {
            if (s.patch == id) n = s.n;
          }
          out_.points.push_back(corners_[c]);
          out_.normals.push_back(n);
          out_.patch.push_back(patch->second);
        }
        out_.triangles.push_back(at->second);
      }
      out_.suspect += t.suspect ? 1 : 0;
    }
    if (out_.triangles.empty()) out_.note = "no surface was found in the field";
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_5]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179