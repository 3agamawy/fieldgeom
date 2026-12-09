---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L645"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .faces()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:645](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:645)

```cpp
  void faces() {
    std::map<std::pair<std::uint32_t, bool>, std::vector<Half>> groups;
    for (std::uint32_t e = 0; e < edges_.size(); ++e) {
      for (std::uint32_t s = 0; s < 2; ++s) {
        groups[{edges_[e].use[s].carrier, edges_[e].use[s].out}].push_back({e, s});
      }
    }
    std::vector<char> has_edges(carriers_.size(), 0);
    for (const auto& [key, halves] : groups) {
      has_edges[key.first] = 1;
      split(key.first, key.second, join(key.first, key.second, halves));
    }
    // A ball or a ring that nothing cuts.
    for (std::uint32_t c = 0; c < carriers_.size(); ++c) {
      const Carrier& k = carriers_[c];
      if (has_edges[c] != 0 || (k.kind != SurfaceKind::Sphere && k.kind != SurfaceKind::Torus)) {
        continue;
      }
      double clear = 0.0;
      Vec3 at;
      for (int i = 0; i < 24; ++i) {
        const double t = 2.399963 * i;
        const double z = (i + 0.5) / 12.0 - 1.0;
        const double flat = std::sqrt(1.0 - z * z);
        const Vec3 d = flat * std::cos(t) * k.f.x + flat * std::sin(t) * k.f.y;
        const Vec3 p = k.kind == SurfaceKind::Sphere
                           ? k.f.origin + k.r * (d + z * k.f.z)
                           : k.f.origin + k.big * unit(d) + k.r * (flat * unit(d) + z * k.f.z);
        double least = k.r;
        for (std::uint32_t o = 0; o < carriers_.size(); ++o) {
          const double v = o == c ? least : std::fabs(value(carriers_[o], p));
          if (v < least && matters(o, p, v)) least = v;
        }
        if (least > clear) {
          clear = least;
          at = p;
        }
      }
      const Vec3 step = 0.1 * clear * normal(k, at);
      const bool below = inside(at - step);
      if (below != inside(at + step)) faces_.push_back({c, below, {}, at});
    }
    if (faces_.empty()) throw Refused{"nothing is left of the part"};
  }
```
<!-- context:end -->

## Connections
- [[dot-inside()_1]] - `calls` [EXTRACTED]
- [[dot-join()_2]] - `calls` [EXTRACTED]
- [[dot-matters()]] - `calls` [EXTRACTED]
- [[dot-run()_3]] - `calls` [EXTRACTED]
- [[dot-split()_1]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[normal()]] - `calls` [INFERRED]
- [[unit()_5]] - `calls` [INFERRED]
- [[value()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_20