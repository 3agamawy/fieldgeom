---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 74"
location: "L178"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# .take_apart()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:178](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:178)

```cpp
  void take_apart(const compile::Leaf& leaf) {
    const IAffine& m = leaf.place.to_local;
    const auto row = [&](int i) { return Vec3{m.m[i][0].mid(), m.m[i][1].mid(), m.m[i][2].mid()}; };
    const double s = 1.0 / norm(row(0));  // one mm of the piece is this long in the world
    const Frame3 f{-(s * s) * (m.c.x.mid() * row(0) + m.c.y.mid() * row(1) + m.c.z.mid() * row(2)),
                   s * row(0), s * row(1), s * row(2)};
    const prim::Params& v = leaf.params;
    const auto flat = [&](const Vec3& direction, double at, std::uint32_t face, bool shows = true) {
      Carrier c;
      c.f = frame_about(f.origin + (s * at) * direction, direction);
      return side(c, 1.0, face, shows);
    };
    const auto round = [&](SurfaceKind kind, double up, double r, double big = 0.0) {
      Carrier c;
      c.kind = kind;
      c.f = f;
      c.f.origin = f.origin + (s * up) * f.z;
      c.r = s * r;
      c.big = s * big;
      return c;
    };
    Piece piece;
    piece.box = grown(leaf.bounds, 1e-6);
    switch (leaf.kind) {
      case LeafKind::Plane: {
        const double len = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        piece.any = {{flat(unit(rotate(f, Vec3{v[0], v[1], v[2]})), v[3] / len, 0)}};
        break;
      }
      case LeafKind::Box:
        piece.any = {{flat(-f.x, v[0], 0), flat(f.x, v[0], 1), flat(-f.y, v[1], 2),
                      flat(f.y, v[1], 3), flat(-f.z, v[2], 4), flat(f.z, v[2], 5)}};
        break;
      case LeafKind::Cylinder:
        piece.any = {{side(round(SurfaceKind::Cylinder, 0.0, v[0]), 1.0, 0), flat(-f.z, v[1], 1),
                      flat(f.z, v[1], 2)}};
        break;
      case LeafKind::Capsule:
        piece.any = {{side(round(SurfaceKind::Cylinder, 0.0, v[0]), 1.0, 0),
                      flat(-f.z, v[1], 1, false), flat(f.z, v[1], 2, false)},
                     {side(round(SurfaceKind::Sphere, -v[1], v[0]), 1.0, 1)},
                     {side(round(SurfaceKind::Sphere, v[1], v[0]), 1.0, 2)}};
        break;
      case LeafKind::Cone: {
        // From the smaller end, with z towards the larger one.
        const bool up = v[1] > v[0];
        Carrier c = round(SurfaceKind::Cone, up ? -v[2] : v[2], std::min(v[0], v[1]));
        c.k = std::fabs(v[1] - v[0]) / (2.0 * v[2]);
        if (!up) {
          c.f.y = -c.f.y;
          c.f.z = -c.f.z;
        }
        if (c.k < kSame) {
          c.kind = SurfaceKind::Cylinder;
          c.k = 0.0;
        }
        piece.any = {{side(c, 1.0, 0), flat(-f.z, v[2], 1), flat(f.z, v[2], 2)}};
        break;
      }
      case LeafKind::Sphere:
        piece.any = {{side(round(SurfaceKind::Sphere, 0.0, v[0]), 1.0, 0)}};
        break;
      case LeafKind::Torus:
        piece.any = {{side(round(SurfaceKind::Torus, 0.0, v[1], v[0]), 1.0, 0)}};
        break;
      default:
        throw Refused{"the design holds an imported solid"};
    }
    pieces_.push_back(std::move(piece));
  }
```
<!-- context:end -->

## Connections
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[dot-run()_3]] - `calls` [EXTRACTED]
- [[dot-side()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Leaf_18]] - `references` [EXTRACTED]
- [[frame_about()]] - `calls` [INFERRED]
- [[grown()_3]] - `calls` [EXTRACTED]
- [[rotate()_1]] - `calls` [INFERRED]
- [[unit()_6]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_74