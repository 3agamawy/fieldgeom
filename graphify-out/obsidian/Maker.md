---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 342"
location: "L348"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_342
---

# Maker

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:348](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:348)

```cpp
class Maker {
 public:
  Maker(const Program& program, Formula& out, std::string& why)
      : program_(program), out_(out), why_(why) {
    const Box3& b = program.bounds;
    bounded_ = std::isfinite(norm(b.hi - b.lo));
    for (const Instr& in : program.tape) bounded_ = bounded_ && in.op != Op::Offset;
  }

  // Puts the steps of instruction `i` on the list, its negative with `flip`. `waiting`: how many
  // values wait below it.
  bool add(std::uint32_t i, bool flip, int waiting, int level) {
    if (waiting >= f::kDepth || level > kMostLevels || out_.steps.size() > kMostSteps) {
      why_ = out_.steps.size() > kMostSteps ? "it has too many shapes" : "it is nested too deeply";
      return false;
    }
    while (program_.tape[i].op == Op::Neg) {
      i = program_.tape[i].a;
      flip = !flip;
    }
    const Instr& in = program_.tape[i];
    switch (in.op) {
      case Op::Leaf: {
        leaf(shape_of(program_.leaves[in.a]), in.a, flip, f::kLoad);
        return true;
      }
      case Op::Offset: {
        if (!add(in.a, flip, waiting, level + 1)) return false;
        f::Step s{};
        s.op = f::kOffset;
        s.upright = 1;
        s.k[0] = static_cast<float>(flip ? -in.c.mid() : in.c.mid());
        s.k[1] = static_cast<float>(in.c.rad() + 2.0 * kU * std::fabs(in.c.mid()));
        put(s);
        return true;
      }
      case Op::Min:
      case Op::Max:
        return join(i, flip, waiting, level);
      default:
        why_ = "it has a step that is not known here";
        return false;
    }
  }

 private:
  void put(const f::Step& s, const Shape& shape = {}, std::uint32_t from = 0) {
    out_.steps.push_back(s);
    out_.shapes.push_back(shape);
    out_.from.push_back(from);
  }
  void leaf(const Shape& s, std::uint32_t from, bool flip, f::Op op) {
    f::Step step = step_of(s, out_.centre);
    step.open = flip && bounded_ ? open_faces(s) : 0;
    step.flip = flip ? 1 : 0;
    step.op = op;
    put(step, s, from);
  }

  // The flat faces of a cut that the whole part is on the inner side of. Cutting on beyond them
  // takes nothing more away, and their distance would only be in the way.
  std::uint32_t open_faces(const Shape& s) const {
    const int first = s.kind == 2 ? 0 : 2;  // axis
    const int low = s.kind == 2 ? 0 : (s.kind == 3 ? 1 : 0);
    if (s.kind == 5) return open_cone(s);
    if (s.kind != 2 && s.kind != 3 && s.kind != f::kPlate) return 0;
    std::uint32_t open = 0;
    const Vec3 half = 0.5 * (program_.bounds.hi - program_.bounds.lo);
    for (int i = first; i < 3; ++i) {
      double mid = 0.0;
      for (int j = 0; j < 3; ++j) mid += s.turn[i][j] * (out_.centre[j] - s.at[j]);
      const double reach = std::fabs(s.turn[i][0]) * half.x + std::fabs(s.turn[i][1]) * half.y +
                           std::fabs(s.turn[i][2]) * half.z;
      const double k = s.kind == 3 ? s.k[1] : s.k[i];
      const int face = low + 2 * i - (s.kind == 2 ? 0 : 4);
      if (mid - reach > -k + 1e-6) open |= 1U << face;
      if (mid + reach < k - 1e-6) open |= 1U << (face + 1);
    }
    return open == 63U ? 0U : open;
  }
```
*… 76 more lines: [src/compile/formula.cpp:348-503](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:348)*
<!-- context:end -->

## Connections
- [[dot-Maker()]] - `method` [EXTRACTED]
- [[dot-add()_10]] - `method` [EXTRACTED]
- [[dot-join()_1]] - `method` [EXTRACTED]
- [[dot-leaf()_2]] - `method` [EXTRACTED]
- [[dot-open_cone()]] - `method` [EXTRACTED]
- [[dot-open_faces()]] - `method` [EXTRACTED]
- [[dot-put()_1]] - `method` [EXTRACTED]
- [[Formula_11]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[bounded_]] - `defines` [EXTRACTED]
- [[formula.cpp]] - `contains` [EXTRACTED]
- [[string_97]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_342