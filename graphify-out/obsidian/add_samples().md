---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 171"
location: "L151"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# add_samples()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:151](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:151)

```cpp
// The samples of a cut or a map.
void add_samples(Pack& pack, std::span<const eval::Sample> samples, Model& model) {
  std::vector<double> value;
  std::vector<float> bound;
  std::vector<std::uint32_t> patch;
  std::vector<std::uint8_t> status;
  {
    const std::lock_guard<std::mutex> lock(model.mutex);
    for (const eval::Sample& s : samples) {
      value.push_back(s.value);
      bound.push_back(up(s.error_bound));
      patch.push_back(model.table.index(s.patch));
      status.push_back(static_cast<std::uint8_t>(s.status));
    }
  }
  pack.add<double>("value", "f64", value);
  pack.add<float>("bound", "f32", bound);
  pack.add<std::uint32_t>("patch", "u32", patch);
  pack.add<std::uint8_t>("status", "u8", status);
}
```
<!-- context:end -->

## Connections
- [[dot-add()_16]] - `calls` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Pack]] - `references` [EXTRACTED]
- [[Sample_11]] - `references` [EXTRACTED]
- [[map_pack()]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[slice_pack()]] - `calls` [EXTRACTED]
- [[span_12]] - `references` [EXTRACTED]
- [[up()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_171