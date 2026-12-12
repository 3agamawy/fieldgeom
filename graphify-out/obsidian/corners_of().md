---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# corners_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:100](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:100)

```cpp
std::vector<Corner> corners_of(const FaceSet::Data& d, const PFace& f) {
  std::vector<Corner> out(f.trim.size());
  struct End {
    std::uint32_t vertex;
    std::uint32_t use;
    int end;
    Vec3 left;
    Vec3 way;  // along the edge, away from the corner
  };
  std::vector<End> ends;
  for (std::uint32_t i = 0; i < f.trim.size(); ++i) {
    const PEdge& e = d.edges[f.trim[i].edge];
    if (e.pieces == kNoIndex && e.st.kind != CurveKind::Line && e.st.sweep == Sweep::Full) {
      continue;
    }
    for (const int end : {0, 1}) {
      const Vec3 x = d.vertices[end == 0 ? e.v0 : e.v1].point;
      Vec3 grows;
      if (plain(e)) {
        grows = grows_at(e.st, x);
      } else if (e.pieces != kNoIndex) {
        grows = travel_at(d.curves[e.pieces], end == 1);
      } else {
        const Dir2 at = end == 0 ? e.st.d0 : e.st.d1;
        const double len = hypot2(at.c, at.s);
        grows = unit((-e.st.a * at.s / len) * e.st.frame.x + (e.st.b * at.c / len) * e.st.frame.y);
      }
      ends.push_back({end == 0 ? e.v0 : e.v1, i, end, left_of(f, f.trim[i].along, x, grows),
                      end == 0 ? grows : -grows});
    }
  }
  std::sort(ends.begin(), ends.end(), [](const End& a, const End& b) {
    return a.vertex != b.vertex ? a.vertex < b.vertex
                                : (a.use != b.use ? a.use < b.use : a.end < b.end);
  });
  for (std::size_t i = 0; i < ends.size();) {
    std::size_t j = i;
    while (j < ends.size() && ends[j].vertex == ends[i].vertex) {
      ++j;
    }
    // One edge arrives and one leaves: the sum of their two ways in points into the face at any
    // corner that is not folded shut.
    Vec3 sum;
    if (j - i == 2 && norm(ends[i].left) > 0.5 && norm(ends[i + 1].left) > 0.5) {
      sum = ends[i].left + ends[i + 1].left;
      sum = norm(sum) > 1e-2 ? unit(sum)
                             : cusp_side(d, f, d.vertices[ends[i].vertex].point,
                                         unit(ends[i].way + ends[i + 1].way));
    }
    for (; i < j; ++i) {
      out[ends[i].use].left[ends[i].end] = sum;
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-face()_3]] - `calls` [EXTRACTED]
- [[Corner_2]] - `references` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[cusp_side()]] - `calls` [EXTRACTED]
- [[grows_at()]] - `calls` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[left_of()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[plain()]] - `calls` [EXTRACTED]
- [[travel_at()]] - `calls` [INFERRED]
- [[unit()_1]] - `calls` [EXTRACTED]
- [[vector_69]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157