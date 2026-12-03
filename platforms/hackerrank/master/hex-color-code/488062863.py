import re
for _ in range(int(input())):
    line = input()
    if ':' in line:
        part = line.split(':', 1)[1]
        for code in re.findall(r'#[0-9a-fA-F]{3}(?:[0-9a-fA-F]{3})?(?![0-9a-fA-F])', part):
            print(code)
