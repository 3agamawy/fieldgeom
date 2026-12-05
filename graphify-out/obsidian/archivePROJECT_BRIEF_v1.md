---
source_file: "docs/archive/PROJECT_BRIEF_v1.md"
type: "document"
community: "Brief, Phases and Plan"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# archive/PROJECT_BRIEF_v1.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/archive/PROJECT_BRIEF_v1.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/archive/PROJECT_BRIEF_v1.md) · 121 lines

Recent commits:

- 2026-12-03 · `ce9bb12` · Adopt project brief v2 (STEP first) and archive the earlier versions

### Full text

You are starting a large, long-running software project with me, and I will not be watching closely. Work autonomously through sections 0, 9 and 10 below, keep a visible task list, and then stop at the approval gate in section 9. Do not ask permission for anything this brief already authorizes.

0. FIRST ACTIONS (in order)
a. If this folder is not a git repo, run git init. Create .gitignore with build outputs, caches and docs/refs/*.pdf (reference PDFs stay local only).
b. Save this entire brief verbatim to docs/PROJECT_BRIEF.md. Create a short CLAUDE.md that points to it and restates the decisions (section 2) and working agreements (section 8).
c. Write docs/ENVIRONMENT.md: OS, compilers, CMake, Python, git, GPU model and driver (nvidia-smi), nvcc/CUDA, compute capability, RAM, VRAM. Report what is missing. Do not install anything large without asking. If there is no CUDA-capable GPU, say so and propose an alternative backend. Keep all GPU code behind an interface either way.
d. Gather and read the reference documents (section 10). They inform the architecture.

1. WHAT WE ARE BUILDING
A GPU-native, field-based geometry engine for design and manufacturing: a C++20 library with a GPU backend, Python bindings, a CLI and a benchmark harness. Geometry is represented as analytic/procedural signed distance fields, with a sparse adaptive structure as a derived cache. One kernel serves CAD, CAM, CNC and CMM: the same field graph that defines a design is what gets machined, simulated and measured. It answers geometry questions (modeling and edits, swept volumes, stock removal, tool-stock engagement, collision, probe contact, deviation, mass properties) and attaches a certified error bound to every result. The first milestones prove the core on manufacturing simulation, because that is where the accuracy and speed claims are hardest. CAD modeling operations follow after M3 (milestone M7), but nothing in the core may block them.

2. DECISIONS ALREADY MADE
- Source of truth: analytic composite fields. ADF/bricks are a cache.
- 3D-native. No 2D slicing.
- One model for all uses: the field graph IS the design model. It must be parametric (named parameters), editable, serializable (deterministic, versioned format) and diffable.
- Every result carries an error bound. Use interval arithmetic for bounds and culling, not sampled culling.
- Persistent identity from day one: each surface patch maps back to the primitive, feature or tool move that created it, and that identity must survive edits (design-side naming as well as manufacturing provenance).
- CPU reference implementation first, in float64. The GPU must match it within the stated bound.
- Local coordinate frame per brick for FP32 precision on the GPU.
- Sign convention: NEGATIVE inside (union = min). State it at the top of every API file. Several reference papers use positive inside, so watch for it.
- Units: millimetres. Deterministic, seeded, no hidden global state.

3. TECHNICAL REQUIREMENTS
- Field graph: primitives (plane, sphere, box, cylinder, capsule, cone, torus), rigid transforms, Booleans (min/max), offsets, and a revolved 2D profile for tools.
- Every node declares its output as EXACT distance, LOWER BOUND, or UNKNOWN, and composition tracks this. Min/max composition gives an exact zero surface but only bounds elsewhere. The inexact regions are at convex creases. Smooth blends and warps break the distance property, and their nodes must say so.
- Evaluation API: batch value, gradient and box-interval evaluation. Each result returns value, gradient, error_bound, patch_id and a status in {certified, bound-only, unknown}.
- Spatial cache behind an interface: start with a uniform octree or hash grid. Culling by interval evaluation with per-region expression simplification.
- Tool sweeps behind an interface: tool as a revolved profile, linear moves first, then general motion. Keep several sweep methods pluggable (section 5, M4).
- Stock = base shape minus the union of swept tools. Keep provenance per patch and the index of the first move that cut each cell.
- Queries: closest point, ray/sphere cast, tool-stock engagement volume, collision, distance/thickness/clearance checks.
- CAD-facing requirements (design the interfaces for these now, implement in M7): parametric graph editing with re-evaluation on parameter change; 2D sketch profiles as fields for extrude, revolve and sweep; blends (fillet/chamfer), shell, linear/circular/mirror patterns; mass properties (volume, centroid, inertia) with error bounds; feature-preserving mesh extraction for display and STL export with an error bound.
- Tooling: CMake, a unit-test framework you propose, clang-format, nanobind or pybind11 (propose one).

4. LITERATURE CONTEXT (numbers are as reported by the sources. Verify against the PDFs and correct docs if they differ)
- Sullivan 2012 (composite ADF NC milling): analytic fields reached cusp accuracy near float precision on a single CPU core. Its sampled culling (25 rays) differed from a 625-ray reference by up to 2 um, hence guaranteed culling here.
- Hasegawa 2018: Booleans were about 1.4% of runtime; about 56% went to distance sampling.
- GPU voxel machining simulation already exists. Schnös et al. 2021 report 18-25x over their own CPU voxel code on roughing. Kurfess/Saldana GPU voxel CAM uses 5-axis accessibility maps. Our differentiator must be analytic fields + certified bounds + provenance, not "GPU" alone.
- Keeter's MPR (2020) shows the proven GPU pattern: interval arithmetic over a spatial hierarchy with a simplified expression per region. It needs only C0 continuity and does not address distance exactness.
- Hard min/max gives exact zero sets, not distances. A 2026 single-author preprint (arXiv 2610.39650, framed around implicit CAD) proposes per-query certificates that return Unknown. It proves hard union only. Treat it as an idea source, not an authority.
- Field-based modeling already exists in CAD-adjacent tools (libfive, nTop). Before claiming any differentiator on the CAD side, check what they do for error bounds and persistent identity.
- R-functions (Shapiro) are a route to smoother Boolean composition with guaranteed differential properties. Evaluate them for blends in M7.
- Constant-engagement toolpaths are demonstrated in 2D/2.5D only (Ibaraki group, Jacso 2019). In the sources found, volumetric field-based subtractive toolpaths are not established, so M5 is the riskiest milestone.
- PARC (Behandish et al.) is the baseline for feature-free planning: C-space accessibility via FFT convolution on voxels, A*/IDA* over Boolean plans.
- No distance-field CMM prior work was found. The CMM design rests on engineering reasoning.

