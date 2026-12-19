public class Solution {
    public bool IsPrefixString(string s, string[] words) {
        int i = 0;
        int n = s.Length;
        foreach (string word in words) {
            foreach (char ch in word) {
                if (i < n && ch == s[i]) {
                    ++i;
                } else {
                    // s ended early or the current character does not match
                    return false;
                }
            }
            if (i == n) {
                // The prefix condition is satisfied
                return true;
            }
        }
        // s still has characters left after all words have been traversed
        return false;
    }
}