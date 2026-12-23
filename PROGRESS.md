# C & C++ for VoIP — Learning Log

## Profile
- Background: VoIP engineer (Asterisk, FreeSWITCH, OpenSIPS; SIP/SDP/RTP/RTCP)
- C/C++ experience at start (2026-12-05): none
- SIP knowledge is practical (REGISTER, OPTIONS, 408, sngrep), not RFC-level: didn't know RFC 3261 timers (T1, T2, Timer F) on 2026-12-18. Explain protocol details from sngrep/real behaviour, don't assume RFC knowledge
- Other scripting/programming: OpenSIPS script (route, failure_route, reply_route), dialplans, Lua call routing, bash, good knowledge of Python (FastAPI, Flask), PHP (Laravel), Java and JavaScript
- Time available: ~2 hours/day, ~14 hours/week
- Environment: Windows 11 + WSL2 Ubuntu 26.04 (user `nambi`, not root), gcc, git, VS Code with WSL extension. SSH key `nambi-Desktop-wsl` added to GitHub.
- Workspace (since 2026-12-15): /mnt/d/learn-c/c-cpp-voip-journey, WSL user `pulse` (earlier: D:\ClaudeProject\learn-c-cpp-git, user `nambi`)
- GitHub repo: https://github.com/Nambi94444/c-cpp-voip-journey (public, for recruiters)
- Language order: C first → C++ (chosen 2026-12-05)
- Pacing: experienced programmer, new to C → F2–F7 fast (quiz-style); go slow on types/sizes, strings, pointers, memory
- Away from PC: GitHub Codespaces for coding (learner types and runs), Claude Code on the web (claude.ai/code) for lessons, quizzes and review. Mentor skill is in `.claude/skills/`, CLAUDE.md tells Claude to use it. Rule: `git pull` first, `git push` last, on every machine.

## North star (final goal)
- Tool path (accepted 2026-12-05):
  1. Call-quality analyzer (`sipq`): pcap → per-call codec, loss, jitter, one-way audio, MOS
  2. SIP trunk/endpoint monitor (`sipwatch`): OPTIONS pings, alerts, metrics
  3. Lightweight RTP relay
  4. Small SIP router
  5. Mini media server (IVR / recording / conference)
- Use case and scale: (to be written as each tool starts)
- My toolkit libraries so far: none yet

## Current position
- Phase: F (Foundations)
- Lesson or milestone: F3 Arithmetic & input — done (2026-12-14); F3 homework done; bandwidth.c ptime-30 bug fixed (2026-12-15, committed in 3de04bb). F4 if / else / switch — done (2026-12-18). F5 Loops — done (2026-12-19). F6 Functions — done (2026-12-22). F7 Arrays — done (2026-12-23). Next: F8 Strings
- Git level: L1 in progress (.gitignore done; one-file commits with `git add <file>` practised; capital imperative verb now used; still to practise: git diff / git diff --staged, specific messages naming the file and purpose; line endings: `.gitattributes` (`* text=auto eol=lf`) created and all files normalized to LF in c325554 on 2026-12-16; 3de04bb mixed 19 files into one vague commit, a lesson in fixing forward instead of rewriting pushed history). Branch: main
- Debugging level: D1 (errors & printf); first memory-corruption bug (stack smashing) diagnosed 2026-12-14
- Next step: F8 Strings (go slowly). Try: given "Call-ID: a84b4c76e66710@pc33", find the `:`, print the header name and the value (skip the space); then check whether a request line starts with INVITE, BYE or OPTIONS. Rule (b): commit → `git log --oneline -1` → `--amend` if needed → push.

## Foundations checklist
- [x] F1 Hello, SIP          - [ ] F8 Strings
- [x] F2 Variables & types   - [ ] F9 Pointers
- [x] F3 Arithmetic & input  - [ ] F10 Structs
- [x] F4 if / switch         - [ ] F11 Files
- [x] F5 Loops               - [ ] F12 Multiple files & Makefile
- [x] F6 Functions           - [ ] F13 Dynamic memory
- [x] F7 Arrays              - [ ] F14 Debugger
- [ ] Graduation check       - [ ] Bridge to C++ (B1–B7)

## Git levels (see git-workflow.md)
- [x] L0 First push           - [ ] L4 CI, protected main, README, releases
- [ ] L1 Everyday commands   - [ ] L5 Conflicts & rebase
- [ ] L2 Branches & undo     - [ ] L6 Bisect, maintainer habits, upstream PR
- [ ] L3 Pull requests

