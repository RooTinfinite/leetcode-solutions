impl Solution {
    pub fn toggle_light_bulbs(bulbs: Vec<i32>) -> Vec<i32> {
        std::iter::successors(
            Some(bulbs.into_iter().fold(0u128, |f, b| f ^ 1 << b)),
            |b| Some(b >> 1),
        )
        .take(101)
        .zip(0..)
        .filter_map(|(b, i)| (b & 1 == 1).then_some(i))
        .collect()
    }
}