# C & C++ for VoIP — Learning Log

## Profile
- Background: VoIP engineer (Asterisk, FreeSWITCH, OpenSIPS; SIP/SDP/RTP/RTCP)
- C/C++ experience at start (2026-12-05): none
- Other scripting/programming: OpenSIPS script (route, failure_route, reply_route), dialplans, Lua call routing, bash, good knowledge of Python (FastAPI, Flask), PHP (Laravel), Java and JavaScript
- Time available: ~2 hours/day, ~14 hours/week
- Environment: Windows 11 + WSL2 Ubuntu 26.04 (user `nambi`, not root), gcc, git, VS Code with WSL extension. SSH key `nambi-Desktop-wsl` added to GitHub.
- Workspace: D:\ClaudeProject\learn-c-cpp-git (in WSL: /mnt/d/ClaudeProject/learn-c-cpp-git)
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
- Lesson or milestone: F2 Variables & types — done (2026-12-14). Next: F3 Arithmetic & input
- Git level: L1 in progress (.gitignore done; one-file commits with `git add <file>` practised; capital imperative verb now used; still to practise: git diff / git diff --staged, specific messages naming the file and purpose). Branch: main
- Debugging level: D1 (errors & printf)
- Next step: check homework (uint8_t 0 - 1), then start F3 Arithmetic & input.

## Foundations checklist
- [x] F1 Hello, SIP          - [ ] F8 Strings
- [x] F2 Variables & types   - [ ] F9 Pointers
- [ ] F3 Arithmetic & input  - [ ] F10 Structs
- [ ] F4 if / switch         - [ ] F11 Files
- [ ] F5 Loops               - [ ] F12 Multiple files & Makefile
- [ ] F6 Functions           - [ ] F13 Dynamic memory
- [ ] F7 Arrays              - [ ] F14 Debugger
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

## Completed projects / milestones
| Date | Project / milestone | Language | PR | Notes |
|------|---------------------|----------|----|-------|
| 2026-12-10 | F1 Hello, SIP + first push | C | direct push (commit cbf9691) | Prints SIP 200 OK status line and Via |
| 2026-12-14 | F2 Variables & types | C | direct push (commits 1fe751e, f0b71a8) | battery.c (uint8_t 250+10 = 4), rtp_seq.c (uint16_t 65534 → 65535 → 0 → 1); predictions correct |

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
| Don't commit generated binaries | Git | 3 | 2026-12-10 |
| .gitignore patterns (`*` wildcard), placed in repo root to cover all folders | Git | 3 | 2026-12-10 |
| Commit messages: imperative verb, specific, about purpose; one logical change per commit | Git | 2 | 2026-12-10 |

## Weak spots to revisit (warm-up questions come from here)
- What -u does in git push (forgot it again on 2026-12-14; re-taught with SIP REGISTER analogy, then answered correctly)
- Thought `git add` creates a branch (corrected: add = stage, commit = snapshot, push = send to GitHub)
- Binary conversion is new: needed the worked method; wrote place values as 1 2 4 8 (biggest goes on the left)
- Commit message accuracy: first wrote "remove compiled files" for a commit that added .gitignore; typo "batter.c" in 1fe751e
- Why `#include` on line 1 didn't break bash (bash comments)
- File naming: lowercase, descriptive names (executable suffix `_sip` chosen; reason not yet given)
- Commit size and messages: put 14 files in one commit "gitigonore fix"; wrote "added" instead of "Add"; vague "C file"
- Shell quoting: unbalanced quote in `-m 'added claude.md file's`

## Homework
- Done: INVITE request line + Max-Forwards from memory (hellohome.c), committed in 89fa9c3.
- Done: cloud setup tried (Codespace opened). Plan: WSL at the PC, Codespaces when away.
- Next: predict `uint8_t x = 0; x = x - 1;` (wheel going backwards), then run it to check.

## Session log
- 2026-12-05: First session. Set profile and north star (call-quality analyzer first), chose C first. Learned F1 concepts on phone (predict question correct).
- 2026-12-10: Setup done (WSL2 Ubuntu, gcc, VS Code, SSH key). F1 complete: compiled, broken-; error, exit codes via $?. Git L0: repo created, first commit pushed. Homework done from memory.
- 2026-12-10 (later): Git L1 started: .gitignore in root (*_sip), pushed commit 89fa9c3 (everything in one commit; reviewed commit message style). Copied mentor skill into .claude/skills + CLAUDE.md for cloud use. Discussed timeline and away-from-PC plan. Started F2 Learn (fixed-size types, uint8_t).
- 2026-12-14: Codespaces tried. Warm-up: re-learned -u and git add (stage, not branch); rewrote commit message. Learned bits/binary from scratch. F2 complete: battery.c (uint8_t wrap) and rtp_seq.c (uint16_t RTP seq wrap), both predicted correctly, committed and pushed one file each.
