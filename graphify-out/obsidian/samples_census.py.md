---
source_file: "tools/samples_census.py"
type: "code"
community: "Python Tools and Fixtures"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Python_Tools_and_Fixtures
---

# samples_census.py

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tools/samples_census.py](vscode://file/C:/Users/3agamawy/fieldgeom/tools/samples_census.py) · 75 lines

Recent commits:

- 2026-12-03 · `b3f32cb` · tools: headless check of view pages, census over a set of model files

Opening comment:

```python
"""What the reader makes of a set of model files, added up: for the P1 report and the gates.

  python -I tools/samples_census.py <fg executable> <file>...

Runs `fg inspect --json` on each file and prints: the totals of faces and edges by kind (how much
is freeform), the types that were reported instead of converted, and the diagnostic codes.
The files are data: nothing in them is run, and their paths are passed as arguments only.
"""
```

> [!abstract]- Full source (75 lines)
> ```python
> #!/usr/bin/env python3
> """What the reader makes of a set of model files, added up: for the P1 report and the gates.
>
>   python -I tools/samples_census.py <fg executable> <file>...
>
> Runs `fg inspect --json` on each file and prints: the totals of faces and edges by kind (how much
> is freeform), the types that were reported instead of converted, and the diagnostic codes.
> The files are data: nothing in them is run, and their paths are passed as arguments only.
> """
> import collections
> import json
> import os
> import subprocess
> import sys
> import time
>
>
> def main(argv):
>     if len(argv) < 3:
>         print(__doc__)
>         return 1
>     fg, files = os.path.abspath(argv[1]), argv[2:]
>     faces, edges = collections.Counter(), collections.Counter()
>     types = collections.Counter()      # type -> instances reported
>     in_files = collections.Counter()   # type -> files it was reported in
>     codes = collections.Counter()
>     code_files = collections.Counter()
>     totals = collections.Counter()
>     slowest = (0.0, '')
>     for path in files:
>         start = time.perf_counter()
>         run = subprocess.run([fg, 'inspect', path, '--json'], capture_output=True)
>         took = time.perf_counter() - start
>         slowest = max(slowest, (took, path))
>         if run.returncode not in (0, 2):
>             print('FAILED (exit %d): %s: %s' % (run.returncode, path,
>                                                run.stderr.decode('utf-8', 'replace').strip()))
>             totals['files that could not be read'] += 1
>             continue
>         report = json.loads(run.stdout.decode('utf-8'))
>         s = report['summary']
>         totals['files'] += 1
>         for key in ('parts', 'solids', 'solids_closed', 'faces', 'edges', 'faces_not_exact',
>                     'errors', 'warnings'):
>             totals[key] += s[key]
>         totals['files without a solid'] += 1 if s['solids'] == 0 else 0
>         totals['edges not measured'] += s['box']['edges_not_measured']
>         faces.update(s['faces_by_kind'])
>         edges.update(s['edges_by_kind'])
>         for c in report['census']:
>             if c['treatment'] in ('unsupported', 'unknown', 'deferred') and c['reported']:
>                 name = '%s (%s)' % (c['type'], c['treatment'])
>                 types[name] += c['reported']
>                 in_files[name] += 1
>         for c in report['diagnostics']['by_code']:
>             codes[c['code']] += c['count']
>             code_files[c['code']] += 1
>
>     print('totals: ' + ', '.join('%d %s' % (v, k) for k, v in totals.items()))
>     for title, kinds in (('faces', faces), ('edges', edges)):
>         n = sum(kinds.values()) or 1
>         print('%s by kind: ' % title + ', '.join(
>             '%s %d (%.1f%%)' % (k, v, 100.0 * v / n) for k, v in kinds.most_common() if v))
>     print('slowest file: %.2f s for %s (the whole tool run, starting the program included)' % slowest)
>     print('reported instead of converted (instances, files):')
>     for name, n in types.most_common():
>         print('  %7d  %3d  %s' % (n, in_files[name], name))
>     print('diagnostics (count, files):')
>     for code, n in codes.most_common():
>         print('  %7d  %3d  %s' % (n, code_files[code], code))
>     return 0
>
>
> if __name__ == '__main__':
>     sys.exit(main(sys.argv))
> ```
<!-- context:end -->

## Connections
- [[Json]] - `imports` [EXTRACTED]
- [[What the reader makes of a set of model files, added up for the P1 report and…]] - `rationale_for` [EXTRACTED]
- [[collections]] - `imports` [EXTRACTED]
- [[main()_5]] - `contains` [EXTRACTED]
- [[os]] - `imports` [EXTRACTED]
- [[subprocess]] - `imports` [EXTRACTED]
- [[sys]] - `imports` [EXTRACTED]
- [[time]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Python_Tools_and_Fixtures