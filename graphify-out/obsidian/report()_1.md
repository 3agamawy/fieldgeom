---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 173"
location: "L168"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:168](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:168)

```cpp
void report(const char* what, const Held& h) {
  std::cout << "[ measured ] " << what << ": " << h.points << " points, " << h.outside_bound
            << " outside the stated bound, " << h.against_design
            << " against the same part as a design, " << h.certified
            << " certified (the farthest from the "
            << "truth by " << h.worst_certified << " mm), " << h.certified_wrong
            << " certified and wrong, " << h.bound_only << " with a bound only, " << h.unknown
            << " unknown\n";
}
```
<!-- context:end -->

## Connections
- [[Held]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173