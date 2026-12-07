---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# Engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:36](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:36)

```text
class Engine final : public BrickEngine {
 public:
  ~Engine() override {
    for (void* p : {static_cast<void*>(grid_), static_cast<void*>(nodes_),
                    static_cast<void*>(cells_), static_cast<void*>(words_),
                    static_cast<void*>(points_), static_cast<void*>(answers_)}) {
      cudaFree(p);
    }
  }

  bool load(const brep::Bricks& b, std::string& why) {
    Check check;
    cudaDeviceProp device{};
    check(cudaGetDeviceProperties(&device, 0));
    name_ = device.name;
    copy(check, grid_, b.grid);
    copy(check, nodes_, b.nodes);
    copy(check, cells_, b.cells);
    copy(check, words_, b.words);
    check(cudaMalloc(&points_, kBatch * sizeof(Vec3)));
    check(cudaMalloc(&answers_, kBatch * sizeof(Answer)));
    view_ = b.view();
    view_.grid = grid_;
    view_.nodes = nodes_;
    view_.cells = cells_;
    view_.words = words_;
    why = check.ok() ? "" : cudaGetErrorString(check.first);
    return check.ok();
  }

  std::string device() const override { return name_; }

  bool evaluate(std::span<const Vec3> points, std::span<Answer> out, BrickTimes& times,
                std::string& why) override {
    using Clock = std::chrono::steady_clock;
    const auto since = [](Clock::time_point from) {
      return std::chrono::duration<double>(Clock::now() - from).count();
    };
    const Clock::time_point start = Clock::now();
    Check check;
    times = {};
    const std::size_t n = std::min(points.size(), out.size());
    for (std::size_t at = 0; at < n && check.ok(); at += kBatch) {
      const std::size_t count = std::min(kBatch, n - at);
      check(cudaMemcpy(points_, points.data() + at, count * sizeof(Vec3), cudaMemcpyHostToDevice));
      check(cudaDeviceSynchronize());
      const Clock::time_point kernel = Clock::now();
      run<<<static_cast<unsigned>((count + 255) / 256), 256>>>(
          view_, reinterpret_cast<const double*>(points_), answers_, static_cast<unsigned>(count));
      check(cudaGetLastError());
      check(cudaDeviceSynchronize());
      times.kernel += since(kernel);
      check(cudaMemcpy(out.data() + at, answers_, count * sizeof(Answer), cudaMemcpyDeviceToHost));
    }
    times.total = since(start);
    why = check.ok() ? "" : cudaGetErrorString(check.first);
    return check.ok();
  }

 private:
  static constexpr std::size_t kBatch = std::size_t{1} << 22;

  template <class T>
  static void copy(Check& check, T*& to, const std::vector<T>& from) {
    const std::size_t bytes = std::max<std::size_t>(1, from.size()) * sizeof(T);
    check(cudaMalloc(&to, bytes));
    if (check.ok() && !from.empty()) {
      check(cudaMemcpy(to, from.data(), from.size() * sizeof(T), cudaMemcpyHostToDevice));
    }
  }

  std::string name_;
  View view_{};
  std::uint32_t* grid_ = nullptr;
  std::uint32_t* nodes_ = nullptr;
  Cell* cells_ = nullptr;
  float* words_ = nullptr;
  Vec3* points_ = nullptr;
  Answer* answers_ = nullptr;
};
```
<!-- context:end -->

## Connections
- [[dot-copy()]] - `method` [EXTRACTED]
- [[dot-device()_1]] - `method` [EXTRACTED]
- [[dot-evaluate()_2]] - `method` [EXTRACTED]
- [[dot-load()_1]] - `method` [EXTRACTED]
- [[dot-~Engine()]] - `method` [EXTRACTED]
- [[Answer]] - `references` [EXTRACTED]
- [[BrickEngine]] - `inherits` [EXTRACTED]
- [[Cell_4]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[answers_]] - `defines` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[cells_]] - `defines` [EXTRACTED]
- [[grid_]] - `defines` [EXTRACTED]
- [[kBatch]] - `defines` [EXTRACTED]
- [[name_]] - `defines` [EXTRACTED]
- [[nodes_]] - `defines` [EXTRACTED]
- [[points_]] - `defines` [EXTRACTED]
- [[size_t_19]] - `references` [EXTRACTED]
- [[string_36]] - `references` [EXTRACTED]
- [[uint32_t_22]] - `references` [EXTRACTED]
- [[view_]] - `defines` [EXTRACTED]
- [[words_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190