---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L548"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:548](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:548)

```cpp
int main(int argc, char** argv) {
  std::size_t runs = 2000;
  double seconds = 0.0;
  std::vector<std::string> files;
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--runs") == 0 && i + 1 < argc) {
      runs = std::max<std::size_t>(1, std::strtoul(argv[++i], nullptr, 10));
    } else if (std::strcmp(argv[i], "--gpu") == 0 && i + 1 < argc) {
      seconds = std::strtod(argv[++i], nullptr);
    } else {
      files.emplace_back(argv[i]);
    }
  }
  std::string why;
  const auto engine = fg::gpu::BrickEngine::empty(why);
  if (engine == nullptr || files.empty()) {
    std::printf("%s\n", engine == nullptr ? why.c_str() : "which designs?");
    return 2;
  }
  const unsigned threads = std::min(8U, std::max(1U, std::thread::hardware_concurrency()));
  if (seconds > 0.0) {
    return compare(files, runs, seconds, *engine, threads);
  }
  std::printf("%s\n", engine->device().c_str());
  bool good = true;
  for (const std::string& f : files) {
    good = check(f, runs, *engine, threads) && good;
  }
  return good ? 0 : 1;
}
```
<!-- context:end -->

## Connections
- [[check()_4]] - `calls` [EXTRACTED]
- [[compare()_2]] - `calls` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69