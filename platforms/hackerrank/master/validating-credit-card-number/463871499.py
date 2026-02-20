import re

n = int(input())

for _ in range(n):
    card = input().strip()
    
    # 1. Check if the card matches the exact structural format required
    # It must start with 4, 5, or 6 and be exactly 16 digits (with or without hyphens every 4 digits)
    if re.match(r"^[456]([0-9]{15}|[0-9]{3}-[0-9]{4}-[0-9]{4}-[0-9]{4})$", card):
        
        # Strip the hyphens to check the sequence of raw digits
        card_no_hyphens = card.replace("-", "")
        
        # 2. Check for 4 or more consecutive repeated digits
        if re.search(r"(\d)\1{3}", card_no_hyphens):
            print("Invalid")
        else:
            print("Valid")
            
    else:
        print("Invalid")
