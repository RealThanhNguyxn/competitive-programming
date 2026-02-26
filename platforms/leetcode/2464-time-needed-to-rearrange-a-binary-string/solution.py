class Solution:
    def secondsToRemoveOccurrences(self, s: str) -> int:

        # count = 0
        # while '01' in s:
        #     s = s.replace('01', '10')
        #     count+=1
        # return count

        zeros = 0
        seconds = 0
        for c in s:
            if c == '0':
                zeros += 1
            elif c == '1' and zeros > 0:  # c == '1' with zeros to its left
                seconds = max(seconds + 1, zeros)
        return seconds
