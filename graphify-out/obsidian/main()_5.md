---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 280"
location: "L584"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_280
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cpp]] · [bench/freeform_trial.cpp:584](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:584)

```cpp
int main(int argc, char** argv) {
  Settings settings;
  bool good = true;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--points" && i + 1 < argc) {
      settings.points = std::strtoull(argv[++i], nullptr, 10);
    } else if (arg == "--check" && i + 1 < argc) {
      settings.check = std::strtoull(argv[++i], nullptr, 10);
    } else {
      good = run(arg, settings) && good;
    }
  }
  return good ? 0 : 1;
}
```
<!-- context:end -->

## Connections
- [[freeform_trial.cpp]] - `contains` [EXTRACTED]
- [[run()_6]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_280