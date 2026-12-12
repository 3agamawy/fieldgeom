---
source_file: "apps/service/service.h"
type: "code"
community: "Community 122"
location: "L104"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# impl_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.h]] · [apps/service/service.h:104](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.h:104)

```cpp
  std::unique_ptr<Impl> impl_;
```

Defined at [apps/service/service.cpp:566](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:566):

```cpp
struct Service::Impl {
  explicit Impl(const Config& c) : config(c), key(new_key()) {
    api::EngineConfig e;
    e.threads = std::max(1U, c.threads);
    e.gpu = c.gpu;
    e.gpu_memory = c.gpu_memory;
    e.overlap_check = c.overlap_check;
    engine = api::Engine::create(e);
    routes();
  }

  // ------------------------------------------------------------------ who may ask
  static bool refuse(Response& r) {
    r.status = 403;
    r.set_header("Connection", "close");  // what else was sent is not read
    r.set_content("{\"error\":\"open the viewer with its start link\"}", "application/json");
    return true;
  }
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

  // ------------------------------------------------------------------ models and jobs
  template <typename T>
  std::shared_ptr<T> find(const std::map<std::uint64_t, std::shared_ptr<T>>& in, const Request& q) {
    const std::string text = q.matches[1];
    std::uint64_t id = 0;
    std::from_chars(text.data(), text.data() + text.size(), id);
    const std::lock_guard<std::mutex> lock(mutex);
    const auto it = in.find(id);
    if (it == in.end()) throw Refused(404, "there is no such model or job");
    return it->second;
  }

  std::string add(std::shared_ptr<Work> work) {
    const std::lock_guard<std::mutex> lock(mutex);
    if (models.find(work->model->id) == models.end()) throw Refused(404, "the model was closed");
    if (works.size() >= kMostJobs) throw Refused(429, "too many jobs are open");
    work->id = next++;
    const std::uint64_t id = work->id;
    works.emplace(id, std::move(work));
    return id_json(id);
  }

  std::string state() {
    const std::lock_guard<std::mutex> lock(mutex);
    JsonWriter w;
    const auto progress = [&](const api::Job& job) {
      const api::JobProgress p = job.progress();
      w.key("state").text(api::to_string(p.state));
      w.key("stage").text(p.stage);
      w.key("fraction").number(p.fraction);
      w.key("failure").text(p.state == api::JobState::Failed ? job.failure() : "");
      w.end_object();
    };
    w.begin_object();
    w.key("models").begin_array();
    for (const auto& [id, m] : models) {
      w.begin_object(true);
      w.key("id").count(id);
      w.key("name").text(m->name);
      w.key("bytes").count(m->bytes);
```
<!-- context:end -->

## Connections
- [[dot-Impl()_1]] - `method` [EXTRACTED]
- [[dot-add()_20]] - `method` [EXTRACTED]
- [[dot-address()]] - `method` [EXTRACTED]
- [[dot-begin()_1]] - `method` [EXTRACTED]
- [[dot-close()_2]] - `method` [EXTRACTED]
- [[dot-curvature()]] - `method` [EXTRACTED]
- [[dot-deviation()]] - `method` [EXTRACTED]
- [[dot-dfm()_1]] - `method` [EXTRACTED]
- [[dot-direct()]] - `method` [EXTRACTED]
- [[dot-document()_1]] - `method` [EXTRACTED]
- [[dot-drop()_2]] - `method` [EXTRACTED]
- [[dot-edit()_2]] - `method` [EXTRACTED]
- [[dot-face()_6]] - `method` [EXTRACTED]
- [[dot-find()_8]] - `method` [EXTRACTED]
- [[dot-fingerprint()]] - `method` [EXTRACTED]
- [[dot-guard()]] - `method` [EXTRACTED]
- [[dot-look()_2]] - `method` [EXTRACTED]
- [[dot-open()_2]] - `method` [EXTRACTED]
- [[dot-patches()_2]] - `method` [EXTRACTED]
- [[dot-pick()]] - `method` [EXTRACTED]
- [[dot-picture()_3]] - `method` [EXTRACTED]
- [[dot-probe()_4]] - `method` [EXTRACTED]
- [[dot-record()]] - `method` [EXTRACTED]
- [[dot-refuse()]] - `method` [EXTRACTED]
- [[dot-result()_3]] - `method` [EXTRACTED]
- [[dot-routes()]] - `method` [EXTRACTED]
- [[dot-set()_3]] - `method` [EXTRACTED]
- [[dot-slice()]] - `method` [EXTRACTED]
- [[dot-state()_2]] - `method` [EXTRACTED]
- [[dot-stepped()]] - `method` [EXTRACTED]
- [[dot-stop()_1]] - `method` [EXTRACTED]
- [[dot-surface()_6]] - `method` [EXTRACTED]
- [[dot-undo()_3]] - `method` [EXTRACTED]
- [[dot-view()_3]] - `method` [EXTRACTED]
- [[dot-witnesses()_1]] - `method` [EXTRACTED]
- [[Config]] - `references` [EXTRACTED]
- [[Engine_4]] - `references` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Server_1]] - `references` [EXTRACTED]
- [[Service]] - `defines` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[config_1]] - `defines` [EXTRACTED]
- [[engine_5]] - `defines` [EXTRACTED]
- [[key_1]] - `defines` [EXTRACTED]
- [[listed]] - `defines` [EXTRACTED]
- [[map_1]] - `references` [EXTRACTED]
- [[models]] - `defines` [EXTRACTED]
- [[mutex_11]] - `defines` [EXTRACTED]
- [[mutex_3]] - `references` [EXTRACTED]
- [[next]] - `defines` [EXTRACTED]
- [[port]] - `defines` [EXTRACTED]
- [[server]] - `defines` [EXTRACTED]
- [[service.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[string_8]] - `references` [EXTRACTED]
- [[thread_3]] - `defines` [EXTRACTED]
- [[thread]] - `references` [EXTRACTED]
- [[uint64_t_6]] - `references` [EXTRACTED]
- [[unique_ptr_4]] - `references` [EXTRACTED]
- [[vector_111]] - `references` [EXTRACTED]
- [[works]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122