---
source_file: "apps/fg/view.cpp"
type: "code"
community: "Community 76"
location: "L161"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_76
---

# view_page()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view.cpp]] · [apps/fg/view.cpp:161](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.cpp:161)

```cpp
std::string view_page(const io::ImportResult& r, const io::ModelExtent& extent, ViewStats& stats,
                      const std::string& slices_json) {
  // The page is cut at its four marks first, so that nothing a file says can pose as a mark.
  const std::string_view page(reinterpret_cast<const char*>(kPage), sizeof kPage);
  const std::string_view marks[] = {"<!--FG_TITLE-->", "/*FG_REPORT*/", "/*FG_MODEL*/",
                                    "/*FG_SLICES*/"};
  const std::string fill[] = {html_text(io::base_name(r.file.name)), io::report_json(r, extent),
                              view_model_json(r, extent, stats), slices_json};
  std::string out;
  std::size_t from = 0;
  for (std::size_t i = 0; i < 4; ++i) {
    const std::size_t at = page.find(marks[i], from);
    if (at == std::string_view::npos) break;
    out.append(page, from, at - from);
    out += fill[i];
    from = at + marks[i].size();
  }
  out.append(page, from, page.size() - from);
  return out;
}
```
<!-- context:end -->

## Connections
- [[F18 the view page draws a distance only between four certified samples; elsewhere the slice is chequered, the legend counts those samples and the read-out calls the number a guess]] - `rationale_for` [INFERRED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[ModelExtent]] - `references` [EXTRACTED]
- [[Placeholders for the title, the report and the model that fg view fills in]] - `references` [INFERRED]
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - `rationale_for` [INFERRED]
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - `implements` [INFERRED]
- [[ViewStats]] - `references` [EXTRACTED]
- [[html_text()_1]] - `calls` [EXTRACTED]
- [[string_102]] - `references` [EXTRACTED]
- [[view()]] - `calls` [INFERRED]
- [[view.cpp]] - `contains` [EXTRACTED]
- [[view_model_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_76