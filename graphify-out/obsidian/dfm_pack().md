---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L478"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# dfm_pack()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:478](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:478)

```cpp
// The answer of a check: the engine's own JSON, with the faces it names as the page numbers
// them and the state it was made on.
std::string dfm_pack(const Work& work) {
  const api::DfmReport& report = work.dfm->report();
  std::vector<std::uint32_t> patch;
  {
    const std::lock_guard<std::mutex> lock(work.model->mutex);
    for (const PatchId& p : api::faces_of(report)) patch.push_back(work.model->table.index(p));
  }
  Pack pack;
  pack.add<std::uint32_t>("patch", "u32", patch);
  JsonWriter answer;
  api::write_json(report, answer);
  return pack.take("{\"made_on\":" + std::to_string(work.made_on) + ",\"dfm\":" + answer.take() +
                   "}");
}
```
<!-- context:end -->

## Connections
- [[dot-add()_21]] - `calls` [INFERRED]
- [[dot-result()_3]] - `calls` [EXTRACTED]
- [[dot-take()_7]] - `calls` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Work]] - `references` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171