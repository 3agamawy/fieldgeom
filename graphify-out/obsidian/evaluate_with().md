---
source_file: "src/eval/reference.cpp"
type: "code"
community: "Community 51"
location: "L182"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_51
---

# evaluate_with()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reference.cpp]] · [src/eval/reference.cpp:182](vscode://file/C:/Users/3agamawy/fieldgeom/src/eval/reference.cpp:182)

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
  run(program, scratch.at_point, [&](std::uint32_t leaf) {
    const LeafSample& sample = scratch.samples[leaf] = compile::leaf_eval(program, leaf, p);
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
      witness(program, scratch, win.closest)) {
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
      s.value = out.distance.mid();
      s.error_bound = out.distance.rad();
    } else if (outside || inside || at_surface) {
      s.status = Status::BoundOnly;
      s.error_bound = root.f.rad();
    }
  }
  if (options.gradient) {
    s.gradient = root.flipped ? -win.gradient : win.gradient;
  }
  const compile::FaceFrom face = compile::named(program.leaves[root.winner], win.face);
  s.patch = {face.source.v, face.face, face.instance};
  return out;
}
```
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
- [[evaluate()_3]] - `calls` [EXTRACTED]
- [[reference.cpp]] - `contains` [EXTRACTED]
- [[run()_6]] - `calls` [EXTRACTED]
- [[witness()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_51