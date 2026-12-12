---
source_file: "apps/service/service.h"
type: "code"
community: "Community 38"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_38
---

# Service

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service` · in [[service.h]] · [apps/service/service.h:84](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:84)

```cpp
class Service {
 public:
  explicit Service(const Config& config);
  ~Service();  // stops
  Service(const Service&) = delete;
  Service& operator=(const Service&) = delete;

  bool start();  // false: the port is taken. Answers come from threads of its own
  void wait();   // until somebody calls stop()
  void stop();

  int port() const;
  // Every request the service answers, as "METHOD path" with ID for a number.
  const std::vector<std::string>& requests() const;
  const std::string& key() const;  // what a request must carry, as X-FG-Key or in the cookie
  std::string url() const;         // for the browser, with the key
  std::string banner() const;      // what to print at the start: the link, and who sees what

 private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
};
```
<!-- context:end -->

## Connections
- [[dot-Service()]] - `method` [EXTRACTED]
- [[dot-banner()]] - `method` [EXTRACTED]
- [[dot-key()_1]] - `method` [EXTRACTED]
- [[dot-operator=()_7]] - `method` [EXTRACTED]
- [[dot-port()]] - `method` [EXTRACTED]
- [[dot-requests()]] - `method` [EXTRACTED]
- [[dot-start()]] - `method` [EXTRACTED]
- [[dot-stop()]] - `method` [EXTRACTED]
- [[dot-url()]] - `method` [EXTRACTED]
- [[dot-wait()_1]] - `method` [EXTRACTED]
- [[Impl_2]] - `references` [EXTRACTED]
- [[ServiceTest]] - `references` [EXTRACTED]
- [[impl_]] - `defines` [EXTRACTED]
- [[service.h]] - `contains` [EXTRACTED]
- [[unique_ptr_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_38