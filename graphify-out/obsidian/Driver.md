---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# Driver

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Driver` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:62](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:62)

```text
// The driver's calls that put memory behind addresses set aside beforehand, so that a piece of
// memory can grow where it is. They are looked up, not linked: the program must also start where
// there is no driver. `step`: pieces are multiples of it. 0: this GPU cannot do it.
struct Driver {
  decltype(&cuMemAddressReserve) reserve = nullptr;
  decltype(&cuMemAddressFree) unreserve = nullptr;
  decltype(&cuMemCreate) create = nullptr;
  decltype(&cuMemRelease) release = nullptr;
  decltype(&cuMemMap) map = nullptr;
  decltype(&cuMemUnmap) unmap = nullptr;
  decltype(&cuMemSetAccess) access = nullptr;
  CUmemAllocationProp kind{};
  std::size_t step = 0;
  std::size_t total = 0;  // the GPU's memory

  static Driver of_this_gpu() {
    Driver d;
    decltype(&cuDeviceGet) get_device = nullptr;
    decltype(&cuDeviceGetAttribute) attribute = nullptr;
    decltype(&cuMemGetAllocationGranularity) granularity = nullptr;
    const auto find = [](const char* name, auto& call) {
      void* p = nullptr;
      if (cudaGetDriverEntryPoint(name, &p, cudaEnableDefault) != cudaSuccess || p == nullptr) {
        return false;
      }
      call = reinterpret_cast<std::remove_reference_t<decltype(call)>>(p);
      return true;
    };
    int number = 0;
    CUdevice device = 0;
    int can = 0;
    std::size_t step = 0;
    std::size_t free = 0;
    d.kind.type = CU_MEM_ALLOCATION_TYPE_PINNED;
    d.kind.location.type = CU_MEM_LOCATION_TYPE_DEVICE;
    if (find("cuDeviceGet", get_device) && find("cuDeviceGetAttribute", attribute) &&
        find("cuMemGetAllocationGranularity", granularity) &&
        find("cuMemAddressReserve", d.reserve) && find("cuMemAddressFree", d.unreserve) &&
        find("cuMemCreate", d.create) && find("cuMemRelease", d.release) &&
        find("cuMemMap", d.map) && find("cuMemUnmap", d.unmap) &&
        find("cuMemSetAccess", d.access) && cudaGetDevice(&number) == cudaSuccess &&
        get_device(&device, number) == CUDA_SUCCESS &&
        attribute(&can, CU_DEVICE_ATTRIBUTE_VIRTUAL_MEMORY_MANAGEMENT_SUPPORTED, device) ==
            CUDA_SUCCESS &&
        can != 0 && cudaMemGetInfo(&free, &d.total) == cudaSuccess) {
      d.kind.location.id = number;
      if (granularity(&step, &d.kind, CU_MEM_ALLOC_GRANULARITY_MINIMUM) == CUDA_SUCCESS) {
        d.step = step;
      }
    }
    return d;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-add()_18]] - `references` [INFERRED]
- [[dot-close()_1]] - `references` [INFERRED]
- [[dot-of_this_gpu()]] - `method` [EXTRACTED]
- [[dot-open()_1]] - `references` [INFERRED]
- [[CUmemAllocationProp]] - `references` [EXTRACTED]
- [[OnCard]] - `references` [EXTRACTED]
- [[access]] - `defines` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[create]] - `defines` [EXTRACTED]
- [[kind_42]] - `defines` [EXTRACTED]
- [[map_19]] - `defines` [EXTRACTED]
- [[release]] - `defines` [EXTRACTED]
- [[reserve]] - `defines` [EXTRACTED]
- [[size_t_65]] - `references` [EXTRACTED]
- [[step_11]] - `defines` [EXTRACTED]
- [[total_4]] - `defines` [EXTRACTED]
- [[unmap]] - `defines` [EXTRACTED]
- [[unreserve]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89