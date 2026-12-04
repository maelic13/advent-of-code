use std::error::Error;
use std::time::Instant;

use aoc_shared::{Map2D, read_input, report_times};

fn count_squares(map: &Map2D<char>, rotations: bool) -> usize {
    let mut square_count: usize = 0;

    for y in 0..map.height() - 1 {
        for x in 0..map.width() - 1 {
            if *map.get(x, y).expect("Bad coordinate.") != '#' {
                continue;
            }

            let y2_end = if rotations {
                (y + x + 1).min(map.height() - 1)
            } else {
                y + 1
            };
            for y2 in y..y2_end {
                let x2_end = (x + map.height() - y2).min(map.width());
                for x2 in (x + 1)..x2_end {
                    if *map.get(x2, y2).expect("Bad coordinate.") != '#' {
                        continue;
                    }
                    if find_square(&map, x, y, x2, y2) {
                        square_count += 1;
                    }
                }
            }
        }
    }

    square_count
}

fn find_square(
    map: &Map2D<char>,
    x: impl TryInto<isize>,
    y: impl TryInto<isize>,
    x2: impl TryInto<isize>,
    y2: impl TryInto<isize>,
) -> bool {
    let x = x.try_into().ok().expect("Conversion failed.");
    let y = y.try_into().ok().expect("Conversion failed.");
    let x2 = x2.try_into().ok().expect("Conversion failed.");
    let y2 = y2.try_into().ok().expect("Conversion failed.");

    match map.get(x - (y2 - y), y + (x2 - x)) {
        Some('#') => {}
        _ => return false,
    }
    match map.get(x2 - (y2 - y), y2 + (x2 - x)) {
        Some('#') => {}
        _ => return false,
    }
    true
}

fn main() -> Result<(), Box<dyn Error>> {
    let start = Instant::now();

    // read and parse file
    let input = read_input("2026", "3", false)?;
    let map: Map2D<char> = Map2D::from_lines(input.lines());
    let file_read_time = start.elapsed();

    // part 1
    let part1_result: usize = count_squares(&map, false);
    let part1_time = start.elapsed();

    // part 2
    let part2_result: usize = count_squares(&map, true);
    let part2_time = start.elapsed();

    // report results and times
    println!("{part1_result}");
    println!("{part2_result}");
    report_times(file_read_time, part1_time, part2_time);
    Ok(())
}
