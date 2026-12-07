---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L671"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .edge_entry()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:671](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:671)

```cpp
  void edge_entry(std::uint32_t index, const Lists& lists, double H) {
    const PEdge& e = d_.edges[index];
    const std::uint32_t face = d_.faces[e.face[0]].model_face;
    const auto across = [&](const Vec3& x) {
      if (e.uses != 2 || e.seam) {
        return Vec3{};
      }
      const PFace& a = d_.faces[e.face[0]];
      const PFace& b = d_.faces[e.face[1]];
      IVec3 na;
      IVec3 nb;
      if (!a.exact || !b.exact || !normal_at(a.g, IVec3(x), na) || !normal_at(b.g, IVec3(x), nb)) {
        return Vec3{};
      }
      return (d_.flip * a.sense) * na.mid() + (d_.flip * b.sense) * nb.mid();
    };
    bool whole = false;
    double radii = 0.0;
    const bool is_plain = plain(e);
    if (!is_plain) {
      for (const Link& k : s_.chains[index]) {
        if (out_of_reach(k, lists.corners, c_, D_)) {
          continue;
        }
        if (!(k.arc.off < kInf)) {
          box(brick::kRedo, k.arc.box, face);
          continue;
        }
        // Without a normal: where a link is the nearest thing, it does not tell the side. The
        // nearest point of the chain is not the nearest point of the edge, and how far the two
        // may be apart is not bounded here.
        link(k, c_, H, false, face, Vec3{}, radii);
        error = std::max(error, distance_error(H, D_, radii) + k.arc.off);
        cost += k.arc.radius > 0.0 ? 2 : 1;
      }
    } else if (curve(e, c_, H, false, face, across, whole, radii)) {
      error = std::max(error, distance_error(H, D_, radii));
      cost += e.st.kind == CurveKind::Line ? 1 : 2;
    }
    if (!has_ends(e)) {
      return;
    }
    for (const int end : {0, 1}) {
      const Vec3 x = end_point(e, end);
      const std::uint32_t v = end == 0 ? e.v0 : e.v1;
      // Is the nearest point of this edge always on the near side of the end?
      const bool beaten =
          is_plain && (whole || (e.st.kind == CurveKind::Line && dot(c_ - x, st_way(e, end)) > H));
      bool known = false;
      for (End& other : ends_) {
        if (other.vertex == v && norm(other.x - x) < kSame) {
          other.beaten = other.beaten || beaten;
          known = true;
        }
      }
      if (!known) {
        const PVertex& pv = d_.vertices[v];
        const Vec3 n = pv.decided ? d_.flip * unit(pv.normal.mid()) : Vec3{};
        const bool far = norm(c_ - x) > D_;
        ends_.push_back({v, face, x, n, beaten || far});
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-box()_1]] - `calls` [EXTRACTED]
- [[dot-curve()_1]] - `calls` [EXTRACTED]
- [[dot-end_point()]] - `calls` [EXTRACTED]
- [[dot-has_ends()]] - `calls` [EXTRACTED]
- [[dot-link()_1]] - `calls` [EXTRACTED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-out_of_reach()]] - `calls` [EXTRACTED]
- [[dot-st_way()]] - `calls` [EXTRACTED]
- [[dot-write()]] - `calls` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[Lists]] - `references` [EXTRACTED]
- [[distance_error()]] - `calls` [EXTRACTED]
- [[dot()_3]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[normal_at()]] - `calls` [INFERRED]
- [[plain()]] - `calls` [EXTRACTED]
- [[uint32_t_48]] - `references` [EXTRACTED]
- [[unit()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89