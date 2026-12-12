---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L1268"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .routes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::routes` · in [[service.cpp]] · [apps/service/service.cpp:1268](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1268)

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
    // Every request is written down as it is registered: Service::requests().
    const auto note = [this](const char* method, std::string path) {
      for (std::size_t at = path.find("(\\d+)"); at != std::string::npos;
           at = path.find("(\\d+)")) {
        path.replace(at, 5, "ID");
      }
      listed.push_back(std::string(method) + " " + path);
    };
    const auto get = [&](const std::string& path, httplib::Server::Handler handler) {
      note("GET", path);
      server.Get(path, std::move(handler));
    };
    const auto post = [&](const std::string& path, httplib::Server::Handler handler) {
      note("POST", path);
      server.Post(path, std::move(handler));
    };
    const auto remove = [&](const std::string& path, httplib::Server::Handler handler) {
      note("DELETE", path);
      server.Delete(path, std::move(handler));
    };
    get(v1 + "info", json([this](const Request&) {
          const api::ApiVersion v = engine->version();
          return "{\"protocol\":1,\"engine\":\"" + std::to_string(v.major) + "." +
                 std::to_string(v.minor) + "." + std::to_string(v.patch) +
                 "\",\"surface_paths\":[\"mesh\",\"direct\",\"witnesses\"]}";
        }));
    get(v1 + "state", json([this](const Request&) { return state(); }));
    post(v1 + "models", json([this](const Request& q) { return open(q); }));
    remove(model, json([this](const Request& q) {
             close(find(models, q));
             return std::string("{}");
           }));
    get(model + "/view", json([this](const Request& q) { return view(*find(models, q)); }));
    get(model + "/patches",
        json([this](const Request& q) { return patches(*find(models, q), q); }));
    get(model + "/face", json([this](const Request& q) { return face(*find(models, q), q); }));
    get(model + "/record", json([this](const Request& q) { return record(*find(models, q), q); }));
    get(model + "/document", json([this](const Request& q) { return document(*find(models, q)); }));
    post(model + "/set", json([this](const Request& q) { return set(*find(models, q), q); }));
    post(model + "/edit", json([this](const Request& q) { return edit(*find(models, q), q); }));
    post(model + "/undo", json([this](const Request& q) { return undo(*find(models, q), true); }));
    post(model + "/redo", json([this](const Request& q) { return undo(*find(models, q), false); }));
    post(model + "/fingerprint",
```
*… 23 more lines: [apps/service/service.cpp:1267-1369](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1267)*
<!-- context:end -->

## Connections
- [[dot-Impl()_1]] - `calls` [EXTRACTED]
- [[dot-close()_2]] - `calls` [EXTRACTED]
- [[dot-curvature()]] - `calls` [EXTRACTED]
- [[dot-deviation()]] - `calls` [EXTRACTED]
- [[dot-dfm()_1]] - `calls` [EXTRACTED]
- [[dot-direct()]] - `calls` [EXTRACTED]
- [[dot-document()_1]] - `calls` [EXTRACTED]
- [[dot-drop()_2]] - `calls` [EXTRACTED]
- [[dot-edit()_2]] - `calls` [EXTRACTED]
- [[dot-face()_6]] - `calls` [EXTRACTED]
- [[dot-find()_8]] - `calls` [EXTRACTED]
- [[dot-fingerprint()]] - `calls` [EXTRACTED]
- [[dot-guard()]] - `calls` [EXTRACTED]
- [[dot-patches()_2]] - `calls` [EXTRACTED]
- [[dot-pick()]] - `calls` [EXTRACTED]
- [[dot-picture()_3]] - `calls` [EXTRACTED]
- [[dot-probe()_4]] - `calls` [EXTRACTED]
- [[dot-record()]] - `calls` [EXTRACTED]
- [[dot-result()_3]] - `calls` [EXTRACTED]
- [[dot-slice()]] - `calls` [EXTRACTED]
- [[dot-state()_2]] - `calls` [EXTRACTED]
- [[dot-surface()_6]] - `calls` [EXTRACTED]
- [[dot-undo()_3]] - `calls` [EXTRACTED]
- [[dot-view()_3]] - `calls` [EXTRACTED]
- [[dot-witnesses()_1]] - `calls` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[json_string()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_122