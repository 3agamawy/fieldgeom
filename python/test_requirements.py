"""Run by ctest: python test_requirements.py <tests/data>.

Requirements as code from Python (docs/specs/STEP_34.md, marks 180 and 184): the answer is the
engine's own, byte for byte what `fg require --json` prints, and a batch of versions gives every
version the bytes it gives alone. FG_CLI is the `fg` program.
"""

import importlib.util
import json
import os
import subprocess
import sys
import time
from pathlib import Path

import fieldgeom as fg

folder = Path(sys.argv[1]) / "requirements"
repository = Path(__file__).resolve().parent.parent
plate_file = folder / "plate.shape.json"
jaw_file = folder / "jaw.shape.json"
asked_file = folder / "plate.requirements.json"

engine = fg.Engine(threads=2, gpu=False)
plate = engine.load(plate_file)
jaw = engine.load(jaw_file)
asked = asked_file.read_text("utf-8")

# --- mark 184: the bytes of the command line, which are the API's (tests/cli_test.cpp) ----------
answer = engine.require(plate, asked, bodies={"jaw": jaw})
command = [os.environ["FG_CLI"], "require", str(plate_file), str(asked_file), "--body",
           "jaw=" + str(jaw_file), "--json"]
ran = subprocess.run(command, capture_output=True)
assert ran.returncode == 0, ran.stderr.decode()
printed = ran.stdout.decode("utf-8").replace("\r\n", "\n")
assert answer.text == printed, "Python and fg require give different bytes"
assert answer.ok and len(answer) == 7 and not answer.failed()
assert answer["holes"]["proof"] == "everywhere" and answer["walls"]["proof"] == "at_points"
assert abs(answer["holes"]["value"] - 20 / 6) <= answer["holes"]["bound"]
assert "seconds" not in answer.text and answer.seconds > 0
# The three ways to hand over a requirements file give the same answer.
assert engine.require(plate, asked_file, bodies={"jaw": jaw}).text == answer.text
assert engine.require(plate, json.loads(asked), bodies={"jaw": jaw}).text == answer.text
print("[ measured ] Engine.require: %d bytes, the bytes of fg require --json, in %.2f s"
      % (len(answer.text), answer.seconds))

# --- the report and the file against their published schemas -------------------------------------
spec = importlib.util.spec_from_file_location("check", repository / "tools" / "check_shape_schema.py")
check = importlib.util.module_from_spec(spec)
spec.loader.exec_module(check)
specs = repository / "docs" / "specs"
file_schema = check.strict_json((specs / "requirements_v1.schema.json").read_text("utf-8"))
report_schema = check.strict_json((specs / "verdicts_v1.schema.json").read_text("utf-8"))
assert check.check_text(asked, file_schema) == [], check.check_text(asked, file_schema)
assert check.check_text(answer.text, report_schema) == [], check.check_text(answer.text, report_schema)
unknown = asked.replace('"wall_thickness"', '"flatness"')
assert check.check_text(unknown, file_schema) != [], "the schema takes a kind that is not one"

# --- a requirement that is not met, and one without its target -----------------------------------
thin = engine.require(plate.changed(hole_d=4.0), asked, bodies={"jaw": jaw})
assert not thin.ok and [v["name"] for v in thin.failed()] == ["holes"]
assert thin["holes"]["answer"] == "no" and abs(thin["holes"]["value"] - 5.0) <= thin["holes"]["bound"]
alone = engine.require(plate, asked)
assert alone["jaw gap"]["target"] is False and alone["jaw gap"]["answer"] != "yes"
try:
    engine.require(plate, asked.replace("wall_thickness", "flatness"))
    raise AssertionError("a file with an unknown kind was answered")
except fg.Error as refused:
    assert '"walls"' in str(refused) and "flatness" in str(refused), str(refused)

# --- mark 180: a batch of versions --------------------------------------------------------------
coarse = json.loads(asked)
coarse["spacing"] = 5.0
versions = [{"hole_d": 4.0 + 0.5 * i, "pocket_y": -3.0 + i} for i in range(8)]
start = time.perf_counter()
batch = engine.require(plate, coarse, bodies={"jaw": jaw}, versions=versions)
together = time.perf_counter() - start
assert len(batch) == len(versions)
for sizes, verdicts in zip(versions, batch):
    one = engine.require(plate.changed(**sizes), coarse, bodies={"jaw": jaw})
    assert one.text == verdicts.text, "a version in a batch differs from the version alone: %r" % sizes
passed = sum(1 for verdicts in batch if verdicts.ok)
print("[ measured ] %d versions in one call from Python: %.2f s, %d meet every requirement, each "
      "the bytes it gives alone" % (len(versions), together, passed))
try:
    engine.require(plate, asked, versions=[{"no_such_size": 1.0}])[0]["holes"]
except fg.Error:
    pass
else:
    bad = engine.require(plate, asked, versions=[{"no_such_size": 1.0}])[0]
    assert not bad.ok and "cannot be built" in bad.report["note"], bad.report["note"]
print("requirements from Python: ok")
