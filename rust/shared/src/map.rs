use std::clone::Clone;
use std::fmt::Display;
use std::fs::File;
use std::io::{BufReader, Lines};

#[derive(Clone)]
pub struct Map2D<T> {
    data: Vec<T>,
    width: usize,
    height: usize,
}

impl<T: Clone + Display + ParseElement> Map2D<T> {
    pub fn from_lines(lines: Lines<BufReader<File>>) -> Self {
        let mut data: Vec<T> = vec![];
        let mut width: usize = 0;
        let mut height: usize = 0;

        for line in lines {
            let line = line.expect("Failed to read line");
            if line.is_empty() {
                continue;
            }

            data.extend(line.chars().map(T::parse_element));
            if height == 0 {
                width = data.len();
            }
            height += 1;
        }

        Map2D {
            data,
            width,
            height,
        }
    }

    pub fn index(&self, x: usize, y: usize) -> usize {
        y * self.width + x
    }

    pub fn get(&self, x: impl TryInto<usize>, y: impl TryInto<usize>) -> Option<&T> {
        self.data.get(self.checked_index(x, y)?)
    }

    pub fn set(&mut self, x: impl TryInto<usize>, y: impl TryInto<usize>, value: T) -> bool {
        let Some(index) = self.checked_index(x, y) else {
            return false;
        };
        let Some(cell) = self.data.get_mut(index) else {
            return false;
        };
        *cell = value;
        true
    }

    fn checked_index(&self, x: impl TryInto<usize>, y: impl TryInto<usize>) -> Option<usize> {
        let x = x.try_into().ok()?;
        let y = y.try_into().ok()?;
        if x >= self.width || y >= self.height {
            return None;
        }
        Some(self.index(x, y))
    }

    pub fn print_map(&self) {
        for row in 0..self.height {
            for col in 0..self.width {
                print!("{} ", self.get(col, row).expect("Missing Map2D cell."));
            }
            println!();
        }
        println!();
    }

    pub fn width(&self) -> usize {
        self.width
    }

    pub fn height(&self) -> usize {
        self.height
    }
}

pub trait ParseElement {
    fn parse_element(c: char) -> Self;
}

impl ParseElement for char {
    fn parse_element(c: char) -> Self {
        c
    }
}

impl ParseElement for usize {
    fn parse_element(c: char) -> Self {
        c.to_digit(10).expect("Could not parse char into digit.") as usize
    }
}

impl ParseElement for isize {
    fn parse_element(c: char) -> Self {
        c.to_digit(10).expect("Could not parse char into digit.") as isize
    }
}

impl ParseElement for String {
    fn parse_element(c: char) -> Self {
        c.to_string()
    }
}
