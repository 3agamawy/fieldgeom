---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 168"
location: "L90"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Numerics decisions (N1 to N14)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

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

Open in VS Code: [docs/DECISIONS.md:90](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:90)
<!-- context:end -->

## Connections
- [[N10 the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback]] - `references` [EXTRACTED]
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `references` [EXTRACTED]
- [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]] - `references` [EXTRACTED]
- [[N13 the in-trim test is three-valued (inside, outside, undecided), computed on intervals]] - `references` [EXTRACTED]
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - `references` [EXTRACTED]
- [[N1 the distance class is tracked per side (outside, inside), with a Lipschitz bound]] - `references` [EXTRACTED]
- [[N2 tape instructions are whole primitives, not arithmetic operations]] - `references` [EXTRACTED]
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - `references` [EXTRACTED]
- [[N4 the CPU reference evaluates points as degenerate intervals]] - `references` [EXTRACTED]
- [[N5 kernels use only correctly rounded operations]] - `references` [EXTRACTED]
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - `references` [EXTRACTED]
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - `references` [EXTRACTED]
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - `references` [EXTRACTED]
- [[N9 an imported solid is one leaf whose value is the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168