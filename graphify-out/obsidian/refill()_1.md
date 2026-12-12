---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L669"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# refill()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:669](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:669)

```cpp
Refilled refill(WitnessCache& cache, const compile::Program& program,
                const eval::Evaluator& evaluator, std::span<const Box3> dirty,
                const WitnessOptions& options, JobContext& job) {
  Refilled out;
  if (dirty.empty()) {
    out.done = true;
    return out;
  }
  SurfaceCells cells = cache.cells;
  const std::uint64_t asked_before = cells.asked;
  std::vector<Cell> again;
  if (!view::refill(cells, program, evaluator, dirty, cell_options(options), job, &again)) {
    return out;
  }
  Made made;
  if (!make(again, cells, evaluator, cache.tolerance, options.within_mm, job, made)) return out;
  const auto touched = [&](const Cell& c) {
    const Box3 box = cells.box(c);
    for (const Box3& d : dirty) {
      if (touch(box, d)) return true;
    }
    return false;
  };
  // What a witness was before: kept with no other face near, kept with one near, or made anew.
  enum class Was : std::uint8_t { Alone, Near, New };
  struct Held {
    Witness witness;
    Was was = Was::New;
  };
  const std::vector<std::uint8_t> near_before = near_another_face(cache.points);
  std::vector<Held> held;
  held.reserve(cache.points.size() + made.points.size());
  for (std::size_t n = 0; n < cache.points.size(); ++n) {
    if (touched(cache.points[n].cell)) {
      ++out.dropped;
    } else {
      held.push_back({cache.points[n], near_before[n] != 0 ? Was::Near : Was::Alone});
    }
  }
  std::vector<Cell> open;
  for (const Cell& c : cache.open) {
    if (!touched(c)) open.push_back(c);
  }
  for (const Witness& w : made.points) held.push_back({w, Was::New});
  open.insert(open.end(), made.open.begin(), made.open.end());
  std::sort(held.begin(), held.end(),
            [](const Held& a, const Held& b) { return a.witness.cell < b.witness.cell; });
  std::sort(open.begin(), open.end());
  std::vector<Witness> points(held.size());
  for (std::size_t n = 0; n < held.size(); ++n) points[n] = held[n].witness;
  // The ends of the pieces, so that the cache is the one a new start would give. A kept witness
  // keeps its ends when the field around it is as it was: its disc reaches no dirty box, and it
  // had another face near it before as it has now.
  const std::vector<std::uint8_t> near = near_another_face(points);
  std::vector<std::size_t> which;
  std::vector<std::size_t> plain;  // no other face is near any more
  for (std::size_t n = 0; n < points.size(); ++n) {
    const Witness& w = points[n];
    if (near[n] == 0) {
      if (held[n].was == Was::Near) plain.push_back(n);
      continue;
    }
    bool anew = held[n].was != Was::Near;
    for (std::size_t d = 0; d < dirty.size() && !anew; ++d) {
      anew = far_from(w.point, dirty[d]) <= w.footprint;
    }
    if (anew) which.push_back(n);
  }
  std::uint64_t asked_for_ends = 0;
  if (options.pieces && !find_ends(points, which, plain, evaluator, options.within_mm,
                                   hair_of(cache.tolerance), job, asked_for_ends)) {
    return out;
  }
  out.made = made.points.size();
  out.cells = again.size();
  out.asked = cells.asked - asked_before + made.asked + asked_for_ends;
  cache.cells = std::move(cells);
  cache.points = std::move(points);
  cache.open = std::move(open);
  cache.asked += out.asked;
```
*… 3 more lines: [src/view/witness.cpp:669-751](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:669)*
<!-- context:end -->

## Connections
- [[dot-box()_5]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Refilled]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[WitnessOptions]] - `references` [EXTRACTED]
- [[cell_options()]] - `calls` [EXTRACTED]
- [[far_from()]] - `calls` [EXTRACTED]
- [[find_ends()]] - `calls` [EXTRACTED]
- [[hair_of()]] - `calls` [EXTRACTED]
- [[make()]] - `calls` [EXTRACTED]
- [[near_another_face()]] - `calls` [EXTRACTED]
- [[refill()_1]] - `calls` [EXTRACTED]
- [[span_26]] - `references` [EXTRACTED]
- [[touch()_1]] - `calls` [INFERRED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246