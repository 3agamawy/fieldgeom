# fieldgeom

GPU-native, field-based geometry engine for design and manufacturing (C++20 library, GPU backend,
Python bindings, CLI, benchmark harness).

**The full brief is `docs/PROJECT_BRIEF.md`. Read it before doing anything.** It is the authority;
this file only restates the parts that must never be forgotten. Current status and the next gate are
in `docs/TASKS.md`.

## Decisions already made (brief section 2)

- Source of truth: analytic composite fields. ADF/bricks are a cache.
- 3D-native. No 2D slicing.
- One model for all uses: the field graph IS the design model. It must be parametric (named
  parameters), editable, serializable (deterministic, versioned format) and diffable.
- Every result carries an error bound. Interval arithmetic for bounds and culling, not sampled
  culling.
- Persistent identity from day one: each surface patch maps back to the primitive, feature or tool
  move that created it, and that identity must survive edits.
- CPU reference implementation first, in float64. The GPU must match it within the stated bound.
- Local coordinate frame per brick for FP32 precision on the GPU.
- Sign convention: NEGATIVE inside (union = min). State it at the top of every API file. Several
  reference papers use positive inside.
- Units: millimetres. Deterministic, seeded, no hidden global state.

## Working agreements (brief section 8)

- Plan first. Ask the user about any fork that is expensive to undo.
- Tests before implementation. Every accuracy or speed claim comes from a test or benchmark that was
  actually run, with the numbers shown.
- Never state a number that was not measured. Say what could not be verified.
- Keep `docs/DECISIONS.md` (engineering rationale) and `docs/OPEN_QUESTIONS.md` current.
- Small commits, one concern each.
- Confirm pass criteria with the user before each milestone starts. Do not start a milestone that
  has not been approved.

## Other standing rules from the brief

- Legal or patent observations: one line in chat only. Never in the repo, commits or docs.
- Ask before copying third-party code or documents, or adopting a dependency whose license would
  constrain us. Reference PDFs live in `docs/refs/` and are never committed; never copy their text
  or figures into code or docs.
- Keep the spatial structure, the swept-volume method and all GPU code behind interfaces.
- Do not install anything large without asking.

## Build and test (Windows, MSVC)

```powershell
./tools/build.ps1                    # configure + build + run tests (loads the MSVC environment itself)
./tools/build.ps1 -Preset clang-cl   # second compiler; run both before committing
./tools/build.ps1 -Bench -Format     # also run the benchmark harness and the format check
```

Details, other platforms and the toolchain inventory: `docs/ENVIRONMENT.md`.
