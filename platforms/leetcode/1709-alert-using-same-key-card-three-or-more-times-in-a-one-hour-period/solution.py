from collections import defaultdict


class Solution:
    def alertNames(self, keyName: list[str], keyTime: list[str]) -> list[str]:
        times = defaultdict(list)
        for name, time in zip(keyName, keyTime):
            hours, minutes = time.split(":")
            times[name].append(int(hours) * 60 + int(minutes))

        alerts = []
        for name, minutes_list in times.items():
            minutes_list.sort()
            for i in range(len(minutes_list) - 2):
                if minutes_list[i + 2] - minutes_list[i] <= 60:
                    alerts.append(name)
                    break

        return sorted(alerts)
