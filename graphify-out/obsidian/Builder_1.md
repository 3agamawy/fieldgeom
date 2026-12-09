---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# Builder

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:144](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:144)

```cpp
class Builder {
 public:
  Builder(const compile::Program& design, unsigned threads, Memory::Impl* memory)
      : design_(design), threads_(std::max(1U, threads)), memory_(memory) {}

  void run(Table& out) {
    if (design_.tape.empty()) throw Refused{"the design is empty"};
    for (std::uint32_t i = 0; i < design_.leaves.size(); ++i) take_apart(design_.leaves[i]);
    for (const compile::Instr& i : design_.tape) {
      if (i.op == Op::Offset) throw Refused{"the design has an offset"};
      if (i.op != Op::Leaf && i.op != Op::Min && i.op != Op::Max && i.op != Op::Neg) {
        throw Refused{"the design has an operation that is not known here"};
      }
    }
    if (!design_.bounds.is_finite()) throw Refused{"the shape has no end"};
    users();
    curves();
    stretches();
    merge();
    faces();
    finish(out);
  }

 private:
  // ---------------------------------------------------------------------- 1. the surfaces
  Side side(Carrier c, double sign, std::uint32_t face, bool shows = true) {
    double turned = 1.0;
    for (std::uint32_t i = 0; i < carriers_.size(); ++i) {
      if (same(carriers_[i], c, turned)) return {i, sign * turned, face, shows};
    }
    carriers_.push_back(c);
    return {static_cast<std::uint32_t>(carriers_.size() - 1), sign, face, shows};
  }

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
```
*… 320 more lines: [src/boundary/table.cpp:144-543](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:144)*
<!-- context:end -->

## Connections
- [[dot-Builder()]] - `method` [EXTRACTED]
- [[dot-corner()]] - `method` [EXTRACTED]
- [[dot-curves()]] - `method` [EXTRACTED]
- [[dot-faces()]] - `method` [EXTRACTED]
- [[dot-finish()_2]] - `method` [EXTRACTED]
- [[dot-from()]] - `method` [EXTRACTED]
- [[dot-hold_against_the_formula()]] - `method` [EXTRACTED]
- [[dot-in_piece()]] - `method` [EXTRACTED]
- [[dot-inside()_1]] - `method` [EXTRACTED]
- [[dot-join()_2]] - `method` [EXTRACTED]
- [[dot-keep()_1]] - `method` [EXTRACTED]
- [[dot-leaving()]] - `method` [EXTRACTED]
- [[dot-matters()]] - `method` [EXTRACTED]
- [[dot-meeting()]] - `method` [EXTRACTED]
- [[dot-merge()]] - `method` [EXTRACTED]
- [[dot-on_face()]] - `method` [EXTRACTED]
- [[dot-origin()]] - `method` [EXTRACTED]
- [[dot-run()_3]] - `method` [EXTRACTED]
- [[dot-side()]] - `method` [EXTRACTED]
- [[dot-split()_1]] - `method` [EXTRACTED]
- [[dot-stretch()]] - `method` [EXTRACTED]
- [[dot-stretches()]] - `method` [EXTRACTED]
- [[dot-take_apart()]] - `method` [EXTRACTED]
- [[dot-to()]] - `method` [EXTRACTED]
- [[dot-use_of()]] - `method` [EXTRACTED]
- [[dot-users()]] - `method` [EXTRACTED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Corner]] - `references` [EXTRACTED]
- [[Curve_11]] - `references` [EXTRACTED]
- [[Edge_3]] - `references` [EXTRACTED]
- [[Face_1]] - `contains` [EXTRACTED]
- [[Impl_1]] - `references` [EXTRACTED]
- [[Loop_1]] - `contains` [EXTRACTED]
- [[Piece_3]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[carriers_]] - `defines` [EXTRACTED]
- [[cells__1]] - `defines` [EXTRACTED]
- [[corners__1]] - `defines` [EXTRACTED]
- [[edges__1]] - `defines` [EXTRACTED]
- [[int64_t_4]] - `references` [EXTRACTED]
- [[map_5]] - `references` [EXTRACTED]
- [[memory__2]] - `defines` [EXTRACTED]
- [[pieces__3]] - `defines` [EXTRACTED]
- [[table.cpp]] - `contains` [EXTRACTED]
- [[threads__3]] - `defines` [EXTRACTED]
- [[truth_]] - `defines` [EXTRACTED]
- [[tuple_1]] - `references` [EXTRACTED]
- [[uint32_t_39]] - `references` [EXTRACTED]
- [[vector_47]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20