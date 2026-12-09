---
source_file: "apps/service/service.h"
type: "code"
community: "Community 150"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_150
---

# .start()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::start` · in [[service.h]] · [apps/service/service.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:55)

```cpp
  bool start();  // false: the port is taken. Answers come from threads of its own
```

Defined at [apps/service/service.cpp:814](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:814):

```cpp
bool Service::start() {
  Impl& s = *impl_;
  if (!listen_problem(s.config.listen).empty()) return false;  // never every address at once
  if (s.config.port == 0) {
    s.port = s.server.bind_to_any_port(s.address());
  } else if (s.server.bind_to_port(s.address(), s.config.port)) {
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
- [[listen_problem()]] - `calls` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[thread_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_150