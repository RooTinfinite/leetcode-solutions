public class Solution {
    public string ReplaceDigits(string s) {
        char[] arr = s.ToCharArray();
        for (int i = 1; i < arr.Length; i += 2) {
            arr[i] = (char)(arr[i - 1] + (arr[i] - '0'));
        }
        return new string(arr);
    }
}