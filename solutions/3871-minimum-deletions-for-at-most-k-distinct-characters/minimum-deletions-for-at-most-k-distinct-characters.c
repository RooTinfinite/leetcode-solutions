int cmp(const void* a, const void* b) { return (*(int*)a) - (*(int*)b); }

int minDeletion(char* s, int k) {
    int cnt[26] = {0};
    for (int i = 0; s[i] != '\0'; i++) {
        cnt[s[i] - 'a']++;
    }
    qsort(cnt, 26, sizeof(int), cmp);
    int sum = 0;
    for (int i = 0; i < 26 - k; i++) {
        sum += cnt[i];
    }
    return sum;
}