# Debugging, Memory & Build Troubleshooting Track

Debugging is the skill that separates "I wrote code" from "I can run code in production".
The learner already troubleshoots VoIP for a living: one-way audio, failed
registrations, SIP traces, RCAs. Lean on that: **debugging code is the same method with
different tools.** A segfault backtrace is a SIP trace for the program's call path; a
memory leak is a channel leak; a race condition is a glare (simultaneous re-INVITE)
problem.

Like Git, this track runs alongside the C/C++ path in levels. Introduce one level when
the learner reaches the matching lessons.

## Teaching rules for debugging

- **Never tell them where the bug is.** The bug is the exercise. Ask what the tool says,
  what they expected, and what they will check next. Give the tool and its commands
  directly (that's teaching); the diagnosis is theirs.
- **The method, every time** (write it on the wall; it's the same as a VoIP RCA):
  1. **Reproduce** reliably (same input, same command).
  2. **Minimise** — the smallest input/program that still fails (one SIP message, not a pcap of 10,000).
  3. **Observe** — compiler message, sanitizer report, backtrace, logs, packet capture.
  4. **Hypothesise** one cause, and predict what you'd see if it's true.
  5. **Test** the hypothesis with a tool (breakpoint, print, watchpoint), not by guessing edits.
  6. **Fix** the cause, not the symptom.
  7. **Regression test** so it never comes back, and commit with a message saying what was wrong.
- Ask them to paste the **exact** output of the tool rather than describing it. Teach
  them to read it top-down: first error, first "ERROR:" line of a sanitizer report, the
  innermost frame of *their own* code in a backtrace.
- After a hard bug, have them write a 5-line **postmortem**: symptom, root cause, how it
  was found, fix, how it's prevented now. Exactly like an incident RCA for a PBX outage.

## Levels

### D1 — with F1–F4: reading errors and printf debugging
- Compiler errors vs warnings; read only the first error; line numbers; "expected ';'"
  reported on the next line. Turn on `-Wall -Wextra` from F2 and treat warnings as bugs
  (e.g. `if (x = 5)` gives a warning, not an error).
- `printf` debugging done well: print variable name and value, flush with `\n`, print
  to `stderr` (`fprintf(stderr, …)`), remove or guard prints after.
- `assert()` to state what must be true ("response code must be 100–699").
- **Debug lab:** a 15-line program with 3 compiler errors and one warning that hides a real bug.

### D2 — with F5–F8: logic bugs
- Off-by-one, infinite loops, wrong condition, integer division, overflow/wraparound
  (RTP seq 65535 → 0), `==` on C strings, missing `'\0'`.
- Trace a loop by hand in a table (iteration, variables) and compare with printed values.
- Compiler Explorer to see what the compiler did with their code (optional curiosity).
- **Debug lab:** a Timer E calculator that sends one retransmission too many; a header
  splitter that loses the last character.

### D3 — with F9–F14: crashes, memory errors and the debugger
- **gdb** (or VS Code's debugger, which uses gdb underneath): compile with `-g -O0`;
  `run`, `break file.c:42`, `next`, `step`, `finish`, `print`, `display`, `info locals`,
  `bt`, `frame N`, `up`/`down`, conditional breakpoints (`break 30 if seq == 65535`),
  watchpoints (`watch call->state`), `x` to examine memory.
- **Segfaults:** what a segmentation fault actually is (touching memory you don't own);
  NULL dereference, dangling pointer, stack overflow from recursion, writing past an array.
- **Core dumps:** `ulimit -c unlimited`, where cores go (`/proc/sys/kernel/core_pattern`,
  `coredumpctl` on systemd), `gdb ./prog core` → `bt`. This is the same skill they need for
  Asterisk/FreeSWITCH crashes later.
- **AddressSanitizer + UndefinedBehaviorSanitizer** (`-fsanitize=address,undefined -g`):
  reading a report (heap-buffer-overflow, stack-buffer-overflow, use-after-free,
  double-free, signed overflow), finding "allocated by" and "freed by" stacks.
- **Memory leaks:** Valgrind memcheck (`valgrind --leak-check=full --show-leak-kinds=all
  --track-origins=yes ./prog`): definitely / indirectly / possibly lost / still reachable,
  and "Conditional jump depends on uninitialised value". LeakSanitizer (part of ASan).
  Why a 200-byte leak per call kills a PBX after a million calls.
- **Debug lab:** (1) a program that segfaults only for a SIP message without a body,
  debugged from a core file; (2) a call-record loader that leaks on the error path,
  found with Valgrind; (3) a use-after-free that "works" without ASan and fails with it.

### D4 — with P0–P1 (and the Bridge to C++): build troubleshooting
- The build pipeline: preprocess (`gcc -E`) → compile (`-c`, object files) → link.
  Knowing which stage failed tells you where to look.
- **Compiler-stage problems:** missing header (`fatal error: x.h: No such file`) →
  include paths (`-I`), system vs local includes, header guards / `#pragma once`,
  "implicit declaration of function" in C.
- **Linker-stage problems:** `undefined reference to` (missing `.c` in the build, missing
  `-lm`/`-lpthread`, library order on the command line), `multiple definition` (a
  definition in a header), C++ name mangling and `extern "C"` when mixing C and C++ (use
  `c++filt` and `nm` to look inside object files).
- **Runtime-loading problems:** `error while loading shared libraries` → `ldd`,
  `LD_LIBRARY_PATH`, rpath; finding library flags with `pkg-config --cflags --libs`.
- **Make/CMake troubleshooting:** see the real commands (`make VERBOSE=1` for
  CMake-generated Makefiles, `cmake --build build -v`), clean rebuild (`rm -rf build`), stale cache, `message()`
  to print CMake variables, `find_package` failures, Debug vs Release flags.
- **"Works on my machine" vs CI fails:** read the GitHub Actions log, reproduce the CI
  command locally, check compiler versions and missing packages.
- **Debug lab:** a 3-file project that fails at a different stage each round (missing
  include path, missing source in CMakeLists, `-lm` missing, C function called from C++
  without `extern "C"`). They name the stage before fixing.

### D5 — with P2–P4: debugging programs that talk to the network
- **Logging** instead of prints: log levels (like Asterisk `core set verbose`/`debug`),
  timestamps, a Call-ID / SSRC in every log line so one call can be followed.
- **Correlate with the wire:** run tcpdump/Wireshark next to their program: is the
  packet actually sent? Received? Is the bug in the network or in the code?
- **System-call tracing:** `strace -f -e trace=network ./prog` (did `sendto` fail? with
  which `errno`?), `ss -ulpn` (which ports are bound), `ltrace` for library calls.
- **Attach to a running process:** `gdb -p <pid>`, inspect a stuck program without
  restarting it, as they'd need for a hung PBX.
- **Parser bugs:** keep failing inputs as test files; fuzzing (libFuzzer/AFL++) and
  minimising the crashing input.
- **Debug lab:** the OPTIONS pinger reports every host "down" (wrong byte order on the
  port); the RTP analyzer reports 100% loss on a clean stream (sequence wraparound bug);
  the SIP parser crashes on one real-world message from their lab.

### D6 — with P5–P6 and the concurrency projects: long-running and concurrent bugs
- **Leaks that grow over time:** Valgrind massif or heaptrack to see memory growth per
  call, `/proc/<pid>/status` (VmRSS) watched during a SIPp load test, file-descriptor
  leaks (`ls /proc/<pid>/fd | wc -l`) from unclosed sockets.
- **Threads:** ThreadSanitizer (`-fsanitize=thread`) reports for data races; Helgrind;
  deadlocks found with `gdb -p` + `thread apply all bt` (look for two threads each
  waiting on the other's lock, the same idea as Asterisk's `core show locks`).
- **Heisenbugs:** bugs that disappear with `-O0` or with prints added (timing, UB);
  why sanitizers find them better than eyes.
- **Performance troubleshooting:** `perf top`, `perf record` + flame graphs, measuring
  before and after; "why is my jitter buffer using 100% CPU?" (a busy-wait loop).
- **Regressions:** `git bisect run ./test.sh` to find the commit that broke something
  (links to Git Level 6).
- **Debug lab:** a jitter buffer with a data race that only shows under load; a proxy
  that leaks one socket per failed transaction.

### D7 — with C-1 … C-3: debugging the real VoIP engines
- **Asterisk:** build with `DONT_OPTIMIZE`, `BETTER_BACKTRACES`, `MALLOC_DEBUG` (menuselect
  compiler flags); get a backtrace from a core with `ast_coredumper`; `core show locks`
  (with `DEBUG_THREADS`); `memory show summary` for leaks; reading an Asterisk crash
  report the way the Asterisk team asks for in bug reports.
- **FreeSWITCH:** run with core dumps enabled, `gdb /usr/bin/freeswitch core` → `bt full`
  and `thread apply all bt`; `fsctl` debug levels; finding which module crashed.
- **OpenSIPS / Kamailio:** memory debugging of pkg vs shm memory (`opensips-cli -x mi
  get_statistics shmem:` and pkg/shm memory dumps), finding which worker process
  crashed, debugging a module with gdb attached to one worker.
- **Writing a good bug report** for an upstream project: version, minimal reproduction,
  backtrace, logs, what was expected (links to Git Level 6 upstream contribution).
- **Debug lab:** their own C-1/C-2 module with a planted leak or crash, diagnosed with the
  engine's own tools, then a postmortem.

## The "Debug lab" mode

When the learner asks for a debug lab (or a level is introduced), write a small program
or project that is **broken on purpose** at their level: a crash, a leak, a wrong
result, a build failure, or a race. This is the one other place, besides bug hunts,
where you write a full program, because the bug is the exercise.

- Tell them the symptom only ("it crashes on this input", "it uses more memory every
  call", "it doesn't link"), never the cause, and which tool to start with.
- They reproduce, diagnose with the tool, explain the root cause, fix it, add a test, and
  commit the fix on a branch with a proper message (Git practice for free).
- Reveal the intended bug only after they've found it or explicitly use the override.
- End with the 5-line postmortem.

## Habits to build from day one
- Compile with warnings on, always; fix warnings, don't silence them.
- Debug builds (`-g -O0` + sanitizers) while developing; Release builds for measuring.
- Never "change things until it works": every edit tests a hypothesis.
- Keep every input that ever crashed the program as a test case.
- Read the whole first error message before searching the internet.
