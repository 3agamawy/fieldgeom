---
source_file: "apps/service/service.h"
type: "code"
community: "Community 122"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .banner()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::banner` · in [[service.h]] · [apps/service/service.h:100](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:100)

```cpp
  const std::string& key() const;  // what a request must carry, as X-FG-Key or in the cookie
  std::string url() const;         // for the browser, with the key
  std::string banner() const;      // what to print at the start: the link, and who sees what
```

Defined at [apps/service/service.cpp:1422](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1422):

```cpp
std::string Service::banner() const {
  std::string out = "The viewer runs at\n  " + url() + "\n";
  if (!impl_->config.listen.empty()) {
    out +=
        "Send this link to the others on the network. Everyone with the link sees every open "
        "file.\n";
  }
  return out + "Close this window to end it.\n";
}
```
<!-- context:end -->

## Connections
- [[dot-url()]] - `calls` [EXTRACTED]
- [[Service]] - `method` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122