5. MILESTONES (confirm pass criteria with me before each one starts)
M0  Repo, build, test runner, benchmark harness.
M1  Closed-form cusp test: 4 mm ball-end tool (R = 2 mm), 100 um pass spacing, parallel linear passes on a cube. Expected cusp height R - sqrt(R^2 - (s/2)^2) = 0.6251 um. Pass: measured value within the reported bound, and the bound is at most 50 nm (propose tighter if achievable). Also property tests: the lower-bound property is never violated against brute-force distances, and Booleans behave as declared.
M2  Interval bounds and guaranteed culling with per-region expression simplification, plus the per-query status. Pass: results with culling are identical to results without on randomized scenes. Synthetic workload of at least 500,000 cutter locations with time and memory reported.
M3  GPU port of distance sampling and culling. Also build a simple GPU voxel/dexel baseline and compare at EQUAL accuracy, not only against our CPU reference. Report speedups for both. Evaluate NanoVDB vs a custom hash-grid for the brick cache (ask me about license before adopting).
M4  5-axis swept volumes behind the sweep interface. Implement inverted-trajectory tracing first. Evaluate or stub SVSDF (Wang 2024), spacetime continuation (Sellán 2021) and conservative depth-buffer sweeps (von Dziegielewski) as alternatives. Validate against a high-resolution brute-force reference. Collision only needs outside distance lower bounds.
M5  Curve tracing as field intersection, then toolpaths. Validate first on 2.5D constant engagement and 3-axis scallop height against published baselines, then attempt 3D.
M6  Accessibility and sequencing: C-space accessibility, compared against the PARC-style FFT convolution baseline.
M7  CAD modeling layer: parametric graph editing and serialization, sketch profiles, blends/shell/patterns, mass properties with bounds, feature-preserving mesh extraction for display and STL export. Propose pass criteria after M3, using closed-form checks (for example volumes of sphere, box and torus within the reported bound, and a fillet radius check).
KILL CRITERION: after M3, if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, stop and report before continuing. Also report where it stands against the voxel/dexel GPU baseline.

6. OUT OF SCOPE FOR NOW
STEP/DWG/PDF/STL import, drawings, a CAD user interface or sketcher UI, G-code output and post-processors, controller work, error compensation, force and wear physics, machine-specific work.

7. LEGAL / LICENSING
Do not let legal or patent concerns steer design. If you notice one, tell me in one line in chat, keep working, and keep it out of the repo, commits and docs. Keep the spatial structure and swept-volume method behind interfaces so they are cheap to change. Ask me first before copying third-party code or documents, or relying on a dependency whose license would constrain us. Pre-approved exception: downloading the reference papers listed in section 10 into docs/refs/ for private reading.

