/**
 * @param {Function} fn
 * @return {Function}
 */
function memoize(fn) {
    const cache = new Map();
    const RESULT_KEY = Symbol('result')
    
    return function(...args) {
        let currentLevel = cache;


    for (const arg of args){
        if (!currentLevel.has(arg)){
            currentLevel.set(arg, new Map());
        }
        currentLevel = currentLevel.get(arg);
    }
    if (currentLevel.has(RESULT_KEY)) {
            return currentLevel.get(RESULT_KEY);
    
    }
        const result = fn(...args);
        currentLevel.set(RESULT_KEY, result);
        
        return result;

    }
}


/** 
 * let callCount = 0;
 * const memoizedFn = memoize(function (a, b) {
 *	 callCount += 1;
 *   return a + b;
 * })
 * memoizedFn(2, 3) // 5
 * memoizedFn(2, 3) // 5
 * console.log(callCount) // 1 
 */
