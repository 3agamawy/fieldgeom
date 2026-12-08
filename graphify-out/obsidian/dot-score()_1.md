---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L535"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# .score()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::score` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:535](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:535)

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
    const std::size_t most =
        std::clamp<std::size_t>((std::size_t{1} << 23) / balls / work, 256, 1U << 18);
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
    open_.resize(kOpenRoom);
    const Board board{best_.data(),    counts_.data(), counts_.data() + n, counts_.data() + 2 * n,
                      nearest_.data(), open_.data(),   counts_.data() + 3 * n, kOpenRoom};
    std::size_t first = 0;
    std::size_t count = 0;
    while (run_.ok() && take(first, count)) {
      for (const std::size_t end = first + count; first < end && run_.ok(); first += most) {
        const auto some = static_cast<unsigned>(std::min(most, end - first));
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
        const auto quick = with     ? score_poses<false, false, true>
                           : alone_ ? score_poses<true, false, false>
                                    : score_poses<false, false, false>;
        quick<<<(some + 127U) / 128U, 128>>>(solids(), body_.data(), balls, reach, there, base, again, 0U, some, static_cast<unsigned>(first),
                                             tolerance, board, said_.data());
        run_.check(cudaGetLastError());
        const auto fine = with     ? score_poses<false, true, true>
                          : alone_ ? score_poses<true, true, false>
                                   : score_poses<false, true, false>;
        in_pieces(again, 1U << 14, [&](unsigned from, unsigned n_again) {
          fine<<<(n_again + 127U) / 128U, 128>>>(solids(), body_.data(), balls, reach, there, base, again, from, n_again,
                                                 static_cast<unsigned>(first), tolerance, board,
                                                 said_.data());
        });
        keep_nearest<<<(some + 127U) / 128U, 128>>>(there, base, some, board, said_.data());
        run_.check(cudaGetLastError());
        run_.check(cudaDeviceSynchronize());
      }
    }
    counts = run_.copy(counts_.data(), counts.size());
    const std::vector<Score> nearest = run_.copy(nearest_.data(), n);
    const std::vector<Open> left =
        run_.copy(open_.data(), std::min<std::size_t>(kOpenRoom, counts[3 * n]));
    why = run_.why();
    if (!run_.ok()) {
      return false;
    }
    for (std::size_t i = 0; i < n; ++i) {
      Score s = nearest[i];
      s.at_least = unordered(counts[i]);
      s.gouging = counts[n + i];
      s.unsure = counts[2 * n + i];
      merge(runs[i], s);
```
*… 4 more lines: [src/gpu/brick_engine.cu:535-618](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:535)*
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [INFERRED]
- [[dot-copy()_3]] - `calls` [INFERRED]
- [[dot-data()_2]] - `calls` [EXTRACTED]
- [[dot-in_pieces()]] - `calls` [EXTRACTED]
- [[dot-merge()]] - `calls` [INFERRED]
- [[dot-none_again()]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-put()_3]] - `calls` [INFERRED]
- [[dot-solids()_1]] - `calls` [EXTRACTED]
- [[dot-use()_5]] - `calls` [EXTRACTED]
- [[dot-why()_1]] - `calls` [INFERRED]
- [[Ball]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[Open]] - `references` [EXTRACTED]
- [[Poses_1]] - `references` [EXTRACTED]
- [[Score]] - `references` [EXTRACTED]
- [[TakePoses]] - `references` [EXTRACTED]
- [[ordered()]] - `calls` [EXTRACTED]
- [[span_5]] - `references` [EXTRACTED]
- [[string_7]] - `references` [EXTRACTED]
- [[unordered()]] - `calls` [EXTRACTED]
- [[vector_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131