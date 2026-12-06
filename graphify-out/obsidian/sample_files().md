---
source_file: "tests/real_files_test.cpp"
type: "code"
community: "Real Files Tests"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# sample_files()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[real_files_test.cpp]] · [tests/real_files_test.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:34)

```cpp
std::vector<fs::path> sample_files() {
  std::vector<fs::path> files;
  std::error_code ec;
  const fs::path root = FG_SAMPLES_DIR;
  if (!fs::is_directory(root, ec)) return files;
  for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
    if (!it->is_regular_file(ec)) continue;
    std::string ext = it->path().extension().string();
    for (char& c : ext) c = (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
    if (ext == ".stp" || ext == ".step" || ext == ".p21") files.push_back(it->path());
  }
  std::sort(files.begin(), files.end());
  return files;
}
```
<!-- context:end -->

## Connections
- [[TEST()_1]] - `calls` [EXTRACTED]
- [[path_2]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `contains` [EXTRACTED]
- [[vector_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests