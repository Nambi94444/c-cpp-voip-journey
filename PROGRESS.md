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
- Lesson or milestone: F1 done → next F2 Variables & types
- Git level: L0 done → next L1 (everyday commands, .gitignore, good commits). Branch: main, synced with origin/main
- Debugging level: D1 (errors & printf)
- Next step: Git Level 1: add .gitignore for executables, use git diff, commit the hello.c comment and the INVITE homework as separate good commits; then F2

## Foundations checklist
- [x] F1 Hello, SIP          - [ ] F8 Strings
- [ ] F2 Variables & types   - [ ] F9 Pointers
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
| git push -u sets upstream (origin/main tracking) | Git | 3 | 2026-12-10 |
| Don't commit generated binaries | Git | 3 | 2026-12-10 |

## Weak spots to revisit (warm-up questions come from here)
- What -u does in git push (needed help to see it)
- Why `#include` on line 1 didn't break bash (bash comments)
- File naming: lowercase, descriptive names

## Homework
- Done: INVITE request line + Max-Forwards from memory (hellohome.c). Not committed yet.

## Session log
- 2026-12-05: First session. Set profile and north star (call-quality analyzer first), chose C first. Learned F1 concepts on phone (predict question correct).
- 2026-12-10: Setup done (WSL2 Ubuntu, gcc, VS Code, SSH key). F1 complete: compiled, broken-; error, exit codes via $?. Git L0: repo created, first commit pushed. Homework done from memory.
