---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 162"
location: "L189"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:189](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:189)

```cpp
bool run(const std::string& file, const Settings& settings) {
  const unsigned threads = std::max(1U, std::thread::hardware_concurrency());
  const auto engine = fg::api::Engine::create();
  const auto load = engine->load_file(file);
  const auto name = file.substr(file.find_last_of("/\\") + 1);
  if (load->wait() != fg::api::JobState::Succeeded || load->scene() == nullptr ||
      load->scene()->solids.empty()) {
    std::printf("%s: no solid (%s)\n", name.c_str(), load->failure().c_str());
    return false;
  }
  const std::shared_ptr<const FaceSet> set = load->scene()->solids[0].set;
  const fg::brep::FaceSetInfo& info = set->info();
  std::printf("\n%s: %zu solid(s), the first has %u faces, %u of them not evaluated\n",
              name.c_str(), load->scene()->solids.size(), info.faces, info.bound_only);

  fg::brep::BrickOptions options = settings.bricks;
  options.threads = threads;
  const Clock::time_point start = Clock::now();
  const std::shared_ptr<const fg::brep::Bricks> bricks = build_bricks(set, options);
  if (bricks == nullptr) {
    std::printf("  the solid has no field to cut up\n");
    return false;
  }
  const double took = since(start);
  std::size_t redo_cells = 0;
  double part_of_cube[3][brick::kLevels + 1] = {};  // by reason and level
  for (const brick::Cell& c : bricks->cells) {
    if (c.side == brick::kAllRedo) {
      ++redo_cells;
      part_of_cube[c.first][c.count] += std::ldexp(1.0, -3 * static_cast<int>(c.count));
    }
  }
  std::printf("  bricks: %.2f s to build, %zu cells (%zu left to the reference), %.1f MB\n", took,
              bricks->cells.size(), redo_cells, bricks->bytes() / 1048576.0);
  for (const brick::Reason reason : {brick::kTooLong, brick::kTooCoarse}) {
    for (int level = 0; level <= brick::kLevels; ++level) {
      if (part_of_cube[reason][level] > 0.0) {
        std::printf("    left, %s, level %d: %.4f%% of the cube\n",
                    reason == brick::kTooLong ? "list too long" : "error too large", level,
                    100.0 * part_of_cube[reason][level]);
      }
    }
  }
  std::fflush(stdout);
  std::string why;
  const auto card = fg::gpu::BrickEngine::create(*bricks, why);
  if (card == nullptr) {
    std::printf("  no graphics card: %s\n", why.c_str());
  }

  bool good = true;
  for (const bool slices : {false, true}) {
    const std::size_t n = settings.points;
    const std::vector<Vec3> made = make_points(info.bounds, n, slices);
    void* in = fg::gpu::pinned(n * sizeof(Vec3));
    void* back = fg::gpu::pinned(n * sizeof(brick::Answer));
    std::vector<Vec3> own_in;
    std::vector<brick::Answer> own_back;
    if (in == nullptr || back == nullptr) {
      own_in.resize(n);
      own_back.resize(n);
    }
    const std::span<Vec3> points(own_in.empty() ? static_cast<Vec3*>(in) : own_in.data(), n);
    const std::span<brick::Answer> from_card(
        own_back.empty() ? static_cast<brick::Answer*>(back) : own_back.data(), n);
    std::copy(made.begin(), made.end(), points.begin());
    std::vector<brick::Answer> from_cpu(n);

    // The reference, on as many points as it takes to be measured well.
    const std::size_t some = std::min<std::size_t>(n, 20'000);
    const std::size_t step = n / some;
    std::vector<double> sink(threads * 64, 0.0);
    const double ref1 =
        timed(1, some, [&](std::size_t i) { sink[0] += set->eval(made[i * step]).value.lo(); });
    const std::size_t many = std::min<std::size_t>(n, 200'000);
    const double ref_all = timed(threads, many, [&](std::size_t i) {
      sink[(i % threads) * 64] += set->eval(made[i * (n / many)]).value.lo();
    });

    const std::size_t part = n / 8;
```
*… 158 more lines: [bench/speed_check.cpp:189-426](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:189)*
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [INFERRED]
- [[Settings]] - `references` [EXTRACTED]
- [[build_bricks()]] - `calls` [INFERRED]
- [[dump()_1]] - `calls` [EXTRACTED]
- [[main()]] - `calls` [EXTRACTED]
- [[make_points()]] - `calls` [EXTRACTED]
- [[since()]] - `calls` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]
- [[string_22]] - `references` [EXTRACTED]
- [[timed()]] - `calls` [EXTRACTED]
- [[why_unsure()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162