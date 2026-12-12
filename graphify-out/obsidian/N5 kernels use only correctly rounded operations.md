---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 168"
location: "L98"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_168
---

# N5: kernels use only correctly rounded operations

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Reproducible across compilers, with simple interval enclosures

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | Component | Licence | Planned for | Reaches customers |
> |---|---|---|---|
> | nanobind | BSD-3-Clause | Python bindings, P2 | Yes, compiled into the Python module |
> | NumPy | BSD-style licence text. GitHub does not classify the file because it also lists bundled components | arrays in the Python API, P2 | As a dependency of the Python module |
> | pytest | MIT | Python tests, P2 | No |
> | cpp-httplib 0.67.0 | MIT | in use since P4: the service | Yes |
> | TypeScript 7.0.2 | Apache-2.0 | in use since P4: the browser UI | No, build tool |
> | esbuild 0.28.2 | MIT | in use since P4: bundling the UI | No, build tool |
> | React 19.3.1 (with react-dom and scheduler) | MIT | in use since P4: the browser UI | Yes |
> | three.js 0.187.0 | MIT | in use since P4: 3D rendering in the browser | Yes |
> | Node.js 26.14.0 with npm | MIT. Two setup scripts of its ICU part mention the GPL, with an exception for such use | in use since P4: running the UI build tools and tests | No |
> | OpenVDB with NanoVDB | Apache-2.0 | a candidate only. Compared with a hash grid at gate G1 | Only if chosen |

Open in VS Code: [docs/DECISIONS.md:98](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:98)
<!-- context:end -->

## Connections
- [[C1 proposed pass criteria the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism]] - `references` [INFERRED]
- [[E2 a hyperbola is one rational piece of degree 2 in s = tanh(u  2), a parabola one polynomial piece of degree 2; only add, subtract, multiply, divide and square root]] - `references` [EXTRACTED]
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - `references` [INFERRED]
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - `references` [EXTRACTED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_168