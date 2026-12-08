---
source_file: "apps/fg/cli.cpp"
type: "code"
community: "Community 238"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# html_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli.cpp]] · [apps/fg/cli.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.cpp:49)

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
- [[string_43]] - `references` [EXTRACTED]
- [[string_view_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238