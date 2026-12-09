---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L715"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .routes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::routes` · in [[service.cpp]] · [apps/service/service.cpp:715](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:715)

```cpp
  // ------------------------------------------------------------------ the table of requests
  void routes() {
    server.set_payload_max_length(config.most_bytes);
    server.new_task_queue = [] { return new httplib::ThreadPool(8); };
    server.set_default_headers(
        {{"Content-Security-Policy",
          "default-src 'none'; script-src 'self'; style-src 'self'; img-src 'self' data: blob:; "
          "connect-src 'self'; base-uri 'none'; form-action 'none'; frame-ancestors 'none'"},
         {"X-Content-Type-Options", "nosniff"},
         {"Referrer-Policy", "no-referrer"},
         {"Cache-Control", "no-store"}});
    server.set_pre_routing_handler([this](const Request& q, Response& r) {
      return guard(q, r) ? httplib::Server::HandlerResponse::Handled
                         : httplib::Server::HandlerResponse::Unhandled;
    });
    server.set_exception_handler([](const Request&, Response& r, std::exception_ptr e) {
      std::string why = "unknown";
      r.status = 500;
      try {
        std::rethrow_exception(e);
      } catch (const Refused& x) {
        r.status = x.status;
        why = x.what();
      } catch (const std::exception& x) {
        why = x.what();
      } catch (...) {
        why = "something that is not an error was thrown";
      }
      r.set_content("{\"error\":" + json_string(why) + "}", "application/json");
    });
    const auto json = [](auto answer) {
      return
          [answer](const Request& q, Response& r) { r.set_content(answer(q), "application/json"); };
    };
    const std::string v1 = "/api/v1/";
    const std::string model = v1 + "models/(\\d+)";
    const std::string job = v1 + "jobs/(\\d+)";
    server.Get(v1 + "info", json([this](const Request&) {
                 const api::ApiVersion v = engine->version();
                 return "{\"protocol\":1,\"engine\":\"" + std::to_string(v.major) + "." +
                        std::to_string(v.minor) + "." + std::to_string(v.patch) + "\"}";
               }));
    server.Get(v1 + "state", json([this](const Request&) { return state(); }));
    server.Post(v1 + "models", json([this](const Request& q) { return open(q); }));
    server.Delete(model, json([this](const Request& q) {
                    close(find(models, q));
                    return std::string("{}");
                  }));
    server.Get(model + "/view", json([this](const Request& q) { return view(*find(models, q)); }));
    server.Get(model + "/patches",
               json([this](const Request& q) { return patches(*find(models, q), q); }));
    server.Get(model + "/face",
               json([this](const Request& q) { return face(*find(models, q), q); }));
    server.Post(model + "/probe",
                json([this](const Request& q) { return probe(*find(models, q), q); }));
    server.Post(model + "/pick",
                json([this](const Request& q) { return pick(*find(models, q), q); }));
    server.Post(model + "/surface",
                json([this](const Request& q) { return surface(find(models, q), q); }));
    server.Post(model + "/slice",
                json([this](const Request& q) { return slice(find(models, q), q); }));
    server.Post(model + "/deviation",
                json([this](const Request& q) { return deviation(find(models, q), q); }));
    server.Get(job + "/result", [this](const Request& q, Response& r) {
      r.set_content(result(*find(works, q)), "application/octet-stream");
    });
    server.Get(job + "/picture", [this](const Request& q, Response& r) {
      r.set_content(picture(*find(works, q)), "application/octet-stream");
    });
    server.Delete(job, json([this](const Request& q) { return drop(find(works, q)); }));
    if (!config.web.empty()) server.set_mount_point("/", config.web);
  }
```
<!-- context:end -->

## Connections
- [[dot-Impl()_1]] - `calls` [EXTRACTED]
- [[dot-close()_1]] - `calls` [EXTRACTED]
- [[dot-deviation()]] - `calls` [EXTRACTED]
- [[dot-drop()_1]] - `calls` [EXTRACTED]
- [[dot-face()_5]] - `calls` [EXTRACTED]
- [[dot-find()_8]] - `calls` [EXTRACTED]
- [[dot-guard()]] - `calls` [EXTRACTED]
- [[dot-patches()_2]] - `calls` [EXTRACTED]
- [[dot-pick()]] - `calls` [EXTRACTED]
- [[dot-picture()_2]] - `calls` [EXTRACTED]
- [[dot-probe()_3]] - `calls` [EXTRACTED]
- [[dot-result()_3]] - `calls` [EXTRACTED]
- [[dot-slice()]] - `calls` [EXTRACTED]
- [[dot-state()]] - `calls` [EXTRACTED]
- [[dot-surface()_6]] - `calls` [EXTRACTED]
- [[dot-view()_2]] - `calls` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[json_string()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_122