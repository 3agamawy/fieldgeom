---
type: community
members: 47
---

# Open Questions and Later Items

**Members:** 47 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]]: 11
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 10
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 6
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 6
- [[specsP1|docs/specs/P1.md]]: 3
- [[docsCOST_PLAN|docs/COST_PLAN.md]]: 2
- [[docsDECISIONS|docs/DECISIONS.md]]: 2
- [[archivePROJECT_BRIEF_v2_step_first_draft|docs/archive/PROJECT_BRIEF_v2_step_first_draft.md]]: 2
- [[docsTASKS|docs/TASKS.md]]: 1
- [[interactivesw09-gpu-generations.html|docs/interactives/w09-gpu-generations.html]]: 1
- [[refsREADING_LIST|docs/refs/READING_LIST.md]]: 1
- [[specsP2|docs/specs/P2.md]]: 1
- [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]]: 1
<!-- context:end -->

## Members
- [[A1 one more real STEP file is wanted, a part with freeform surfaces]] - concept - docs/OPEN_QUESTIONS.md
- [[A2 which CAD systems and STEP exporters do the customers use]] - concept - docs/OPEN_QUESTIONS.md
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - concept - docs/OPEN_QUESTIONS.md
- [[A5 an independent check against Open CASCADE, in tests only Recommendation yes]] - concept - docs/OPEN_QUESTIONS.md
- [[An honest limit generated files prove agreement with my reading of the format, not with real CAD systems]] - rationale - docs/specs/P1.md
- [[An independent check against Open CASCADE in tests only discussed and deferred]] - concept - docs/COST_PLAN.md
- [[Ask the user for three real files prismatic, with fillets and chamfers, with freeform surfaces]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[B2 Node.js with npm install, before P4]] - concept - docs/OPEN_QUESTIONS.md
- [[B4 pass criteria for P3 to P6 go on without waiting while they stay within the test plan]] - concept - docs/OPEN_QUESTIONS.md
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - concept - docs/OPEN_QUESTIONS.md
- [[C3 the NanoVDB licence is Apache 2.0; nothing is built on it]] - concept - docs/OPEN_QUESTIONS.md
- [[C4 simple toolpath generators on the field]] - concept - docs/PROJECT_BRIEF.md
- [[C5 matching faces between two exports of the same part]] - concept - docs/OPEN_QUESTIONS.md
- [[Consumer cards run float64 at 132 to 164 speed; the H200 runs it at half speed and could run the float64 reference directly]] - rationale - docs/interactives/w09-gpu-generations.html
- [[Deliberately left open (section 16)]] - concept - docs/ARCHITECTURE.md
- [[Entity groups and their treatment read, recognized for P5, unsupported, ignored by design]] - concept - docs/specs/P1.md
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - rationale - docs/ARCHITECTURE.md
- [[GATE 1 stop after P6 for the review of Phase 1]] - concept - docs/PROJECT_BRIEF.md
- [[GATE S1 (hard) step 2 starts only when the user explicitly says so]] - concept - docs/COST_PLAN.md
- [[Hook C4 a strategy is a function registered by name that returns a toolpath]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M4 motion is expressed as tool poses over time, independent of any machine]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M5 curves traced on fields are a reusable result type with identity]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M6 accessibility is a query with a bound, not a voxel map]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M7 feature history as a view, sketch profiles, blends, mass properties, meshing, names for split faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P1 the importer returns diagnostics, census, units, the assembly tree and the source entity of every face]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P2 selections are stored as lists of PatchId, not as screen state]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P3 nothing above the backend interface knows the GPU technology; cache builds are cancellable jobs]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P5 B-spline faces become evaluated faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P6 the census of real files and the data to match faces between two exports]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - rationale - docs/PRODUCT_ROADMAP.md
- [[Koch et al. 2019 ABC, a big CAD model dataset]] - paper - docs/refs/READING_LIST.md
- [[Large models one mesh per part, coarse first and refined as jobs, binary transfer by content hash]] - concept - docs/ARCHITECTURE.md
- [[Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[Outline of the checks for P3 to P6 (not criteria yet)]] - concept - docs/specs/TEST_PLAN.md
- [[P2 test models the P1 models with Boolean twins, a cylinder on a slab, a B-spline-face bracket, perturbed copies, plate and bolts]] - concept - docs/specs/P2.md
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - concept - docs/PROJECT_BRIEF.md
- [[P6 hardening on real files]] - concept - docs/PROJECT_BRIEF.md
- [[Platform a web application; the service runs locally in Phase 1]] - rationale - docs/PROJECT_BRIEF.md
- [[Test files from our own Python script box, cylinder, sphere, torus, cone, bracket, assembly, unit variants, damaged copies]] - concept - docs/specs/P1.md
- [[The web application (section 13)]] - concept - docs/ARCHITECTURE.md
- [[U16 the user's own STEP files are private and secret and stay on this computer only]] - rationale - docs/DECISIONS.md
- [[U9 the platform is a web application]] - rationale - docs/DECISIONS.md
- [[Waiting on the user GATE S1, A3, A5, real files, CAD systems, CUDA, Node.js]] - concept - docs/TASKS.md
- [[Where customer CAD files are stored in Phase 1 nothing leaves the machine; loopback only, with a random token]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers is not decided]] - concept - docs/PROJECT_BRIEF.md
- [[docsOPEN_QUESTIONS]] - document - docs/OPEN_QUESTIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Open_Questions_and_Later_Items
SORT file.name ASC
```

## Connections to other communities
- 17 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 16 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 8 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 8 edges to [[_COMMUNITY_Reading List Papers]]
- 7 edges to [[_COMMUNITY_Reference Rules and Papers]]
- 7 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 6 edges to [[_COMMUNITY_Format Sources and Process]]
- 4 edges to [[_COMMUNITY_Cuts, Culling, User Decisions]]
- 3 edges to [[_COMMUNITY_Web Stack Licences]]
- 3 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 3 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 2 edges to [[_COMMUNITY_View Page and Decisions]]
- 2 edges to [[_COMMUNITY_Cost Plan and README]]
- 2 edges to [[_COMMUNITY_Python Bindings Plan]]
- 2 edges to [[_COMMUNITY_Test Plan Rules]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_Fixture Generator Geometry]]
- 1 edge to [[_COMMUNITY_Bounding Box Reach]]
- 1 edge to [[_COMMUNITY_P1 Work Items]]
- 1 edge to [[_COMMUNITY_No Silent Skips]]
- 1 edge to [[_COMMUNITY_Inspect Report Contract]]
- 1 edge to [[_COMMUNITY_P2 Pass Criteria]]
- 1 edge to [[_COMMUNITY_Explainer Pages]]
- 1 edge to [[_COMMUNITY_Engine Facade]]

## Top bridge nodes
- [[docsOPEN_QUESTIONS]] - degree 19, connects to 6 communities
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - degree 13, connects to 6 communities
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - degree 16, connects to 5 communities
- [[P6 hardening on real files]] - degree 11, connects to 5 communities
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - degree 11, connects to 4 communities