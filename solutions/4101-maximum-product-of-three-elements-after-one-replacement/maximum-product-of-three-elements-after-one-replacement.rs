impl Solution {
    pub fn max_product(nums: Vec<i32>) -> i64 {
        let mut mx = 0i64;
        let mut mx2 = 0i64;
        for &x in nums.iter() {
            let v = (x as i64).abs();
            if v > mx {
                mx2 = mx;
                mx = v;
            } else if v > mx2 {
                mx2 = v;
            }
        }
        mx * mx2 * 100000
    }
}