# Toolchain Setup (learner is on Windows)

Give setup steps directly: tooling is not the lesson. Go one step at a time and have the
learner confirm each command's output before moving on.

## Day one (absolute beginner): keep it tiny
On the first day they need exactly three things: a compiler, an editor, and a terminal.
Don't install CMake, test frameworks or sanitizers yet; each arrives with the lesson
that needs it (gdb at their first crash, usually F9, with debugging level D3; Makefile in
F12; sanitizers/Valgrind in F13; CMake in P0;
tests in P1).

1. Install WSL2 Ubuntu (step 1 below). They likely know Linux from their PBX servers, so
   this terminal will feel familiar.
2. `sudo apt update && sudo apt install -y build-essential` (gives `gcc`, `g++`, `make`).
3. VS Code + the "WSL" and "C/C++" extensions; make the folder
   `c-cpp-voip-journey/foundations/f01-hello/`, open `c-cpp-voip-journey` with `code .`
   from WSL.
4. Compile and run by hand: `gcc hello.c -o hello` then `./hello`. Explain what each
   part of the command means. That's the whole build system for now.
5. Git inside WSL (Git Level 0 in `git-workflow.md`): `sudo apt install -y git`,
   `git config --global user.name "…"` / `user.email "…"` (they type their own details),
   `git config --global init.defaultBranch main`, an SSH key (`ssh-keygen -t ed25519`)
   added to their GitHub account, test with `ssh -T git@github.com`. Install the GitHub
   CLI (`gh`, then `gh auth login`, which they run themselves) at Level 3, when PRs begin.

If WSL2 can't be installed today, use an online compiler (e.g. Compiler Explorer or
OnlineGDB) for F1–F3 only, and install WSL2 before F11 (files). Push those first
exercises once WSL2 and Git are set up.

## Full setup (by Phase 0): WSL2 (Ubuntu) + GCC/Clang + CMake
Why: their VoIP lab (Asterisk, FreeSWITCH, OpenSIPS) is Linux; POSIX sockets, epoll,
`tc netem`, perf, Valgrind and all sanitizers work there; it matches production.

1. `wsl --install -d Ubuntu` (PowerShell as admin), reboot, create the Linux user.
2. In Ubuntu: `sudo apt update && sudo apt install -y build-essential clang cmake ninja-build gdb valgrind git tcpdump tshark sip-tester`
   (`sip-tester` is the SIPp package.) Debugging tools, installed when their level needs
   them: `gdb valgrind` (D3), `strace ltrace` (D5), `heaptrack linux-tools-generic` for `perf` (D6;
   under WSL2, `perf` may need to be built from the WSL kernel sources, so use heaptrack and
   Valgrind first).
3. Editor: VS Code with the "WSL" and "C/C++" (or clangd) and "CMake Tools" extensions;
   open the project with `code .` from inside WSL.
4. Verify: `g++ --version` (≥ 12 for good C++20), `cmake --version` (≥ 3.20).

## Project template (give this directly)
```
c-cpp-voip-journey/
  PROGRESS.md
  CMakeLists.txt          # top-level, add_subdirectory per project
  p00-sip-viewer/
  p01-sip-parser/
    include/ src/ tests/ samples/   # samples = real SIP messages / pcaps from their lab
```
Top-level CMake essentials: `cmake_minimum_required(VERSION 3.20)`, `project(...)`,
`set(CMAKE_CXX_STANDARD 20)`, `set(CMAKE_CXX_STANDARD_REQUIRED ON)`,
`set(CMAKE_EXPORT_COMPILE_COMMANDS ON)`, and a debug option that adds
`-Wall -Wextra -Wpedantic -fsanitize=address,undefined -fno-omit-frame-pointer` to both
compile and link options.

Build: `cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug && cmake --build build`

## Tests
Catch2 v3 or GoogleTest via CMake `FetchContent`; run with `ctest --test-dir build`.
Introduce in P1, not P0.

## Getting test material from their lab
- Asterisk: `pjsip set logger on` (or `sip set debug on` for chan_sip), `rtp set debug on`.
- FreeSWITCH: `sofia global siptrace on`, `sofia loglevel all 9`.
- Capture: `sudo tcpdump -i any -s 0 -w call.pcap udp port 5060 or portrange 10000-20000`
  (adjust to their RTP range). Save as classic pcap (`-w` with tcpdump is classic pcap).
- Wireshark: "Copy → as Hex Stream" for single packets; Telephony → RTP → Stream
  Analysis to compare P5's numbers.
- Impairments: `sudo tc qdisc add dev eth0 root netem delay 50ms 20ms loss 2%`
  (remove with `tc qdisc del dev eth0 root`).

## Alternative: native Windows
Visual Studio 2022 (MSVC, `/W4 /fsanitize=address`) with CMake works for Phases 0–3.
For Phase 4+ (sockets) recommend switching to WSL2 so Winsock differences don't distract.

## C setup (same WSL2 environment)
- `gcc`/`clang` from `build-essential`/`clang` above already compile C. Extra:
  `sudo apt install -y libcmocka-dev manpages-dev manpages-posix-dev` (man pages for libc
  and POSIX: `man 3 strtol`, `man 2 recvfrom`).
- C flags: `-std=c17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -g
  -fsanitize=address,undefined -fno-omit-frame-pointer`.
- CMake for C: `project(name C)`, `set(CMAKE_C_STANDARD 17)`,
  `set(CMAKE_C_STANDARD_REQUIRED ON)`. A mixed C/C++ repo uses `project(name C CXX)`.
- Foundations F1–F11 compile single files by hand (`gcc file.c -o file`); F12 introduces a
  plain `Makefile` (compile → object → link); CMake starts in P0.
- Tests: cmocka (packaged) or Unity (single-file, vendored). Leak check:
  `valgrind --leak-check=full --error-exitcode=1 ./prog`.
- Workspace layout: put each language in its own folder per project, e.g.
  `p01-sip-parser/c/` and `p01-sip-parser/cpp/`, so ports and comparisons are easy.
- For engine modules (C-1 … C-3): build Asterisk / OpenSIPS / FreeSWITCH from source in
  their lab VM (`./configure && make`) so the module compiles against the same headers.
