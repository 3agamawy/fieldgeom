---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L781"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# ServiceDocumentTest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:781](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:781)

```cpp
class ServiceDocumentTest : public ServiceTest {
 protected:
  static std::string shape_path(const std::string& name) {
    return std::string(FG_TEST_DATA_DIR) + "/shape/" + name;
  }
  static std::string step_path(const std::string& name) {
    return std::string(FG_TEST_DATA_DIR) + "/step/" + name;
  }
  std::string load_text(const std::string& name, const std::string& text) {
    const std::string id = id_of(post("/models?name=" + name, text));
    EXPECT_EQ(ended("models", id), "succeeded") << name;
    return id;
  }
  std::string load_shape(const std::string& name) {
    return load_text(name, slurp(shape_path(name)));
  }
  // A model or a job as the state lists it.
  JsonValue listed(const char* list, const std::string& id) {
    const JsonValue state = parse(get("/state"));
    for (const JsonValue& x : state.get(list)->items) {
      if (std::to_string(x.get("id")->count) == id) return x;
    }
    ADD_FAILURE() << list << " " << id << " is not listed";
    return {};
  }
  std::uint64_t change(const std::string& model) {
    return listed("models", model).get("change")->count;
  }
  // The service's answers at these points.
  std::vector<JsonValue> probe(const std::string& model, const std::vector<Vec3>& points) {
    fg::JsonWriter w;
    w.begin_object().key("points").begin_array();
    for (const Vec3& p : points) w.begin_array(true).exact(p.x).exact(p.y).exact(p.z).end_array();
    w.end_array().end_object();
    return parse(post("/models/" + model + "/probe", w.take())).get("points")->items;
  }
  static bool same(const JsonValue& got, const fg::eval::Sample& s) {
    return bits(number(*got.get("value"))) == bits(s.value) &&
           bits(number(*got.get("error_bound"))) == bits(s.error_bound) &&
           got.get("status")->text == fg::eval::to_string(s.status);
  }
  static std::vector<Vec3> scattered(const fg::Box3& box, int count, std::uint64_t seed) {
    std::mt19937_64 rng(seed);
    std::uniform_real_distribution<double> u(-0.1, 1.1);
    const Vec3 size = box.hi - box.lo;
    std::vector<Vec3> out;
    for (int i = 0; i < count; ++i) {
      out.push_back(box.lo + Vec3{u(rng) * size.x, u(rng) * size.y, u(rng) * size.z});
    }
    return out;
  }
  // The index of the round feature of this kind at (x, y) in the document's list.
  static const JsonValue* round_at(const JsonValue& document, const char* kind, double x,
                                   double y) {
    for (const JsonValue& f : document.get("features")->get("round")->get("features")->items) {
      const std::vector<JsonValue>& from = f.get("from")->items;
      if (f.get("kind")->text == kind && std::abs(from[0].number - x) < 1e-9 &&
          std::abs(from[1].number - y) < 1e-9) {
        return &f;
      }
    }
    return nullptr;
  }
  std::string edit(const std::string& model, const JsonValue& feature, const std::string& what,
                   int expect = 200) {
    return post("/models/" + model + "/edit",
                "{\"solid\":" + std::to_string(feature.get("solid")->count) +
                    ",\"index\":" + std::to_string(feature.get("index")->count) + "," + what + "}",
                expect);
  }
};
```
<!-- context:end -->

## Connections
- [[dot-change()]] - `method` [EXTRACTED]
- [[dot-edit()_1]] - `method` [EXTRACTED]
- [[dot-listed()]] - `method` [EXTRACTED]
- [[dot-load_shape()]] - `method` [EXTRACTED]
- [[dot-load_text()]] - `method` [EXTRACTED]
- [[dot-probe()_3]] - `method` [EXTRACTED]
- [[dot-round_at()]] - `method` [EXTRACTED]
- [[dot-same()_1]] - `method` [EXTRACTED]
- [[dot-scattered()]] - `method` [EXTRACTED]
- [[dot-shape_path()]] - `method` [EXTRACTED]
- [[dot-step_path()]] - `method` [EXTRACTED]
- [[ServiceTest]] - `inherits` [EXTRACTED]
- [[TEST_F()]] - `references` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43