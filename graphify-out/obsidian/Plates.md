---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 293"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# Plates

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:85](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:85)

```cpp
// Boxes and cylinders that make a plate with rounded corners together: two crossed boxes with four
// cylinders, or one box with two (a slot). Then plates that make one with a round edge: the whole
// outline, a smaller plate that goes deeper, and the cylinders, rings or balls between them.
class Plates {
 public:
  struct Plate {
    Shape shape;
    std::vector<Formula::From> faces;
  };
  explicit Plates(std::vector<Group>& group) : group_(group) {}

  // What is in a plate is marked as used.
  std::vector<Plate> find() {
    std::vector<Plate> found;
    for (std::size_t i = 0; i < group_.size(); ++i) {
      for (int up = 0; up < 3 && is(i, 2); ++up) {
        for (std::size_t j = i + 1; j <= group_.size() && is(i, 2); ++j) {
          Plate p{{}, std::vector<Formula::From>(18)};
          if (j < group_.size() ? crossed(i, j, up, p) : slot(i, up, p)) {
            found.push_back(std::move(p));
          }
        }
      }
    }
    for (Plate& p : found) {
      if (p.shape.round == 0.0) deepen(p, found);
    }
    std::erase_if(found, [](const Plate& p) { return p.faces.empty(); });
    for (std::size_t i = 0; i < group_.size(); ++i) {  // a round one
      if (is(i, 3)) {
        Plate p{group_[i].shape, std::vector<Formula::From>(18)};
        p.shape.kind = f::kPlate;
        p.shape.k[2] = p.shape.k[1];
        p.shape.k[3] = p.shape.k[0];
        p.shape.k[0] = p.shape.k[1] = 0.0;
        for (std::uint32_t k = 0; k < 10; ++k) p.faces[k] = {group_[i].leaf, k < 2 ? k + 1 : 0};
        group_[i].used = true;
        if (deepen(p, found)) {
          found.push_back(std::move(p));
        } else {
          group_[i].used = false;
        }
      }
    }
    return found;
  }

 private:
  static constexpr double kSame = 1e-9;

  bool is(std::size_t i, std::uint32_t kind) const {
    return !group_[i].used && group_[i].shape.kind == kind;
  }
  // The box's frame with axis `up` as z. axis[i]: which axis of the box is axis i of the plate.
  static Shape turned(const Shape& b, int up, int* axis) {
    Shape s = b;
    for (int i = 0; i < 3; ++i) {
      axis[i] = (up + 1 + i) % 3;
      std::copy_n(b.turn[axis[i]], 3, s.turn[i]);
      s.k[i] = b.k[axis[i]];
    }
    s.kind = f::kPlate;
    return s;
  }
  static double size_of(const Shape& s) {
    return std::fabs(s.k[0]) + std::fabs(s.k[1]) + std::fabs(s.k[2]) + std::fabs(s.k[3]);
  }
  static double along(const Shape& a, int i, const Shape& b, int j) {
    return a.turn[i][0] * b.turn[j][0] + a.turn[i][1] * b.turn[j][1] + a.turn[i][2] * b.turn[j][2];
  }
  // Where the origin of s is in the frame of `in`, against (x, y, z).
  static bool at(const Shape& in, const Shape& s, double x, double y, double z, double size) {
    for (int j = 0; j < 3; ++j) {
      const double want = in.at[j] + x * in.turn[0][j] + y * in.turn[1][j] + z * in.turn[2][j];
      if (std::fabs(s.at[j] - want) > kSame * size) return false;
    }
    return true;
  }
  // A shape that is not used yet, at (x, y, z) in the frame of `in`, whose own z goes along axis
  // `axis` of it, with these sizes.
```
*… 185 more lines: [src/compile/formula.cpp:82-346](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:82)*
<!-- context:end -->

## Connections
- [[dot-Plates()]] - `method` [EXTRACTED]
- [[dot-along()_2]] - `method` [EXTRACTED]
- [[dot-at()_4]] - `method` [EXTRACTED]
- [[dot-corners()_2]] - `method` [EXTRACTED]
- [[dot-crossed()]] - `method` [EXTRACTED]
- [[dot-deepen()]] - `method` [EXTRACTED]
- [[dot-face()_1]] - `method` [EXTRACTED]
- [[dot-find()_6]] - `method` [EXTRACTED]
- [[dot-find_one()]] - `method` [EXTRACTED]
- [[dot-is()_1]] - `method` [EXTRACTED]
- [[dot-rounded()]] - `method` [EXTRACTED]
- [[dot-same()]] - `method` [EXTRACTED]
- [[dot-same_turn()]] - `method` [EXTRACTED]
- [[dot-size_of()]] - `method` [EXTRACTED]
- [[dot-slot()]] - `method` [EXTRACTED]
- [[dot-turned()]] - `method` [EXTRACTED]
- [[dot-use()_4]] - `method` [EXTRACTED]
- [[Group_1]] - `references` [EXTRACTED]
- [[Plate]] - `contains` [EXTRACTED]
- [[formula.cpp]] - `contains` [EXTRACTED]
- [[kSame]] - `defines` [EXTRACTED]
- [[vector_95]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293