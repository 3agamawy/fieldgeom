---
source_file: "apps/fg/view.cpp"
type: "code"
community: "View Page Builder"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# html_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view.cpp]] · [apps/fg/view.cpp:20](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.cpp:20)

```cpp
std::string html_text(std::string_view s) {
  std::string out;
  for (const char c : s) {
    if (c == '&') {
      out += "&amp;";
    } else if (c == '<') {
      out += "&lt;";
    } else if (c == '>') {
      out += "&gt;";
    } else {
      out += c;
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[string_16]] - `references` [EXTRACTED]
- [[string_view_11]] - `references` [EXTRACTED]
- [[view.cpp]] - `contains` [EXTRACTED]
- [[view_page()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder