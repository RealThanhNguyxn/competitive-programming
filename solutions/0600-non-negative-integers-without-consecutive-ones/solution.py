class Solution(object):
	def findIntegers(self, num):
		"""
		:type num: int
		:rtype: int
		"""
		num = list(map(int, bin(num)[2:]))
		oneSmall, zeroSmall, oneEven, zeroEven = 0, 0, 0, 1
		for x in num:
			isOne = x == 1
			(
			oneSmall,
			zeroSmall,
			oneEven,
			zeroEven
			) = (
			zeroSmall,
			zeroSmall + oneSmall + (oneEven if isOne else 0) + (zeroEven if isOne else 0),
			zeroEven if isOne else 0,
			(zeroEven if not isOne else 0) + (oneEven if not isOne else 0)
			)
		return oneSmall + zeroSmall + oneEven + zeroEven
