---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 129"
location: "L77"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_129
---

# .SetUp()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:77](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:77)

```cpp
  void SetUp() override {
    fg::service::Config config;
    config.threads = 2;
    config.most_bytes = 4 << 20;
    configure(config);
    service_ = std::make_unique<fg::service::Service>(config);
    ASSERT_TRUE(service_->start());
    http_ = std::make_unique<httplib::Client>("127.0.0.1", service_->port());
    http_->set_default_headers({{"X-FG-Key", service_->key()}});
    http_->set_read_timeout(60);
  }
```
<!-- context:end -->

## Connections
- [[dot-configure()_2]] - `calls` [EXTRACTED]
- [[dot-key()_1]] - `calls` [INFERRED]
- [[dot-port()]] - `calls` [INFERRED]
- [[dot-start()]] - `calls` [INFERRED]
- [[ServiceTest]] - `method` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_129