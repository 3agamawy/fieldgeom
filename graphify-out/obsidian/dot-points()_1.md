---
source_file: "tests/dfm_test.cpp"
type: "code"
community: "Community 457"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_457
---

# .points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm_test.cpp]] · [tests/dfm_test.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/tests/dfm_test.cpp:32)

```cpp
  std::vector<fg::view::Witness> points(double spacing) const {
    fg::view::WitnessOptions how;
    how.pieces = false;  // places to measure at, as the checks ask for them
    how.spacing = spacing;
    fg::view::WitnessCache cache =
        fg::view::witnesses(*program, *evaluator, how, fg::null_job_context());
    EXPECT_TRUE(cache.note.empty()) << cache.note;
    return std::move(cache.points);
  }
```
<!-- context:end -->

## Connections
- [[Part_4]] - `method` [EXTRACTED]
- [[Witness_6]] - `references` [EXTRACTED]
- [[vector_125]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_457