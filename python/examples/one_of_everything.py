"""Every kind of shape that version 1 of the shape file holds, once.

    python one_of_everything.py one_of_everything.shape.json

The file it writes is tests/data/shape/one_of_everything.shape.json, byte for byte.
"""

import sys

from fieldgeom import shapes


def build():
    d = shapes.Design()
    ball_size = d.param('ball "Ø" <mm>', 0.1 + 0.2)
    d.param("", 1e-300)
    ball = d.sphere(ball_size, name="ball")
    box = d.box(4, 5.5, 123456789.12345679)
    rod = d.cylinder(2, 9)
    pill = d.capsule(1.5, 4)
    tip = d.cone(3, 0, 2)
    ring = d.node("torus", (), (6, 1), suppressed=True)
    floor = d.plane(0, 0, 1, -0.25)
    moved = rod.move(-0.0, 2, 3)
    placed = pill.place((1, 2, 3), (0, 1, 0), (-1, 0, 0), (0, 0, 1))
    larger = tip.scale(2.5)
    grown = ball.offset(0.5)
    all_of_them = d.union(box, moved, placed, larger, ring)
    above_floor = all_of_them & floor
    outside_ball = ~grown
    return d, d.intersection(above_floor, outside_ball, name="everything")


if __name__ == "__main__":
    design, part = build()
    if len(sys.argv) > 1:
        design.save(sys.argv[1], part)
    else:
        sys.stdout.write(design.to_json(part))