## Debugging levels (see debugging.md)
- [ ] D1 Errors & printf      - [ ] D5 Network programs (logs, tcpdump, strace)
- [ ] D2 Logic bugs          - [ ] D6 Leaks over time, races, deadlocks, perf
- [ ] D3 gdb, cores, ASan, Valgrind  - [ ] D7 Asterisk/FreeSWITCH/OpenSIPS crashes
- [ ] D4 Build & link troubleshooting

## Postmortems (one line each: symptom → root cause → fix)
- First push: "Repository not found" → repo not created on GitHub yet (SSH auth was fine) → created empty repo, pushed
- bandwidth.c: "*** stack smashing detected ***", then wrong output "totalheader 0" → `scanf("%d")` wrote 4 bytes into `uint8_t`/`uint16_t` variables, overwriting neighbours → changed ptime/bitrate to `int` (format must match type)
- bandwidth.c ptime 30: printed 18480 instead of 18666 → `1000/ptime` truncated 33.33 to 33 before multiplying → reordered to `header * 1000 / ptime`. The tests then caught a hardcoded `30` (the `30 8000` test passed by coincidence), and a stale binary showed the old output until recompiling
- ptimes.c: "*** stack smashing detected ***", no gcc warning → `ptime[3] = 40` wrote outside a 3-element array → used index 1 (the second element)

