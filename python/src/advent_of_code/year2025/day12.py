from dataclasses import dataclass
from time import time_ns

import numpy as np
from scipy.optimize import Bounds, LinearConstraint, milp
from scipy.sparse import csc_matrix

from advent_of_code.infra import read_input, report_times

type Cell = tuple[int, int]
type Orientation = tuple[Cell, ...]


@dataclass(frozen=True)
class Shape:
    area: int
    max_dim: int
    orientations: tuple[Orientation, ...]


@dataclass(frozen=True)
class Region:
    width: int
    height: int
    counts: tuple[int, ...]


def normalize_cells(cells: set[Cell]) -> Orientation:
    min_row = min(r for r, _ in cells)
    min_col = min(c for _, c in cells)
    return tuple(sorted((r - min_row, c - min_col) for r, c in cells))


def parse_shape(block: str) -> Shape:
    grid = block.splitlines()[1:]
    base = {(r, c) for r, row in enumerate(grid) for c, ch in enumerate(row) if ch == "#"}

    orientations: set[Orientation] = set()
    current = base
    for _ in range(4):
        reflected = {(r, -c) for r, c in current}
        orientations.add(normalize_cells(current))
        orientations.add(normalize_cells(reflected))
        current = {(c, -r) for r, c in current}

    max_dim = max(len(grid), *(len(row) for row in grid))
    return Shape(area=len(base), max_dim=max_dim, orientations=tuple(sorted(orientations)))


def parse_input(raw_input: str) -> tuple[list[Shape], list[Region]]:
    blocks = raw_input.strip().split("\n\n")
    shapes = [parse_shape(block) for block in blocks[:-1]]

    regions: list[Region] = []
    for line in blocks[-1].splitlines():
        size_part, counts_part = line.split(": ")
        width_str, height_str = size_part.split("x")
        counts = tuple(int(count) for count in counts_part.split())
        regions.append(Region(width=int(width_str), height=int(height_str), counts=counts))

    return shapes, regions


def iter_placements(shape: Shape, width: int, height: int) -> list[list[int]]:
    placements: list[list[int]] = []
    for orientation in shape.orientations:
        orient_height = max(r for r, _ in orientation) + 1
        orient_width = max(c for _, c in orientation) + 1
        for r0 in range(height - orient_height + 1):
            placements.extend(
                [(r0 + dr) * width + (c0 + dc) for dr, dc in orientation]
                for c0 in range(width - orient_width + 1)
            )
    return placements


def can_fit_exact(region: Region, shapes: list[Shape]) -> bool:
    n_cells = region.width * region.height
    active = [(idx, count) for idx, count in enumerate(region.counts) if count > 0]
    if not active:
        return True

    rows: list[int] = []
    cols: list[int] = []
    data: list[int] = []
    var_idx = 0

    for shape_row_offset, (shape_idx, _count) in enumerate(active):
        placements = iter_placements(shapes[shape_idx], region.width, region.height)
        if not placements:
            return False
        shape_constraint_row = n_cells + shape_row_offset
        for cells in placements:
            rows.extend(cells)
            rows.append(shape_constraint_row)
            cols.extend([var_idx] * (len(cells) + 1))
            data.extend([1] * (len(cells) + 1))
            var_idx += 1

    n_constraints = n_cells + len(active)
    matrix = csc_matrix((data, (rows, cols)), shape=(n_constraints, var_idx))
    required_counts = [count for _, count in active]
    lower_bounds = np.array([0] * n_cells + required_counts, dtype=float)
    upper_bounds = np.array([1] * n_cells + required_counts, dtype=float)

    result = milp(
        c=np.zeros(var_idx),
        integrality=np.ones(var_idx),
        bounds=Bounds(lb=0, ub=1),
        constraints=LinearConstraint(matrix, lower_bounds, upper_bounds),
    )
    return bool(result.success)


def can_fit_region(region: Region, shapes: list[Shape]) -> bool:
    required_area = sum(
        shape.area * count for shape, count in zip(shapes, region.counts, strict=True)
    )
    if required_area > region.width * region.height:
        return False

    box_size = max(shape.max_dim for shape in shapes)
    if sum(region.counts) <= (region.width // box_size) * (region.height // box_size):
        return True

    return can_fit_exact(region, shapes)


def day12() -> None:
    start = time_ns()

    # read and parse file
    raw_input = read_input(2025, 12, example=False)
    shapes, regions = parse_input(raw_input)
    file_read_time = time_ns() - start

    # part 1
    print(sum(can_fit_region(region, shapes) for region in regions))
    part1_time = time_ns() - start

    # part 2
    part2_time = part1_time

    # report times
    report_times(file_read_time, part1_time, part2_time)


if __name__ == "__main__":
    day12()
