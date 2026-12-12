---
source_file: "apps/service/main.cpp"
type: "code"
community: "Community 184"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# open_browser()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[servicemain.cpp]] · [apps/service/main.cpp:37](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/main.cpp:37)

```cpp
void open_browser(const std::string& url) {
#ifdef _WIN32
  ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else
  (void)url;  // the link is on the screen
#endif
}
```
<!-- context:end -->

## Connections
- [[main()_3]] - `calls` [EXTRACTED]
- [[servicemain.cpp]] - `contains` [EXTRACTED]
- [[string_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184