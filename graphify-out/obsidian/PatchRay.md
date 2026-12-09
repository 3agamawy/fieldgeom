---
source_file: "src/brep/patch_ray.cpp"
type: "code"
community: "Community 158"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_158
---

# PatchRay

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchRay` · in [[patch_ray.cpp]] · [src/brep/patch_ray.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_ray.cpp:38)

```cpp
class PatchRay {
 public:
  PatchRay(const PatchFace& f, const Vec3& p, const Vec3& way, double margin)
      : f_(f),
        p_(p),
        way_(way),
        right_(any_perpendicular(way)),
        up_(cross(way, right_)),
        size_(static_cast<std::size_t>(f.surface_.size())),
        err_(f.surface_.error +
             64.0 * kEps * (1.0 + f.reach_ + std::fabs(p.x) + std::fabs(p.y) + std::fabs(p.z))),
        margin_(margin + 4.0 * err_) {}

  bool run(std::vector<PatchCrossing>& out) {
    out.clear();
    std::uint32_t stack[64];
    int depth = 0;
    if (!f_.nodes_.empty()) {
      stack[depth++] = 0;
    }
    while (depth > 0) {
      const PatchFace::Node& node = f_.nodes_[stack[--depth]];
      if (!ray_may_meet(node.box, p_, way_, margin_)) {
        continue;
      }
      if (node.child[0] == kNoIndex) {
        for (std::uint32_t i = 0; i < node.count; ++i) {
          const PatchFace::Leaf& l = f_.leaves_[node.first + i];
          if (ray_may_meet(l.box, p_, way_, margin_) && !leaf(l, out)) {
            return false;
          }
        }
        continue;
      }
      stack[depth++] = node.child[1];
      stack[depth++] = node.child[0];
    }
    return true;
  }

 private:
  // A part of a leaf that was made larger by its collar, in shares of it.
  struct Part {
    double s0, s1, t0, t1;
    int depth;
  };
  enum class Look { Nothing, Found, Unsure, Cut };
  static constexpr int kDeepest = 44;
  static constexpr int kMostParts = kDeepest + 4;

  Control* room(int slot) const {
    thread_local std::vector<Control> all;
    const std::size_t needed = static_cast<std::size_t>(kMostParts + 2) * size_;
    if (all.size() < needed) {
      all.resize(needed);
    }
    return &all[static_cast<std::size_t>(slot) * size_];
  }

  bool leaf(const PatchFace::Leaf& l, std::vector<PatchCrossing>& out) {
    const int du = f_.surface_.du;
    const int dv = f_.surface_.dv;
    // The control points as seen along the ray: to the right of it, above it, along it.
    Control* c = room(0);
    for (std::size_t i = 0; i < size_; ++i) {
      const Control& q = f_.points_[l.first + i];
      const Vec3 d{q.x - p_.x * q.w, q.y - p_.y * q.w, q.z - p_.z * q.w};
      c[i] = {dot(d, right_), dot(d, up_), dot(d, way_), q.w};
    }
    // The margin as a share of the leaf.
    double across[2] = {0.0, 0.0};
    for (int i = 0; i < 9; ++i) {
      const SurfacePoint q =
          patch::divided(patch::evaluate(c, du, dv, 0.5 * (i % 3), 0.5 * (i / 3)));
      across[0] += norm(q.u) / 9.0;
      across[1] += norm(q.v) / 9.0;
    }
    double collar[2];
    for (const int k : {0, 1}) {
      collar[k] = across[k] > 0.0 ? std::clamp(2.0 * margin_ / across[k], 1e-9, 0.1) : 0.1;
```
*… 157 more lines: [src/brep/patch_ray.cpp:38-274](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_ray.cpp:38)*
<!-- context:end -->

## Connections
- [[dot-PatchRay()]] - `method` [EXTRACTED]
- [[dot-leaf()_3]] - `method` [EXTRACTED]
- [[dot-room()_1]] - `method` [EXTRACTED]
- [[dot-run()_13]] - `method` [EXTRACTED]
- [[Look]] - `method` [EXTRACTED]
- [[Part_3]] - `contains` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[budget__1]] - `defines` [EXTRACTED]
- [[err__1]] - `defines` [EXTRACTED]
- [[kDeepest_2]] - `defines` [EXTRACTED]
- [[kMostParts_1]] - `defines` [EXTRACTED]
- [[margin_]] - `defines` [EXTRACTED]
- [[p__2]] - `defines` [EXTRACTED]
- [[patch_ray.cpp]] - `contains` [EXTRACTED]
- [[right_]] - `defines` [EXTRACTED]
- [[size__2]] - `defines` [EXTRACTED]
- [[size_t_12]] - `references` [EXTRACTED]
- [[up_]] - `defines` [EXTRACTED]
- [[way_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_158