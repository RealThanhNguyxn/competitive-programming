const MOD = 1000000007 
func waysToFillArray(queries [][]int) []int {
    fact:=make([]int64,100001)
    fact[0]=1
    for i:=1;i<len(fact);i++{
        fact[i]=(fact[i-1]*(int64(i)))%MOD
    }
    pow := func(a int64, b int, mod int) int64{
    res := int64(1)
    a %= int64(mod)
    for b > 0 {
        if b%2 == 1 {
            res = (res * a) % int64(mod)
        }
        a = (a * a) % int64(mod)
        b/=2
    }
    return res
    }
    modInverse := func(a int64) int64 {
        return pow(a, MOD-2, MOD)
    }
    inverseFact:=make([]int64,100001)
    inverseFact[100000]= modInverse(fact[100000])
    for i := 99999; i >= 0; i-- {
    inverseFact[i] = (inverseFact[i+1] * int64(i+1)) % MOD
    }
    nCr:=func(n,r int)int{
        a:=fact[n]
        b:=(inverseFact[r]*inverseFact[n-r])%MOD
        return int((a*b)%MOD)
    }
    spf := make([]int, 100001)
	for i := 2; i < len(spf); i++ {
		if spf[i] == 0 {
			for j := i; j < len(spf); j += i {
				if spf[j] == 0 {
					spf[j] = i
				}
			}
		}
	}
    factorize:=func(spf []int,x int64)map[int]int{
    factors := make(map[int]int)
	for x > 1 {
		p := spf[int(x)]
		factors[p]++
		x /= int64(p)
	}
	return factors
    }
    res:=make([]int,len(queries))
    for i,num:=range queries{
        n,m:=num[0],num[1]
        factories:=factorize(spf,int64(m))
        maxi:=1
        for _,e:=range factories{
            maxi=(maxi*nCr(n+e-1,e))%MOD
        }
    res[i]=maxi
    }
   return res
}

