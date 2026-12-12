---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# Counter

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:43](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:43)

```cpp
// The faces of one solid as whole numbers of steps, seen from a frame.
class Counter {
 public:
  Counter(const Model& model, const std::vector<char>& seam, double reach)
      : m_(model), seam_(seam), reach_(reach) {}

  // All that says where a face is, the same whatever way it was written.
  void face(const Face& f, const Frame3& frame, Numbers& out) {
    frame_ = &frame;
    to_ = &out;
    out.clear();
    if (f.surface < m_.surfaces.size()) {
      surface(m_.surfaces[f.surface], f.same_sense ? 1.0 : -1.0);
    } else {
      put(-1);
    }
    std::size_t count = 0;
    for (const Loop& loop : f.loops) {
      for (const CoEdge& c : loop.coedges) {
        if (c.edge >= m_.edges.size() || seam_[c.edge] != 0) continue;
        if (count == edges_.size()) edges_.emplace_back();
        to_ = &edges_[count++];
        to_->clear();
        edge(m_.edges[c.edge], c.reversed);
      }
    }
    std::sort(edges_.begin(), edges_.begin() + static_cast<std::ptrdiff_t>(count));
    for (std::size_t i = 0; i < count; ++i) {
      out.push_back(static_cast<std::int64_t>(edges_[i].size()));
      out.insert(out.end(), edges_[i].begin(), edges_[i].end());
    }
  }

 private:
  void put(std::int64_t v) { to_->push_back(v); }
  void length(double v) { put(std::llround(std::clamp(v / kStep, -9e18, 9e18))); }
  void vector(Vec3 v) {
    length(v.x);
    length(v.y);
    length(v.z);
  }
  void point(Vec3 p) { vector(to_local(*frame_, p)); }
  Vec3 turned(Vec3 d) const { return {dot(d, frame_->x), dot(d, frame_->y), dot(d, frame_->z)}; }
  // A direction counts by how far it reaches at the far end of the part.
  void direction(Vec3 d) { vector(reach_ * turned(d)); }
  // One without a front and a back, with a weight.
  void two_way(Vec3 d, double weight) {
    d = turned(d);
    vector((weight * upper_half(d)) * d);
  }

  void surface(const Surface& s, double sense) {
    const Frame3& f = s.frame;
    put(static_cast<std::int64_t>(s.kind));
    if (!is_exact(s.kind) && !is_freeform(m_, s)) return;
    if (s.kind == SurfaceKind::Plane) {
      direction(sense * f.z);
      length(sense * dot(f.origin - frame_->origin, f.z));
      return;
    }
    if (s.kind == SurfaceKind::BSpline) {
      put(sense > 0.0 ? 1 : 0);
      const BSplineSurface& b = m_.spline_surfaces[s.spline];
      put(b.degree_u);
      put(b.degree_v);
      put(b.rows);
      put(static_cast<std::int64_t>(b.points.size()));
      for (const Vec3& p : b.points) point(p);
      weights(b.weights, true);
      knots(b.knots_u, true);
      knots(b.knots_v, true);
      return;
    }
    if (s.kind == SurfaceKind::Revolution || s.kind == SurfaceKind::Extrusion) {
      // Turning z round turns the normal round, and so does the sense of the face.
      direction(sense * f.z);
      const Curve& c = m_.curves[s.curve];
      const auto across = [&](Vec3 v) { return v - dot(v, f.z) * f.z; };
      // The curve is counted in a frame that goes with it where the sweep does not see it: round
      // the axis of a revolution, along the way of an extrusion.
```
*… 142 more lines: [src/brep/fingerprint.cpp:42-263](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:42)*
<!-- context:end -->

## Connections
- [[dot-Counter()]] - `method` [EXTRACTED]
- [[dot-curve()_2]] - `method` [EXTRACTED]
- [[dot-direction()]] - `method` [EXTRACTED]
- [[dot-edge()_2]] - `method` [EXTRACTED]
- [[dot-face()_4]] - `method` [EXTRACTED]
- [[dot-knots()]] - `method` [EXTRACTED]
- [[dot-length()_1]] - `method` [EXTRACTED]
- [[dot-middle_of()]] - `method` [EXTRACTED]
- [[dot-point()_3]] - `method` [EXTRACTED]
- [[dot-put()_3]] - `method` [EXTRACTED]
- [[dot-surface()_4]] - `method` [EXTRACTED]
- [[dot-swept()_1]] - `method` [EXTRACTED]
- [[dot-turned()_1]] - `method` [EXTRACTED]
- [[dot-two_way()]] - `method` [EXTRACTED]
- [[dot-vector()_1]] - `method` [EXTRACTED]
- [[dot-weights()]] - `method` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Model_31]] - `references` [EXTRACTED]
- [[Numbers_3]] - `references` [EXTRACTED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[code_of()_1]] - `references` [EXTRACTED]
- [[edges__2]] - `defines` [EXTRACTED]
- [[frame_]] - `defines` [EXTRACTED]
- [[reach__2]] - `defines` [EXTRACTED]
- [[seen_from()]] - `references` [EXTRACTED]
- [[to_]] - `defines` [EXTRACTED]
- [[vector_121]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_41