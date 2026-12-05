---
source_file: "docs/ENVIRONMENT.md"
type: "concept"
community: "GPU Plan and Thesis Check"
location: "L8"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/GPU_Plan_and_Thesis_Check
---

# Development machine: Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsENVIRONMENT|docs/ENVIRONMENT.md]] › Environment › Summary
> | Item | Value | How it was read |
> |---|---|---|
> | OS | Windows 10 Home, version 10.0.19045, 64-bit | `Get-CimInstance Win32_OperatingSystem` |
> | CPU | Intel Core i7-8700K @ 3.70 GHz, 6 cores / 12 threads | `Get-CimInstance Win32_Processor` |
> | CPU instruction sets | SSE4.2, AVX2 and FMA present. AVX-512 absent | `[System.Runtime.Intrinsics.X86.*]::IsSupported` |
> | RAM | 16 GB (2 x 8 GB modules at 2133 MHz), 15.9 GiB visible to Windows | `Win32_PhysicalMemory`, `Win32_OperatingSystem` |
> | GPU | NVIDIA GeForce GTX 1080 | `nvidia-smi` |
> | GPU driver | 560.94 (Windows driver 32.0.15.6094), WDDM mode | `nvidia-smi`, `Win32_VideoController` |
> | VRAM | 8192 MiB total. 2282 MiB was already in use by desktop applications when measured | `nvidia-smi --query-gpu=memory.total,memory.used` |
> | Compute capability | 6.1 | `nvidia-smi --query-gpu=compute_cap` |
> | Highest CUDA version the driver supports | 12.6 | header line of `nvidia-smi` |
> | CUDA Toolkit / nvcc | **Not installed** (no `nvcc`, no `CUDA_PATH`, no toolkit directory) | `Get-Command nvcc`, `$env:CUDA_PATH` |
> | C++ compiler | MSVC 19.37.32825 for x64 (toolset 14.37.32822), from Visual Studio Build Tools 2022 version 17.7.5 | `vswhere`, `cl` |
> | Second compiler | clang-cl 16.0.5 (bundled with Build Tools, targets the MSVC ABI) | `clang-cl --version` |
> | GCC / MinGW | Not installed | searched PATH and the usual install folders |
> | Windows SDK | 10.0.18362.0, 10.0.19041.0, 10.0.20348.0, 10.0.22621.0 | `C:\Program Files (x86)\Windows Kits\10\Include` |
> | CMake | 3.26.4-msvc4 (bundled with Build Tools, not on PATH) | `cmake --version` inside the MSVC environment |
> | Ninja | 1.11.0 (bundled with Build Tools, not on PATH) | `ninja --version` inside the MSVC environment |
> | clang-format | 16.0.5 (bundled with Build Tools, not on PATH) | `clang-format --version` inside the MSVC environment |
> | Python | 3.12.0 (python.org, default of the `py` launcher, development headers present), 3.10 (python.org), 3.11.4 (Miniconda base, first on PATH) | `py -0p`, `python --version` |
> | conda | 23.5.2 | `conda --version` |
> | Node.js and npm | **Not installed.** `node`, `npm`, `npx`, `yarn`, `pnpm`, `bun` and `deno` are not on PATH, and none of the usual install folders exist (Program Files, nvm, Volta, Scoop, Chocolatey, the conda environments) | `Get-Command`, `Test-Path` |
> | git | 2.42.0.windows.2 | `git --version` |
> | PowerShell | 7.6.10 | `$PSVersionTable` |
> | Free disk space | C: 20.5 GB, D: 930 GB, E: 1268 GB | `Get-PSDrive` |

Open in VS Code: [docs/ENVIRONMENT.md:8](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ENVIRONMENT.md:8)
<!-- context:end -->

## Connections
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - `references` [EXTRACTED]
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - `references` [INFERRED]
- [[Modelled race of an i7-8700K (6 cores, 8 SIMD lanes) and a GTX 1080 (2,560 lanes) rendering one field, from peak specs]] - `references` [INFERRED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/GPU_Plan_and_Thesis_Check