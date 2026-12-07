import re
import sys

for line in sys.stdin:
    m = re.fullmatch(r"landing: r\[(\d+)\] = (\d+)", line.strip())
    if m and int(m[1]) <= 10**17:
        print(m[1], m[2])
