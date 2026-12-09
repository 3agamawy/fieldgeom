---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 12"
location: "L414"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_12
---

# prepare_torus_rings()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:414](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:414)

```cpp
// Torus, for a face that is no rectangle in the two angles: finds points on the rings of
// face_set_data.h whose side of the face is certain. A point next to the boundary gets its side
// from the boundary point nearest to it. From there the side is carried to a ring and around
// it, changing with every crossing of the boundary on the way.
bool prepare_torus_rings(const FaceSet::Data& d, PFace& f) {
  const double big = f.g.big;
  const double small = f.g.r;
  // Below this distance a ball about a point of the torus cuts one piece out of it.
  const double clear = 0.9 * std::min(small, big - small);
  if (!round_edges(d, f) || !(clear > 0.0) || !std::isfinite(clear)) {
    return false;
  }
  const double step = 0.05 * clear;
  NearEdges work;
  struct Seed {
    Vec3 point;
    bool inside = false;
  };
  std::vector<Seed> seeds;
  // From a point of the boundary, a short step to either side of its edge.
  const auto beside = [&](const IVec3& x, const IVec3& left) {
    IVec3 unit;
    if (!direction(left, unit)) {
      return;
    }
    for (const double way : {1.0, -1.0}) {
      const Vec3 c = foot(f.g, x.mid() + (way * step) * unit.mid()).point.mid();
      if (const int side = side_by_nearest(d, f, c, 0.25 * step, clear, work)) {
        seeds.push_back({c, side > 0});
      }
    }
  };
  const Vec3 start = to_world(f.g.frame, Vec3{big + small, 0.0, 0.0});
  for (int k = 0; k < 12 && seeds.size() < 4; ++k) {
    const Vec3 probe = ring_point(f.g, start, k % 2, k / 2);
    if (const int side = side_by_nearest(d, f, probe, 1e-3 * small, clear, work)) {
      seeds.push_back({probe, side > 0});
      continue;
    }
    // The boundary point nearest to the probe.
    IVec3 x;
    IVec3 left;
    if (side_by_nearest(d, f, probe, 0.0, kInf, work, &x, &left) != 0) {
      beside(x, left);
    }
  }
  // A small face can lie where no probe finds an edge of it nearest: from any of them the
  // nearest boundary point is then a corner. So also beside the middle of each edge.
  const std::size_t most_seeds = seeds.size() + 8;
  for (std::size_t i = 0; i < f.trim.size() && seeds.size() < most_seeds; ++i) {
    IVec3 x;
    IVec3 left(Vec3{0.0, 0.0, 0.0});
    side_by_nearest(d, f, middle_of(d, d.edges[f.trim[i].edge]), 0.0, kInf, work, &x, &left);
    beside(x, left);
  }
  for (int ring = 0; ring < kRings; ++ring) {
    for (const Seed& seed : seeds) {
      const Tri odd = torus_to_ring(d, f, IVec3(seed.point), ring);
      if (odd == Tri::Maybe) {
        continue;
      }
      const auto r = static_cast<std::uint8_t>(ring);
      const Vec3 first = ring_point(f.g, seed.point, ring, 0);
      const bool first_inside = seed.inside != (odd == Tri::Yes);
      f.known.push_back({first, first_inside, r});
      // Around the ring by sixths of a turn, one way and then the other, as far as each goes.
      int done = 0;
      for (const int way : {1, -1}) {
        Vec3 here = first;
        bool inside = first_inside;
        const int most = 5 - done;
        for (int k = 1; k <= most; ++k) {
          const Vec3 next = ring_point(f.g, first, ring, way * k);
          const Tri crossed = torus_along_ring(d, f, IVec3(here), IVec3(next), ring);
          if (crossed == Tri::Maybe) {
            break;
          }
          inside = inside != (crossed == Tri::Yes);
          f.known.push_back({next, inside, r});
          here = next;
```
*… 10 more lines: [src/brep/face_set_build.cpp:410-499](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:410)*
<!-- context:end -->

## Connections
- [[dot-direction()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-run()_4]] - `calls` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[middle_of()]] - `calls` [EXTRACTED]
- [[ring_point()]] - `calls` [INFERRED]
- [[round_edges()]] - `calls` [EXTRACTED]
- [[side_by_nearest()]] - `calls` [EXTRACTED]
- [[to_world()]] - `calls` [INFERRED]
- [[torus_along_ring()]] - `calls` [INFERRED]
- [[torus_to_ring()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_12