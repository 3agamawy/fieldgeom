---
source_file: "bench/formula_gaps.cpp"
type: "code"
community: "Community 350"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_350
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_gaps.cpp]] · [bench/formula_gaps.cpp:122](vscode://file/C:/Users/3agamawy/fieldgeom/bench/formula_gaps.cpp:122)

```cpp
int main(int argc, char** argv) {
  std::size_t count = 20000;
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--points") == 0 && i + 1 < argc) {
      count = static_cast<std::size_t>(std::atoll(argv[++i]));
    } else {
      look(argv[i], count);
    }
  }
  return 0;
}
```
<!-- context:end -->

## Connections
- [[formula_gaps.cpp]] - `contains` [EXTRACTED]
- [[look()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_350