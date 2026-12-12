---
source_file: "apps/service/pack.h"
type: "code"
community: "Community 171"
location: "L35"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_171
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Pack::add` · in [[pack.h]] · [apps/service/pack.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/pack.h:35)

```cpp
  template <typename T>
  void add(std::string_view name, std::string_view type, std::span<const T> values) {
    arrays_.key(name).begin_object(true);
    arrays_.key("type").text(type);
    arrays_.key("offset").count(data_.size());
    arrays_.key("count").count(values.size());
    arrays_.end_object();
    if (!values.empty()) {
      data_.append(reinterpret_cast<const char*>(values.data()), values.size_bytes());
    }
    data_.resize((data_.size() + 7) / 8 * 8);
  }
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [INFERRED]
- [[Pack]] - `method` [EXTRACTED]
- [[add_samples()]] - `calls` [INFERRED]
- [[dfm_pack()]] - `calls` [INFERRED]
- [[direct_pack()]] - `calls` [INFERRED]
- [[map_pack()]] - `calls` [INFERRED]
- [[span_10]] - `references` [EXTRACTED]
- [[string_view_10]] - `references` [EXTRACTED]
- [[surface_pack()]] - `calls` [INFERRED]
- [[witness_pack()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_171