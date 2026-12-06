const letters = 'abcdefghijklmnopqrstuvwxyz';
// the two neighbours of every letter
const near = Object.fromEntries([...letters].map((ch, i) => [ch, new Set([letters.at(i - 1), letters.at(i - 25)])]));

var resultingString = function(s) {
    const stack = [''];
    for (const ch of s)
        if (near[ch].has(stack.at(-1)))
            stack.pop();
        else
            stack.push(ch);
    return stack.join('');
};