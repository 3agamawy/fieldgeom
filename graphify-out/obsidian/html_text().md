---
source_file: "apps/fg/cli.cpp"
type: "code"
community: "Community 280"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_280
---

# html_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli.cpp]] · [apps/fg/cli.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.cpp:54)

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
    } else if (c == '"') {
      out += "&quot;";
    } else {
      out += c;
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[cli.cpp]] - `contains` [EXTRACTED]
- [[index_page()]] - `calls` [EXTRACTED]
- [[string_70]] - `references` [EXTRACTED]
- [[string_view_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_280