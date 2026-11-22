#!/usr/bin/env python3
"""Ask the real Kuni (kuni_proxy on localhost:10434) a question and print her answer.

Usage:
  ask.py "вопрос"                       # question from argv
  ask.py -c scene.txt -c docs/x.md "вопрос"   # attach context files before the question
  echo "вопрос" | ask.py                # question from stdin
  ask.py --reasoning "вопрос"           # also print her reasoning (to stderr)
  ask.py --save out.sse "вопрос"        # keep the raw SSE stream

Proxy env vars are dropped for the request: under HTTP(S)_PROXY / ALL_PROXY the proxy answers
«Empty reply from server». The proxy replaces the system prompt with Kuni's own and runs her
#ask (memory/diary) tool itself, so a reply can take a minute or two.
"""
import argparse
import json
import os
import sys
import urllib.error
import urllib.request

URL = "http://localhost:10434/v1/chat/completions"


def main() -> int:
    p = argparse.ArgumentParser()
    p.add_argument("question", nargs="*")
    p.add_argument("-c", "--context", action="append", default=[], help="file whose text goes before the question")
    p.add_argument("-m", "--model", default="deepseek-v4-flash")
    p.add_argument("--reasoning", action="store_true", help="print her reasoning to stderr")
    p.add_argument("--save", help="write the raw SSE stream here")
    p.add_argument("--timeout", type=float, default=600)
    a = p.parse_args()

    question = " ".join(a.question).strip() or sys.stdin.read().strip()
    if not question:
        p.error("no question")
    parts = []
    for path in a.context:
        with open(path, encoding="utf-8") as f:
            parts.append(f"<context file=\"{os.path.basename(path)}\">\n{f.read()}\n</context>")
    parts.append(question)

    body = {
        "model": a.model,
        "stream": True,  # the proxy asserts stream=true
        # the proxy asserts messages[0] is system and overwrites its content with Kuni's prompt
        "messages": [{"role": "system", "content": "x"}, {"role": "user", "content": "\n\n".join(parts)}],
    }
    req = urllib.request.Request(URL, data=json.dumps(body, ensure_ascii=False).encode(),
                                 headers={"Content-Type": "application/json"})
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))  # no proxies
    try:
        resp = opener.open(req, timeout=a.timeout)
    except urllib.error.HTTPError as e:
        print(f"kuni_proxy: HTTP {e.code}: {e.read().decode(errors='replace')}", file=sys.stderr)
        return 1
    except (urllib.error.URLError, ConnectionError) as e:
        print(f"kuni_proxy unreachable ({e}). Is kuni running? (port 10434)", file=sys.stderr)
        return 2

    raw = open(a.save, "w", encoding="utf-8") if a.save else None
    content, reasoning = [], []
    for line in resp:
        line = line.decode("utf-8", errors="replace")
        if raw:
            raw.write(line)
        line = line.strip()
        if not line.startswith("data:") or line.endswith("[DONE]"):
            continue
        try:
            d = json.loads(line[5:])
        except json.JSONDecodeError:
            continue
        for ch in d.get("choices", []):
            delta = ch.get("delta", {})
            content.append(delta.get("content") or "")
            reasoning.append(delta.get("reasoning_content") or delta.get("reasoning") or "")
    if raw:
        raw.close()

    if a.reasoning and "".join(reasoning).strip():
        print("--- reasoning ---\n" + "".join(reasoning).strip() + "\n-----------------", file=sys.stderr)
    text = "".join(content).strip()
    if not text:
        print("kuni_proxy: empty answer (see --save for the raw stream)", file=sys.stderr)
        return 3
    print(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
