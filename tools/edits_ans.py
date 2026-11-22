#!/usr/bin/env python3
"""Mark EDITS.md headers (## ...) with ✅ and append «Ответ Куни» after the first matching section.
usage: edits_ans.py <header prefix> <answer text>   (answer '-' = only mark)"""
import sys, re
key, text = sys.argv[1], sys.argv[2]
s = open('EDITS.md').read().split('\n')
first = None
for i, l in enumerate(s):
    if l.startswith('## ') and not l.startswith('## ✅') and l[3:].startswith(key):
        s[i] = '## ✅ ' + l[3:]
        if first is None: first = i
    elif l.startswith('## ✅ ') and l[5:].startswith(key) and first is None:
        first = i
if first is None:
    sys.exit('header not found: ' + key)
if text != '-':
    j = first + 1
    while j < len(s) and not s[j].startswith('## '): j += 1
    k = j
    while k > first + 1 and s[k - 1].strip() == '': k -= 1
    s[k:k] = ['', '**Ответ Куни:** ' + text]
open('EDITS.md', 'w').write('\n'.join(s))
