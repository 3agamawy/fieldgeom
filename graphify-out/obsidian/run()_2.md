---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 162"
location: "L356"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:356](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:356)

```cpp
bool run(const std::string& file, const Settings& settings) {
  const unsigned threads = settings.threads;
  const auto engine = fg::api::Engine::create();
  const Clock::time_point opened = Clock::now();
  const auto load = engine->load_file(file);
  const auto name = file.substr(file.find_last_of("/\\") + 1);
  if (load->wait() != fg::api::JobState::Succeeded || load->scene() == nullptr ||
      load->scene()->solids.empty()) {
    std::printf("%s: no solid (%s)\n", name.c_str(), load->failure().c_str());
    return false;
  }
  const double reading = since(opened);
  const std::shared_ptr<const FaceSet> set = load->scene()->solids[0].set;
  const fg::brep::FaceSetInfo& info = set->info();
  std::printf("\n%s: %zu solid(s), the first has %u faces, %u of them not evaluated\n",
              name.c_str(), load->scene()->solids.size(), info.faces, info.bound_only);

  fg::brep::BrickOptions options = settings.bricks;
  options.threads = threads;
  if (settings.runs != 0) {
    return simulate(set, options, settings.runs, settings.raster, threads);
  }
  const Clock::time_point first = Clock::now();
  const auto tables = brick_tables(*set, options);
  const double filling = since(first);
  const Clock::time_point start = Clock::now();
  const std::shared_ptr<const fg::brep::Bricks> bricks = build_bricks(set, options);
  if (bricks == nullptr) {
    std::printf("  the solid has no field to cut up\n");
    return false;
  }
  const double took = since(start) - filling;
  std::size_t redo_cells = 0;
  double part_of_cube[3][brick::kLevels + 1] = {};  // by reason and level
  for (const brick::Cell& c : bricks->cells) {
    if (c.side == brick::kAllRedo) {
      ++redo_cells;
      part_of_cube[c.first][c.count] += std::ldexp(1.0, -3 * static_cast<int>(c.count));
    }
  }
  std::printf("  bricks: %zu cells (%zu left to the reference), %.1f MB\n", bricks->cells.size(),
              redo_cells, bricks->bytes() / 1048576.0);
  std::printf("    reading the file %.3f s, tables %.3f s, building on %u threads %.3f s\n",
              reading, filling, threads, took);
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
  double seconds[3] = {};
  std::unique_ptr<fg::gpu::BrickEngine> card;
  for (double& s : seconds) {
    card.reset();
    card = fg::gpu::BrickEngine::build(*tables, s, why);
  }
  if (card == nullptr) {
    std::printf("  no graphics card: %s\n", why.c_str());
  } else {
    fg::brep::Bricks there;
    const auto same = [](const auto& a, const auto& b) {
      return a.size() == b.size() && std::memcmp(a.data(), b.data(), a.size() * sizeof(a[0])) == 0;
    };
    const bool equal = card->copy(there, why) && same(bricks->grid, there.grid) &&
                       same(bricks->nodes, there.nodes) && same(bricks->cells, there.cells) &&
                       same(bricks->words, there.words);
    std::sort(seconds, seconds + 3);
    std::printf("    building on the card %.3f s (middle of 3, %.3f to %.3f), %.1fx. %s\n",
                seconds[1], seconds[0], seconds[2], took / seconds[1],
                equal ? "The same bits" : "DIFFERENT BITS");
  }
  if (settings.only_build) {
    return true;
  }

```
*… 199 more lines: [bench/speed_check.cpp:356-634](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:356)*
<!-- context:end -->

## Connections
- [[dot-copy()]] - `calls` [INFERRED]
- [[dot-device()]] - `calls` [INFERRED]
- [[dot-evaluate()_1]] - `calls` [INFERRED]
- [[Bricks]] - `references` [INFERRED]
- [[Settings]] - `references` [EXTRACTED]
- [[brick_tables()]] - `calls` [INFERRED]
- [[build_bricks()]] - `calls` [INFERRED]
- [[dump()_1]] - `calls` [EXTRACTED]
- [[evaluate()_1]] - `calls` [INFERRED]
- [[main()_2]] - `calls` [EXTRACTED]
- [[make_points()]] - `calls` [EXTRACTED]
- [[near_points()]] - `calls` [EXTRACTED]
- [[simulate()]] - `calls` [EXTRACTED]
- [[since()_3]] - `calls` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]
- [[string_22]] - `references` [EXTRACTED]
- [[timed()_1]] - `calls` [EXTRACTED]
- [[why_unsure()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162