---
source_file: "src/mesh/faces.cpp"
type: "code"
community: "Community 145"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# Cutter

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[faces.cpp]] · [src/mesh/faces.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp:23)

```cpp
class Cutter {
 public:
  Cutter(Surface& surface, const eval::Evaluator& evaluator, JobContext& job)
      : s_(surface), evaluator_(evaluator), job_(job) {}

  void run() {
    const std::size_t count = s_.triangles.size() / 3;
    place_of_.resize(s_.points.size());
    std::map<std::tuple<double, double, double>, std::uint32_t> places;
    std::vector<std::vector<std::uint32_t>> at;  // the corners of each place
    for (std::uint32_t i = 0; i < s_.points.size(); ++i) {
      const Vec3& p = s_.points[i];
      const auto [it, fresh] =
          places.try_emplace({p.x, p.y, p.z}, static_cast<std::uint32_t>(places_.size()));
      if (fresh) {
        places_.push_back(p);
        at.emplace_back();
      }
      place_of_[i] = it->second;
      at[it->second].push_back(i);
    }
    // Triangles that touch a place where two faces run into each other.
    std::vector<char> smooth(places_.size(), 0);
    for (std::size_t p = 0; p < at.size(); ++p) {
      for (const std::uint32_t i : at[p]) {
        for (const std::uint32_t j : at[p]) {
          if (i < j && dot(s_.normals[i], s_.normals[j]) > kSmooth) smooth[p] = 1;
        }
      }
    }
    std::vector<std::uint32_t> near;
    std::vector<Vec3> ask;
    for (std::uint32_t t = 0; t < count; ++t) {
      const Triangle c = corners(t);
      if (smooth[c[0]] + smooth[c[1]] + smooth[c[2]] == 0) continue;
      near.push_back(t);
      for (const std::uint32_t k : c) ask.push_back(inwards(places_[k], t));
    }
    if (near.empty()) return;
    std::vector<eval::Sample> said = eval(ask);
    if (job_.cancelled()) return;
    for (std::size_t p = 0; p < s_.patches.size(); ++p) {
      index_.try_emplace(key(s_.patches[p]), static_cast<std::uint32_t>(p));
    }
    // The face at each corner, and the sides along which it changes.
    labels_.resize(count);
    struct Change {
      Side side;
      std::uint32_t triangle;
      std::uint32_t face;  // at the side's first end
      double lo = 0.0;
      double hi = 1.0;
    };
    std::vector<Change> changes;
    std::map<Side, std::uint32_t> change_of;
    for (std::uint32_t t = 0; t < count; ++t) labels_[t].fill(own(t));
    for (std::size_t i = 0; i < near.size(); ++i) {
      for (std::size_t k = 0; k < 3; ++k) labels_[near[i]][k] = label(said[3 * i + k], near[i]);
    }
    for (const std::uint32_t t : near) {
      const Triangle c = corners(t);
      for (std::size_t k = 0; k < 3; ++k) {
        const std::size_t next = (k + 1) % 3;
        if (labels_[t][k] == labels_[t][next]) continue;
        const bool ahead = c[k] < c[next];
        const Side side = ahead ? Side{c[k], c[next]} : Side{c[next], c[k]};
        const auto fresh = change_of.try_emplace(side, static_cast<std::uint32_t>(changes.size()));
        if (fresh.second) changes.push_back({side, t, labels_[t][ahead ? k : next]});
      }
    }
    for (int round = 0; round < kHalvings; ++round) {
      ask.clear();
      for (const Change& c : changes) ask.push_back(inwards(along(c.side, c.lo, c.hi), c.triangle));
      said = eval(ask);
      if (job_.cancelled()) return;
      for (std::size_t i = 0; i < changes.size(); ++i) {
        Change& c = changes[i];
        const double mid = 0.5 * (c.lo + c.hi);
        (label(said[i], c.triangle) == c.face ? c.lo : c.hi) = mid;
      }
```
*… 132 more lines: [src/mesh/faces.cpp:23-234](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp:23)*
<!-- context:end -->

## Connections
- [[dot-Cutter()]] - `method` [EXTRACTED]
- [[dot-along()_1]] - `method` [EXTRACTED]
- [[dot-corners()]] - `method` [EXTRACTED]
- [[dot-eval()_4]] - `method` [EXTRACTED]
- [[dot-inwards()]] - `method` [EXTRACTED]
- [[dot-key()_2]] - `method` [EXTRACTED]
- [[dot-label()_1]] - `method` [EXTRACTED]
- [[dot-own()]] - `method` [EXTRACTED]
- [[dot-run()_8]] - `method` [EXTRACTED]
- [[dot-write()]] - `method` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Key_1]] - `references` [EXTRACTED]
- [[Side_7]] - `references` [EXTRACTED]
- [[Surface_14]] - `references` [EXTRACTED]
- [[Triangle_2]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[faces.cpp]] - `contains` [EXTRACTED]
- [[index_]] - `defines` [EXTRACTED]
- [[kNone]] - `defines` [EXTRACTED]
- [[labels__1]] - `defines` [EXTRACTED]
- [[map_6]] - `references` [EXTRACTED]
- [[place_of_]] - `defines` [EXTRACTED]
- [[places__2]] - `defines` [EXTRACTED]
- [[split_]] - `defines` [EXTRACTED]
- [[uint32_t_16]] - `references` [EXTRACTED]
- [[vector_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145