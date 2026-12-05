---
source_file: "tools/samples_census.py"
type: "code"
community: "Python Tools and Fixtures"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Python_Tools_and_Fixtures
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[samples_census.py]] · [tools/samples_census.py:18](vscode://file/C:/Users/3agamawy/fieldgeom/tools/samples_census.py:18)

```python
def main(argv):
    if len(argv) < 3:
        print(__doc__)
        return 1
    fg, files = os.path.abspath(argv[1]), argv[2:]
    faces, edges = collections.Counter(), collections.Counter()
    types = collections.Counter()      # type -> instances reported
    in_files = collections.Counter()   # type -> files it was reported in
    codes = collections.Counter()
    code_files = collections.Counter()
    totals = collections.Counter()
    slowest = (0.0, '')
    for path in files:
        start = time.perf_counter()
        run = subprocess.run([fg, 'inspect', path, '--json'], capture_output=True)
        took = time.perf_counter() - start
        slowest = max(slowest, (took, path))
        if run.returncode not in (0, 2):
            print('FAILED (exit %d): %s: %s' % (run.returncode, path,
                                               run.stderr.decode('utf-8', 'replace').strip()))
            totals['files that could not be read'] += 1
            continue
        report = json.loads(run.stdout.decode('utf-8'))
        s = report['summary']
        totals['files'] += 1
        for key in ('parts', 'solids', 'solids_closed', 'faces', 'edges', 'faces_not_exact',
                    'errors', 'warnings'):
            totals[key] += s[key]
        totals['files without a solid'] += 1 if s['solids'] == 0 else 0
        totals['edges not measured'] += s['box']['edges_not_measured']
        faces.update(s['faces_by_kind'])
        edges.update(s['edges_by_kind'])
        for c in report['census']:
            if c['treatment'] in ('unsupported', 'unknown', 'deferred') and c['reported']:
                name = '%s (%s)' % (c['type'], c['treatment'])
                types[name] += c['reported']
                in_files[name] += 1
        for c in report['diagnostics']['by_code']:
            codes[c['code']] += c['count']
            code_files[c['code']] += 1

    print('totals: ' + ', '.join('%d %s' % (v, k) for k, v in totals.items()))
    for title, kinds in (('faces', faces), ('edges', edges)):
        n = sum(kinds.values()) or 1
        print('%s by kind: ' % title + ', '.join(
            '%s %d (%.1f%%)' % (k, v, 100.0 * v / n) for k, v in kinds.most_common() if v))
    print('slowest file: %.2f s for %s (the whole tool run, starting the program included)' % slowest)
    print('reported instead of converted (instances, files):')
    for name, n in types.most_common():
        print('  %7d  %3d  %s' % (n, in_files[name], name))
    print('diagnostics (count, files):')
    for code, n in codes.most_common():
        print('  %7d  %3d  %s' % (n, code_files[code], code))
    return 0
```
<!-- context:end -->

## Connections
- [[collections]] - `calls` [EXTRACTED]
- [[samples_census.py]] - `contains` [EXTRACTED]
- [[subprocess]] - `calls` [EXTRACTED]
- [[time]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Python_Tools_and_Fixtures