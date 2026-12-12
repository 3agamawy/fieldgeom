---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 89"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .of_this_gpu()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Driver::of_this_gpu` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:74](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:74)

```text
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
```
<!-- context:end -->

## Connections
- [[dot-open()_1]] - `calls` [EXTRACTED]
- [[Driver]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89