---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 77"
location: "L40"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_77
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
- [[TEST()_6]] - `calls` [INFERRED]
- [[TEST()_15]] - `calls` [INFERRED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[load()]] - `calls` [INFERRED]
- [[loaded()]] - `calls` [INFERRED]
- [[string_33]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_77