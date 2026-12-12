---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# clearance()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:132](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:132)

```cpp
// ----------------------------------------------------------------------------------- clearance
Clearance clearance(const Body& a, const Body& b, const ClearanceOptions& options,
                    JobContext& job) {
  Clearance out;
  if (a.program == nullptr || b.program == nullptr || a.evaluator == nullptr ||
      b.evaluator == nullptr) {
    out.note = "two bodies are needed";
    return out;
  }
  const Box3& ba = a.program->bounds;
  const Box3& bb = b.program->bounds;
  const Vec3 lo{std::min(ba.lo.x, bb.lo.x), std::min(ba.lo.y, bb.lo.y), std::min(ba.lo.z, bb.lo.z)};
  const Vec3 hi{std::max(ba.hi.x, bb.hi.x), std::max(ba.hi.y, bb.hi.y), std::max(ba.hi.z, bb.hi.z)};
  const double side0 = std::max({hi.x - lo.x, hi.y - lo.y, hi.z - lo.z});
  if (!std::isfinite(side0) || !(side0 > 0.0) || !(options.tolerance > 0.0)) {
    out.note = "a body has no end, or the tolerance is not above 0";
    return out;
  }
  const double tol = options.tolerance;
  double upper = kInf;  // a certified distance between a point of a and a point of b
  double floor = kInf;  // every box given up holds no middle of a pair closer than this
  // Two points, one on each body, found by going to and fro between them from x.
  const auto polish = [&](const Vec3& x) {
    Vec3 pa;
    Vec3 pb;
    double sa = 0.0;
    double sb = 0.0;
    if (!nearest(a, x, pa, sa)) return;
    for (int step = 0; step < 40; ++step) {
      if (!nearest(b, pa, pb, sb)) return;
      Vec3 again;
      if (!nearest(a, pb, again, sa)) return;
      const bool still = norm(again - pa) <= 1e-13 * (1.0 + norm(pa));
      pa = again;
      const double far = norm(pa - pb) + sa + sb;
      if (far < upper) {
        upper = far;
        out.on_a = pa;
        out.on_b = pb;
      }
      if (still) break;
    }
  };

  std::vector<Vec3> boxes{0.5 * (lo + hi)};  // their middles: every box of a round is a cube
  double side = side0;
  std::vector<eval::Sample> sa;
  std::vector<eval::Sample> sb;
  std::vector<Vec3> kept;
  double least_kept = 0.0;
  bool stopped = false;
  for (int level = 0; level < 60 && !boxes.empty(); ++level) {
    if (job.cancelled()) {
      out.note = "cancelled";
      return out;
    }
    job.report("clearance", std::min(0.95, level / 40.0));
    ask(*a.evaluator, boxes, false, sa, out.asked);
    ask(*b.evaluator, boxes, false, sb, out.asked);
    const double r = 0.5 * std::sqrt(3.0) * side;
    // What the round's middles say: a point inside both, and the best pair so far.
    std::size_t best = boxes.size();
    double best_sum = kInf;
    for (std::size_t i = 0; i < boxes.size(); ++i) {
      const eval::Sample& x = sa[i];
      const eval::Sample& y = sb[i];
      const bool known = x.status != eval::Status::Unknown && y.status != eval::Status::Unknown;
      if (known && x.value < -x.error_bound && y.value < -y.error_bound) {
        out.relation = Relation::Cutting;
        out.inside_both = boxes[i];
        out.least = 0.0;
        out.most = 0.0;
        out.reached = true;
        return out;
      }
      if (x.status == eval::Status::Certified && y.status == eval::Status::Certified) {
        const double sum =
            std::max(x.value, 0.0) + x.error_bound + std::max(y.value, 0.0) + y.error_bound;
        if (sum < best_sum) {
          best_sum = sum;
```
*… 59 more lines: [src/dfm/dfm.cpp:131-269](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:131)*
<!-- context:end -->

## Connections
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[dot-report()]] - `calls` [INFERRED]
- [[Body_2]] - `references` [EXTRACTED]
- [[ClearanceOptions]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[ask()_1]] - `calls` [EXTRACTED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[nearest()_2]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_211