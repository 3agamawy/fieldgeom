# Open questions

What I need from you. Each question has my recommendation, so "agreed" is a sufficient answer.

## A. Needed at the approval gate (before M1 starts)

**A1. Do you approve `ARCHITECTURE.md`?** The seven positions in its section 1 are the ones that are
expensive to undo. The two I most want checked are per-side distance classes (position 1) and
primitive-level tapes (position 3).

**A2. Do you approve the M1 pass criteria in `specs/M1.md`?** In particular:

- the cube size (20 mm), depth of cut (1 mm) and number of moves (41), none of which the brief fixes;
- the tighter bound I propose for the CPU reference, 1 nm in place of 50 nm (a target until measured);
- requiring bit-identical results between MSVC and clang-cl;
- pulling interval arithmetic and primitive ranges forward from M2 into M1, because a rigorous
  cusp bound needs them.

**A3. Should the CAD user model be parametric feature history, programmatic/API-first, or both?**
Recommendation: both, in this order. API-first is what the core already is, and it is all that M1
to M6 need. Feature history can be an ordered, named view over the same graph, added in M7. I
reserved what it needs (stable ids, node names, a suppress flag), so choosing "both" costs nothing
now. What your answer changes: if feature history matters, later features will refer to faces of
earlier ones ("fillet this edge"), and the naming of faces that an edit splits or merges becomes an
M7 requirement and not an optional extra (see C3).

**A4. Project name and location.** The repository is `C:\Users\3agamawy\fieldgeom`, the namespace
is `fg`, the Python module will be `fieldgeom`. All are placeholders. Renaming is cheap today and
gets more expensive with every file. Recommendation: confirm or give the real name now.

**A5. Dependencies.** Is GoogleTest (BSD-3-Clause, tests only, downloaded by CMake, not copied into
the repository) acceptable? M0 uses it. Is nanobind (BSD-3-Clause) acceptable for the Python
bindings?

## B. Needed before M2

**B1. What does "identical" cover in the M2 criterion?** Recommendation: value, gradient, patch id
and status, compared bit for bit between cached and uncached evaluation.

**B2. The 500,000-move workload.** The brief says synthetic. Recommendation: a raster finishing
pattern of a ball-end tool over a smooth analytic surface (so the right answer is known
everywhere), with short linear moves, on a 100 mm block. Tell me if you have a real program you
would rather use, and what memory ceiling to design for. This machine has 16 GB.

**B3. Coincident and tangent surfaces.** When two primitives share a face exactly, the winner is a
tie. The architecture breaks ties by leaf order and reports such points as bound-only.
Recommendation: accept that for M1 to M3 and revisit with real CAD models in M7.

**B4. Python bindings and CLI timing.** Recommendation: a minimal CLI in M1 (run the cusp test and
print the numbers), Python bindings from M2.

**B5. Parameters.** Named parameters only for now, expressions between parameters in M7. Angles in
radians in the API. Recommendation: agree, unless you already know you need expressions earlier.

## C. Needed before M3 or later, raised now because they take time

**C1. CUDA Toolkit installation.** M3 needs it and it is a multi-gigabyte install, so I am asking
now. Recommendation: CUDA 12.6 Update 1 or 2, which matches the installed driver, installed to D:
or E: because C: has 20 GB free. May I install it when M3 starts, or will you?

**C2. The kill criterion needs three definitions.**

- *Which CPU reference?* The M1 reference computes intervals on one thread and is built to be
  right, not fast. Beating it by 10x would prove little. Recommendation: compare against an
  optimized multi-threaded float64 CPU path that passes the same tests, and report the
  single-thread reference as well.
- *Which hardware?* A GTX 1080 from 2016 against a 6-core i7-8700K. Schnös 2021 reported 18 to 25x
  on a Tesla V100 against sequential code, and under 2x on a laptop GPU. Recommendation: state the
  criterion for this pair, and say whether a result on a newer card should also be sought.
- *What is "equal error"?* Recommendation: the largest certified surface deviation over the whole
  machined surface, with the voxel or dexel baseline refined until it reaches the same figure, and
  time and memory reported at that point. A voxel grid matching a sub-micron bound over a
  100 mm part may not fit in memory at all. If so, that is itself the result, and the comparison
  would also be reported at the finest resolution the baseline can reach.

**C3. How far must identity go when an edit splits a face?** The core identifies a surface point by
(node, face of that node, instance), which survives any edit. It does not yet give separate names
to the pieces when another feature cuts one face in two. Recommendation: enough for M1 to M6,
required in M7 only if you choose feature history in A3.

**C4. NanoVDB.** The brief says to ask about its licence before adopting it. I have not checked its
current terms. Recommendation: I check and report at the start of M3, and build nothing on it
before you answer.

**C5. Licence of this project's own code.** None has been chosen and no licence file exists. It
does not block anything now.

## D. Reading that is still owed

**D1. Two papers could not be found:** Hasegawa 2018 and Kabaldin 2020. The brief's figures
"Booleans about 1.4% of runtime, about 56% distance sampling" come from the first and are
unverified. Can you supply them? `docs/refs/MISSING.md` has the file names to use.

**D2. Four papers I added are not read yet** because no open copy could be downloaded: Hart 1996
(sphere tracing), Barbier 2025 (Lipschitz pruning), Dekkers 2004 (Lipschitz blends), Saye 2015
(quadrature for mass properties), plus Farjana 2018 (persistent naming). Hart and Barbier should be
read before the distance-class rules and the M2 culling rule are frozen. Links are in `MISSING.md`.

**D3. libfive and nTop.** From slides and public pages I found no certified error bound and no
persistent identity in either, but I did not review libfive's source or nTop's full documentation.
Recommendation: do that properly before any external claim of a differentiator, at the latest
before M7.

**D4. Section 4 of the brief should be corrected in one place.** "Volumetric field-based
subtractive toolpaths are not established" is too strong: Dutta 2025 demonstrates field-based
5-axis roughing layers, though sampled and without guarantees or engagement control. M5 is still
the riskiest milestone, for a narrower reason. I have not edited the brief, which is kept verbatim.
