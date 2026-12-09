---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 162"
location: "L638"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:638](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:638)

```cpp
int main(int argc, char** argv) {
  Settings settings;
  bool good = true;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    const auto number = [&] { return i + 1 < argc ? std::strtoull(argv[++i], nullptr, 10) : 0ULL; };
    if (arg == "--runs") {
      settings.runs = number();
    } else if (arg == "--raster") {
      settings.raster = std::max<std::size_t>(1, number());
    } else if (arg == "--points") {
      settings.points = std::max<std::size_t>(100'000, number());
    } else if (arg == "--check") {
      settings.check = std::max<std::size_t>(1, number());
    } else if (arg == "--entries") {
      settings.bricks.entries = static_cast<std::uint32_t>(number());
    } else if (arg == "--only-build") {
      settings.only_build = true;
    } else if (arg == "--reference") {
      settings.reference = std::max<std::size_t>(10, number());
    } else if (arg == "--threads") {
      settings.threads = std::max(1U, static_cast<unsigned>(number()));
    } else if (arg == "--near") {
      settings.near = true;
    } else if (arg == "--show-gaps") {
      settings.show_gaps = true;
    } else if (arg == "--margin") {
      settings.bricks.margin = i + 1 < argc ? std::strtod(argv[++i], nullptr) : 0.0;
    } else if (arg == "--worth") {
      settings.bricks.worth = i + 1 < argc ? std::strtod(argv[++i], nullptr) : 0.0;
    } else if (arg == "--deepest") {
      settings.bricks.deepest = static_cast<int>(number());
    } else {
      good = run(arg, settings) && good;
    }
    std::fflush(stdout);
  }
  return good ? 0 : 1;
}
```
<!-- context:end -->

## Connections
- [[run()_1]] - `calls` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162