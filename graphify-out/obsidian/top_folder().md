---
source_file: "tests/real_files_test.cpp"
type: "code"
community: "Community 156"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_156
---

# top_folder()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[real_files_test.cpp]] · [tests/real_files_test.cpp:46](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:46)

```cpp
std::string top_folder(const fs::path& path) {
  const fs::path relative = path.lexically_relative(FG_SAMPLES_DIR);
  return relative.has_parent_path() ? relative.begin()->string() : "(top)";
}
```
<!-- context:end -->

## Connections
- [[TEST()_7]] - `calls` [EXTRACTED]
- [[path_7]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `contains` [EXTRACTED]
- [[sample_files()]] - `calls` [EXTRACTED]
- [[string_30]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_156