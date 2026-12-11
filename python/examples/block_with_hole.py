"""A block with a drilled hole, written in Python and saved as a shape file.

    python block_with_hole.py block_with_hole.shape.json

The file it writes is tests/data/shape/block_with_hole.shape.json, byte for byte.
"""

import sys

from fieldgeom import shapes


def build():
    d = shapes.Design()
    hole = d.param("hole_diameter", 10)
    block = d.box(40, 30, 12, name="block")
    drill = d.cylinder(hole, 20, name="drill")
    return d, d.difference(block, drill, name="block with hole")


if __name__ == "__main__":
    design, part = build()
    if len(sys.argv) > 1:
        design.save(sys.argv[1], part)
    else:
        sys.stdout.write(design.to_json(part))
