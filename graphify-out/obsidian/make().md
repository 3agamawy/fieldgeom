---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# make()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:60](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:60)

```cpp
// One witness for each of `cells`, or the cell among the open ones. False: cancelled.
bool make(const std::vector<Cell>& cells, const SurfaceCells& grid,
          const eval::Evaluator& evaluator, double tolerance, double within_mm, JobContext& job,
          Made& out) {
  const double half = grid.half_diagonal();
  const double far = 2.0 * grid.size;
  eval::EvalOptions how;
  how.gradient = true;
  how.within_mm = within_mm;
  const std::size_t batch = std::max<std::size_t>(1, evaluator.batch());
  std::vector<Seeker> seekers(cells.size());
  std::vector<std::uint8_t> kept(cells.size(), 0);
  std::vector<Witness> found(cells.size());
  for (std::size_t n = 0; n < cells.size(); ++n) {
    seekers[n].cell = n;
    seekers[n].at = grid.middle(cells[n]);
  }
  std::vector<std::size_t> active(cells.size());
  for (std::size_t n = 0; n < active.size(); ++n) active[n] = n;
  std::vector<Vec3> points;
  std::vector<eval::Sample> samples;
  const auto keep = [&](Seeker& s, double bound) {
    Witness& w = found[s.cell];
    w.point = s.point;
    w.normal = s.got.gradient;
    w.patch = s.got.patch;
    w.named = s.got.patch;
    w.bound = bound;
    w.status = s.got.status;
    w.cell = cells[s.cell];
    w.footprint = half + norm(s.point - grid.middle(cells[s.cell]));
    kept[s.cell] = 1;
    s.step = Step::Done;
  };
  while (!active.empty()) {
    if (job.cancelled()) return false;
    points.resize(active.size());
    samples.resize(active.size());
    for (std::size_t k = 0; k < active.size(); ++k) points[k] = seekers[active[k]].at;
    for (std::size_t at = 0; at < points.size(); at += batch) {
      const std::size_t count = std::min(batch, points.size() - at);
      evaluator.eval(std::span<const Vec3>(points).subspan(at, count), how,
                     std::span<eval::Sample>(samples).subspan(at, count));
    }
    out.asked += points.size();
    for (std::size_t k = 0; k < active.size(); ++k) {
      Seeker& s = seekers[active[k]];
      const eval::Sample& a = samples[k];
      switch (s.step) {
        case Step::Move: {
          const double length = norm(a.gradient);
          const bool known = a.status != eval::Status::Unknown && std::isfinite(a.error_bound);
          if (!known || !(length > 0.5) || !std::isfinite(a.value)) {
            s.step = Step::Done;  // nothing to go by: the cell stays open
            break;
          }
          if (std::abs(a.value) <= tolerance) {
            s.point = s.at;
            s.got = a;
            if (a.status == eval::Status::Certified &&
                std::abs(a.value) + a.error_bound <= tolerance) {
              keep(s, std::abs(a.value) + a.error_bound);
              break;
            }
            // The field does not certify the place. Two points beside it have to.
            s.at = s.point + tolerance * a.gradient;
            s.step = Step::Outside;
            break;
          }
          s.at = s.at - a.value * a.gradient;
          ++s.moves;
          if (s.moves > kMostMoves || norm(s.at - grid.middle(cells[s.cell])) > far) {
            s.step = Step::Done;
          }
          break;
        }
        case Step::Outside:
          if (a.value > a.error_bound) {
            s.at = s.point - tolerance * s.got.gradient;
            s.step = Step::Inside;
```
*… 30 more lines: [src/view/witness.cpp:59-168](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:59)*
<!-- context:end -->

## Connections
- [[dot-batch()_4]] - `calls` [INFERRED]
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[dot-eval()_3]] - `calls` [INFERRED]
- [[dot-middle()_2]] - `calls` [INFERRED]
- [[Cell_6]] - `references` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Made]] - `references` [EXTRACTED]
- [[SurfaceCells]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[refill()_1]] - `calls` [EXTRACTED]
- [[vector_79]] - `references` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]
- [[witnesses()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246