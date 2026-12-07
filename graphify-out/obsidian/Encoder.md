---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L438"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# Encoder

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:438](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:438)

```cpp
class Encoder {
 public:
  explicit Encoder(const Shared& s) : s_(s), d_(s.d) {}

  std::vector<float> words;
  std::uint32_t count = 0;
  std::uint32_t cost = 0;
  double error = 0.0;

  // Writes the list of a cell. False: it cannot be written, or takes too much work.
  bool write(const Vec3& c, double H, const Lists& lists, double reach) {
    words.clear();
    ends_.clear();
    count = cost = 0;
    c_ = c;
    D_ = reach;
    error = distance_error(H, D_, 0.0);
    for (const FaceRef& ref : lists.faces) {
      if (!face(ref, lists, H)) {
        return false;
      }
    }
    for (const std::uint32_t index : lists.edges) {
      edge_entry(index, lists, H);
    }
    for (const End& end : ends_) {
      if (!end.beaten && !lists.corners.beats(c_, end.x)) {
        head(brick::kPoint, 0, 0, end.face);
        put(end.x - c_);
        put(end.normal);
        cost += 1;
      }
    }
    for (const std::uint32_t index : lists.dark) {
      box(brick::kDark, d_.faces[index].box, d_.faces[index].model_face);
    }
    error *= 1.0 + 1e-3;
    return true;
  }

 private:
  struct End {
    std::uint32_t vertex;
    std::uint32_t face;
    Vec3 x;
    Vec3 normal;
    bool beaten;
  };

  void put(double v) { words.push_back(static_cast<float>(v)); }
  void put(const Vec3& v) {
    put(v.x);
    put(v.y);
    put(v.z);
  }
  void put_word(std::uint32_t w) {
    float f;
    std::memcpy(&f, &w, 4);
    words.push_back(f);
  }
  void head(std::uint32_t kind, std::uint32_t flags, std::uint32_t votes, std::uint32_t face) {
    put_word(kind | flags << 4 | votes << 16);
    put_word(face);
    ++count;
  }
  void numbers_of_box(const Box3& b, const Vec3& from) {
    put(b.lo - from);
    put(b.hi - from);
  }

  // Can no point that `corners` stands for have the link as its nearest, or as near as `limit`?
  static bool out_of_reach(const Link& k, const Corners& corners, const Vec3& c, double limit) {
    if (box_distance(k.arc.box, c) > limit + kStray) {
      return true;
    }
    if (!(k.arc.off < kInf)) {
      return corners.beats(c, k.arc.box);
    }
    const Vec3 chord = k.arc.to - k.arc.from;
    const double s = std::clamp(dot(c - k.arc.from, chord) / dot(chord, chord), 0.0, 1.0);
```
*… 320 more lines: [src/brep/bricks_build.cpp:438-837](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:438)*
<!-- context:end -->

## Connections
- [[dot-Encoder()]] - `method` [EXTRACTED]
- [[dot-apex()]] - `method` [EXTRACTED]
- [[dot-axis()]] - `method` [EXTRACTED]
- [[dot-boundary()]] - `method` [EXTRACTED]
- [[dot-box()_1]] - `method` [EXTRACTED]
- [[dot-curve()_1]] - `method` [EXTRACTED]
- [[dot-edge_entry()]] - `method` [EXTRACTED]
- [[dot-end_point()]] - `method` [EXTRACTED]
- [[dot-face()_2]] - `method` [EXTRACTED]
- [[dot-feet_of()]] - `method` [EXTRACTED]
- [[dot-has_ends()]] - `method` [EXTRACTED]
- [[dot-head()]] - `method` [EXTRACTED]
- [[dot-link()_1]] - `method` [EXTRACTED]
- [[dot-numbers_of_box()]] - `method` [EXTRACTED]
- [[dot-out_of_reach()]] - `method` [EXTRACTED]
- [[dot-put()]] - `method` [EXTRACTED]
- [[dot-put_word()]] - `method` [EXTRACTED]
- [[dot-st_way()]] - `method` [EXTRACTED]
- [[dot-write()]] - `method` [EXTRACTED]
- [[D_]] - `defines` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[End]] - `contains` [EXTRACTED]
- [[Shared]] - `references` [EXTRACTED]
- [[Task]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[c_]] - `defines` [EXTRACTED]
- [[cost]] - `defines` [EXTRACTED]
- [[count_8]] - `defines` [EXTRACTED]
- [[ends_]] - `defines` [EXTRACTED]
- [[error_3]] - `defines` [EXTRACTED]
- [[uint32_t_48]] - `references` [EXTRACTED]
- [[vector_4]] - `references` [EXTRACTED]
- [[words_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89