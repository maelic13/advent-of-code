use std::error::Error;
use std::time::Instant;

use aoc_shared::{read_input, report_times};

fn find_shortest_instruction(barcode: &str) -> usize {
    let barcode_bytes = barcode.as_bytes();

    for length in 1..=barcode_bytes.len() {
        let mut instruction = barcode_bytes[0..length].to_vec();
        let mut possible = true;

        'chunk_loop: for chunk in barcode_bytes.chunks(length) {
            for (i, &b) in chunk.iter().enumerate() {
                if b == b'?' {
                    continue;
                }

                if instruction[i] == b'?' {
                    instruction[i] = b;
                } else if instruction[i] != b {
                    possible = false;
                    break 'chunk_loop;
                }
            }
        }

        if possible {
            return length;
        }
    }

    panic!("Could not find shortest instruction.");
}

fn main() -> Result<(), Box<dyn Error>> {
    let start = Instant::now();

    // read and parse file
    let mut input = read_input("2026", "4", false)?;
    let file_read_time = start.elapsed();

    // part 1
    let mut part1_result: usize = 0;
    for line in input.lines() {
        if line.is_empty() {
            continue;
        }
        part1_result += find_shortest_instruction(line);
    }
    let part1_time = start.elapsed();

    // part 2
    input = input.replace("\n", "").replace("\r", "");
    let part2_result: usize = find_shortest_instruction(&input);
    let part2_time = start.elapsed();

    // report results and times
    println!("{part1_result}");
    println!("{part2_result}");
    report_times(file_read_time, part1_time, part2_time);
    Ok(())
}
