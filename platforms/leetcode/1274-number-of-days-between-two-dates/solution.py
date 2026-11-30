class Solution:
    def daysBetweenDates(self, date1: str, date2: str) -> int:
        return abs(self._to_days(date1) - self._to_days(date2))

    def _to_days(self, date: str) -> int:
        year, month, day = map(int, date.split("-"))
        days = (year - 1) * 365 + (year - 1) // 4 - (year - 1) // 100 + (year - 1) // 400
        month_days = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]
        days += sum(month_days[:month - 1]) + day
        if month > 2 and self._is_leap(year):
            days += 1
        return days

    def _is_leap(self, year: int) -> bool:
        return year % 4 == 0 and (year % 100 != 0 or year % 400 == 0)