8. WORKING AGREEMENTS
- Plan first. Ask me about any fork that is expensive to undo.
- Tests before implementation. Every accuracy or speed claim comes from a test or benchmark you ran, with the numbers shown.
- Never state a number you did not measure. Say what you could not verify.
- Keep docs/DECISIONS.md (engineering rationale) and docs/OPEN_QUESTIONS.md current.
- Small commits, one concern each.

9. DELIVERABLES AND APPROVAL GATE
Produce, in this order:
1. docs/ENVIRONMENT.md.
2. docs/refs/READING_LIST.md and the downloaded PDFs (section 10).
3. docs/ARCHITECTURE.md: module boundaries and interface sketches for the field graph, evaluation API, cache, sweep and queries, informed by the reading. Include a "CAD readiness" section showing how parametric editing, serialization, persistent identity, mass properties and mesh extraction fit the same core without changing it later.
4. M0 and M1 specifications and a test plan.
5. Your tooling choices and why, in docs/DECISIONS.md.
6. docs/OPEN_QUESTIONS.md: what you need answered before M2. Include this question for me: should the CAD user model be parametric feature history, programmatic/API-first, or both?
Then build M0 only (CMake skeleton, test runner, empty benchmark harness, a trivial passing test), commit it, and STOP. Do not start M1 implementation until I approve ARCHITECTURE.md and the M1 spec. End with a summary of at most 15 lines: what exists, what the reading changed in the plan, and your questions.

10. REFERENCE DOCUMENTS (find, download, read)
Inventory docs/refs/ first. I may already have placed papers there (Frisken 2000 and 2006 on adaptively sampled distance fields, Sullivan 2012, Hasegawa 2018, Kabaldin 2020, Karakoç et al. JMMP 2024). Do not re-download those.
Download rules: use only the links below, or legitimate open copies you find (arXiv, publisher open access, author or institution pages). Do not bypass paywalls or use shadow libraries. If a document cannot be retrieved, add it to docs/refs/MISSING.md with the reason and keep going. If a link is dead, search for the paper by title.
Name files Author-Year-ShortTitle.pdf. Never copy text or figures from them into code or docs. In docs/refs/READING_LIST.md give each entry: title, venue/year, link, status (read, skimmed or not read), a one-line summary in your own words, what it means for our design, and what you verified or contradicted from section 4.
Read priority A fully, skim B. You may add up to 10 more papers you find yourself, marked "added by Claude". Include CAD-side searches (implicit/field-based modeling, blends, feature-preserving meshing, mass properties of implicit solids).

Priority A:
- Sullivan et al. 2012, MERL TR2012-025: https://merl.com/publications/docs/TR2012-025.pdf (if not already local)
- Keeter, Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces, SIGGRAPH 2020: https://www.mattkeeter.com/research/mpr/keeter_mpr20.pdf
- Schnös et al., GPU accelerated voxel-based machining simulation, IJAMT 115, 2021: https://link.springer.com/article/10.1007/s00170-021-07001-w
- Pei, Witnessed Boolean Contracts, arXiv 2610.39650: https://arxiv.org/pdf/2610.39650
- Wang et al., Implicit Swept Volume SDF, ACM TOG 43(4), 2024: https://arxiv.org/pdf/2405.00362
- Sellán, Aigerman, Jacobson, Swept Volumes via Spacetime Numerical Continuation, SIGGRAPH 2021: https://www.dgp.toronto.edu/projects/swept-volumes/swept-volumes.pdf
- Behandish, Nelaturi, de Kleer, Automated Process Planning for Hybrid Manufacturing, arXiv 1805.07035: https://arxiv.org/pdf/1805.07035

