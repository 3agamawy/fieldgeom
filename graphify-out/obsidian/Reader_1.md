---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L92"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# Reader

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:92](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:92)

```cpp
class Reader {
 public:
  Reader(const brep::Model& model, std::uint32_t solid, const brep::FaceSet& set)
      : model_(model), set_(set) {
    const Box3& b = set.info().bounds;
    const double size = norm(b.hi - b.lo);
    tol_ = std::max(4.0 * set.info().tolerance, 1e-7 * (1.0 + (std::isfinite(size) ? size : 1.0)));
    if (solid < model.solids.size()) {
      for (const brep::Shell& shell : model.solids[solid].shells) {
        faces_.insert(faces_.end(), shell.faces.begin(), shell.faces.end());
      }
    }
    std::sort(faces_.begin(), faces_.end());
    faces_.erase(std::unique(faces_.begin(), faces_.end()), faces_.end());
  }

  RoundFeatures read() {
    group();
    for (std::uint32_t g = 0; g < walls_.size(); ++g) borders(g);
    for (std::uint32_t g = 0; g < walls_.size(); ++g) cover(g);
    for (std::uint32_t g = 0; g < walls_.size(); ++g) ends(g);
    RoundFeatures out;
    out.list.resize(walls_.size());
    for (std::uint32_t g = 0; g < walls_.size(); ++g) out.list[g] = name(g);
    // A countersink is as good as its hole.
    for (RoundFeature& f : out.list) {
      if (f.kind != RoundKind::Countersink || f.of == kNoFeature) continue;
      if (f.state == Recognition::Recognized && out.list[f.of].state != Recognition::Recognized) {
        f.state = Recognition::Ambiguous;
        f.reason = "the hole it belongs to is not recognized";
      }
    }
    for (std::uint32_t g = 0; g < walls_.size(); ++g) side(g, out.list[g]);
    for (const RoundFeature& f : out.list) {
      out.recognized += f.state == Recognition::Recognized ? 1 : 0;
      out.ambiguous += f.state == Recognition::Ambiguous ? 1 : 0;
      out.unsupported += f.state == Recognition::Unsupported ? 1 : 0;
    }
    out.asked = asked_;
    return out;
  }

 private:
  // ---- 1. the faces of one round surface that face the same way are one wall
  void group() {
    for (const std::uint32_t f : faces_) {
      if (f >= model_.faces.size()) continue;
      const brep::Face& face = model_.faces[f];
      if (face.surface >= model_.surfaces.size()) continue;
      Round round;
      if (!round_of(model_.surfaces[face.surface], round)) continue;
      const bool material = face.same_sense != set_.info().inside_out;
      std::uint32_t g = 0;
      for (; g < walls_.size(); ++g) {
        if (walls_[g].material == material && same_round(walls_[g].round, round, tol_)) break;
      }
      if (g == walls_.size()) {
        walls_.push_back({});
        walls_[g].round = round;
        walls_[g].material = material;
      }
      walls_[g].faces.push_back(f);
      walls_[g].exact = walls_[g].exact && brep::is_exact(model_, face);
      wall_of_[f] = g;
    }
    for (const std::uint32_t f : faces_) {
      if (f >= model_.faces.size()) continue;
      for (const brep::Loop& loop : model_.faces[f].loops) {
        for (const brep::CoEdge& c : loop.coedges) users_[c.edge].push_back(f);
      }
    }
  }

  // ---- 2. the borders of a wall: rims, and whatever else cuts it
  void borders(std::uint32_t g) {
    Wall& wall = walls_[g];
    const Round& round = wall.round;
    std::map<std::uint32_t, std::uint32_t> uses;  // edge -> uses by the wall's own faces
    const auto reach = [&](std::uint32_t vertex) {
      if (vertex >= model_.vertices.size()) return;
```
*… 320 more lines: [src/feature/recognise.cpp:92-491](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:92)*
<!-- context:end -->

## Connections
- [[dot-Reader()_1]] - `method` [EXTRACTED]
- [[dot-borders()]] - `method` [EXTRACTED]
- [[dot-cover()]] - `method` [EXTRACTED]
- [[dot-end()]] - `method` [EXTRACTED]
- [[dot-ends()]] - `method` [EXTRACTED]
- [[dot-group()]] - `method` [EXTRACTED]
- [[dot-name()_1]] - `method` [EXTRACTED]
- [[dot-on()]] - `method` [EXTRACTED]
- [[dot-read()_3]] - `method` [EXTRACTED]
- [[dot-rim()]] - `method` [EXTRACTED]
- [[dot-side()_1]] - `method` [EXTRACTED]
- [[FaceSet_11]] - `references` [EXTRACTED]
- [[Model_21]] - `references` [EXTRACTED]
- [[Wall_1]] - `references` [EXTRACTED]
- [[asked_]] - `defines` [EXTRACTED]
- [[faces__4]] - `defines` [EXTRACTED]
- [[map_8]] - `references` [EXTRACTED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[tol_]] - `defines` [EXTRACTED]
- [[uint32_t_45]] - `references` [EXTRACTED]
- [[uint64_t_28]] - `references` [EXTRACTED]
- [[users_]] - `defines` [EXTRACTED]
- [[vector_68]] - `references` [EXTRACTED]
- [[wall_of_]] - `defines` [EXTRACTED]
- [[walls_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238