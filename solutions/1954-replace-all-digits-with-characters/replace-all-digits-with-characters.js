var replaceDigits = function (s) {
    const arr = s.split("");
    for (let i = 1; i < arr.length; i += 2) {
        arr[i] = String.fromCharCode(
            arr[i - 1].charCodeAt(0) +
                (arr[i].charCodeAt(0) - "0".charCodeAt(0)),
        );
    }
    return arr.join("");
};