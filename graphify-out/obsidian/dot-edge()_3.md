---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L353"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:353](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:353)

```cpp
  // The curves of an edge.
  void edge(std::uint32_t index) {
    const PEdge& e = d_.edges[index];
    first_[index] = static_cast<std::uint32_t>(t_.curves.size());
    if (!plain(e)) {
      chains_[index] = chain_of(d_, e);
      for (const Link& k : chains_[index]) {
        link(k);
      }
      return;
    }
    const Stretch& st = e.st;
    brick::CurveT<double> k{};
    if (st.kind == CurveKind::Line) {
      k.kind = brick::kLine;
      k.o = flat(st.frame.origin + st.t0 * st.frame.x - mid_);
      k.z = flat(st.frame.x);
      k.len = st.t1 - st.t0;
    } else {
      k.kind = brick::kCircle;
      k.flags = st.sweep == Sweep::Full    ? 0U
                : st.sweep == Sweep::Minor ? static_cast<std::uint32_t>(brick::kArcMinor)
                : st.sweep == Sweep::Half  ? static_cast<std::uint32_t>(brick::kArcHalf)
                                           : static_cast<std::uint32_t>(brick::kArcMajor);
      k.o = flat(st.frame.origin - mid_);
      k.z = flat(st.frame.z);
      k.radius = st.a;
      const auto way = [&](const Dir2& t) { return unit(t.c * st.frame.x + t.s * st.frame.y); };
      const Vec3 centre = st.frame.origin - mid_;
      k.n0 = flat(cross(st.frame.z, way(st.d0)));
      k.v0 = flat(centre + st.a * way(st.d0));
      k.n1 = flat(cross(way(st.d1), st.frame.z));
      k.v1 = flat(centre + st.a * way(st.d1));
    }
    add(k, e.box);
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_5]] - `calls` [EXTRACTED]
- [[dot-all()_1]] - `calls` [EXTRACTED]
- [[dot-link()_1]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[chain_of()]] - `calls` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[flat()]] - `calls` [EXTRACTED]
- [[plain()]] - `calls` [EXTRACTED]
- [[uint32_t_14]] - `references` [EXTRACTED]
- [[unit()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157