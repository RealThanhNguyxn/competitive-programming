

function vowelsAndConsonants(s) {
    const vowels = "aeiou";

    // In vowels trước
    for (let i = 0; i < s.length; i++) {
        if (vowels.includes(s[i])) {
            console.log(s[i]);
        }
    }

    // In consonants sau
    for (let i = 0; i < s.length; i++) {
        if (!vowels.includes(s[i])) {
            console.log(s[i]);
        }
    }
}

