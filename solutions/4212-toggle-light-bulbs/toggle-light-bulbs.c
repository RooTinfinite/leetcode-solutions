int* toggleLightBulbs(int* bulbs, int bulbsSize, int* returnSize) {
    bool on[101] = {false};
    int* ans = malloc(bulbsSize * sizeof(int));
    *returnSize = 0;
    for (int i = 0; i < bulbsSize; ++i) {
        int bulb = bulbs[i];
        on[bulb] = !on[bulb];
    }
    for (int i = 1; i <= 100; ++i) {
        if (on[i]) {
            ans[(*returnSize)++] = i;
        }
    }
    return ans;
}