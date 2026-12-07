---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 229"
location: "L68"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_229
---

# .evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:68](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:68)

```text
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
```
<!-- context:end -->

## Connections
- [[Answer]] - `references` [EXTRACTED]
- [[BrickTimes]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[span_10]] - `references` [EXTRACTED]
- [[string_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_229