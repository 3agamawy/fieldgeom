---
source_file: "docs/ENVIRONMENT.md"
type: "document"
community: "GPU Plan and Thesis Check"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/GPU_Plan_and_Thesis_Check
---

# docs/ENVIRONMENT.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/ENVIRONMENT.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ENVIRONMENT.md) · 110 lines

Recent commits:

- 2026-12-03 · `0a26ec7` · Record that Node and npm are not installed
- 2026-12-03 · `453721d` · Record M0 outcome and update the task list
- 2026-12-03 · `91286d8` · Add environment survey

### Full text

#### Environment

Measured on 2026-12-03 on the development machine. Every value below was read from the machine with
the command shown, unless it is marked "from vendor documentation".

##### Summary

| Item | Value | How it was read |
|---|---|---|
| OS | Windows 10 Home, version 10.0.19045, 64-bit | `Get-CimInstance Win32_OperatingSystem` |
| CPU | Intel Core i7-8700K @ 3.70 GHz, 6 cores / 12 threads | `Get-CimInstance Win32_Processor` |
| CPU instruction sets | SSE4.2, AVX2 and FMA present. AVX-512 absent | `[System.Runtime.Intrinsics.X86.*]::IsSupported` |
| RAM | 16 GB (2 x 8 GB modules at 2133 MHz), 15.9 GiB visible to Windows | `Win32_PhysicalMemory`, `Win32_OperatingSystem` |
| GPU | NVIDIA GeForce GTX 1080 | `nvidia-smi` |
| GPU driver | 560.94 (Windows driver 32.0.15.6094), WDDM mode | `nvidia-smi`, `Win32_VideoController` |
| VRAM | 8192 MiB total. 2282 MiB was already in use by desktop applications when measured | `nvidia-smi --query-gpu=memory.total,memory.used` |
| Compute capability | 6.1 | `nvidia-smi --query-gpu=compute_cap` |
| Highest CUDA version the driver supports | 12.6 | header line of `nvidia-smi` |
| CUDA Toolkit / nvcc | **Not installed** (no `nvcc`, no `CUDA_PATH`, no toolkit directory) | `Get-Command nvcc`, `$env:CUDA_PATH` |
| C++ compiler | MSVC 19.37.32825 for x64 (toolset 14.37.32822), from Visual Studio Build Tools 2022 version 17.7.5 | `vswhere`, `cl` |
| Second compiler | clang-cl 16.0.5 (bundled with Build Tools, targets the MSVC ABI) | `clang-cl --version` |
| GCC / MinGW | Not installed | searched PATH and the usual install folders |
| Windows SDK | 10.0.18362.0, 10.0.19041.0, 10.0.20348.0, 10.0.22621.0 | `C:\Program Files (x86)\Windows Kits\10\Include` |
| CMake | 3.26.4-msvc4 (bundled with Build Tools, not on PATH) | `cmake --version` inside the MSVC environment |
| Ninja | 1.11.0 (bundled with Build Tools, not on PATH) | `ninja --version` inside the MSVC environment |
| clang-format | 16.0.5 (bundled with Build Tools, not on PATH) | `clang-format --version` inside the MSVC environment |
| Python | 3.12.0 (python.org, default of the `py` launcher, development headers present), 3.10 (python.org), 3.11.4 (Miniconda base, first on PATH) | `py -0p`, `python --version` |
| conda | 23.5.2 | `conda --version` |
| Node.js and npm | **Not installed.** `node`, `npm`, `npx`, `yarn`, `pnpm`, `bun` and `deno` are not on PATH, and none of the usual install folders exist (Program Files, nvm, Volta, Scoop, Chocolatey, the conda environments) | `Get-Command`, `Test-Path` |
| git | 2.42.0.windows.2 | `git --version` |
| PowerShell | 7.6.10 | `$PSVersionTable` |
| Free disk space | C: 20.5 GB, D: 930 GB, E: 1268 GB | `Get-PSDrive` |

##### What this means

**Nothing had to be installed for M0.** The C++ compiler, CMake, Ninja and clang-format all come
from the existing Visual Studio Build Tools 2022 installation. They are not on PATH, so
`tools/build.ps1` finds the installation with `vswhere`, loads the MSVC environment and then runs
CMake. Nothing was added to PATH and no system setting was changed.

**There is a CUDA-capable GPU, so CUDA is the proposed GPU backend.** The GTX 1080 reports compute
capability 6.1 and the installed driver supports CUDA up to 12.6.

##### What is missing

