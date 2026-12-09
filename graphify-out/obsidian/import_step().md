---
source_file: "tests/brep_support.h"
type: "code"
community: "Diagnostics Counts"
location: "L41"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Diagnostics_Counts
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
- [[TEST()_31]] - `calls` [INFERRED]
- [[TEST()_19]] - `calls` [INFERRED]
- [[TEST()_30]] - `calls` [INFERRED]
- [[TEST()_14]] - `calls` [INFERRED]
- [[TEST()_7]] - `calls` [INFERRED]
- [[TEST()_21]] - `calls` [INFERRED]
- [[TEST_P()_1]] - `calls` [INFERRED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[bricks_of()]] - `calls` [INFERRED]
- [[load()_2]] - `calls` [INFERRED]
- [[loaded()_1]] - `calls` [INFERRED]
- [[make_case()]] - `calls` [INFERRED]
- [[model_of()]] - `calls` [INFERRED]
- [[scene_of()]] - `calls` [INFERRED]
- [[string_82]] - `references` [EXTRACTED]
- [[tower()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Diagnostics_Counts