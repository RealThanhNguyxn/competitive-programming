type CacheKey = [number, number, number, number];

function canMakePalindromeQueries(s: string, queries: number[][]): boolean[] {
    const cache = new Map<string, boolean>();
    const n = s.length;
    const m = queries.length;
    const result: boolean[] = Array(m).fill(false);
    const letterAmount = new Map<string, number>();

    for (let i = 0; i < n / 2; i++) {
        const leftChar = s[i];
        const rightChar = s[i + n / 2];
        letterAmount.set(leftChar, (letterAmount.get(leftChar) || 0) + 1);
        letterAmount.set(rightChar, (letterAmount.get(rightChar) || 0) - 1);
    }

    for (const [, value] of letterAmount.entries()) {
        if (value !== 0) {
            return result;
        }
    }

    for (let i = 0; i < m; i++) {
        result[i] = performQuery(s, queries[i], cache);
    }

    return result;
}

function performQuery(
    s: string,
    query: number[],
    cache: Map<string, boolean>
): boolean {
    const key: CacheKey = [query[0], query[1], query[2], query[3]];
    const cacheKey = key.join(",");

    if (cache.has(cacheKey)) {
        return cache.get(cacheKey)!;
    }

    const n = s.length;
    const half = n / 2;
    const left = new Map<string, number>();
    const right = new Map<string, number>();
    const letters = new Set<string>();

    for (let l = 0; l < half; l++) {
        const r = n - l - 1;
        const inLeftInterval = l >= query[0] && l <= query[1];
        const inRightInterval = r >= query[2] && r <= query[3];

        if (inLeftInterval && inRightInterval) {
            left.set(s[l], (left.get(s[l]) || 0) + 1);
            right.set(s[r], (right.get(s[r]) || 0) + 1);
        } else if (!inLeftInterval && !inRightInterval) {
            if (s[l] !== s[r]) {
                cache.set(cacheKey, false);
                return false;
            }
        } else if (inLeftInterval) {
            left.set(s[l], (left.get(s[l]) || 0) + 1);
            left.set(s[r], (left.get(s[r]) || 0) - 1);
        } else {
            right.set(s[l], (right.get(s[l]) || 0) - 1);
            right.set(s[r], (right.get(s[r]) || 0) + 1);
        }

        letters.add(s[l]);
        letters.add(s[r]);
    }

    for (const letter of letters) {
        const l = left.get(letter) || 0;
        const r = right.get(letter) || 0;
        if (l < 0 || r < 0 || l !== r) {
            cache.set(cacheKey, false);
            return false;
        }
    }

    cache.set(cacheKey, true);
    return true;
}
