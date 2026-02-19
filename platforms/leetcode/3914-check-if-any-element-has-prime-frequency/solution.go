func checkPrimeFrequency(nums []int) bool {
    mp := [101]int{}
    for _, n := range nums {
        mp[n]++
    }
    for _, n := range mp {
        if n > 1 && isSimple(n) {
            return true
        }
    }
    return false
}

func isSimple(x int) bool {
    for i := 2; i < x; i++ {
        if x % i == 0 {
            return false
        }
    }
    return true
}
