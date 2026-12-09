---
source_file: "apps/service/service.h"
type: "code"
community: "Community 262"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_262
---

# .start()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::start` · in [[service.h]] · [apps/service/service.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:48)

```cpp
  bool start();  // false: the port is taken. Answers come from threads of its own
```

Defined at [apps/service/service.cpp:704](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:704):

```cpp
bool Service::start() {
  Impl& s = *impl_;
  if (s.config.port == 0) {
    s.port = s.server.bind_to_any_port("127.0.0.1");
  } else if (s.server.bind_to_port("127.0.0.1", s.config.port)) {
    s.port = s.config.port;
  }
  if (s.port <= 0) return false;
  s.thread = std::thread([&s] { s.server.listen_after_bind(); });
  s.server.wait_until_ready();
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-SetUp()]] - `calls` [INFERRED]
- [[Service]] - `method` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[thread_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_262