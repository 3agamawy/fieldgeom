---
source_file: "apps/service/main.cpp"
type: "code"
community: "Community 251"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_251
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[servicemain.cpp]] · [apps/service/main.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/main.cpp:47)

```cpp
int main(int argc, char** argv) {
  fg::service::Config config;
  // Some processors stay free for everything else.
  const unsigned all = std::max(1U, std::thread::hardware_concurrency());
  config.threads = std::clamp(all > 4 ? all - 4 : 1U, 1U, 8U);
  config.gpu = true;
  bool open = true;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    const bool more = i + 1 < argc;
    if (arg == "--port" && more) {
      config.port = std::atoi(argv[++i]);
    } else if (arg == "--listen" && more) {
      config.listen = argv[++i];
    } else if (arg == "--threads" && more) {
      config.threads = static_cast<unsigned>(std::clamp(std::atoi(argv[++i]), 1, 256));
    } else if (arg == "--web" && more) {
      config.web = argv[++i];
    } else if (arg == "--gpu-memory" && more) {
      const long long mb = std::clamp(std::atoll(argv[++i]), 1LL, 1LL << 30);
      config.gpu_memory = static_cast<std::uint64_t>(mb) << 20;
    } else if (arg == "--overlap-check" && more && std::string(argv[i + 1]) == "all") {
      config.overlap_check = fg::brep::OverlapCheck::All;
      ++i;
    } else if (arg == "--overlap-check" && more && std::string(argv[i + 1]) == "freeform") {
      config.overlap_check = fg::brep::OverlapCheck::Freeform;
      ++i;
    } else if (arg == "--no-gpu") {
      config.gpu = false;
    } else if (arg == "--no-open") {
      open = false;
    } else {
      std::fputs(kUsage, arg == "--help" ? stdout : stderr);
      return arg == "--help" ? 0 : 1;
    }
  }
  if (config.web.empty()) {
    std::error_code none;
    config.web = (std::filesystem::absolute(argv[0], none).parent_path() / "web").string();
  }
  if (!std::filesystem::exists(std::filesystem::path(config.web) / "index.html")) {
    std::fprintf(stderr, "fg_service: the page is not in \"%s\" (docs/RUNBOOK.md)\n",
                 config.web.c_str());
    return 1;
  }
  if (!config.listen.empty()) {
    const std::string problem = fg::service::listen_problem(config.listen);
    if (!problem.empty()) {
      std::fprintf(stderr, "fg_service: --listen %s: %s\n", config.listen.c_str(), problem.c_str());
      return 1;
    }
  }
  fg::service::Service service(config);
  if (!service.start()) {
    if (config.listen.empty()) {
      std::fprintf(stderr, "fg_service: port %d is taken\n", config.port);
    } else {
      std::fprintf(stderr,
                   "fg_service: cannot listen at %s port %d: the port is taken, or the address is "
                   "not one of this computer's\n",
                   config.listen.c_str(), config.port);
    }
    return 1;
  }
  std::fputs(service.banner().c_str(), stdout);
  std::fflush(stdout);
  if (open) open_browser(service.url());
  service.wait();
  return 0;
}
```
<!-- context:end -->

## Connections
- [[open_browser()]] - `calls` [EXTRACTED]
- [[servicemain.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_251