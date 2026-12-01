use std::cmp::Reverse;
use std::collections::HashMap;
use std::error::Error;
use std::time::Instant;

use aoc_shared::{read_input, report_times};

fn main() -> Result<(), Box<dyn Error>> {
    let start = Instant::now();

    // read and parse file
    let input = read_input("2026", "1", false)?;

    let mut items: HashMap<usize, usize> = HashMap::new();
    for line in input {
        let line = line?;
        if line.is_empty() {
            continue;
        }
        let value = line.parse::<usize>()?;
        *items.entry(value).or_insert(0) += 1;
    }
    let file_read_time = start.elapsed();

    // part 1
    let mut items_sorted: Vec<_> = items.into_iter().collect();
    items_sorted.sort_unstable_by_key(|(_, count)| Reverse(*count));
    let part1_result: usize = items_sorted[0].0 * items_sorted[1].0 * items_sorted[2].0;
    let part1_time = start.elapsed();

    // part 2
    let part2_result: usize = items_sorted[items_sorted.len() - 1].0
        * items_sorted[items_sorted.len() - 2].0
        * items_sorted[items_sorted.len() - 3].0;
    let part2_time = start.elapsed();

    // report results and times
    println!("{part1_result}");
    println!("{part2_result}");
    report_times(file_read_time, part1_time, part2_time);
    Ok(())
}
