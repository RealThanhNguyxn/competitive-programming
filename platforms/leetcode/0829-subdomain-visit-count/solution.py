class Solution:
    def subdomainVisits(self, cpdomains: list[str]) -> list[str]:
        counts = {}
        for entry in cpdomains:
            rep, domain = entry.split()
            count = int(rep)
            parts = domain.split(".")
            for i in range(len(parts)):
                subdomain = ".".join(parts[i:])
                counts[subdomain] = counts.get(subdomain, 0) + count
        return [f"{count} {domain}" for domain, count in counts.items()]

