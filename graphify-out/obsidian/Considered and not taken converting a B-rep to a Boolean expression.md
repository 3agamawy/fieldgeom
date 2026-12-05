---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Reading List Papers"
location: "L1390"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Considered and not taken: converting a B-rep to a Boolean expression

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** It needs extra separating surfaces and loses the exact distance

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 15. What the reading changed, and what each source contributed
> | Source | Change |
> |---|---|
> | Bærentzen and Aanæs 2005 | The sign of an imported solid comes from the nearest face, edge or vertex (section 4.4) |
> | Spainhour 2026, Spainhour and Weiss 2025, Jacobson 2013 | Winding numbers are the check and the replacement fallback, not the primary sign. Their reported loading failures on public CAD files are why the reader validates every loop and reports instead of guessing |
> | Bao 2025 | The in-trim test works on the surface with tolerance near the boundary. Extended here into an error-bound term (section 4.3) |
> | Barbier 2025 | Confirms value-preserving pruning. The GPU may form ranges from centre values. Far-field constants only classify (sections 6.3, 7.2) |
> | Hart 1996 | Uniform scale added to the class table. The cone kernel must treat the apex region to claim EXACT |
> | Pujol and Chica 2023 | Per-cell face lists as in section 4.7, with a tighter optional test |
> | Snyder 1992, second pass | The plan for certified closest points on B-spline faces (section 4.10) |
> | Shapiro 2007, second pass | Converting a B-rep to a Boolean expression was considered and not taken: it needs extra separating surfaces and loses exact distance |
> | Hasegawa 2018 | The brief's profile figures are confirmed. Effort belongs in swept-distance evaluation (section 8) |

Open in VS Code: [docs/ARCHITECTURE.md:1390](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1390)
<!-- context:end -->

## Connections
- [[Shapiro 2007 Semi-Analytic Geometry with R-Functions]] - `cites` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `conceptually_related_to` [INFERRED]
- [[What the reading changed, and what each source contributed (section 15)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Reading_List_Papers