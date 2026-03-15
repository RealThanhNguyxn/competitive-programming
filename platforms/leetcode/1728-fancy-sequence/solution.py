class Fancy:
    def __init__(self):
        self.seq = []
        self.add = 0
        self.mul = 1
        self.MOD = 10**9 + 7

    def append(self, val: int) -> None:
        # Tính giá trị gốc x để khi áp dụng mul và add hiện tại, nó sẽ bằng đúng val
        # x = (val - add) * (mul^-1) % MOD
        inv_mul = pow(self.mul, self.MOD - 2, self.MOD)
        real_val = ((val - self.add) * inv_mul) % self.MOD
        self.seq.append(real_val)

    def addAll(self, inc: int) -> None:
        self.add = (self.add + inc) % self.MOD

    def multAll(self, m: int) -> None:
        self.mul = (self.mul * m) % self.MOD
        self.add = (self.add * m) % self.MOD

    def getIndex(self, idx: int) -> int:
        if idx >= len(self.seq):
            return -1
        
        # Áp dụng công thức biến đổi tuyến tính để ra giá trị hiện tại
        return (self.seq[idx] * self.mul + self.add) % self.MOD

# Your Fancy object will be instantiated and called as such:
# obj = Fancy()
# obj.append(val)
# obj.addAll(inc)
# obj.multAll(m)
# param_4 = obj.getIndex(idx)
