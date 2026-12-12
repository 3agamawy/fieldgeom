---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 286"
location: "L411"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_286
---

# search()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[freeform_trial.cu]] · [bench/freeform_trial.cu:411](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu:411)

```text
bool search(const Part& part, const std::vector<Query>& points, std::vector<Answer>& out,
            double& kernel, double& total, std::string& why) {
  Memory memory;
  View v{};
  std::copy(part.centre, part.centre + 3, v.centre);
  v.pieces = memory.copy(part.pieces);
  v.nodes = memory.copy(part.nodes);
  v.sides = memory.copy(part.sides);
  v.side_nodes = memory.copy(part.side_nodes);
  const std::size_t n = points.size();
  auto* in = memory.room<double4>(n);
  auto* back = memory.room<Answer>(n);
  if (memory.bad) {
    why = "not enough memory";
    return false;
  }
  out.resize(n);
  cudaDeviceSynchronize();
  const Clock::time_point start = Clock::now();
  cudaMemcpy(in, points.data(), n * sizeof(Query), cudaMemcpyHostToDevice);
  cudaDeviceSynchronize();
  const Clock::time_point begun = Clock::now();
  // In steps that stay far below the two seconds after which Windows restarts the GPU.
  std::size_t step = 16384;
  for (std::size_t at = 0; at < n;) {
    const std::size_t now = std::min(step, n - at);
    const Clock::time_point from = Clock::now();
    ask<<<int((now + 63) / 64), 64>>>(v, in + at, back + at, int(now));
    const cudaError_t e = cudaDeviceSynchronize();
    if (e != cudaSuccess) {
      why = cudaGetErrorString(e);
      return false;
    }
    at += now;
    if (since(from) < 0.1) {
      step = std::min<std::size_t>(step * 4, 1U << 20);
    } else if (since(from) > 0.5) {
      step = std::max<std::size_t>(step / 4, 1024);
    }
  }
  kernel = since(begun);
  cudaMemcpy(out.data(), back, n * sizeof(Answer), cudaMemcpyDeviceToHost);
  total = since(start);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-copy()_1]] - `calls` [EXTRACTED]
- [[Part_13]] - `references` [EXTRACTED]
- [[Query]] - `references` [EXTRACTED]
- [[answer()]] - `references` [EXTRACTED]
- [[freeform_trial.cu]] - `contains` [EXTRACTED]
- [[since()_5]] - `calls` [EXTRACTED]
- [[string_78]] - `references` [EXTRACTED]
- [[vector_97]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_286