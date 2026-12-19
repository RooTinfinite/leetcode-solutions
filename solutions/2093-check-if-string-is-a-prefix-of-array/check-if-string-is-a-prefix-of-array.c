bool isPrefixString(char* s, char** words, int wordsSize) {
    int i = 0;
    int n = strlen(s);

    for (int w = 0; w < wordsSize; w++) {
        int len = strlen(words[w]);
        for (int j = 0; j < len; j++) {
            if (i < n && words[w][j] == s[i]) {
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