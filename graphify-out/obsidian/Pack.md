---
source_file: "apps/service/pack.h"
type: "code"
community: "Community 171"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# Pack

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Pack` · in [[pack.h]] · [apps/service/pack.h:32](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/pack.h:32)

```cpp
class Pack {
 public:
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

  Pack() { arrays_.begin_object(); }

 private:
  JsonWriter arrays_;
  std::string data_;
};
```
<!-- context:end -->

## Connections
- [[dot-Pack()]] - `method` [EXTRACTED]
- [[dot-add()_16]] - `method` [EXTRACTED]
- [[dot-take()_5]] - `method` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[add_samples()]] - `references` [EXTRACTED]
- [[arrays_]] - `defines` [EXTRACTED]
- [[data_]] - `defines` [EXTRACTED]
- [[pack.h]] - `contains` [EXTRACTED]
- [[string_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171