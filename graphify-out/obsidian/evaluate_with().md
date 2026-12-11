---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 51"
location: "L232"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_51
---

# evaluate_with()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:232](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:232)

```cpp
Detail evaluate_with(const Program& program, const Vec3& p, const EvalOptions& options,
                     bool want_closest, Scratch& scratch) {
  Detail out;
  out.field = Interval::entire();
  out.distance = Interval::entire();
  out.sample.error_bound = kInf;
  if (program.tape.empty()) {
    return out;
  }
  scratch.samples.resize(program.leaves.size());
  const bool unions =
      !options.every_solid && program.leaves.size() > 1 && is_finite(p) && only_unions(program);
  double nearest = kInf;  // the surface of one that was asked is no farther than this
  std::size_t first = program.leaves.size();
  const auto ask = [&](std::uint32_t leaf) {
    const LeafSample& sample = scratch.samples[leaf] = compile::leaf_eval(program, leaf, p);
    nearest = sample.upper_ok ? std::min(nearest, sample.value.hi()) : nearest;
  };
  if (unions) {
    // First the one whose box is nearest: then most of the others are certainly farther.
    scratch.away.resize(program.leaves.size());
    first = 0;
    for (std::uint32_t leaf = 0; leaf < program.leaves.size(); ++leaf) {
      scratch.away[leaf] = away_from(program, program.leaves[leaf], IVec3(p));
      first = scratch.away[leaf] < scratch.away[first] ? leaf : first;
    }
    ask(static_cast<std::uint32_t>(first));
  }
  run(program, scratch.at_point, [&](std::uint32_t leaf) {
    if (unions && scratch.away[leaf] > std::max(nearest, 0.0)) {
      return farther(leaf, scratch.away[leaf]);
    }
    if (leaf != first) {
      ask(leaf);
    }
    const LeafSample& sample = scratch.samples[leaf];
    Slot s;
    s.f = sample.value;
    s.lower_ok = sample.lower_ok;
    s.upper_ok = sample.upper_ok;
    s.winner = leaf;
    return s;
  });
  const Slot root = scratch.at_point.back();
  const LeafSample& win = scratch.samples[root.winner];

  double lo = root.lower_ok ? root.f.lo() : -kInf;
  double hi = root.upper_ok ? root.f.hi() : kInf;
  const bool two_sided = std::isfinite(lo) && std::isfinite(hi);
  if (options.certify != Certify::None && win.has_closest && (!two_sided || want_closest) &&
      witness(program, scratch, win.closest, unions)) {
    // A point of the surface is this near, so the surface is no farther, on either side. That
    // completes the value only on the side the point is known to be on (section 6.2 of
    // ARCHITECTURE.md), or where the winning leaf finds the point on its own surface, which has
    // no side to know. A known end that leaves both signs open, as beside a face that is not
    // evaluated, would otherwise become "0, give or take the reach": certified, and saying
    // nothing. A value that was two-sided already is left as it is, so that asking for the
    // closest point never changes the value.
    const bool side_known = (std::isfinite(lo) && lo >= 0.0) || (std::isfinite(hi) && hi <= 0.0);
    const bool on_winner = win.lower_ok && win.upper_ok && win.value.contains(0.0);
    if (!two_sided && (side_known || on_winner)) {
      const double reach = norm(IVec3(p) - win.closest).hi();
      lo = std::max(lo, -reach);
      hi = std::min(hi, reach);
    }
    out.has_closest = true;
    out.closest = win.closest;
  }

  Sample& s = out.sample;
  out.field = root.f;
  s.value = root.f.mid();
  s.status = Status::Unknown;
  if (lo <= hi) {
    out.distance = Interval(lo, hi);
    const bool outside = root.lower_ok && root.f.lo() > 0.0;
    const bool inside = root.upper_ok && root.f.hi() < 0.0;
    const bool at_surface = (root.lower_ok || root.upper_ok) && root.f.contains(0.0);
    if (std::isfinite(lo) && std::isfinite(hi)) {
      s.status = Status::Certified;
```
*… 14 more lines: [src/eval/reference.cpp:232-325](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:232)*
<!-- context:end -->

## Connections
- [[dot-entire()]] - `calls` [EXTRACTED]
- [[dot-eval()_5]] - `calls` [EXTRACTED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[dot-rad()]] - `calls` [INFERRED]
- [[Detail]] - `references` [EXTRACTED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Scratch]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[away_from()]] - `calls` [EXTRACTED]
- [[evaluate()_4]] - `calls` [EXTRACTED]
- [[farther()]] - `calls` [EXTRACTED]
- [[only_unions()]] - `calls` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[run()_7]] - `calls` [EXTRACTED]
- [[witness()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_51