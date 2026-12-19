func isPrefixString(s string, words []string) bool {
	i := 0
	n := len(s)
	for _, word := range words {
		for _, ch := range word {
			if i < n && byte(ch) == s[i] {
				i++
			} else {
				// s ended early or the current character does not match
				return false
			}
		}
		if i == n {
			// The prefix condition is satisfied
			return true
		}
	}
	// s still has characters left after all words have been traversed
	return false
}