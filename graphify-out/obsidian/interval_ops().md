---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L1120"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# interval_ops()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1120](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1120)

```text
// fieldgeom/gpu/interval_probe.h: the one place that rounds outward, run on the device.
template <class R>
__global__ void interval_ops(std::uint32_t op, const Bounds<R>* a, const Bounds<R>* b,
                             Bounds<R>* out, unsigned n) {
  const unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i >= n) {
    return;
  }
  using M = IntervalMath<R>;
  switch (op) {
    case 0:
      out[i] = M::add(a[i], b[i]);
      break;
    case 1:
      out[i] = M::sub(a[i], b[i]);
      break;
    case 2:
      out[i] = M::mul(a[i], b[i]);
      break;
    case 3:
      out[i] = M::div(a[i], b[i]);
      break;
    default:
      out[i] = M::sqrt(a[i]);
      break;
  }
}
```
<!-- context:end -->

## Connections
- [[Bounds]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[uint32_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132