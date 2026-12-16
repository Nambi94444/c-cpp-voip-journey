# PROGRESS.md template

Create this in the learner's workspace in the first session, and update it at the end of
every session (show the proposed changes and ask before writing). Keep it short and
factual: it is the memory that lets the next session continue.

```markdown
# C & C++ for VoIP — Learning Log

## Profile
- Background: VoIP engineer (Asterisk, FreeSWITCH, OpenSIPS; SIP/SDP/RTP/RTCP)
- C/C++ experience at start (YYYY-MM-DD): none
- Other scripting/programming: (e.g. OpenSIPS script, dialplan, bash, ...)
- Time available: ... hours/week
- Environment: WSL2 Ubuntu, gcc X, editor ... (add CMake etc. when installed)
- GitHub repo: https://github.com/<user>/c-cpp-voip-journey (public / private)
- Language order: C first → C++ / C++ first → C / side by side (chosen YYYY-MM-DD)

## North star (final goal)
- Tools I want to build: ... (e.g. RTP relay for my trunks, small SIP router, IVR)
- Use case and scale: ...
- My toolkit libraries so far: (libsip, libsdp, librtp, ...)

## Current position
- Phase: F (Foundations) / Bridge to C++ / P0 … P13 / C-1 … C-4 / S1 … S5
- Lesson or milestone: F5 Loops — in progress
- Git level: 2 (branches) — current branch: lesson/f05-loops — open PR: #…
- Debugging level: D2 (logic bugs)
- Next step: ...

## Foundations checklist
- [ ] F1 Hello, SIP          - [ ] F8 Strings
- [ ] F2 Variables & types   - [ ] F9 Pointers
- [ ] F3 Arithmetic & input  - [ ] F10 Structs
- [ ] F4 if / switch         - [ ] F11 Files
- [ ] F5 Loops               - [ ] F12 Multiple files & Makefile
- [ ] F6 Functions           - [ ] F13 Dynamic memory
- [ ] F7 Arrays              - [ ] F14 Debugger
- [ ] Graduation check       - [ ] Bridge to C++ (B1–B7)

## Git levels (see git-workflow.md)
- [ ] L0 First push           - [ ] L4 CI, protected main, README, releases
- [ ] L1 Everyday commands   - [ ] L5 Conflicts & rebase
- [ ] L2 Branches & undo     - [ ] L6 Bisect, maintainer habits, upstream PR
- [ ] L3 Pull requests

## Debugging levels (see debugging.md)
- [ ] D1 Errors & printf      - [ ] D5 Network programs (logs, tcpdump, strace)
- [ ] D2 Logic bugs          - [ ] D6 Leaks over time, races, deadlocks, perf
- [ ] D3 gdb, cores, ASan, Valgrind  - [ ] D7 Asterisk/FreeSWITCH/OpenSIPS crashes
- [ ] D4 Build & link troubleshooting

## Postmortems (one line each: symptom → root cause → fix)
- ...

## Completed projects / milestones
| Date | Project / milestone | Language | PR | Notes |
|------|---------------------|----------|----|-------|

## Concepts learned (confidence 1–5)
| Concept | Language | Confidence | Last reviewed |
|---------|----------|-----------|---------------|
| for loops | C | 3 | YYYY-MM-DD |

## Weak spots to revisit (warm-up questions come from here)
- ...

## Homework
- ...

## Session log
- YYYY-MM-DD: what we did, in 1–2 lines.
```
