---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L450"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .edge_entries()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:450](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:450)

```cpp
  // An edge and its ends as entries of a cell.
  void edge_entries(std::uint32_t index, Points& points) {
    const PEdge& e = d_.edges[index];
    const std::uint32_t name = d_.faces[e.face[0]].model_face;
    const auto across = [&](const Vec3& x) {
      if (e.uses != 2 || e.seam) {
        return Vec3{};
      }
      const PFace& a = d_.faces[e.face[0]];
      const PFace& b = d_.faces[e.face[1]];
      IVec3 na;
      IVec3 nb;
      if (!a.exact || !b.exact || !face_normal(a, IVec3(x), na) || !face_normal(b, IVec3(x), nb)) {
        return Vec3{};
      }
      return (d_.flip * a.sense) * na.mid() + (d_.flip * b.sense) * nb.mid();
    };
    if (plain(e)) {
      t_.entries.push_back(use(first_[index], normal_of(e.st, across), name));
    }
    // A link has no normal here: where it is the nearest thing, it does not tell the side. The
    // nearest point of the chain is not the nearest point of the edge, and how far the two may be
    // apart is not bounded.
    for (std::uint32_t i = 0; i < chains_[index].size(); ++i) {
      t_.entries.push_back(use(first_[index] + i, {}, name));
    }
    for (const int end : {0, 1}) {
      if (has_ends(e)) {
        const PVertex& v = d_.vertices[end == 0 ? e.v0 : e.v1];
        points.add(end == 0 ? e.v0 : e.v1, end_point(e, end),
                   v.decided ? d_.flip * unit(v.normal.mid()) : Vec3{}, name,
                   plain(e) ? first_[index] << 1 | static_cast<std::uint32_t>(end) : kNoIndex);
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-all()_1]] - `calls` [EXTRACTED]
- [[dot-end_point()]] - `calls` [EXTRACTED]
- [[dot-has_ends()]] - `calls` [EXTRACTED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-normal_of()]] - `calls` [EXTRACTED]
- [[dot-use()_4]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[Points]] - `references` [EXTRACTED]
- [[face_normal()]] - `calls` [INFERRED]
- [[plain()_1]] - `calls` [EXTRACTED]
- [[uint32_t_21]] - `references` [EXTRACTED]
- [[unit()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157