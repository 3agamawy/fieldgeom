---
source_file: "tools/gentle.ps1"
type: "code"
community: "Community 244"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_244
---

# gentle.ps1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tools/gentle.ps1](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gentle.ps1) · 81 lines

Recent commits:

- 2026-12-09 · `6b8eab316` · gentle: allow up to 10 GB, still never more than free memory less 3 GB
- 2026-12-07 · `826e5e19a` · tools: gentle.ps1 takes 8 processors and leaves whole cores free
- 2026-12-07 · `1540b687a` · tools: gentle.ps1 runs a command with few processors and a memory cap

> [!abstract]- Full source (81 lines)
> ```powershell
> <#
> .SYNOPSIS
>   Runs a command, and everything it starts, with a limit on processors and memory.
> .DESCRIPTION
>   For a computer that cannot take a full load. The command runs at low priority on a few processors.
>   When it wants more memory than it may have it fails, and the computer goes on. The graphics card
>   is not limited.
> .EXAMPLE
>   pwsh tools/gentle.ps1 pwsh -NoProfile -File tools/build.ps1 -Only '^Bricks'
> .EXAMPLE
>   $env:FG_GENTLE_GB = 3; pwsh tools/gentle.ps1 build/default/bench/fg_speed_check.exe part.stp
> #>
> $ErrorActionPreference = 'Stop'
> if ($args.Count -eq 0) { throw 'Give a command to run.' }
> $processors = $env:FG_GENTLE_PROCESSORS ? [int]$env:FG_GENTLE_PROCESSORS : 8
> $gigabytes = $env:FG_GENTLE_GB ? [double]$env:FG_GENTLE_GB : 10
>
> # Always leave 3 GB for everything else.
> $free = (Get-CimInstance Win32_OperatingSystem).FreePhysicalMemory / 1MB
> $gigabytes = [Math]::Min($gigabytes, $free - 3)
> if ($gigabytes -lt 1) { throw ('Only {0:n1} GB of memory is free: not started.' -f $free) }
>
> # The first ones, so that whole cores stay free. At least one processor is left over.
> $processors = [Math]::Max(1, [Math]::Min($processors, [Environment]::ProcessorCount - 1))
> [long]$mask = (1L -shl $processors) - 1
>
> Add-Type -TypeDefinition @'
> using System;
> using System.ComponentModel;
> using System.Runtime.InteropServices;
> public static class Limits {
>   [StructLayout(LayoutKind.Sequential)]
>   struct Extended {
>     public long ProcessTime, JobTime;
>     public uint Flags;
>     public UIntPtr MinSet, MaxSet;
>     public uint Processes;
>     public UIntPtr Affinity;
>     public uint Priority, Scheduling;
>     public ulong Io0, Io1, Io2, Io3, Io4, Io5;
>     public UIntPtr ProcessMemory, JobMemory, PeakProcess, PeakJob;
>   }
>   [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode)]
>   static extern IntPtr CreateJobObjectW(IntPtr security, string name);
>   [DllImport("kernel32.dll", SetLastError = true)]
>   static extern bool SetInformationJobObject(IntPtr job, int kind, ref Extended info, int size);
>   [DllImport("kernel32.dll", SetLastError = true)]
>   static extern bool QueryInformationJobObject(IntPtr job, int kind, ref Extended info, int size, IntPtr got);
>   [DllImport("kernel32.dll", SetLastError = true)]
>   static extern bool AssignProcessToJobObject(IntPtr job, IntPtr process);
>   [DllImport("kernel32.dll")]
>   static extern IntPtr GetCurrentProcess();
>   static IntPtr job;
>   public static void Set(ulong bytes, ulong processors) {
>     job = CreateJobObjectW(IntPtr.Zero, null);
>     var x = new Extended();
>     x.Flags = 0x200 | 0x10 | 0x20;  // memory of all together, processors, priority
>     x.JobMemory = (UIntPtr)bytes;
>     x.Affinity = (UIntPtr)processors;
>     x.Priority = 0x4000;  // below normal
>     if (job == IntPtr.Zero || !SetInformationJobObject(job, 9, ref x, Marshal.SizeOf(x)) ||
>         !AssignProcessToJobObject(job, GetCurrentProcess())) {
>       throw new Win32Exception();
>     }
>   }
>   public static ulong Peak() {
>     var x = new Extended();
>     return QueryInformationJobObject(job, 9, ref x, Marshal.SizeOf(x), IntPtr.Zero) ? (ulong)x.PeakJob : 0;
>   }
> }
> '@
> [Limits]::Set([ulong]($gigabytes * 1GB), [ulong]$mask)
> $env:CMAKE_BUILD_PARALLEL_LEVEL = $processors
> $env:CTEST_PARALLEL_LEVEL = 1
> $command = $args[0]
> $rest = @($args | Select-Object -Skip 1)
> & $command @rest
> $code = $LASTEXITCODE
> Write-Host ('gentle: {0} processors, at most {1:n1} GB allowed, {2:n1} GB asked for' -f
>   $processors, $gigabytes, ([Limits]::Peak() / 1GB))
> exit $code
> ```
<!-- context:end -->

#graphify/code #graphify/EXTRACTED #community/Community_244