---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L306"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:306](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:306)

```cpp
  Surface run() {
    Cell root;
    root.size = units_;
    root.near_count = static_cast<std::uint32_t>(elements_.size());
    for (std::uint32_t e = 0; e < elements_.size(); ++e) near_.push_back(e);
    cells_.push_back(root);
    started_ = Clock::now();
    begin(0, "");
    SurfaceTimes& t = out_.times;
    Clock::time_point at = Clock::now();
    grow({0});
    t.grow += since(at);
    constexpr int kRounds = 10;
    for (int round = 0; round < kRounds && !job_.cancelled(); ++round) {
      round_ = round + 1;
      t.rounds = round + 1;
      at = Clock::now();
      begin(0, "where the surface crosses the cells");
      find_crossings();
      t.crossings += since(at);
      at = Clock::now();
      begin(1, "corners");
      place_corners();
      t.corners += since(at);
      at = Clock::now();
      begin(2, "triangles");
      make_triangles();
      t.triangles += since(at);
      at = Clock::now();
      begin(3, "checking the triangles");
      const std::vector<std::uint32_t> again = check_triangles();
      t.check += since(at);
      if (again.empty() || round + 1 == kRounds) break;
      if (options_.on_round && !job_.cancelled() &&
          since(pictured_ ? last_picture_ : started_) >=
              (pictured_ ? options_.picture_every : options_.first_picture)) {
        at = Clock::now();
        picture();
        t.write += since(at);
      }
      at = Clock::now();
      begin(4, "finer cells");
      std::vector<std::uint32_t> fresh;
      for (const std::uint32_t c : again) split(c, fresh);
      if (fresh.empty()) break;
      grow(std::move(fresh));
      t.grow += since(at);
    }
    if (job_.cancelled()) {
      Surface none;
      none.note = "cancelled";
      return none;
    }
    at = Clock::now();
    job_.report("writing the triangles", last_);
    write(out_, triangles_);
    t.write += since(at);
    t.field = field_.waited();
    return std::move(out_);
  }
```
<!-- context:end -->

## Connections
- [[dot-begin()]] - `calls` [EXTRACTED]
- [[dot-check_triangles()]] - `calls` [EXTRACTED]
- [[dot-find_crossings()]] - `calls` [EXTRACTED]
- [[dot-grow()_1]] - `calls` [EXTRACTED]
- [[dot-make_triangles()]] - `calls` [EXTRACTED]
- [[dot-picture()_2]] - `calls` [EXTRACTED]
- [[dot-place_corners()]] - `calls` [EXTRACTED]
- [[dot-split()]] - `calls` [EXTRACTED]
- [[dot-write()_2]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[Surface_11]] - `references` [EXTRACTED]
- [[since()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179