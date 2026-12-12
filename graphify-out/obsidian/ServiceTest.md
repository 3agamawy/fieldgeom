---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# ServiceTest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:85](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:85)

```cpp
class ServiceTest : public ::testing::Test {
 protected:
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

  virtual void configure(fg::service::Config&) {}

  std::string post(const std::string& path, const std::string& body, int expect = 200) {
    const auto r = http_->Post("/api/v1" + path, body, "application/octet-stream");
    EXPECT_TRUE(r) << path;
    if (!r) return "null";
    EXPECT_EQ(r->status, expect) << path << " " << r->body;
    return r->body;
  }
  std::string get(const std::string& path, int expect = 200) {
    const auto r = http_->Get("/api/v1" + path);
    EXPECT_TRUE(r) << path;
    if (!r) return "null";
    EXPECT_EQ(r->status, expect) << path << " " << r->body.substr(0, 300);
    return r->body;
  }
  void drop(const std::string& path, int expect = 200) {
    const auto r = http_->Delete("/api/v1" + path);
    ASSERT_TRUE(r);
    EXPECT_EQ(r->status, expect) << path;
  }
  static std::string id_of(const std::string& answer) {
    const JsonValue v = parse(answer);
    const JsonValue* id = v.get("id");
    return id == nullptr ? "0" : std::to_string(id->count);
  }
  // Waits for a model ("models") or a job ("jobs") and says how it ended.
  std::string ended(const char* list, const std::string& id) {
    for (int i = 0; i < 3000; ++i) {
      const JsonValue state = parse(get("/state"));
      bool there = false;
      for (const JsonValue& x : state.get(list)->items) {
        if (std::to_string(x.get("id")->count) != id) continue;
        there = true;
        const std::string s = x.get("state")->text;
        if (s != "queued" && s != "running") return s;
      }
      if (!there) return "gone";
      std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    return "still running";
  }
  std::string load(const std::string& name) {
    const std::string id = id_of(post("/models?name=" + name, step(name)));
    EXPECT_EQ(ended("models", id), "succeeded") << name;
    return id;
  }
  Unpacked result(const std::string& job) {
    EXPECT_EQ(ended("jobs", job), "succeeded");
    return unpack(get("/jobs/" + job + "/result"));
  }

  std::unique_ptr<fg::service::Service> service_;
  std::unique_ptr<httplib::Client> http_;
};
```
<!-- context:end -->

## Connections
- [[dot-SetUp()]] - `method` [EXTRACTED]
- [[dot-configure()_2]] - `method` [EXTRACTED]
- [[dot-drop()]] - `method` [EXTRACTED]
- [[dot-ended()]] - `method` [EXTRACTED]
- [[dot-get()_6]] - `method` [EXTRACTED]
- [[dot-id_of()]] - `method` [EXTRACTED]
- [[dot-load()_2]] - `method` [EXTRACTED]
- [[dot-post()]] - `method` [EXTRACTED]
- [[dot-result()_2]] - `method` [EXTRACTED]
- [[Client]] - `references` [EXTRACTED]
- [[Service]] - `references` [EXTRACTED]
- [[ServiceCardTest]] - `inherits` [EXTRACTED]
- [[ServiceDocumentTest]] - `inherits` [EXTRACTED]
- [[ServiceFreeformCheckTest]] - `inherits` [EXTRACTED]
- [[TEST_F()]] - `references` [EXTRACTED]
- [[http_]] - `defines` [EXTRACTED]
- [[service_]] - `defines` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[testingTest]] - `inherits` [EXTRACTED]
- [[unique_ptr_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43