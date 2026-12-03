# Decisions

Engineering decisions and why they were made. Decisions fixed by the brief (section 2) are in
`CLAUDE.md` and are not repeated. Each entry says whether it is cheap or expensive to change later.
Items marked "confirm" also appear in `OPEN_QUESTIONS.md`.

## Tooling

| # | Decision | Why | Cost to change |
|---|---|---|---|
| T1 | **CMake 3.24 or later, Ninja, CMake presets** | Already installed with the compiler. Presets make the MSVC and clang-cl builds one command each. 3.24 is the first version that lets a dependency be taken from the system or downloaded with one declaration | Cheap |
| T2 | **MSVC is the primary compiler, clang-cl the second** | Both are installed. Two front ends catch non-portable code and differing warnings early. No GCC is installed (see `ENVIRONMENT.md`) | Cheap |
| T3 | **Unit tests: GoogleTest, a release archive pinned by its SHA-256 hash, downloaded by CMake at configure time** (confirm) | Its typed and parameterized suites let one test body run for both scalar types (`double`, `Interval`) and, from M3, for both backends, which is how "the GPU must match the CPU" will be tested. BSD-3-Clause, used only by tests, nothing copied into the repository. Alternatives considered: Catch2 (slower to build), doctest (lightest, but weaker parameterized suites) | Cheap now, moderate once there are many tests |
| T4 | **Property tests: a small in-house seeded generator, no property-testing library** | The properties need domain-specific generators (random field graphs) and domain-specific failure output (the scene). A library would add a dependency for little | Cheap |
| T5 | **Benchmarks: in-house harness, JSON output** | The brief requires accuracy to be reported with speed and comparisons at equal accuracy. A result record therefore needs error and bound fields, and memory, which general harnesses do not carry | Cheap |
| T6 | **Python bindings: nanobind** (confirm) | Smaller and faster-compiling than pybind11, with direct support for exchanging arrays without copies, including arrays on a GPU, which fits the batch API. BSD-3-Clause. Not needed before M2 | Moderate once bindings exist |
| T7 | **clang-format 16** with a committed `.clang-format` | Already installed. One style, no discussion | Cheap |
| T8 | **`tools/build.ps1` is the entry point on Windows** | The compiler, CMake and Ninja are installed but not on PATH. The script finds them and changes nothing on the machine | Cheap |
| T9 | **Dependencies are declared in CMake and pinned by content hash. Nothing third-party is copied into the repository** | Keeps licences and versions explicit and honours the brief's rule about third-party code | Cheap |

Third-party components in use:

| Component | Version | Licence | Used by | Shipped with the library |
|---|---|---|---|---|
| GoogleTest | 1.18.0 (release archive, SHA-256 `6e3191c1...37d8b5`, full value in `tests/CMakeLists.txt`) | BSD-3-Clause | tests only | No |
| pypdf | 7.2.0, in the local `.venv` | BSD-3-Clause | reading the reference PDFs | No |

## Structure

| # | Decision | Why | Cost to change |
|---|---|---|---|
| S1 | **The project lives in its own folder, `fieldgeom`, with namespace `fg`** (confirm) | The session started in your home folder. A repository there would have captured unrelated files. The names are placeholders | Cheap now, grows with every file |
| S2 | **Modules and dependency order as in `ARCHITECTURE.md` section 2** | Keeps the model (graph) free of evaluation code and keeps the cache, sweep method and backend replaceable, as the brief requires | Expensive once M2 exists |
| S3 | **The graph is an immutable value. An edit returns a new version** | No hidden state, safe to share across threads, old versions stay valid for diff and undo | Moderate |
| S4 | **Line endings are LF in the repository, enforced by `.gitattributes`** | Byte-identical files across machines, which deterministic serialization will rely on | Cheap |

## Numerics

| # | Decision | Why | Cost to change |
|---|---|---|---|
| N1 | **Distance class is tracked per side (outside, inside), with a Lipschitz bound** | One class per node hides the most useful fact about stock: its material side is exact. It is also needed to reject offsets that would give the wrong shape | Expensive after M1 |
| N2 | **Tape instructions are whole primitives, not arithmetic operations** | Identity, closest point, class and tight ranges are properties of primitives | Expensive after M1 |
| N3 | **Intervals round outward with `nextafter`. The rounding mode is never changed** | No hidden global state, safe with threads and optimizers. Costs at most one extra unit in the last place per operation | Cheap, it is inside one class |
| N4 | **The CPU reference evaluates points as degenerate intervals** | The reported error bound is then rigorous. A faster plain-float64 path can be added later and tested against it | Cheap |
| N5 | **Kernels use only correctly rounded operations (add, subtract, multiply, divide, square root)** | Makes results reproducible across compilers and makes interval enclosures simple to prove. Trigonometry is confined to building transforms | Moderate |
| N6 | **No fast-math, no fused multiply-add contraction, checked by a test** | Both silently break N3 to N5 | Cheap |
| N7 | **Culling is value-preserving: a primitive is dropped only when ranges prove it cannot win** | Makes "identical with and without culling" true by construction | Moderate |
| N8 | **GPU backend: CUDA 12.x, behind the backend interface** (needs your approval to install) | The only GPU here is an NVIDIA GTX 1080. CUDA offers arithmetic with a chosen rounding direction, which interval bounds on the GPU need. CUDA 13 dropped this card, so 12.x is the ceiling | Moderate, the interface isolates it |

## Process

| # | Decision | Why |
|---|---|---|
| P1 | **Reference papers were taken only from the brief's links and legitimate open copies.** A suggestion made during the work to use a shadow library was not followed, because the brief rules it out | Brief section 10 |
| P2 | **Git author identity is set for this repository only** | No global identity existed and commits need one. Nothing global was changed |
| P3 | **Legal and patent observations are reported in chat only** | Brief section 7 |
