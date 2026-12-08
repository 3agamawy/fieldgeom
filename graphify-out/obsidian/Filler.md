---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L245"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# Filler

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:245](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:245)

```cpp
// Fills the tables. Everything in them is relative to the centre of the cube.
class Filler {
 public:
  Filler(const FaceSet::Data& d, const Vec3& mid, brick::Tables& t) : d_(d), mid_(mid), t_(t) {}

  void all() {
    first_.assign(d_.edges.size(), kNoIndex);
    chains_.resize(d_.edges.size());
    for (const std::uint32_t index : d_.exact) {
      for (const TrimUse& u : d_.faces[index].trim) {
        if (first_[u.edge] == kNoIndex) {
          edge(u.edge);
        }
      }
    }
    Points points;
    for (std::uint32_t i = 0; i < d_.edges.size(); ++i) {
      if (first_[i] != kNoIndex) {
        edge_entries(i, points);
      }
    }
    for (const Point& p : points.all) {
      t_.entries.push_back(point(p));
    }
    for (const std::uint32_t index : d_.exact) {
      face(d_.faces[index]);
    }
    for (const std::uint32_t index : d_.boxes) {
      t_.entries.push_back(
          use(box(brick::kDark, d_.faces[index].box), {}, d_.faces[index].model_face));
    }
    for (std::uint32_t i = 0; i < t_.faces.size(); ++i) {
      const std::uint32_t name = t_.faces[i].name;
      t_.face_at.resize(std::max<std::size_t>(t_.face_at.size(), name + 1U), brick::kNoFace);
      t_.face_at[name] = i;
    }
    for_float32();
  }

 private:
  // The end of an edge, and the curves that end there (curve << 1 | which end).
  struct Point {
    Vec3 x;
    Vec3 normal;
    std::uint32_t name;
    std::vector<std::uint32_t> by;
  };
  struct Points {
    std::vector<Point> all;
    std::unordered_map<std::uint32_t, std::vector<std::size_t>> at;  // by vertex

    void add(std::uint32_t vertex, const Vec3& x, const Vec3& normal, std::uint32_t name,
             std::uint32_t by) {
      std::vector<std::size_t>& here = at[vertex];
      auto same = std::find_if(here.begin(), here.end(),
                               [&](std::size_t i) { return norm(all[i].x - x) < brick::kSame; });
      if (same == here.end()) {
        here.push_back(all.size());
        all.push_back({x, normal, name, {}});
        same = here.end() - 1;
      }
      if (by != kNoIndex) {
        all[*same].by.push_back(by);
      }
    }
  };

  std::uint32_t add(brick::CurveT<double> k, const Box3& b) {
    k.lo = flat(b.lo - mid_);
    k.hi = flat(b.hi - mid_);
    t_.curves.push_back(k);
    return static_cast<std::uint32_t>(t_.curves.size() - 1);
  }
  std::uint32_t box(std::uint32_t kind, const Box3& b) {
    brick::CurveT<double> k{};
    k.kind = kind;
    return add(k, b);
  }
  std::uint32_t use(std::uint32_t curve, const Vec3& n, std::uint32_t name) {
    brick::UseT<double> u{};
```
*… 280 more lines: [src/brep/bricks_build.cpp:244-603](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:244)*
<!-- context:end -->

## Connections
- [[dot-Filler()]] - `method` [EXTRACTED]
- [[dot-add()_5]] - `method` [EXTRACTED]
- [[dot-all()_1]] - `method` [EXTRACTED]
- [[dot-box()]] - `method` [EXTRACTED]
- [[dot-edge()_3]] - `method` [EXTRACTED]
- [[dot-edge_entries()]] - `method` [EXTRACTED]
- [[dot-end_point()]] - `method` [EXTRACTED]
- [[dot-error()_1]] - `method` [EXTRACTED]
- [[dot-face()_3]] - `method` [EXTRACTED]
- [[dot-for_float32()]] - `method` [EXTRACTED]
- [[dot-has_ends()]] - `method` [EXTRACTED]
- [[dot-link()_1]] - `method` [EXTRACTED]
- [[dot-low()]] - `method` [EXTRACTED]
- [[dot-normal_of()]] - `method` [EXTRACTED]
- [[dot-tip()]] - `method` [EXTRACTED]
- [[dot-use()_4]] - `method` [EXTRACTED]
- [[Data]] - `references` [EXTRACTED]
- [[Link]] - `references` [EXTRACTED]
- [[Point_1]] - `method` [EXTRACTED]
- [[Points]] - `contains` [EXTRACTED]
- [[Tables_4]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[chains_]] - `defines` [EXTRACTED]
- [[first_]] - `defines` [EXTRACTED]
- [[mid_]] - `defines` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]
- [[vector_96]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157