## Completed projects / milestones
| Date | Project / milestone | Language | PR | Notes |
|------|---------------------|----------|----|-------|
| 2026-12-10 | F1 Hello, SIP + first push | C | direct push (commit cbf9691) | Prints SIP 200 OK status line and Via |
| 2026-12-14 | F2 Variables & types | C | direct push (commits 1fe751e, f0b71a8) | battery.c (uint8_t 250+10 = 4), rtp_seq.c (uint16_t 65534 → 65535 → 0 → 1); predictions correct |
| 2026-12-14 | F3 Arithmetic & input | C | direct push (commit 0b3684f) | bandwidth.c: ptime + bitrate → bandwidth incl. 40-byte headers; G.711 = 80000, G.729 = 24000 bit/s |
| 2026-12-18 | F4 if / else / switch | C | direct push (d2c4a8f, 92c317c, 134ffc9, eaa5f6a) | bandwidth.c guards ptime/bitrate <= 0 (divide-by-zero crash); response_class.c (if/else-if ranges, edge tests 100/199/200/699); payload_type.c (switch, scanf check, range 0-127) |
| 2026-12-19 | F5 Loops | C | direct push (0b60ee4, d0eff87, dec3295) | timer_e.c (Timer E schedule, cap, edge-tested T1=300); rtp_wrap.c (for + uint16_t wrap); timer_e_reply.c (break on 200 OK after N sends, flag, 408 on Timer F) |
| 2026-12-22 | F6 Functions | C | direct push (2ab9008, 3c78958, 2b20fd6, 99f65ec, 41cc117) | sip_funcs.c: response_class(), is_final_response(), bandwidth_bps() (5 tests pass); declaration above main, definition below |
| 2026-12-23 | F7 Arrays | C | direct push (0900457, 3bed1a8) | ptimes.c (create, change, loop); codec_match.c (nested loops: codecs both sides support, in the offerer's order) |

## Concepts learned (confidence 1–5)
| Concept | Language | Confidence | Last reviewed |
|---------|----------|-----------|---------------|
| Source → gcc → executable (machine code, ELF); a .c file can't be run directly | C | 4 | 2026-12-10 |
| printf and \n (no automatic newline) | C | 4 | 2026-12-10 |
| main = entry point; return value = exit code ($?) | C | 4 | 2026-12-10 |
| Every statement ends with ; (not every line) | C | 4 | 2026-12-10 |
| Reading gcc errors: file:line:column, check the line above | C | 4 | 2026-12-10 |
| #include = preprocessor; header has declarations, code lives in libc | C | 3 | 2026-12-10 |
| Comments: // and /* */ (bash # = comment, C # = preprocessor) | C | 3 | 2026-12-10 |
| Git areas: working folder → stage → local repo → remote | Git | 3 | 2026-12-10 |
| git push -u sets upstream (origin/main tracking); after that plain `git push` | Git | 3 | 2026-12-14 |
| git add = put changes on the stage (list for next commit); does NOT create a branch | Git | 3 | 2026-12-14 |
| Bits and binary: place values double (8 4 2 1, biggest on the left); n bits hold 0 to 2^n − 1 | C | 3 | 2026-12-14 |
| uint8_t (0–255) / uint16_t (0–65535) from <stdint.h>; wraparound = carry falls off the end | C | 4 | 2026-12-14 |
| `x += 1` shorthand for `x = x + 1` | C | 4 | 2026-12-14 |
| Integer `/` drops the fraction; `%` = remainder | C | 4 | 2026-12-14 |
| Multiply first, divide last (`20 / 1000 * 8000` = 0) | C | 3 | 2026-12-14 |
| scanf returns how many items it read (partial read: "20 abc" with "%d %d" → 1); check `!= N` | C | 3 | 2026-12-14 |
| scanf format must match type: `%d` int, `%hhu` uint8_t, `%hu` uint16_t (or SCNu8/SCNu16 from <inttypes.h>) | C | 3 | 2026-12-14 |
| sizeof gives bytes (`%zu`); uint8/16/32_t = 1/2/4 bytes; RTP header = 1+1+2+4+4 = 12 bytes | C | 4 | 2026-12-14 |
| Bandwidth = (payload + 40 header bytes) × 8 × packets/sec; packets/sec = 1000 / ptime | VoIP/C | 4 | 2026-12-14 |
| Don't commit generated binaries | Git | 3 | 2026-12-10 |
| .gitignore patterns (`*` wildcard), placed in repo root to cover all folders | Git | 3 | 2026-12-10 |
| Commit messages: imperative verb, specific, about purpose; one logical change per commit | Git | 2 | 2026-12-10 |
| `*` and `/` equal priority, left to right; `+` and `-` lower | C | 3 | 2026-12-15 |
| Integer division silently under-counts (capacity-planning error, no warning) | C | 4 | 2026-12-15 |
| Hardcoded value; one passing test proves little, so test several inputs | C | 3 | 2026-12-15 |
| Sample rate vs bitrate (G.729: 8 kHz samples, 8 kbit/s; G.711: 64 kbit/s) | VoIP | 4 | 2026-12-15 |
| if / else if order: narrowest condition first (first match wins) | C | 4 | 2026-12-18 |
| `&&`, `||`, `!` (used && and || before being taught) | C | 4 | 2026-12-18 |
| 0 = false, any non-zero = true; a comparison produces 1 or 0 | C | 3 | 2026-12-18 |
| switch: compares once, jumps to the case, runs downward until break (fall-through) | C | 3 | 2026-12-18 |
| `=` inside `if` assigns (always true for non-zero, destroys the old value) vs `==` | C | 4 | 2026-12-18 |
| Edge testing: test the first/last value of each range, not the middle | C | 3 | 2026-12-18 |
| `-Wall -Wextra` warn about fall-through and assignment in `if` | C | 3 | 2026-12-18 |
| Integer division by zero crashes ("Floating point exception"); validate input before dividing | C | 4 | 2026-12-18 |
| `while`: start, condition, change; infinite loop, Ctrl+C | C | 3 | 2026-12-18 |
| Tracing a loop pass by pass on paper | C | 3 | 2026-12-18 |
| Capping a value (maximum); look-ahead check `wait * 2 < 4000` | C | 3 | 2026-12-18 |
| `<` vs `<=` at the stop edge: match the spec even when tests can't show it | C | 3 | 2026-12-18 |
| SIP retransmission over UDP: T1 500 ms doubling, T2 4000 ms cap, Timer F 32 s → 408 | VoIP | 3 | 2026-12-18 |
| `for (start; condition; change)`; `for` when the count is known, `while` until something happens | C | 3 | 2026-12-18 |
| Two variables, two jobs: `int` counter for passes, `uint16_t` for the value | C | 4 | 2026-12-18 |
| `break` (leave the loop) / `continue` (skip to the next pass; in `while` it can skip the change) | C | 3 | 2026-12-18 |
| Infinite loop causes: no change, or a condition that can never be false (`uint16_t <= 65535`) | C | 3 | 2026-12-18 |
| `git commit --amend`: only before push; gives a new commit ID (c480160 → d0eff87) | Git | 2 | 2026-12-18 |
| Flag variable (0/1) to remember inside a loop what happened; check it after the loop | C | 3 | 2026-12-19 |
| Function: return type, name, parameters, `return`; define above main | C | 3 | 2026-12-19 |
| Parameters receive values from the caller (not scanf); a call can sit inside printf | C | 3 | 2026-12-19 |
| Function computes and returns; the caller prints/counts (building block for a library) | C | 3 | 2026-12-19 |
| Pass by value: the parameter is a copy (reset(seq) leaves main's seq at 500); scope; change via return (or pointers, F9) | C | 3 | 2026-12-19 |
| `void` = returns nothing | C | 4 | 2026-12-19 |
| A returned value must be stored or used immediately, otherwise it is lost | C | 3 | 2026-12-22 |
| Early return: check bad input first and leave the function | C | 3 | 2026-12-22 |
| Declaration (prototype) vs definition; declare before the call | C | 3 | 2026-12-22 |
| Compiler error (`implicit declaration`) vs linker error (`undefined reference`) | C | 2 | 2026-12-22 |
| Refactoring: change names, not behaviour; tests prove nothing broke | C | 3 | 2026-12-22 |
| Arrays: fixed size, index 0 to N − 1; `[N]` is the count when creating, the position everywhere else | C | 3 | 2026-12-23 |
| Reading or writing outside an array is undefined behaviour (random value, crash, no warning) | C | 3 | 2026-12-23 |
| `sizeof(a) / sizeof(a[0])` = number of elements (used it before it was taught) | C | 4 | 2026-12-23 |
| `size_t` is unsigned, print with `%zu`; comparing it with `int` gives a sign-compare warning | C | 3 | 2026-12-23 |
| Nested loops: the outer loop decides the order; `break` leaves only the inner loop | C | 3 | 2026-12-23 |
| SDP offer/answer: codec order in the m= line is the offerer's preference | VoIP | 3 | 2026-12-23 |
| `git restore <file>` permanently drops uncommitted changes (run `git diff` first) | Git | 2 | 2026-12-22 |
| Push rejected (non-fast-forward) → `git pull --rebase`, never `--force` | Git | 2 | 2026-12-19 |
| LF vs CRLF line endings; `.gitattributes` (only text files, applied on add/checkout) | Git | 3 | 2026-12-16 |
| `git add --renormalize .`, `git restore --staged <file>`, `git diff --staged --ignore-cr-at-eol` to prove a diff is only line endings | Git | 2 | 2026-12-16 |

## Weak spots to revisit (warm-up questions come from here)
- What -u does in git push (forgot it again on 2026-12-14; re-taught with SIP REGISTER analogy, then answered correctly; 2026-12-15: half right first, correct after a hint; 2026-12-16: explained fully without a hint, so treat as learned)
- Precedence: worked `1000/20*2` as multiply first (25), then misread `*` as `/` (2026-12-15)
- When rewriting the formula, dropped the `1000` and put ptime on the multiply side (`320*30`)
- Stale binary again (2nd time, 2026-12-15): edited the .c file, didn't rebuild. Habit: same output after a fix → `ls -l` / recompile
- Mentor note: long multi-part questions confused the learner, so give one step at a time
- Thought `git add` creates a branch (corrected: add = stage, commit = snapshot, push = send to GitHub)
- Binary conversion is new: needed the worked method; wrote place values as 1 2 4 8 (biggest goes on the left)
- Commit message accuracy: first wrote "remove compiled files" for a commit that added .gitignore; typo "batter.c" in 1fe751e
- scanf partial read: answered 0 for "20 abc" with "%d %d" (correct: 1)
- First bandwidth formula added headers once instead of per packet (× ptime instead of × packets/sec)
- Ran an old binary from the repo root instead of the freshly built one
- Commit messages still lowercase and about the learner, not the code ("add bandwidth learned scanf" in 0b3684f); 2026-12-16/18: lowercase and typos in 92c317c "add respone code for sip", d2c4a8f, 134ffc9 "add playlod type". Agreed rule (a): send the message to the mentor before every commit (kept getting skipped; replaced on 2026-12-18 by rule (b): commit → `git log --oneline -1` → `--amend` if needed → push). eaa5f6a was much better (capital verb, file, why) but says 128 instead of 127, and wasn't fixed despite `git log -1` before push. 0b60ee4 "Add timer_e.c: print SIP Timer E resend schedule" was well-formed and checked with `git log -1` before push (win)
- switch fall-through: needed 3 tries; thought `case` labels are checked again after the jump (fixed with dialplan priority analogy + running it)
- Binary named without `_sip` (`payload_type`) showed in git status; the old binary had to be deleted separately
- Compiled but forgot to run the program (gcc builds, ./prog runs)
- Loop trace: wrote the variable's value in the condition column instead of true/false (1/0)
- Cap logic in timer_e.c took several tries (`<= 4000` caused 4000/8000 flip-flop); the "double first, then check" hint didn't land; the learner found their own look-ahead fix (`wait * 2 < 4000`)
- Stale binary a 3rd time (2026-12-18: source 11:32, binary 07:22)
- Sometimes pastes code/output without doing the requested test or print, so ask for one specific step at a time
- Always-true `uint16_t` condition (`seq <= 65535`): needed a step-by-step trace; first predicted it would stop at 65534/65535
- Commit message without "what" (`Add rtp_wrap.c`), fixed with first `--amend`
- A shell paste with an unbalanced quote left bash waiting (Ctrl+C was right); forgot `--amend` on the retry
- `for` loop order: thought the change runs before the first pass (`for (i = 10; i > 0; i -= 3)` → said 7 4 1, correct 10 7 4 1) (2026-12-19)
- Misread what an input means in timer_e_reply.c (used it as a response code instead of "reply after N sends"); the flag/break/408 structure was right. Mentor note: describe inputs with a concrete example first ("type 4 → 4 sends, then 200 OK")
- Needed the exact variable named (`send`) before changing `replay == 200`
- Functions: first wrapped the whole old program (scanf + printf inside, returned 0/1); then moved scanf into the function and dropped the parameter; took ~5 rounds to reach parameter in → return out → caller prints. Re-check in F7
- Pass by value: predicted reset(seq) would change main's seq (knew pointers/addresses would, from other languages)
- Re-ran `git commit --amend` on an already-pushed commit (2ab9008, probably via shell history ↑) → push rejected; fixed with `git pull --rebase` (skipped duplicate 882d91b)
- Committed a template placeholder literally (`<function name>`), fixed with amend before push
- Commit messages: "Update" for a new file (should be "Add"); past tense after the colon ("stopped"); fixed with `--amend` before push (dec3295). 8ff49bf has a literal "..." from the mentor's template, so use `<describe here>` for blanks
- Missing `#include <stdio.h>`: first said `undefined reference`; got `implicit declaration` after hints. Re-check compiler vs linker (2026-12-22)
- Pushes before the message is reviewed (2b20fd6, 99f65ec, 41cc117), so typos in 41cc117 ("Fucnction declaraton") stayed
- Says "done" when one requested step is still missing (the rename); check the file
- `for` loop order and pass by value: both correct in the 2026-12-22 warm-up (improved)
- Off-by-one with arrays: wrote index 3, then 2, for the second element; `i < 3` for a 4-element array (2026-12-23)
- Outer/inner loop: put `local` outside, so the order was wrong; took 3 tries, fixed after a trace table
- Often skips the "explain why" questions; ask one at a time. Commit typos continue ("codac" in 3bed1a8); suggested the Code Spell Checker extension
- Why `#include` on line 1 didn't break bash (bash comments)
- File naming: lowercase, descriptive names (executable suffix `_sip` chosen; reason not yet given)
- Commit size and messages: put 14 files in one commit "gitigonore fix"; wrote "added" instead of "Add"; vague "C file"
- Shell quoting: unbalanced quote in `-m 'added claude.md file's`

## Homework
- Done: INVITE request line + Max-Forwards from memory (hellohome.c), committed in 89fa9c3.
- Done: cloud setup tried (Codespace opened). Plan: WSL at the PC, Codespaces when away.
- Done: `uint8_t x = 0 - 1` → 255 (underflow); challenge: lost = expected − received with duplicates → 65535 in uint16_t.
- Done: bandwidth.c with `30 8000`: 1000/30 = 33 (true 33.33), so the result was too low (18480 vs 18666); fixed by multiplying first.
- Done: `2 + 6 / 4 * 3` = 5 (correct; + is lower priority, not just "left to right"); ptime 0 → "value should be a positive number" (correct, also covers negatives).
- Done: ptime 0 crash understood; F4 homework: payload type upper limit 127 (2^7 - 1) added in eaa5f6a.
- Optional: merge the two payload_type.c range checks into one `if` with `||`.
- Done: infinite loop `while (i < 3)` with no change (correct: change of i is needed).
- Done: F5 Try 3 (timer_e_reply.c, flag + break + 408).
- Optional: shrink response_class() to 2 cases using `code / 100`; let is_final_response() call response_class().
- Optional challenge: what should timer_e_reply.c do for input 0 or -3 (reply before any send is impossible)? Add a check like payload_type.c?
- Done: last index of a 4-element array = 3 (N − 1).
- To do (given 2026-12-23): how many bytes does the text "INVITE" need in C, and why?

## Session log
- 2026-12-05: First session. Set profile and north star (call-quality analyzer first), chose C first. Learned F1 concepts on phone (predict question correct).
- 2026-12-10: Setup done (WSL2 Ubuntu, gcc, VS Code, SSH key). F1 complete: compiled, broken-; error, exit codes via $?. Git L0: repo created, first commit pushed. Homework done from memory.
- 2026-12-10 (later): Git L1 started: .gitignore in root (*_sip), pushed commit 89fa9c3 (everything in one commit; reviewed commit message style). Copied mentor skill into .claude/skills + CLAUDE.md for cloud use. Discussed timeline and away-from-PC plan. Started F2 Learn (fixed-size types, uint8_t).
- 2026-12-14: Codespaces tried. Warm-up: re-learned -u and git add (stage, not branch); rewrote commit message. Learned bits/binary from scratch. F2 complete: battery.c (uint8_t wrap) and rtp_seq.c (uint16_t RTP seq wrap), both predicted correctly, committed and pushed one file each.
- 2026-12-14 (later): F3 complete: integer / and %, multiply-first rule, scanf return count, sizeof (RTP header 12 bytes). bandwidth.c built from own design; debugged stack smashing / corrupted neighbours from scanf format-type mismatch; G.711 80000 and G.729 24000 correct. Pushed 0b3684f.
- 2026-12-15: Warm-up (-u, precedence). Homework: worked out the integer-division error at ptime 30, reordered the formula, fixed hardcoded 30 and a stale binary. Learned LF/CRLF; `.gitattributes` next.
- 2026-12-16: Homework correct (precedence = 5; ptime must be positive). Learned LF/CRLF and .gitattributes; found 3de04bb (everything in one vague pushed commit) and fixed forward: renormalized to LF, verified with --ignore-cr-at-eol, pushed c325554. Explained -u fully without a hint.
- 2026-12-16 to 18: F4 complete. if/else-if (order matters), &&/||, 0 = false, switch/break/fall-through (-Wextra warning), `=` vs `==`. Guarded bandwidth.c, wrote response_class.c with edge tests and payload_type.c (scanf check, 0-127). Caught an unignored binary. Agreed to send commit messages for review first.
- 2026-12-18 (later): F5 started: `while`, loop tracing. timer_e.c (Timer E schedule, 11 sends) built from own design, edge-tested with T1 = 300, fixed cap and `<` stop condition. Pushed 0b60ee4.
- 2026-12-18 (later): `for` and wraparound (rtp_wrap.c, d0eff87), the always-true-condition trap, `break`/`continue` (predict correct), first `--amend`. Rule (b) for commits made official.
- 2026-12-19: Warm-up (10/4*4 = 8 correct; for-loop order wrong, re-taught). timer_e_reply.c: flag variable, break on 200 OK after N sends, 408 on Timer F; all tests pass. F5 complete. Amended a commit message before push (dec3295).
- 2026-12-19 (later): F6 started: functions, parameters, return, pass by value (reset experiment). sip_funcs.c with response_class() and is_final_response(), tested from main. First non-fast-forward push rejection (amended a pushed commit), fixed with `git pull --rebase`.
- 2026-12-22: Warm-up correct (for order, pass by value). F6 complete: bandwidth_bps() with early return, bits/bytes rename as a refactor, declaration vs definition, and the compiler and linker errors seen on purpose. Used `git restore`.
- 2026-12-23: F7 complete. Saw out-of-bounds reads (random values) and a write (stack smashing) in ptimes.c. codec_match.c: nested loops, sizeof length, offerer's order; both final check questions correct.
