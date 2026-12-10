---
source_file: "bench/draw_check.cpp"
type: "code"
community: "Community 327"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_327
---

# draw_check.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/draw_check.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/bench/draw_check.cpp) · 125 lines

Recent commits:

- 2026-12-10 · `55506f8ca` · bench: fg_draw_check says on the way how long the bar stood still
- 2026-12-10 · `9070cdfc3` · bench: fg_draw_check says how long the bar stood still at most
- 2026-12-09 · `2bbc8dd9c` · bench: fg_draw_check, a drawing as the viewer makes it and where its points went

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Draws the solid of each file as the viewer does (one engine with the graphics card, the
// drawing's own tolerance) and says where its points were answered and how long it took
// (plans/P6.md, item 2). Files are numbered, never named, so that the output can be kept for
// private files too.
//
//   fg_draw_check [--threads n] [--no-gpu] [--gpu-memory MB] <file> ...
//
// For each file also: how long the bar stood still at most while the solid was drawn.
```

> [!abstract]- Full source (125 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Draws the solid of each file as the viewer does (one engine with the graphics card, the
> // drawing's own tolerance) and says where its points were answered and how long it took
> // (plans/P6.md, item 2). Files are numbered, never named, so that the output can be kept for
> // private files too.
> //
> //   fg_draw_check [--threads n] [--no-gpu] [--gpu-memory MB] <file> ...
> //
> // For each file also: how long the bar stood still at most while the solid was drawn.
> #include <algorithm>
> #include <chrono>
> #include <cstdint>
> #include <cstdio>
> #include <cstdlib>
> #include <string>
> #include <thread>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
>
> namespace {
>
> using Clock = std::chrono::steady_clock;
>
> double since(Clock::time_point from) {
>   return std::chrono::duration<double>(Clock::now() - from).count();
> }
>
> }  // namespace
>
> int main(int argc, char** argv) {
>   const unsigned all = std::max(1U, std::thread::hardware_concurrency());
>   fg::api::EngineConfig config;
>   config.threads = std::min(8U, all > 4 ? all - 4 : 1U);
>   config.gpu = true;
>   std::vector<std::string> files;
>   for (int i = 1; i < argc; ++i) {
>     const std::string arg = argv[i];
>     if (arg == "--threads" && i + 1 < argc) {
>       config.threads = static_cast<unsigned>(std::max(1, std::atoi(argv[++i])));
>     } else if (arg == "--no-gpu") {
>       config.gpu = false;
>     } else if (arg == "--gpu-memory" && i + 1 < argc) {
>       config.gpu_memory = static_cast<std::uint64_t>(std::max(1, std::atoi(argv[++i]))) << 20;
>     } else if (!arg.empty() && arg[0] == '-') {
>       std::fputs("fg_draw_check [--threads n] [--no-gpu] [--gpu-memory MB] <file> ...\n", stderr);
>       return 1;
>     } else {
>       files.push_back(arg);
>     }
>   }
>   int code = 0;
>   const auto engine = fg::api::Engine::create(config);
>   for (std::size_t k = 0; k < files.size(); ++k) {
>     const Clock::time_point start = Clock::now();
>     const auto load = engine->load_file(files[k]);
>     if (load->wait() != fg::api::JobState::Succeeded || load->scene()->program == nullptr) {
>       std::printf("file %zu: not loaded\n", k + 1);
>       code = 1;
>       continue;
>     }
>     const double loaded = since(start);
>     const auto drawing = engine->surface(load->scene());
>     // How long the bar stood still at most while the solid was drawn: its number (the share done)
>     // and its text (the stage), seen every 20 ms as the page would see them.
>     double still_number = 0.0;
>     double still_text = 0.0;
>     double number = -1.0;
>     std::string text;
>     Clock::time_point number_since = Clock::now();
>     Clock::time_point text_since = number_since;
>     // Where it is, every ten seconds: the stage and the share done, nothing about the part.
>     for (Clock::time_point said = Clock::now();;) {
>       const fg::api::JobProgress p = drawing->progress();
>       if (p.state != fg::api::JobState::Queued && p.state != fg::api::JobState::Running) break;
>       if (p.fraction != number) {
>         number = p.fraction;
>         number_since = Clock::now();
>       }
>       if (p.stage != text) {
>         text = p.stage;
>         text_since = Clock::now();
>       }
>       still_number = std::max(still_number, since(number_since));
>       still_text = std::max(still_text, since(text_since));
>       if (since(said) >= 10.0) {
>         std::printf("file %zu: at %.0f s: %s, %.3f; the bar stood still at most %.2f s\n", k + 1,
>                     since(start), p.stage.c_str(), p.fraction, still_number);
>         std::fflush(stdout);
>         said = Clock::now();
>       }
>       std::this_thread::sleep_for(std::chrono::milliseconds(20));
>     }
>     if (drawing->wait() != fg::api::JobState::Succeeded) {
>       std::printf("file %zu: not drawn: %s\n", k + 1, drawing->failure().c_str());
>       code = 1;
>       continue;
>     }
>     const double solid = since(start);
>     const fg::api::GpuUse& u = drawing->gpu();
>     const fg::api::GpuUse::LeftBy& b = u.left_by;
>     std::printf(
>         "file %zu: load %.3f s, solid %.3f s, triangles %zu, gpu %s, points %llu, left %llu "
>         "(%.4f%%), processor %.3f s, preparing %.3f s, groups %u, bricks %llu bytes, needed %llu, "
>         "by exact %llu failed %llu outside %llu no_list %llu nothing %llu dark %llu unknown %llu "
>         "box %llu trim %llu side %llu together %llu wide %llu%s%s\n",
>         k + 1, loaded, solid, drawing->surface().triangles.size(), u.used ? "yes" : "no",
>         static_cast<unsigned long long>(u.points), static_cast<unsigned long long>(u.left),
>         u.points != 0 ? 100.0 * static_cast<double>(u.left) / static_cast<double>(u.points) : 0.0,
>         u.asking, u.preparing, u.groups, static_cast<unsigned long long>(u.memory),
>         static_cast<unsigned long long>(u.needed), static_cast<unsigned long long>(b.exact),
>         static_cast<unsigned long long>(b.failed), static_cast<unsigned long long>(b.outside),
>         static_cast<unsigned long long>(b.no_list), static_cast<unsigned long long>(b.nothing),
>         static_cast<unsigned long long>(b.dark), static_cast<unsigned long long>(b.unknown),
>         static_cast<unsigned long long>(b.box), static_cast<unsigned long long>(b.trim),
>         static_cast<unsigned long long>(b.side), static_cast<unsigned long long>(b.together),
>         static_cast<unsigned long long>(b.wide), u.why.empty() ? "" : ", why: ", u.why.c_str());
>     std::printf("file %zu: the bar stood still at most %.2f s (number), %.2f s (text)\n", k + 1,
>                 still_number, still_text);
>     std::fflush(stdout);
>     engine->forget(load->scene());
>   }
>   return code;
> }
> ```
<!-- context:end -->

## Connections
- [[Clock_10]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[main()_9]] - `contains` [EXTRACTED]
- [[since()_7]] - `contains` [EXTRACTED]
- [[string_115]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_327