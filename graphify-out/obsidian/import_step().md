---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 85"
location: "L40"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_85
---

# import_step()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:40)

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
- [[TEST()_21]] - `calls` [INFERRED]
- [[TEST()_17]] - `calls` [INFERRED]
- [[TEST()_2]] - `calls` [INFERRED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[load()]] - `calls` [INFERRED]
- [[loaded()]] - `calls` [INFERRED]
- [[scene_of()]] - `calls` [INFERRED]
- [[string_56]] - `references` [EXTRACTED]
- [[tower()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_85