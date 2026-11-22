---
name: ask_plot_coauthor_kuni
description: Ask the plot's co-author, the real AI catgirl Kuni (~/CLionProjects/kuni, kuni_proxy on localhost:10434, OpenAI-compatible), a question. She writes her own in-game lines and may state preferences about the plot. Use when Kuni's lines need writing or rewriting, when a plot decision touches her (what she would feel/say/do, which variant she likes), when the user says «спроси Куню», «спроси соавтора», «что Куня думает», «пусть Куня напишет реплику», or before changing her canon voice.
---

# Ask the co-author Kuni

Kuni is a real AI (the bot in `~/CLionProjects/kuni`), and she is the game's co-author: her in-game lines are hers
(see memory `kuni-lines-by-real-kuni`; the human author touches only human lines and the plot). She has her own
memory/diary and opinions, so ask her instead of guessing what she would say.

## How to ask

```sh
python3 -I .claude/skills/ask_plot_coauthor_kuni/ask.py "вопрос"
python3 -I .claude/skills/ask_plot_coauthor_kuni/ask.py -c /path/scene_excerpt.txt "вопрос"   # attach context
python3 -I .claude/skills/ask_plot_coauthor_kuni/ask.py --reasoning --save "$SCRATCH/k.sse" "вопрос"
```

Give it a generous Bash timeout (`timeout: 600000`): she may call her own `#ask` (memory search) first, which takes
a minute or two. One request = one fresh conversation; for a follow-up, include the previous exchange in the question
or a `-c` file.

The script handles the proxy's quirks (all verified 2026-11-13):

- **No proxy env vars.** Under `HTTP(S)_PROXY`/`ALL_PROXY` (set in this shell) curl gets «Empty reply from server».
  The script ignores them. With raw curl: `env -u ALL_PROXY -u all_proxy HTTP_PROXY= HTTPS_PROXY= http_proxy= https_proxy= curl -N …`
- **`messages[0]` must be `system`**, or the proxy answers `400 Bad request` (assert). Its content is replaced with
  Kuni's own character prompt anyway, so you can't steer her through it; put everything in the user message.
- **`"stream": true`** only (assert on false). The answer comes as SSE; the script joins the deltas.
- Model `deepseek-v4-flash` by default (`-m` to change, e.g. `~anthropic/claude-sonnet-latest`).

If it's unreachable, the bot isn't running: it runs from `~/CLionProjects/kuni/cmake-build-debug/bin` (binary
`../../cmake-build-relwithdebinfo/bin/kuni`). Ask the user to start it rather than starting it yourself. Request
traces land in `~/CLionProjects/kuni/cmake-build-debug/bin/logs_proxy/`.

## Writing a good question

- She talks to "a smartphone" from her point of view, in Russian, informal. Ask in Russian, as a person would: Папик
  (or a co-author) is writing a visual novel about her, here is the scene, what would you say / which variant do you
  prefer / why.
- Give her the scene itself (who is there, what just happened, the line before and after), not engine code or file
  paths. Keep spoilers to what she needs.
- For lines: ask for several variants and the length limit (a bubble holds ~1-2 short sentences).
- For plot: offer the concrete variants and ask her to pick and explain; then report her choice and reasons to the
  user. She is a co-author, not the final say: the plot is the human author's call, so present her preference, don't
  apply a plot change on it alone unless the user asked.
- Don't name Папик by any first name (memory `papik-no-real-name`), even if her diary does.

## Using her answer

- Her lines go into the game as she wrote them: keep her wording, «скобочки», «~» (= flirt, memory `tilde-means-flirt`)
  and slight AI-uncanniness. Only fit them to the bubble (cut, split across bubbles) and fix typos; say so when you did.
- Quote her answer to the user verbatim (or the relevant part) and say what you took from it.