Priority B (skim):
- Wang et al. 2025, Swept Volume Computation with Enhanced Geometric Detail Preservation, arXiv 2509.09325: https://arxiv.org/pdf/2509.09325
- von Dziegielewski, Erbes, Schömer, Conservative Swept Volume Boundary Approximation: https://www.staff.uni-mainz.de/schoemer/publications/SPM10.pdf
- Peternell, Pottmann, Steiner, Zhao, Swept Volumes, CAD&A 2005: https://webapps.math.uci.edu/~zhao/publication/mypapers/pdf/swept_volume.pdf
- Abdel-Malek et al., Swept volumes: foundation, perspectives, and applications, 2006: https://user.engineering.uiowa.edu/~amalek/papers/swept-volume-review.pdf
- Galin et al., Segment Tracing Using Local Lipschitz Bounds, 2020: https://diglib7.eg.org/bitstream/handle/10.1111/cgf13951/v39i2pp545-554.pdf
- Snyder, Interval Analysis for Computer Graphics, SIGGRAPH 1992: https://microsoft.com/en-us/research/wp-content/uploads/2017/01/snyder0_siggraph92.pdf
- Sifakis et al., Dynamic GPU Sparse Grids and Voxel-sequential Processing in NanoVDB, arXiv 2611.08665: https://arxiv.org/pdf/2611.08665
- NanoVDB (2021): https://research.nvidia.com/labs/prl/nanovdb/nanovdb2021.pdf
- Kurfess et al., Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies (2018): https://par.nsf.gov//servlets/purl/10064948
- Kurfess et al., Converting Multi-Axis Machine Tools into Subtractive 3D Printers: https://cps-vo.org/sites/cps-vo.org/files/cpsvo_file_nodes/Converting_Multi-Axis_Machine_Tools_into_Subtractive_3D_Printers_by_using_Intelligent_Discrete_Geometry_Data_Structures.pdf
- Miers et al., Voxel-Based Modeling of Transient Material Removal in Machining: https://par.nsf.gov/servlets/purl/10327432
- Harabin and Behandish, Hybrid Manufacturing Process Planning for Arbitrary Part and Tool Shapes, arXiv 2205.11805: https://arxiv.org/pdf/2205.11805
- Behandish et al., Automated Process Planning for Turning: A Feature-Free Approach, arXiv 1905.09434: https://arxiv.org/pdf/1905.09434
- Harabin, Mirzendehdel, Behandish, Deep Neural Implicit Representation of Accessibility, arXiv 2409.02115: https://arxiv.org/pdf/2409.02115
- Jacso, Matyasi, Szalay, The fast constant engagement offsetting method, IJAMT 103, 2019: https://link.springer.com/article/10.1007/s00170-019-03834-8
- Ibaraki et al., Constant Engagement Tool Path Generation for Two-dimensional End Milling: https://mecdes.hiroshima-u.ac.jp/~ibaraki.h0523/pubs/papers/jusfa04_ibaraki.pdf
- Dutta et al., Implicit Neural Field-Based Process Planning for Multi-Axis Manufacturing, arXiv 2511.17578: https://arxiv.org/pdf/2511.17578
- Qu et al., INF-3DP, arXiv 2509.05345: https://arxiv.org/pdf/2509.05345
- Shen et al., Topology-Preserving Scalar Field Optimization for Spiral Toolpaths, arXiv 2512.22502: https://arxiv.org/pdf/2512.22502
- Liu et al., Optimal Path Planning for Automated Dimensional Inspection of Free-Form Surfaces, arXiv 2005.07823: https://arxiv.org/pdf/2005.07823
- Bank and Bugdayci, FusionCut, arXiv 2603.03504: https://arxiv.org/pdf/2603.03504
- Chen et al., review of machining process route planning, Frontiers in Mechanical Engineering, July 2026: https://www.frontiersin.org/journals/mechanical-engineering/articles/10.3389/fmech.2026.1842661/full
- Van Hook, Real-time shaded NC milling display, SIGGRAPH 1986 (ACM DOI 10.1145/15886.15887, likely paywalled)
- Shapiro, Semi-analytic geometry with R-functions, Acta Numerica 2007, and the R-function notes at https://ftp1.cs.wisc.edu/pub/users/prem/rfuns.pdf (verify what this file actually is)
- Zhang et al., B-Rep Distance Functions (BR-DF), arXiv 2511.14870: https://arxiv.org/pdf/2511.14870 (B-rep to distance function, approximate and ML-focused; relevant to later CAD import)
- Spainhour, Whitlock, Weiss, Spatially Accelerated Winding Numbers for Curved Geometry, arXiv 2605.19200: https://arxiv.org/pdf/2605.19200 (inside/outside for trimmed NURBS; relevant to later CAD import)

Groups it belongs to:

- The brief's lineage: version 1, the step-first draft, version 2: with [[archivePROJECT_BRIEF_v2_step_first_draft]], [[docsPROJECT_BRIEF]]
<!-- context:end -->

## Connections
- [[CLAUDE]] - `references` [INFERRED]
- [[Kill criterion after M3 stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error]] - `references` [EXTRACTED]
- [[M1 was the closed-form cusp test, 0.6251 um]] - `references` [EXTRACTED]
- [[Milestones M0 to M7]] - `references` [EXTRACTED]
- [[Question for the user parametric feature history, API-first, or both]] - `references` [EXTRACTED]
- [[Reading list in priority A (read fully) and B (skim)]] - `references` [EXTRACTED]
- [[STEP, DWG, PDF and STL import were out of scope]] - `references` [EXTRACTED]
- [[Version 1 a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7]] - `references` [EXTRACTED]
- [[archivePROJECT_BRIEF_v2_step_first_draft]] - `conceptually_related_to` [INFERRED]

#graphify/document #graphify/EXTRACTED #community/Brief_Phases_and_Plan