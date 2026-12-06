---
source_file: "tests/real_files_test.cpp"
type: "code"
community: "Community 156"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_156
---

# sample_files()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[real_files_test.cpp]] · [tests/real_files_test.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/tests/real_files_test.cpp:47)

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
  if (fg::test::full_tier()) return files;
  std::map<std::string, std::vector<fs::path>> folders;
  for (const fs::path& path : files) folders[top_folder(path)].push_back(path);
  files.clear();
  for (const auto& [name, all] : folders) {
    const std::size_t n = all.size();
    for (std::size_t k = 0; k < std::min(n, kQuickFiles); ++k) {
      files.push_back(all[n <= kQuickFiles ? k : k * n / kQuickFiles]);
    }
  }
  std::sort(files.begin(), files.end());
  return files;
}
```
<!-- context:end -->

## Connections
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[path_6]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `contains` [EXTRACTED]
- [[top_folder()]] - `calls` [EXTRACTED]
- [[vector_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_156