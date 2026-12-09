---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L691"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .join()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:691](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:691)

```cpp
  // The loops of one surface, with the face on their left.
  std::vector<Loop> join(std::uint32_t carrier, bool out, const std::vector<Half>& halves) const {
    std::map<std::uint32_t, std::vector<std::size_t>> starts;
    std::map<std::uint32_t, std::vector<std::size_t>> ends;
    for (std::size_t i = 0; i < halves.size(); ++i) {
      starts[from(halves[i])].push_back(i);
      ends[to(halves[i])].push_back(i);
    }
    std::vector<std::size_t> next(halves.size(), halves.size());
    for (const auto& [at, in] : ends) {
      std::vector<std::size_t> leave = starts[at];
      if (leave.size() != in.size()) {
        throw Refused{"the faces do not close at " + place(corners_[at].p)};
      }
      const Vec3 n = (out ? 1.0 : -1.0) * normal(carriers_[carrier], corners_[at].p);
      for (const std::size_t i : in) {
        // Between the edge that leaves and the one that arrives lies the face, so the right one
        // is the first that is met turning clockwise.
        std::size_t best = 0;
        if (leave.size() > 1) {
          const Vec3 back = leaving(halves[i], false);
          double least = 2.0 * kTurn;
          for (std::size_t j = 0; j < leave.size(); ++j) {
            const Vec3 d = leaving(halves[leave[j]], true);
            double turn = std::atan2(dot(n, cross(d, back)), dot(d, back));
            if (turn <= 1e-9) turn += kTurn;
            if (turn < least) {
              least = turn;
              best = j;
            }
          }
        }
        next[i] = leave[best];
        leave.erase(leave.begin() + static_cast<std::ptrdiff_t>(best));
      }
    }
    std::vector<Loop> loops;
    std::vector<char> done(halves.size(), 0);
    for (std::size_t i = 0; i < halves.size(); ++i) {
      if (done[i] != 0) continue;
      Loop loop;
      for (std::size_t j = i; done[j] == 0; j = next[j]) {
        done[j] = 1;
        loop.halves.push_back(halves[j]);
      }
      loops.push_back(std::move(loop));
    }
    return loops;
  }
```
<!-- context:end -->

## Connections
- [[dot-faces()]] - `calls` [EXTRACTED]
- [[dot-from()]] - `calls` [EXTRACTED]
- [[dot-hold_against_the_formula()]] - `calls` [EXTRACTED]
- [[dot-leaving()]] - `calls` [EXTRACTED]
- [[dot-to()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Half]] - `references` [EXTRACTED]
- [[Loop_1]] - `references` [EXTRACTED]
- [[normal()]] - `calls` [INFERRED]
- [[place()_2]] - `calls` [INFERRED]
- [[uint32_t_37]] - `references` [EXTRACTED]
- [[vector_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20