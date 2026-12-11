---
source_file: "docs/refs/READING_LIST.md"
type: "concept"
community: "Community 84"
location: "L1333"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_84
---

# Brief section 4, claim by claim: confirmed, confirmed in part, or narrowed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list
> **Added on 2026-12-10, named by you**
>
> Nine documents that you named on 2026-12-10, with the 22 steps you added to the plan that day
> (#1 to #22 in `../ROADMAP.md`). On your word of the same day ("yes read", `../OPEN_QUESTIONS.md`,
> D4) seven were fetched from open copies and read: four from arXiv, two from their first authors'
> own pages (one of them as kept by the Internet Archive) and one from the wiki of a renderer that
> uses its method. Two could not be fetched by a program and are in `MISSING.md`: Duff 1992 and Roth
> 1982. The nine were named by you, so they do not count against the 15 additions of brief section
> 11, of which five are still open. No claim of brief section 4 concerns any of them, because the
> brief was written before they were named. `../REFERENCES.md` states for each what is in use, what
> is planned and where fieldgeom differs.
>
> **What the reading changed, in short.** The detail is under each entry.
>
> 1. Kensler's method is not the algebra of ray spans. It is the alternative to it. Plan A of step #8
>    therefore has two ways to combine leaves along a ray, and they ask different things of a
>    leaf.
> 2. Neither Knoll 2009 nor Sharp and Jacobson 2022 rounds outward, and both say so. Their guarantees
>    hold in exact arithmetic. Step #3 is what would turn such ranges into bounds.
> 3. A hit in Knoll's tracer is a short piece of the ray that may hold a root, not a proven root. A
>    narrow gap can be drawn closed. The spring case of step #8 measures exactly this.
> 4. The occupancy bits of Müller 2022 are estimates from random samples, and the paper has no update
>    of only the boxes that changed. That part of step #8 is the plan's own design.
> 5. Drawing one splat per sample left pinholes in Mark 1997, and Huang 2024 keeps an edge-on disc
>    alive with a blur on the screen. The witnesses of Plan B need their coverage proven from the
>    field.
> 6. Fayolle and Maltsev 2025 use POSITIVE inside. Their fit minimises the raw value of the field,
>    and gradient descent alone ended far from the data in their example.
> 7. Mark 1997 names the "rubber sheet" itself and calls its own result an approximation. The wording
>    of decision X1 was made exact after reading it.
>
> **Kensler. Ray Tracing CSG Objects Using Single Hit Intersections**
>
> - **Venue / year:** A note of three pages, dated 10 April 2006. It carries no report series and no
>   number.
> - **Link:** None at the author's address, which no longer serves it. The copy read is attached to
>   the wiki of the XRT renderer, which uses the method: http://xrt.wikidot.com/doc:csg (the same
>   page lists corrections to the note's tables).
> - **File:** `Kensler-2006-CSGSingleHitIntersections.pdf`, retrieved on 2026-12-10.
> - **Status:** Read.
> - **Phase it matters for:** Phase 1.5 (step #8, Plan A).
> - **Sign convention:** None. The note has no field: a solid is known by where a ray enters and
>   leaves it.
> - **Summary:** Finds the nearest hit of a ray on the union, the difference or the intersection of
>   two solids by asking each solid only for its nearest hit beyond a given distance. Each hit is
>   classed as entering, leaving or missing, from the direction of the ray against the normal. For
>   each operation a table of three by three cases then says what to do: return this hit, report a
>   miss, or move one solid past its hit and ask again. Nothing is stored or sorted along the ray.
>   The tables are given without a derivation.
> - **What it means for our design:**
>   - It is not the algebra of ray spans, and its introduction argues against that approach: all
>     crossings have to be found, kept and ordered. You named it beside Roth 1982 as one
>     precedent. They are two different ways to do Plan A. Spans need every crossing of every leaf,
>     stored for each ray. This method needs one question per leaf, "your nearest hit beyond `t`",
>     and no storage, which suits a GPU thread with few registers.
>   - Its stated condition: both solids are closed, do not pass through themselves and have normals
>     that point one way. The ten coil springs of the P6 census whose surface passes through itself
>     do not meet it (`../reports/P6.md`).
>   - A returned hit belongs to one of the two solids, so the face of the hit comes with it.
>   - The published tables hold errors, by the account of the XRT wiki. They would be derived again
>
> *… 222 more lines in the source.*

Open in VS Code: [docs/refs/READING_LIST.md:1334](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1334)
<!-- context:end -->

## Connections
- [[Literature context, as verified against the papers (brief section 4)]] - `references` [EXTRACTED]
- [[refsREADING_LIST]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_84