| Missing | Needed for | Size | Action |
|---|---|---|---|
| CUDA Toolkit (nvcc, headers, runtime libraries) | P3 (GPU evaluation). Not needed for P1 or P2 | Large (multi-GB installer) | **Needs your approval.** Not installed until you say so. I will ask again when P3 is next. See the next section for which version |
| Node.js with npm | P4 (building and testing the browser UI). Not needed for P1 to P3, and not needed to run the engine or its service | Not checked | **Needs your approval.** Not installed until you say so. I will ask when P4 is next |
| GCC or another non-MSVC compiler | Nothing yet. A second compiler family would catch portability problems early | Medium | Optional. clang-cl is already available as a second front end |
| Python packages for bindings and tests (nanobind, numpy, pytest) | The Python bindings, from P2 on | Small | Will go in the project-local `.venv`, not a global Python |

One small thing was installed, inside the project only: a Python virtual environment at `.venv`
(ignored by git) holding `pypdf`, used to extract text from the reference PDFs for reading.

##### CUDA Toolkit: which version, and two cautions

These points are from NVIDIA documentation. They were not verified on this machine because no
toolkit is installed.

- **The toolkit must be a 12.x release.** NVIDIA removed offline compilation and library support
  for the Maxwell, Pascal and Volta architectures (compute capability below 7.5) in CUDA 13.0. The
  GTX 1080 is a Pascal card with compute capability 6.1, so CUDA 13 and later cannot target it.
  ([NVIDIA CUDA features archive](https://docs.nvidia.com/cuda/archive/13.3.0/cuda-features-archive/index.html))
- **CUDA 12.6 Update 1 or Update 2 fits the driver that is installed now.** NVIDIA's release notes
  list a minimum Windows driver of 560.94 for those two updates, and 560.94 is exactly what is
  installed. CUDA 12.6 Update 3 lists 561.17 and the later 12.8 and 12.9 releases need newer
  drivers still, so they would require a driver update first.
  ([CUDA release notes, driver table](https://docs.nvidia.com/cuda/archive/13.0.3/cuda-toolkit-release-notes/index.html))
- **Caution 1, disk space.** Drive C: has 20.5 GB free. The toolkit should be installed to D: or E:.
- **Caution 2, the hardware is a generation that NVIDIA has stopped developing for.** Any speedup
  measured in P3 or at the thesis check (gate G1) is a GTX 1080 number. The brief settles how this
  is handled: the check names this GTX 1080 and the i7-8700K, and whether a newer card is also
  tested is decided before G1 (brief section 10, C2).

I could not confirm from the sources I found which MSVC versions CUDA 12.6 accepts as host compiler.
MSVC 19.37 (Visual Studio 2022 17.7) is older than the toolkit, so it is expected to be accepted,
but that is unverified until the toolkit is installed.

##### GPU backend plan

- All GPU code sits behind the compute-backend interface described in `ARCHITECTURE.md`. The CPU
  float64 reference backend is the only backend built until P3.
- Primary GPU backend: CUDA 12.x, built only when CMake finds the toolkit. The build does not fail
  without it.
- CUDA was chosen over the portable alternatives because it exposes floating-point operations with
  an explicit rounding direction, which interval arithmetic on the GPU needs. If the project later
  has to run on non-NVIDIA hardware, the candidates are Vulkan compute and SYCL. Neither offers
  per-operation directed rounding, so interval bounds there would have to be widened by a fixed
  number of units in the last place instead. The backend interface is designed so that either
  could be added without touching the layers above it.

##### How to build

```powershell
./tools/build.ps1                    # configure, build, run tests (MSVC)
./tools/build.ps1 -Preset clang-cl   # the same with clang-cl
./tools/build.ps1 -Bench             # also run the benchmark harness
./tools/build.ps1 -Format            # also check formatting
./tools/build.ps1 -Clean             # delete this preset's build directory first
```

On other platforms, or from a shell that already has a C++20 compiler, CMake 3.24 or later and
Ninja on PATH:

```sh
cmake --preset default
cmake --build --preset default
ctest --preset default
```
<!-- context:end -->

## Connections
- [[A project-local .venv holding pypdf, ignored by git]] - `references` [EXTRACTED]
- [[Building on Windows with toolsbuild.ps1]] - `references` [EXTRACTED]
- [[CLAUDE]] - `references` [EXTRACTED]
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - `references` [EXTRACTED]
- [[Caution any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for]] - `references` [EXTRACTED]
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - `references` [EXTRACTED]
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - `references` [EXTRACTED]
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - `references` [EXTRACTED]
- [[M0 measured outcome (2026-12-03, commit 4cb9d66) 6 of 6 tests on MSVC and on clang-cl, no warnings]] - `references` [EXTRACTED]
- [[Node.js and npm are not installed; needed for P4]] - `references` [EXTRACTED]
- [[Python 3.12.0 (py launcher), 3.10, and Miniconda 3.11.4 first on PATH]] - `references` [EXTRACTED]
- [[The CUDA Toolkit is not installed; it needs approval, asked when P3 is next]] - `references` [EXTRACTED]
- [[Toolchain from VS Build Tools 2022 MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH]] - `references` [EXTRACTED]
- [[What an item's report contains]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/GPU_Plan_and_Thesis_Check