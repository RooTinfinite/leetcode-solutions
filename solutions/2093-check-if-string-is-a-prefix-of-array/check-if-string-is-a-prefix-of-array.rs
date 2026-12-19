impl Solution {
    pub fn is_prefix_string(s: String, words: Vec<String>) -> bool {
        let s_bytes = s.as_bytes();
        let mut i = 0;
        let n = s_bytes.len();
        
        for word in &words {
            for ch in word.bytes() {
                if i < n && ch == s_bytes[i] {
                    i += 1;
                } else {
                    // s ended early or the current character does not match
                    return false;
                }
            }
            if i == n {
                // The prefix condition is satisfied
                return true;
            }
        }
        // s still has characters left after all words have been traversed
        false
    }
}