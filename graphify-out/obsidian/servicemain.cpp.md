---
source_file: "apps/service/main.cpp"
type: "code"
community: "Community 375"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_375
---

# service/main.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/service/main.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/main.cpp) · 116 lines

Recent commits:

- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-09 · `56949f3df` · engine, service, page: open files share the memory for bricks, and say how much
- 2026-12-09 · `d1fc275f6` · Service: share on the local network with --listen (item 11)
- 2026-12-08 · `c645b8dea` · service: the engine behind a local web interface, with jobs, probes and comparisons

Opening comment:

```cpp
// `fg_service`: the web viewer on this computer. Starts the service and opens the browser.
```

> [!abstract]- Full source (116 lines)
> ```cpp
> // `fg_service`: the web viewer on this computer. Starts the service and opens the browser.
> #include <algorithm>
> #include <cstdint>
> #include <cstdio>
> #include <cstdlib>
> #include <filesystem>
> #include <string>
> #include <thread>
>
> #include "service.h"
>
> #ifdef _WIN32
> #ifndef NOMINMAX
> #define NOMINMAX
> #endif
> #ifndef WIN32_LEAN_AND_MEAN
> #define WIN32_LEAN_AND_MEAN
> #endif
> #include <windows.h>
> // After windows.h
> #include <shellapi.h>
> #endif
>
> namespace {
>
> constexpr const char* kUsage =
>     "fg_service [--port N] [--listen ADDRESS] [--threads N] [--web DIR] [--no-gpu] [--no-open]\n"
>     "           [--gpu-memory MB] [--overlap-check all|freeform]\n"
>     "  Starts the web viewer on this computer and opens the browser. Ctrl+C ends it.\n"
>     "  --listen ADDRESS: also for the others on the network, at this computer's address there\n"
>     "  (such as 192.168.1.20). They need the link with its key (docs/RUNBOOK.md).\n"
>     "  --gpu-memory MB: what the bricks of all open files may take together. Without it the\n"
>     "  service learns it from the graphics card and the memory this program may take.\n"
>     "  --overlap-check all|freeform: which solids are searched for a surface that passes through\n"
>     "  itself: every one (the default), or only those with freeform faces.\n";
>
> void open_browser(const std::string& url) {
> #ifdef _WIN32
>   ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
> #else
>   (void)url;  // the link is on the screen
> #endif
> }
>
> }  // namespace
>
> int main(int argc, char** argv) {
>   fg::service::Config config;
>   // Some processors stay free for everything else.
>   const unsigned all = std::max(1U, std::thread::hardware_concurrency());
>   config.threads = std::clamp(all > 4 ? all - 4 : 1U, 1U, 8U);
>   config.gpu = true;
>   bool open = true;
>   for (int i = 1; i < argc; ++i) {
>     const std::string arg = argv[i];
>     const bool more = i + 1 < argc;
>     if (arg == "--port" && more) {
>       config.port = std::atoi(argv[++i]);
>     } else if (arg == "--listen" && more) {
>       config.listen = argv[++i];
>     } else if (arg == "--threads" && more) {
>       config.threads = static_cast<unsigned>(std::clamp(std::atoi(argv[++i]), 1, 256));
>     } else if (arg == "--web" && more) {
>       config.web = argv[++i];
>     } else if (arg == "--gpu-memory" && more) {
>       const long long mb = std::clamp(std::atoll(argv[++i]), 1LL, 1LL << 30);
>       config.gpu_memory = static_cast<std::uint64_t>(mb) << 20;
>     } else if (arg == "--overlap-check" && more && std::string(argv[i + 1]) == "all") {
>       config.overlap_check = fg::brep::OverlapCheck::All;
>       ++i;
>     } else if (arg == "--overlap-check" && more && std::string(argv[i + 1]) == "freeform") {
>       config.overlap_check = fg::brep::OverlapCheck::Freeform;
>       ++i;
>     } else if (arg == "--no-gpu") {
>       config.gpu = false;
>     } else if (arg == "--no-open") {
>       open = false;
>     } else {
>       std::fputs(kUsage, arg == "--help" ? stdout : stderr);
>       return arg == "--help" ? 0 : 1;
>     }
>   }
>   if (config.web.empty()) {
>     std::error_code none;
>     config.web = (std::filesystem::absolute(argv[0], none).parent_path() / "web").string();
>   }
>   if (!std::filesystem::exists(std::filesystem::path(config.web) / "index.html")) {
>     std::fprintf(stderr, "fg_service: the page is not in \"%s\" (docs/RUNBOOK.md)\n",
>                  config.web.c_str());
>     return 1;
>   }
>   if (!config.listen.empty()) {
>     const std::string problem = fg::service::listen_problem(config.listen);
>     if (!problem.empty()) {
>       std::fprintf(stderr, "fg_service: --listen %s: %s\n", config.listen.c_str(), problem.c_str());
>       return 1;
>     }
>   }
>   fg::service::Service service(config);
>   if (!service.start()) {
>     if (config.listen.empty()) {
>       std::fprintf(stderr, "fg_service: port %d is taken\n", config.port);
>     } else {
>       std::fprintf(stderr,
>                    "fg_service: cannot listen at %s port %d: the port is taken, or the address is "
>                    "not one of this computer's\n",
>                    config.listen.c_str(), config.port);
>     }
>     return 1;
>   }
>   std::fputs(service.banner().c_str(), stdout);
>   std::fflush(stdout);
>   if (open) open_browser(service.url());
>   service.wait();
>   return 0;
> }
> ```
<!-- context:end -->

## Connections
- [[algorithm]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[filesystem]] - `imports` [EXTRACTED]
- [[main()_10]] - `contains` [EXTRACTED]
- [[open_browser()]] - `contains` [EXTRACTED]
- [[service.h]] - `imports` [EXTRACTED]
- [[shellapi]] - `imports` [EXTRACTED]
- [[string_115]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[windows]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_375