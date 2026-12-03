import re
import email.utils
for _ in range(int(input())):
    line = input()
    name, addr = email.utils.parseaddr(line)
    if re.match(r'^[a-zA-Z][a-zA-Z0-9._-]*@[a-zA-Z]+\.[a-zA-Z]{1,3}$', addr):
        print(email.utils.formataddr((name, addr)))
