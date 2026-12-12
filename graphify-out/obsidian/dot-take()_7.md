---
source_file: "apps/service/pack.h"
type: "code"
community: "Community 171"
location: "L48"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_171
---

# .take()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Pack::take` · in [[pack.h]] · [apps/service/pack.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/pack.h:48)

```cpp
  // `meta` is a JSON value. The pack is empty afterwards.
  std::string take(std::string_view meta) {
    arrays_.end_object();
    std::string header = "{\"meta\":" + std::string(meta) + ",\"arrays\":" + arrays_.take() + "}";
    header.resize((header.size() + 7) / 8 * 8, ' ');
    const auto length = static_cast<std::uint32_t>(header.size());
    std::string out = "FGB1";
    out.append(reinterpret_cast<const char*>(&length), 4);
    out += header;
    out += data_;
    data_.clear();
    arrays_.begin_object();
    return out;
  }
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [INFERRED]
- [[Pack]] - `method` [EXTRACTED]
- [[dfm_pack()]] - `calls` [INFERRED]
- [[direct_pack()]] - `calls` [INFERRED]
- [[map_pack()]] - `calls` [INFERRED]
- [[slice_pack()]] - `calls` [INFERRED]
- [[string_37]] - `references` [EXTRACTED]
- [[string_view_10]] - `references` [EXTRACTED]
- [[surface_pack()]] - `calls` [INFERRED]
- [[witness_pack()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_171