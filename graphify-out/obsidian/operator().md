---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 284"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# operator[]()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:55)

```cpp
// Poses to score. `versions`: all of them once for each of so many designs, without a copy of them.
// Pose i is then at[i % count] with i / count more as its design, and that many times `runs` more
// as its run.
struct Poses {
  const Pose* at = nullptr;
  std::size_t count = 0;
  std::uint32_t versions = 1;
  std::uint32_t runs = 0;  // of one version
  // check_poses() has passed these poses once. It need not look at each of them again.
  bool looked_over = false;

  Poses() = default;
  Poses(std::span<const Pose> all) : at(all.data()), count(all.size()) {}
  Poses(const std::vector<Pose>& all) : at(all.data()), count(all.size()) {}
  Poses(std::span<const Pose> all, std::uint32_t designs, std::uint32_t runs_each)
      : at(all.data()), count(all.size()), versions(designs), runs(runs_each) {}
  FG_HD_MEMBER std::size_t size() const { return count * versions; }
  FG_HD_MEMBER Pose operator[](std::size_t i) const {
    if (versions == 1) {
      return at[i];
    }
    const auto all = static_cast<std::uint32_t>(count);
    const std::uint32_t version = static_cast<std::uint32_t>(i) / all;
    Pose p = at[static_cast<std::uint32_t>(i) % all];
    p.run += version * runs;
    p.design += version;
    return p;
  }
};
```
<!-- context:end -->

## Connections
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[size_t_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284