# Missing reference documents

Documents from brief section 11 that are not in `docs/refs/`, with the reason. If you have a copy,
put it in `docs/refs/` under the suggested name and it will be picked up at the next reading pass.

Only the links in the brief and legitimate open copies (arXiv, publisher open access, author or
institution pages) were used. No paywall was bypassed and no shadow library was used.

**State after the second pass (December 2026):** five documents are still missing. Each was retried
once, as the brief asked. **None of them blocks a decision in Phase 1 or Phase 2.** The table says
when each one starts to matter.

Resolved since the first pass: Hasegawa 2018 and Kabaldin 2020 were supplied by you and are read.
Barbier 2025 and Hart 1996 were found as open copies and are read. All four now have entries in
`READING_LIST.md` and lines in `sources.tsv`.

## Still missing

| Document | Suggested file name | Result of the retry | Where to get it | When it matters |
|---|---|---|---|---|
| Kurfess et al., "Converting Multi-Axis Machine Tools into Subtractive 3D Printers by using Intelligent Discrete Geometry Data Structures" (a project slide deck) | `Kurfess-SubtractivePrinters.pdf` | The host still rejects automated requests ("Request Rejected") | Open the brief's link in a browser: https://cps-vo.org/sites/cps-vo.org/files/cpsvo_file_nodes/Converting_Multi-Axis_Machine_Tools_into_Subtractive_3D_Printers_by_using_Intelligent_Discrete_Geometry_Data_Structures.pdf | Gate G1, as context for the voxel baseline. The two Georgia Tech papers that were read cover the same system |
| Van Hook, "Real-time shaded NC milling display", SIGGRAPH 1986 | `VanHook-1986-RealTimeShadedNCMilling.pdf` | Paywalled at the publisher, which also refuses automated requests (HTTP 403). No open copy found | https://doi.org/10.1145/15886.15887 | Never critical. Historical background for dexel methods |
| Dekkers, van Overveld, Golsteijn, "Combining CSG modeling with soft blending using Lipschitz-based implicit surfaces", The Visual Computer 20(6), 2004 | `Dekkers-2004-LipschitzSoftBlending.pdf` | The publisher serves only its paywalled page. A repository copy refused automated download (HTTP 403) | https://doi.org/10.1007/s00371-002-0198-3 | M7, before the blend nodes are designed |
| Saye, "High-Order Quadrature Methods for Implicitly Defined Surfaces and Volumes in Hyperrectangles", SIAM J. Sci. Comput. 37(2), 2015 | `Saye-2015-ImplicitQuadrature.pdf` | The author's page gives "not found" (HTTP 404). The repository copy refused automated download (HTTP 403) | https://escholarship.org/uc/item/2fj3v12g | M7, before mass properties are implemented |
| Farjana, Han, "Mechanisms of Persistent Identification of Topological Entities in CAD Systems: A Review", Alexandria Engineering Journal 57(4), 2018 | `Farjana-2018-PersistentIdentificationReview.pdf` | Open access, but the publisher refuses automated download (HTTP 403) | https://doi.org/10.1016/j.aej.2018.01.007 | M7, before the naming of split faces is designed. It would also inform how face identity is kept when a customer re-exports an edited STEP file |

Saye and Farjana sit on open sites that refuse only automated clients, so they should open in an
ordinary browser (not verified). Dekkers is paywalled at the publisher. Saving a copy into
`docs/refs/` under the name above is all that is needed.

## Looked for in the second pass and not retrieved

These two were candidates for the "added by Claude" list. They are not in `READING_LIST.md`.

| Document | Reason | Consequence |
|---|---|---|
| Barill, Dickson, Schmidt, Levin, Jacobson, "Fast Winding Numbers for Soups and Clouds", SIGGRAPH 2018 | The download failed twice with no connection | None. Spainhour 2026, which was read, describes the same kind of hierarchy for curved patches |
| A 2011 paper by Krishnamurthy, McMains and co-authors on GPU minimum distance and clearance queries between NURBS models | No open copy found | None before P5. The group's open 2009 paper was retrieved in its place |
