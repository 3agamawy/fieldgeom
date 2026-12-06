---
source_file: "docs/COST_PLAN.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L48"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Slimmed P2: criteria 1 to 18 and 22, no Python bindings

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsCOST_PLAN|docs/COST_PLAN.md]] › Cost plan › New order
> **Kept cheap to check independently later:** step 1 adds the model's bounding box (per solid and in
> total, in mm) to `fg inspect --json`. Step 2 adds `fg probe --points <file> --json`, which takes a
> list of points and writes the results in a fixed machine-readable form, besides the one-point form.
> An independent check against Open CASCADE (OCCT), used only in tests and never in the product, was
> discussed on 2026-12-03 and deferred. Estimate if added: $90-155, mostly in step 2. It would change
> the brief's rule against OpenCascade, so it needs the user's yes. Raise it again at GATE S1.
>
> **Slimmed P2:** keep pass criteria 1 to 18 and 22 of `specs/P2.md`. Skip the Python bindings (19).
> Run determinism across runs and thread counts always. Run clang-cl, and determinism across the two
> compilers (20, 21), only at checkpoints. Use the quick test tier while developing and the full tier
> once at the end of the step.

Open in VS Code: [docs/COST_PLAN.md:65](vscode://file/C:/Users/3agamawy/fieldgeom/docs/COST_PLAN.md:65)
<!-- context:end -->

## Connections
- [[F16 the Python bindings (P2 criterion 19) are not built in step 2]] - `references` [EXTRACTED]
- [[P2 criteria 20 and 21 determinism, and a clean build on both compilers]] - `references` [EXTRACTED]
- [[P2 criterion 19 Python equals C++ bit for bit]] - `references` [EXTRACTED]
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]
- [[Step 2 P2 slimmed, with slices (fg probe)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity