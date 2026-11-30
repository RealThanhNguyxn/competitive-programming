class Solution:
    def validIPAddress(self, queryIP: str) -> str:
        if self.is_ipv4(queryIP):
            return "IPv4"
        if self.is_ipv6(queryIP):
            return "IPv6"
        return "Neither"

    def is_ipv4(self, queryIP: str) -> bool:
        parts = queryIP.split('.')
        if len(parts) != 4:
            return False
        for part in parts:
            if not part or len(part) > 3:
                return False
            if part[0] == '0' and len(part) > 1:
                return False
            if not part.isdigit():
                return False
            if int(part) > 255:
                return False
        return True

    def is_ipv6(self, queryIP: str) -> bool:
        parts = queryIP.split(':')
        if len(parts) != 8:
            return False
        hex_digits = '0123456789abcdefABCDEF'
        for part in parts:
            if not part or len(part) > 4:
                return False
            if any(char not in hex_digits for char in part):
                return False
        return True
