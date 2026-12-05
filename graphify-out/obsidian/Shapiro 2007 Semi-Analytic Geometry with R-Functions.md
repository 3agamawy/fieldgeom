---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L801"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Shapiro 2007: Semi-Analytic Geometry with R-Functions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › R-functions
> **Shapiro. Semi-Analytic Geometry with R-Functions**
>
> - **Venue / year:** Acta Numerica (2007), 65 pages.
> - **Link:** https://ftp1.cs.wisc.edu/pub/users/prem/rfuns.pdf
> - **File:** `Shapiro-2007-SemiAnalyticGeometryRFunctions.pdf`
> - **Status:** Skimmed (the definitions, the normalization section and the blending section).
>   Second pass: the parts on trimming, joining, and turning a boundary representation into a
>   Boolean expression.
> - **Phase it matters for:** Phase 3: M7 (blends). Re-read for Phase 1 because it also covers turning
>   a B-rep into a Boolean expression, a route P2 does not take.
> - **What the linked file is:** The brief asked to verify this. The file at that address is the
>   author's copy of the Acta Numerica 2007 survey itself, not separate notes. So the survey is not
>   missing.
> - **Sign convention:** POSITIVE inside (a shape is where the function is non-negative).
> - **Summary:** An R-function is a real function whose sign depends only on the signs of its
>   arguments, which makes it a real-valued stand-in for a logical operation. Replacing min and max
>   by R-functions turns a Boolean expression of primitives into one function that is smooth
>   everywhere except at the corners of the shape. A "normalized" function matches the distance to
>   a chosen order near the boundary, and only there. Blends are R-functions modified near the
>   corner.
> - **What it means for our design:**
>   - For M7 blends this is the candidate with stated differentiability. The result is not a
>     distance and not a lower bound on one, so such a node declares UNKNOWN.
>   - My own observation, not from the paper and still to be tested: the common form (sum of the
>     two arguments plus or minus the square root of the sum of their squares), applied to two
>     fields that each change by at most 1 per unit length, changes by at most 2 + sqrt(2) per unit
>     length. Dividing by that constant gives a guaranteed lower bound on distance. So an
>     R-function node can declare a Lipschitz bound and still take part in culling and casting,
>     at the price of looser bounds.
>   - Second pass, for STEP import: the survey describes two ways to get one function from a
>     boundary. The first joins per-face functions, each trimmed to its face. The result is an
>     approximate normalized function, not a distance. The second converts the B-rep into a
>     Boolean expression of half-spaces, which in general needs extra separating half-spaces that
>     are not faces of the model. Neither gives an exact distance with the face that owns it, so
>     P2 computes the distance to the trimmed faces directly. The conversion is recorded as an
>     alternative that was considered and not taken.
> - **Brief section 4, verified:** "A route to smoother Boolean composition with guaranteed
>   differential properties": **confirmed.**
>

Open in VS Code: [docs/refs/READING_LIST.md:801](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:801)
<!-- context:end -->

## Connections
- [[Composition rules for distance classes union, intersection, difference, offset, sweep]] - `conceptually_related_to` [EXTRACTED]
- [[Considered and not taken converting a B-rep to a Boolean expression]] - `cites` [EXTRACTED]
- [[Literature context, as verified against the papers (brief section 4)]] - `cites` [EXTRACTED]
- [[M7 CAD modeling layer]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers