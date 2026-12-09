---
source_file: "src/mesh/faces.cpp"
type: "code"
community: "Community 145"
location: "L152"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# .write()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[faces.cpp]] · [src/mesh/faces.cpp:152](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp:152)

```cpp
  void write(std::uint32_t count) {
    // What is there already keeps its normals.
    std::map<std::pair<std::uint32_t, std::uint32_t>, std::uint32_t> corner;
    for (std::uint32_t i = 0; i < place_of_.size(); ++i) {
      corner.try_emplace({place_of_[i], s_.patch[i]}, i);
    }
    const auto put = [&](std::uint32_t place, std::uint32_t face, const Vec3& normal) {
      const auto [it, fresh] =
          corner.try_emplace({place, face}, static_cast<std::uint32_t>(s_.points.size()));
      if (fresh) {
        s_.points.push_back(places_[place]);
        s_.normals.push_back(normal);
        s_.patch.push_back(face);
      }
      return it->second;
    };
    const auto middle = [&](std::uint32_t a, std::uint32_t b) {
      const auto it = split_.find(a < b ? Side{a, b} : Side{b, a});
      return it == split_.end() ? kNone : it->second;
    };
    std::vector<std::uint32_t> out;
    out.reserve(s_.triangles.size());
    const std::uint32_t sure = count - static_cast<std::uint32_t>(s_.suspect);
    std::uint64_t suspect = 0;
    for (std::uint32_t t = 0; t < count; ++t) {
      const Triangle c = corners(t);
      const Triangle face = labels_[t];
      Vec3 normal[3];
      for (std::uint32_t k = 0; k < 3; ++k) normal[k] = s_.normals[s_.triangles[3 * t + k]];
      const Vec3 mean = normal[0] + normal[1] + normal[2];
      const Vec3 flat = norm(mean) > 0.0 ? mean / norm(mean) : normal[0];
      const std::size_t before = out.size();
      const auto add = [&](std::uint32_t a, std::uint32_t b, std::uint32_t d, std::uint32_t f) {
        for (const std::uint32_t place : {a, b, d}) {
          Vec3 n = flat;
          for (std::size_t k = 0; k < 3; ++k) {
            if (c[k] == place) n = normal[k];
          }
          out.push_back(put(place, f, n));
        }
      };
      const std::uint32_t m[3] = {middle(c[0], c[1]), middle(c[1], c[2]), middle(c[2], c[0])};
      const int cuts = (m[0] != kNone) + (m[1] != kNone) + (m[2] != kNone);
      if (cuts == 0) {
        add(c[0], c[1], c[2], face[0]);
      } else if (cuts == 1) {
        const std::size_t k = m[0] != kNone ? 0 : m[1] != kNone ? 1 : 2;
        const std::size_t next = (k + 1) % 3;
        const std::size_t last = (k + 2) % 3;
        add(c[k], m[k], c[last], face[k]);
        add(m[k], c[next], c[last], face[next]);
      } else if (cuts == 2) {
        // Both cut sides meet at corner k.
        const std::size_t k = m[1] == kNone ? 0 : m[2] == kNone ? 1 : 2;
        const std::size_t next = (k + 1) % 3;
        const std::size_t last = (k + 2) % 3;
        add(c[k], m[k], m[last], face[k]);
        add(m[k], c[next], c[last], face[next]);
        add(m[k], c[last], m[last], face[next]);
      } else {
        const auto centre = static_cast<std::uint32_t>(places_.size());
        places_.push_back((places_[m[0]] + places_[m[1]] + places_[m[2]]) / 3.0);
        for (std::size_t k = 0; k < 3; ++k) {
          add(centre, m[(k + 2) % 3], c[k], face[k]);
          add(centre, c[k], m[k], face[k]);
        }
      }
      if (t >= sure) suspect += (out.size() - before) / 3;
    }
    s_.triangles = std::move(out);
    s_.suspect = suspect;
  }
```
<!-- context:end -->

## Connections
- [[dot-corners()]] - `calls` [EXTRACTED]
- [[dot-run()_8]] - `calls` [EXTRACTED]
- [[Cutter]] - `method` [EXTRACTED]
- [[uint32_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145