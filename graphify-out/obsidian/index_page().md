---
source_file: "apps/fg/cli.cpp"
type: "code"
community: "Step 1 Commands and Report"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Step_1_Commands_and_Report
---

# index_page()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli.cpp]] · [apps/fg/cli.cpp:90](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/cli.cpp:90)

```cpp
std::string index_page(const std::vector<Viewed>& rows) {
  std::string h =
      "<!doctype html>\n<html lang=\"en\"><head><meta charset=\"utf-8\">"
      "<title>fieldgeom views</title>\n<style>"
      "body{background:#14171c;color:#dfe3ea;font:13px/1.5 \"Segoe UI\",system-ui,sans-serif;"
      "margin:24px}table{border-collapse:collapse}td,th{padding:4px 14px 4px 0;text-align:left;"
      "border-bottom:1px solid #2c323c;vertical-align:top}th{color:#8e97a6;font-weight:500}"
      "td.n{text-align:right}a{color:#6cb6ff}.loaded{color:#63d297}.partly{color:#f2c14e}"
      ".failed,.nosolid{color:#ff6b6b}.dim{color:#8e97a6}</style></head><body>\n"
      "<h1 style=\"font-size:18px\">Models read by fieldgeom</h1>\n"
      "<p class=\"dim\">One page per model: its edges in 3D and the inspection report. "
      "\"partly\" says what was left out.</p>\n<table>\n"
      "<tr><th>Model</th><th>Status</th><th>Parts</th><th>Solids</th><th>Faces</th>"
      "<th>not exact yet</th><th>Edges</th><th>on B-splines</th><th>not drawn</th>"
      "<th>Errors</th><th>Warnings</th><th>Left out, or why it failed</th></tr>\n";
  for (const Viewed& v : rows) {
    const std::string name = html_text(std::filesystem::path(v.file).filename().string());
    std::string css = v.status;  // the class that colours it: "no solid" is "nosolid"
    std::erase(css, ' ');
    h += "<tr><td>" +
         (v.page.empty() ? name : "<a href=\"" + html_text(v.page) + "\">" + name + "</a>") +
         "</td><td class=\"" + css + "\">" + v.status + "</td>";
    for (const std::uint64_t n : {v.parts, v.solids, v.faces, v.faces_not_exact, v.edges,
                                  v.spline_edges, v.not_drawn, v.errors, v.warnings}) {
      h += "<td class=\"n\">" + std::to_string(n) + "</td>";
    }
    h += "<td>" + html_text(v.note) + "</td></tr>\n";
  }
  h += "</table>\n</body></html>\n";
  return h;
}
```
<!-- context:end -->

## Connections
- [[U17 the view index calls a file without a solid no solid, not failed]] - `rationale_for` [INFERRED]
- [[Viewed]] - `references` [EXTRACTED]
- [[cli.cpp]] - `contains` [EXTRACTED]
- [[html_text()_1]] - `calls` [EXTRACTED]
- [[string_32]] - `references` [EXTRACTED]
- [[vector_40]] - `references` [EXTRACTED]
- [[view()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Step_1_Commands_and_Report