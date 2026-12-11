---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L625"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# PatchSolver

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSolver` · in [[patch.cpp]] · [src/brep/patch.cpp:625](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:625)

```cpp
// Looks for the low points of the distance on the parts of one face.
class PatchSolver {
 public:
  PatchSolver(const PatchFace& f, const Vec3& p, double limit, bool trimmed)
      : f_(f),
        p_(p),
        best_(limit),
        trimmed_(trimmed),
        size_(static_cast<std::size_t>(f.surface_.size())),
        err_(f.surface_.error +
             64.0 * kEps * (1.0 + f.reach_ + std::fabs(p.x) + std::fabs(p.y) + std::fabs(p.z))) {}

  PatchFoot run() {
    found().clear();
    if (f_.nodes_.empty()) {
      return {};
    }
    std::uint32_t stack[64];
    int depth = 0;
    stack[depth++] = 0;
    while (depth > 0) {
      const PatchFace::Node& node = f_.nodes_[stack[--depth]];
      if (away(node.box) > best_) {
        continue;
      }
      if (node.child[0] == kNoIndex) {
        for (std::uint32_t i = 0; i < node.count; ++i) {
          leaf(f_.leaves_[node.first + i]);
        }
        continue;
      }
      const bool left = away(f_.nodes_[node.child[0]].box) <= away(f_.nodes_[node.child[1]].box);
      stack[depth++] = node.child[left ? 1 : 0];
      stack[depth++] = node.child[left ? 0 : 1];
    }
    return answer();
  }

 private:
  struct Part {
    double u0, u1, v0, v1;
    bool cut;
    int depth;
  };
  // A place where the nearest point may be.
  struct Found {
    double lo;
    double hi;
    Vec3 at;
    Vec3 normal;
    double u, v;
    int side;
  };
  static constexpr int kDeepest = 48;
  static constexpr int kMostParts = 60;  // on the stack: one more for every cut

  static std::vector<Found>& found() {
    thread_local std::vector<Found> list;
    return list;
  }
  // Room for the control points of the parts on the stack.
  Control* room(int slot) const {
    thread_local std::vector<Control> all;
    const std::size_t needed = static_cast<std::size_t>(kMostParts + 2) * size_;
    if (all.size() < needed) {
      all.resize(needed);
    }
    return &all[static_cast<std::size_t>(slot) * size_];
  }

  double away(const Box3& b) const {
    const double dx = std::max({b.lo.x - p_.x, p_.x - b.hi.x, 0.0});
    const double dy = std::max({b.lo.y - p_.y, p_.y - b.hi.y, 0.0});
    const double dz = std::max({b.lo.z - p_.z, p_.z - b.hi.z, 0.0});
    return std::sqrt(dx * dx + dy * dy + dz * dz) * (1.0 - 1e-14);
  }

  // A lower bound of the distance to the part: how far it is at least along the way n.
  double along(const Control* c, const Vec3& n) const {
    const double at = dot(p_, n);
```
*… 189 more lines: [src/brep/patch.cpp:624-892](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:624)*
<!-- context:end -->

## Connections
- [[dot-PatchSolver()]] - `method` [EXTRACTED]
- [[dot-add()_13]] - `method` [EXTRACTED]
- [[dot-along()_3]] - `method` [EXTRACTED]
- [[dot-answer()]] - `method` [EXTRACTED]
- [[dot-away()]] - `method` [EXTRACTED]
- [[dot-gap()]] - `method` [EXTRACTED]
- [[dot-leaf()_4]] - `method` [EXTRACTED]
- [[dot-middle()_1]] - `method` [EXTRACTED]
- [[dot-room()_2]] - `method` [EXTRACTED]
- [[dot-run()_14]] - `method` [EXTRACTED]
- [[dot-settle()_1]] - `method` [EXTRACTED]
- [[Found]] - `method` [EXTRACTED]
- [[Part_2]] - `contains` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[best__1]] - `defines` [EXTRACTED]
- [[budget__1]] - `defines` [EXTRACTED]
- [[err_]] - `defines` [EXTRACTED]
- [[kBudget]] - `defines` [EXTRACTED]
- [[kDeepest]] - `defines` [EXTRACTED]
- [[kMostParts]] - `defines` [EXTRACTED]
- [[p__1]] - `defines` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[size__1]] - `defines` [EXTRACTED]
- [[size_t_18]] - `references` [EXTRACTED]
- [[trimmed_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153