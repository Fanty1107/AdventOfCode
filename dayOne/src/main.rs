use std::{collections::HashMap, fs};

fn parse_to_ints(content: &String) -> Vec<i32> {
    let list = content
        .lines()
        .filter_map(|line| line.trim().parse::<i32>().ok())
        .map(|n| n as i32)
        .collect();
    list
}
fn indexing_all(list: Vec<i32>) -> HashMap<i32, i32> {
    let mut map = HashMap::new();
    for numbers in list.into_iter() {
        *map.entry(numbers).or_insert(0) += 1;
    }
    map
}
fn min_product_three(map: &HashMap<i32, i32>) -> i32 {
    let mut numbers: Vec<(i32, i32)> = map
        .iter()
        .map(|(&number, &times)| (number, times))
        .collect();

    numbers.sort_by(|a, b| a.1.cmp(&b.1));

    numbers
        .iter()
        .take(3)
        .map(|(numbers, _times)| *numbers)
        .product()
}
fn max_product_three(map: &HashMap<i32, i32>) -> i32 {
    let mut numbers: Vec<_> = map.iter().collect();
    numbers.sort_by(|a, b| b.1.cmp(&a.1));

    numbers.iter().take(3).map(|(nums, _times)| *nums).product()
}

fn main() {
    let content = fs::read_to_string("list.txt");
    match content {
        Ok(text) => {
            let list = parse_to_ints(&text);
            let map = indexing_all(list);
            //println!("{:?}", map);
            let max = max_product_three(&map);
            let min = min_product_three(&map);
            println!("{max}");
            println!("{min}");
        }
        Err(e) => eprintln!("{}", e),
    }
}
