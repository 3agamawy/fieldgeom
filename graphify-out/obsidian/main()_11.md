---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 398"
location: "L690"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_398
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:690](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:690)

```cpp
int main(int argc, char** argv) {
  const unsigned all = std::max(1U, std::thread::hardware_concurrency());
  api::EngineConfig config;
  config.threads = std::min(4U, all > 4 ? all - 4 : 1U);
  config.gpu = true;
  Bench b;
  std::string spring_file;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--threads" && i + 1 < argc) {
      config.threads = static_cast<unsigned>(std::max(1, std::atoi(argv[++i])));
    } else if (arg == "--no-gpu") {
      config.gpu = false;
    } else if (arg == "--rows" && i + 1 < argc) {
      b.rows = static_cast<std::uint32_t>(std::clamp(std::atoi(argv[++i]), 12, 720));
    } else if (arg == "--spring" && i + 1 < argc) {
      spring_file = argv[++i];
    } else if (arg == "--no-plate") {
      b.with_plate = false;
    } else {
      std::fputs(
          "fg_surface_paths [--threads n] [--no-gpu] [--rows n] [--no-plate] [--spring <file>]\n",
          stderr);
      return 1;
    }
  }
  b.threads = config.threads;
  b.engine = api::Engine::create(config);
  std::printf("fg_surface_paths: %u threads, GPU %s, pictures of %u x %u\n", config.threads,
              config.gpu ? "asked for" : "not asked for", b.rows * 4 / 3, b.rows);
  if (b.with_plate) plate(b);
  if (!spring_file.empty()) spring(b, spring_file);
  return b.failed ? 1 : 0;
}
```
<!-- context:end -->

## Connections
- [[plate()_1]] - `calls` [EXTRACTED]
- [[spring()]] - `calls` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_398