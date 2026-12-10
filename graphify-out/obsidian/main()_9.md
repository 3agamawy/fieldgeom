---
source_file: "bench/draw_check.cpp"
type: "code"
community: "Community 327"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_327
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[draw_check.cpp]] · [bench/draw_check.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/bench/draw_check.cpp:32)

```cpp
int main(int argc, char** argv) {
  const unsigned all = std::max(1U, std::thread::hardware_concurrency());
  fg::api::EngineConfig config;
  config.threads = std::min(8U, all > 4 ? all - 4 : 1U);
  config.gpu = true;
  std::vector<std::string> files;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--threads" && i + 1 < argc) {
      config.threads = static_cast<unsigned>(std::max(1, std::atoi(argv[++i])));
    } else if (arg == "--no-gpu") {
      config.gpu = false;
    } else if (arg == "--gpu-memory" && i + 1 < argc) {
      config.gpu_memory = static_cast<std::uint64_t>(std::max(1, std::atoi(argv[++i]))) << 20;
    } else if (!arg.empty() && arg[0] == '-') {
      std::fputs("fg_draw_check [--threads n] [--no-gpu] [--gpu-memory MB] <file> ...\n", stderr);
      return 1;
    } else {
      files.push_back(arg);
    }
  }
  int code = 0;
  const auto engine = fg::api::Engine::create(config);
  for (std::size_t k = 0; k < files.size(); ++k) {
    const Clock::time_point start = Clock::now();
    const auto load = engine->load_file(files[k]);
    if (load->wait() != fg::api::JobState::Succeeded || load->scene()->program == nullptr) {
      std::printf("file %zu: not loaded\n", k + 1);
      code = 1;
      continue;
    }
    const double loaded = since(start);
    const auto drawing = engine->surface(load->scene());
    // How long the bar stood still at most while the solid was drawn: its number (the share done)
    // and its text (the stage), seen every 20 ms as the page would see them.
    double still_number = 0.0;
    double still_text = 0.0;
    double number = -1.0;
    std::string text;
    Clock::time_point number_since = Clock::now();
    Clock::time_point text_since = number_since;
    // Where it is, every ten seconds: the stage and the share done, nothing about the part.
    for (Clock::time_point said = Clock::now();;) {
      const fg::api::JobProgress p = drawing->progress();
      if (p.state != fg::api::JobState::Queued && p.state != fg::api::JobState::Running) break;
      if (p.fraction != number) {
        number = p.fraction;
        number_since = Clock::now();
      }
      if (p.stage != text) {
        text = p.stage;
        text_since = Clock::now();
      }
      still_number = std::max(still_number, since(number_since));
      still_text = std::max(still_text, since(text_since));
      if (since(said) >= 10.0) {
        std::printf("file %zu: at %.0f s: %s, %.3f; the bar stood still at most %.2f s\n", k + 1,
                    since(start), p.stage.c_str(), p.fraction, still_number);
        std::fflush(stdout);
        said = Clock::now();
      }
      std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    if (drawing->wait() != fg::api::JobState::Succeeded) {
      std::printf("file %zu: not drawn: %s\n", k + 1, drawing->failure().c_str());
      code = 1;
      continue;
    }
    const double solid = since(start);
    const fg::api::GpuUse& u = drawing->gpu();
    const fg::api::GpuUse::LeftBy& b = u.left_by;
    std::printf(
        "file %zu: load %.3f s, solid %.3f s, triangles %zu, gpu %s, points %llu, left %llu "
        "(%.4f%%), processor %.3f s, preparing %.3f s, groups %u, bricks %llu bytes, needed %llu, "
        "by exact %llu failed %llu outside %llu no_list %llu nothing %llu dark %llu unknown %llu "
        "box %llu trim %llu side %llu together %llu wide %llu%s%s\n",
        k + 1, loaded, solid, drawing->surface().triangles.size(), u.used ? "yes" : "no",
        static_cast<unsigned long long>(u.points), static_cast<unsigned long long>(u.left),
        u.points != 0 ? 100.0 * static_cast<double>(u.left) / static_cast<double>(u.points) : 0.0,
        u.asking, u.preparing, u.groups, static_cast<unsigned long long>(u.memory),
```
*… 14 more lines: [bench/draw_check.cpp:32-125](vscode://file/C:/Users/3agamawy/fieldgeom/bench/draw_check.cpp:32)*
<!-- context:end -->

## Connections
- [[draw_check.cpp]] - `contains` [EXTRACTED]
- [[since()_7]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_327