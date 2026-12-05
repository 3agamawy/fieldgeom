---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L209"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Pei 2026: Witnessed Boolean Contracts (preprint)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority A
> **Pei. Witnessed Boolean Contracts: Sound Local Distance Guarantees for Approximate Implicit CSG**
>
> - **Venue / year:** arXiv 2610.39650 v1, 29 October 2026. Preprint, single author, not peer
>   reviewed. The author states that an AI tool helped prepare the manuscript.
> - **Link:** https://arxiv.org/abs/2610.39650
> - **File:** `Pei-2026-WitnessedBooleanContracts.pdf`
> - **Status:** Read.
> - **Phase it matters for:** Phase 1: P2 (the witness check and the result status).
> - **Sign convention:** Negative inside, union = min. Same as ours.
> - **Summary:** The minimum of two signed distance fields has the right sign but under-reports depth
>   wherever the nearest point of the winning shape is buried inside the other shape. The paper
>   gives a per-query test that proves the nearest point is really on the union's surface, and
>   answers Unknown whenever the test cannot be completed.
> - **What it means for our design:**
>   - It names the mechanism behind our LOWER BOUND class precisely. The value is exact when the
>     winning primitive's nearest point (the "witness") is visible on the composite surface and is
>     only a lower bound when another operand hides it. That is a test we can run per query, and
>     it is what turns a `bound-only` result into a `certified` one.
>   - Its "fail closed" rule is the one we adopt for the status field: a check that cannot be
>     evaluated is a failed check, never a pass.
>   - Its first theorem is a warning for the GPU port. A field can be accurate in value to any
>     tolerance and still have a gradient that points almost sideways, so a witness obtained by
>     stepping along the gradient cannot be trusted from a value error bound alone. Our leaves
>     therefore supply the nearest point directly (closed form for primitives, from the motion
>     parameter for sweeps) with its own position error, and do not derive it from a gradient.
>   - Its assumptions are too narrow for us as stated, and it says so. It needs the winning shape to
>     have a smooth surface with positive reach, which excludes boxes, cylinders and cones, that is,
>     most of our primitives and every flat-end tool. It also needs a gradient error bound, because
>     it is written for approximate operands.
>   - For exact operands the situation is simpler than the paper's general case, and the argument
>     needs neither smoothness nor gradients: any nearest point on the winning primitive that lies
>     strictly outside every other operand is on the union surface, so the depth equals the field
>     value. The same argument carries to intersection and difference by taking complements, and to
>     mixed trees by requiring every sibling on the path from the winning leaf to the root to be
>     strictly inactive at the witness. This is my own derivation, written out in ARCHITECTURE.md.
>     It is not a result of the paper and it must be covered by the M1 and M2 property tests before
>     it is relied on.
>   - It cites two papers that bear directly on our culling and on our lower-bound tracking
>     (Lipschitz pruning of primitive trees, and operations on signed-distance estimates). Both are
>     followed up in the "added by Claude" section. For the second, an earlier open-access paper by
>     the same authors was read instead of the one cited.
> - **Brief section 4, verified:**
>   - "Per-query certificates that return Unknown": **confirmed.**
>   - "It proves hard union only": **confirmed.** There is a theorem for the union of two operands
>     and a corollary for the union of any finite number. Intersection and difference are tested
>     numerically and explicitly not claimed as theorems. Trees that mix operators are not claimed.
>   - "Single-author 2026 preprint, framed around implicit CAD": **confirmed.**
>   - "Treat it as an idea source, not an authority": **agreed**, for the reasons above. Its reported
>     experiments (about 91% of narrow-band samples certified, none wrongly) are on smooth shapes
>     only and say nothing about sharp-edged parts.
>

Open in VS Code: [docs/refs/READING_LIST.md:209](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:209)
<!-- context:end -->

## Connections
- [[Literature context, as verified against the papers (brief section 4)]] - `cites` [EXTRACTED]
- [[N9 an imported solid is one leaf whose value is the exact distance to its trimmed faces]] - `semantically_similar_to` [INFERRED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority A papers]] - `references` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `cites` [EXTRACTED]
- [[What each status promises certified, bound-only, unknown]] - `conceptually_related_to` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers