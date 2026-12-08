---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 74"
location: "L29"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_74
---

# full_tier()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:29](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:29)

```cpp
// The tests run a quick version by default. FG_TEST_TIER=full runs the counts the pass criteria
// name (docs/specs/P2.md, section 8).
inline bool full_tier() {
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4996)  // getenv: read here only, never written
#endif
  const char* tier = std::getenv("FG_TEST_TIER");
#ifdef _MSC_VER
#pragma warning(pop)
#endif
  return tier != nullptr && std::string(tier) == "full";
}
```
<!-- context:end -->

## Connections
- [[TEST()_27]] - `calls` [INFERRED]
- [[TEST()_4]] - `calls` [INFERRED]
- [[TEST()_17]] - `calls` [INFERRED]
- [[TEST()_14]] - `calls` [INFERRED]
- [[TEST()_26]] - `calls` [INFERRED]
- [[TEST()_28]] - `calls` [INFERRED]
- [[TEST()_15]] - `calls` [INFERRED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[expect_honest()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_74