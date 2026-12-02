use std::error::Error;
use std::time::Instant;

use aoc_shared::{read_input, report_times};

fn measure_travelled_distance(program: &String) -> usize {
    let mut current_position: usize = 0;
    let mut distance_travelled: usize = 0;

    for target in program.bytes() {
        let position = match target {
            b'r' => 0,
            b'o' => 1,
            b'y' => 2,
            b'g' => 3,
            b'b' => 4,
            b'v' => 5,
            _ => panic!("No matching checkpoint"),
        };

        let wrap_offset = if position <= current_position { 6 } else { 0 };
        let distance = wrap_offset + position - current_position;
        current_position = position;
        distance_travelled += distance;
    }

    distance_travelled
}

fn main() -> Result<(), Box<dyn Error>> {
    let start = Instant::now();

    // read and parse file
    let program = read_input("2026", "2", false)?;
    let file_read_time = start.elapsed();

    // part 1
    let part1_result: usize = measure_travelled_distance(&program);
    let part1_time = start.elapsed();

    // part 2
    let part2_result: usize = 6 * program.len() - 5;
    let part2_time = start.elapsed();

    // report results and times
    println!("{part1_result}");
    println!("{part2_result}");
    report_times(file_read_time, part1_time, part2_time);
    Ok(())
}
