---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 305"
location: "L374"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_305
---

# .guard()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::guard` · in [[service.cpp]] · [apps/service/service.cpp:374](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:374)

```cpp
  // True: the answer is ready.
  bool guard(const Request& q, Response& r) const {
    const std::string at = ":" + std::to_string(port);
    const std::string host = q.get_header_value("Host");
    const bool there = !config.listen.empty() && host == config.listen + at;  // --listen
    if (host != "127.0.0.1" + at && host != "localhost" + at && !there) return refuse(r);
    if (q.has_header("Origin") && q.get_header_value("Origin") != "http://" + host) {
      return refuse(r);
    }
    const std::string name = "fg_key_" + std::to_string(port);
    if (q.method == "GET" && q.path == "/" && q.has_param("key")) {
      if (!same(q.get_param_value("key"), key)) return refuse(r);
      r.set_header("Set-Cookie", name + "=" + key + "; Path=/; HttpOnly; SameSite=Strict");
      r.set_redirect("/", 303);
      return true;
    }
    const std::string header = q.get_header_value("X-FG-Key");
    const std::string cookies = q.get_header_value("Cookie");
    if (same(header, key) || same(cookie(cookies, name), key)) return false;
    return refuse(r);
  }
```
<!-- context:end -->

## Connections
- [[dot-refuse()]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[Response]] - `references` [EXTRACTED]
- [[cookie()]] - `calls` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[same()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_305