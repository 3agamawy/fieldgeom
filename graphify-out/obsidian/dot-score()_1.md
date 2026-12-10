---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L699"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .score()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::score` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:699](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:699)

```text
  bool score(std::span<const Ball> body, const Poses& poses, float tolerance,
             const TakePoses& take, std::span<Score> runs, std::vector<Open>& open,
             std::string& why) override {
    use();
    const std::size_t n = runs.size();
    const auto balls = static_cast<unsigned>(body.size());
    // Short enough for Windows, which stops a card that is busy for two seconds.
    const bool with = design_count_ != 0;
    const std::size_t work = 1 + places_ / 4 + (with ? most_steps_ / 16 : 0);
    // Designs alone are quick, and large portions leave fewer lanes waiting at their ends.
    const std::size_t more = with && places_ == 0 ? 2 : 0;
    const std::size_t most = std::clamp<std::size_t>((std::size_t{1} << (23 + more)) / balls / work,
                                                     256, std::size_t{1} << (18 + more));
    const float reach = brep::brick::reach_of(body);
    run_.put(body_, std::vector<Ball>(body.begin(), body.end()));
    run_.put(nearest_, std::vector<Score>(n));
    run_.put(best_, std::vector<unsigned long long>(n, ~0ULL));
    std::vector<unsigned> counts(3 * n + 1, 0U);
    std::fill_n(counts.begin(), n, ordered(brep::brick::kFar));
    run_.put(counts_, counts);
    const bool here =
        poses.count != 0 && kept_.data() == poses.at && kept_.size() == poses.count;
    Poses there = poses;
    poses_.resize(most);
    said_.resize(most);
    saved_.resize(with ? most : 1);
    open_.resize(kOpenRoom);
    const Board board{best_.data(),    counts_.data(), counts_.data() + n, counts_.data() + 2 * n,
                      nearest_.data(), open_.data(),   counts_.data() + 3 * n, kOpenRoom};
    std::size_t first = 0;
    std::size_t count = 0;
    while (run_.ok() && take(first, count)) {
      std::size_t done = 0;
      for (const std::size_t end = first + count; first < end && run_.ok(); first += done) {
        done = std::min({most, end - first, freeform_ ? poses_at_once_ : most});
        const auto some = static_cast<unsigned>(done);
        const Clock::time_point start = Clock::now();
        unsigned base = static_cast<unsigned>(first);
        there.at = kept_poses_.data();
        if (!here) {
          std::vector<Pose> made;
          for (unsigned i = 0; i < some && poses.versions != 1; ++i) {
            made.push_back(poses[first + i]);
          }
          run_.check(cudaMemcpy(poses_.data(), made.empty() ? poses.at + first : made.data(),
                                some * sizeof(Pose), cudaMemcpyHostToDevice));
          there = Poses(std::span<const Pose>(poses_.data(), some));
          base = 0;
        }
        if (!run_.ok()) {
          break;
        }
        const Again again = none_again(some);
        const Looks looks{saved_.data(), again_count_.data() + 1};
        const auto quick = with && places_ == 0 ? score_poses<kDesigns, false>
                           : with               ? score_poses<kSolidsAndDesigns, false>
                           : alone_             ? score_poses<kAloneSolid, false>
                                                : score_poses<kSolids, false>;
        quick<<<(some + 127U) / 128U, 128>>>(solids(), body_.data(), balls, reach, there, base,
                                             again, looks, 0U, some, static_cast<unsigned>(first),
                                             tolerance, board, said_.data());
        run_.check(cudaGetLastError());
        if (with) {
          const auto look = rims_ ? look_at_designs<prim::formula::kAll>
                                  : look_at_designs<prim::formula::kEdges>;
          in_pieces(looks.count, 1U << 16, [&](unsigned from, unsigned n_looks) {
            look<<<(n_looks + 127U) / 128U, 128>>>(solids(), body_.data(), there, base, again,
                                                   looks, from, n_looks,
                                                   static_cast<unsigned>(first), tolerance, board,
                                                   said_.data());
          });
        }
        const auto fine = with && places_ == 0 ? score_poses<kDesigns, true>
                          : with               ? score_poses<kSolidsAndDesigns, true>
                          : alone_             ? score_poses<kAloneSolid, true>
                                               : score_poses<kSolids, true>;
        in_pieces(again.count, 1U << 14, [&](unsigned from, unsigned n_again) {
          fine<<<(n_again + 127U) / 128U, 128>>>(solids(), body_.data(), balls, reach, there, base,
                                                 again, looks, from, n_again,
                                                 static_cast<unsigned>(first), tolerance, board,
```
*… 28 more lines: [src/gpu/brick_engine.cu:699-806](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:699)*
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [INFERRED]
- [[dot-copy()_4]] - `calls` [INFERRED]
- [[dot-data()_2]] - `calls` [EXTRACTED]
- [[dot-in_pieces()]] - `calls` [EXTRACTED]
- [[dot-none_again()]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-put()_4]] - `calls` [INFERRED]
- [[dot-solids()_1]] - `calls` [EXTRACTED]
- [[dot-use()_6]] - `calls` [EXTRACTED]
- [[dot-why()_1]] - `calls` [INFERRED]
- [[Ball]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[Open]] - `references` [EXTRACTED]
- [[Poses_5]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[TEST()_27]] - `calls` [INFERRED]
- [[TakePoses]] - `references` [EXTRACTED]
- [[follow()]] - `calls` [EXTRACTED]
- [[ordered()]] - `calls` [EXTRACTED]
- [[simulate()]] - `calls` [INFERRED]
- [[since()_1]] - `calls` [EXTRACTED]
- [[span_3]] - `references` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]
- [[unordered()]] - `calls` [EXTRACTED]
- [[vector_20]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131