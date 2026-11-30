/**
 * @param {number[]} rain
 * @return {string[]}
 */
var assignUmbrella = function(rain) {
    let r = [];
    let alice = 0, bob = 0;

    for (let i = 0; i < rain.length; i++) {
        if (rain[i] === 1 && i + 1 === rain.length) {
            r.push("Bob");
            bob++;
            break;
        }

        if (rain[i] === 0) {
            r.push("None");
        } else {
            if (rain[i] === 1 && rain[i + 1] === 1) {
                if (alice <= bob) {
                    r.push("Alice");
                    alice++;
                } else {
                    r.push("Bob");
                    bob++;
                }
            } else if (rain[i] === 1 && rain[i + 1] !== 1) {
                r.push("Bob");
                bob++;
            }
        }
    }

    return r;
}