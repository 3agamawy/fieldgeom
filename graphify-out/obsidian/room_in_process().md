---
source_file: "src/api/gpu_evaluator.cpp"
type: "code"
community: "Community 207"
location: "L444"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_207
---

# room_in_process()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu_evaluator.cpp]] · [src/api/gpu_evaluator.cpp:444](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:444)

```cpp
// What this process may still take: under the limit of the job object it runs in (tools/gentle.ps1
// makes one), else of the memory that is free. Less a margin for everything else it does: the
// reference, the drawings, the files.
std::uint64_t room_in_process(std::string& from) {
  std::uint64_t room = 0;
#ifdef _WIN32
  BOOL in_job = FALSE;
  JOBOBJECT_EXTENDED_LIMIT_INFORMATION job{};
  PROCESS_MEMORY_COUNTERS_EX mine{};
  mine.cb = sizeof mine;
  if (IsProcessInJob(GetCurrentProcess(), nullptr, &in_job) && in_job &&
      QueryInformationJobObject(nullptr, JobObjectExtendedLimitInformation, &job, sizeof job,
                                nullptr) &&
      (job.BasicLimitInformation.LimitFlags & JOB_OBJECT_LIMIT_JOB_MEMORY) != 0 &&
      GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&mine),
                           sizeof mine)) {
    const std::uint64_t limit = job.JobMemoryLimit;
    room = limit > mine.PrivateUsage ? limit - mine.PrivateUsage : 0;
    from = "the limit of the job this program runs in";
  } else {
    MEMORYSTATUSEX status{};
    status.dwLength = sizeof status;
    if (GlobalMemoryStatusEx(&status)) room = status.ullAvailPhys;
    from = "the memory that was free at the start";
  }
#else
  const long pages = sysconf(_SC_AVPHYS_PAGES);
  const long size = sysconf(_SC_PAGESIZE);
  if (pages > 0 && size > 0) room = static_cast<std::uint64_t>(pages) * size;
  from = "the memory that was free at the start";
#endif
  // A quarter, and at least 512 MB, stays for the rest of the work.
  const std::uint64_t margin = std::max<std::uint64_t>(room / 4, std::uint64_t{512} << 20);
  return room > margin ? room - margin : 0;
}
```
<!-- context:end -->

## Connections
- [[CardBudgetCardBudget()]] - `calls` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[string_44]] - `references` [EXTRACTED]
- [[uint64_t_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_207