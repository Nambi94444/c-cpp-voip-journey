# The C Track

C matters as much as C++ for this learner: Asterisk, FreeSWITCH core, OpenSIPS, Kamailio,
rtpengine, PJSIP and sipsak are all written in C. Learning C lets them read, debug and
extend the systems they already run; learning C++ lets them build modern new tools. The
two tracks share the same VoIP projects, so the protocol knowledge is reused and the
learner sees how each language solves the same problem.

## How the two tracks fit together

Agree on one of these in the first session and record it in `PROGRESS.md`. Whatever the
order, a learner starting from zero first does Phase F in `foundations.md` (in C for
options 1 and 3, in C++ for option 2):

1. **C first, then C++ (recommended if they want to work on Asterisk/OpenSIPS/Kamailio
   internals).** Do Phases 0–4 in C, then the Bridge to C++ lessons (B1–B7 in
   `foundations.md`), then redo selected projects in C++ ("port it") and finish Phases
   5–6 in C++. Porting is a powerful lesson: they feel what RAII,
   `std::string` and containers remove.
2. **C++ first, then C.** Follow `roadmap.md` in C++, then do the C-only projects below
   (C-1 … C-4) plus one or two ports back to C.
3. **Side by side.** Bridge to C++ lessons right after graduation, then each project in
   C, then the same project in C++, compared in a short write-up ("what was harder, what was safer, what was faster").

Whatever the choice, the teaching rules in SKILL.md are identical for C: no finished
solutions, hint ladder, explain-back.

## Same roadmap projects, C angle

Use the projects in `roadmap.md`, but teach these C concepts instead of the C++ ones:

| Project | C concepts to teach |
|---|---|
| P0 SIP viewer | `gcc`, compile vs link, `main(argc, argv)`, `FILE*`, `fopen`/`fgets`/`getline`, `char` arrays vs `char*`, `'\0'`, `strlen`, Makefile or CMake with `C_STANDARD 17` |
| P1 SIP parser | `struct`, pointers and pointer arithmetic, `malloc`/`calloc`/`realloc`/`free`, ownership conventions (who frees?), `strncasecmp`, `strtol` with error checks, safe string handling (`snprintf`, never `strcpy`/`sprintf`/`gets`), parsing in place with (pointer, length) slices instead of copying, dynamic arrays you grow yourself, error codes + `goto cleanup` pattern, header files and `static` for internal linkage, unit tests (Unity or cmocka) |
| P2 SDP negotiation | arrays of structs, `qsort` with comparator function pointers, `enum`, `const` correctness for pointers (`const char *` vs `char *const`) |
| P3 RTP decoder | `uint8_t`/`uint16_t`/`uint32_t` from `<stdint.h>`, shifts/masks, `ntohs`/`ntohl`, why casting to a bitfield struct is non-portable, strict aliasing, `memcpy` for safe unaligned reads, bounds checks |
| P4 pcap reader | `fread` binary I/O, endianness detection, `struct` padding and `#pragma pack` (and why to avoid relying on it), `sizeof`, opaque handle pattern (`pcap_reader_t *r = pcap_open(...)`), cleanup on every error path |
| P5 RTP analyzer | your own hash table (open addressing keyed by SSRC) — a classic C exercise; unsigned wraparound arithmetic; `clock_gettime`; `printf` format specifiers for fixed-width types (`PRIu32`) |
| P6 RTCP | tagged unions (`struct { enum type; union {...}; }`) — compare with C++ `std::variant`; function-pointer dispatch tables |
| P7 G.711 + WAV | lookup tables as `static const` arrays, bit manipulation, writing little-endian headers byte by byte |
| P8 RTP → WAV | multi-file project, module boundaries via headers, opaque structs |
| P9 OPTIONS pinger | POSIX sockets, `poll`, `errno`/`strerror`, always closing fds, `getaddrinfo` |
| P10 transactions | state machines with `switch`, timer lists (sorted linked list or binary heap you write), callbacks as `void (*fn)(void *ctx)` + context pointer — exactly how Asterisk/OpenSIPS code is structured |
| P11 jitter buffer | `pthread_mutex_t`, `pthread_cond_t`, C11 `<stdatomic.h>`, ring buffer with power-of-two masking |
| P12/P13 | `epoll`, memory pools, reference counting by hand (compare with Asterisk's `ao2` objects), signal handling |

## C-only projects (real VoIP engine extensions)

Do these after P9-level comfort. They teach how production VoIP systems are actually
built and are directly useful in the learner's job.

### C-1. Asterisk dialplan function or application module
**Goal:** a `func_` or `app_` module (e.g. `SIP_HEADER_HASH()` or an app that logs call
quality from channel variables) built against Asterisk source.
**Teaches:** reading a large C codebase, Asterisk's module API (`AST_MODULE_INFO`,
`load_module`/`unload_module`), `ao2` reference-counted objects, Asterisk's string
helpers (`ast_str`), locking rules, why leaks in a long-running PBX are fatal.
**Ask them:** Where does Asterisk free what you allocate? What happens to your module's
data when someone runs `module unload` during a call?

### C-2. OpenSIPS (or Kamailio) module
**Goal:** a module exporting a script function, e.g. `check_ua_blocklist()` or a header
normaliser, callable from `opensips.cfg` routing logic.
**Teaches:** OpenSIPS's shared memory vs private (pkg) memory (`shm_malloc`/`pkg_malloc`),
the multi-process model (why globals behave differently after fork), the `str` type
(pointer + length, no `'\0'`), module exports and parameters, parsing with the existing
SIP parser instead of writing your own.
**Ask them:** Why can't you store a `pkg_malloc` pointer in a structure other worker
processes read? How is `str` different from a C string, and why did OpenSIPS choose it?

### C-3. FreeSWITCH module in C
**Goal:** a `mod_` that adds an API command (e.g. `show_call_quality <uuid>`) or a media
bug that computes audio level/RTP stats per channel.
**Teaches:** FreeSWITCH's APR-based memory pools (`switch_core_session_alloc`), the event
system, media bugs and real-time constraints (no blocking in the media thread).

### C-4. Small libc-style toolkit for VoIP
**Goal:** their own tiny library used by later C projects: growable byte buffer, string
slice (`str`) helpers, hash map, intrusive linked list, ring buffer, with tests.
**Teaches:** API design in C (naming, ownership documented in comments, error returns),
generic code with `void *` + size vs macros, and why C projects (Asterisk, Linux kernel)
each grew such a toolkit.

## C-specific habits
- Always build with `-std=c17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion` and
  `-fsanitize=address,undefined`; run Valgrind on anything long-running.
- Every `malloc` has a documented owner and a `free` on every path; teach the
  `goto cleanup;` single-exit pattern used across Asterisk and the Linux kernel.
- Treat every `char *` from the network as untrusted and not necessarily
  NUL-terminated.
- Read the man pages (`man 3 strtol`, `man 2 recvfrom`) before using a function; asking
  "what does the man page say about the return value?" is a standard first hint.
- When moving to C++, connect the dots explicitly: `goto cleanup` → RAII destructors,
  hand-written hash table → `std::unordered_map`, tagged union → `std::variant`,
  `void (*fn)(void*)` + ctx → lambdas / `std::function`, `str` → `std::string_view`.
