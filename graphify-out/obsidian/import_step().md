---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 75"
location: "L41"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_75
---

# import_step()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:41)

```cpp
inline fg::io::ImportResult import_step(const std::string& name) {
  std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/step/" + name, std::ios::binary);
  std::ostringstream text;
  text << in.rdbuf();
  return fg::step::read(text.str(), name, fg::null_job_context());
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST()_48]] - `calls` [INFERRED]
- [[TEST()_29]] - `calls` [INFERRED]
- [[TEST()_11]] - `calls` [INFERRED]
- [[TEST()_8]] - `calls` [INFERRED]
- [[TEST()_31]] - `calls` [INFERRED]
- [[TEST()_12]] - `calls` [INFERRED]
- [[TEST()_36]] - `calls` [INFERRED]
- [[TEST_P()_2]] - `calls` [INFERRED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[bricks_of()_1]] - `calls` [INFERRED]
- [[load()_2]] - `calls` [INFERRED]
- [[loaded()_4]] - `calls` [INFERRED]
- [[make_case()]] - `calls` [INFERRED]
- [[model_of()]] - `calls` [INFERRED]
- [[model_of()_1]] - `calls` [INFERRED]
- [[scene_of()]] - `calls` [INFERRED]
- [[string_132]] - `references` [EXTRACTED]
- [[tower()]] - `calls` [INFERRED]
- [[two_boxes()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_75