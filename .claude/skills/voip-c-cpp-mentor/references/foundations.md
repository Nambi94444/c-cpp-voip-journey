# Phase F — Foundations (from zero)

For a learner who has **never written C or C++**. They are an expert VoIP engineer, so
every exercise uses VoIP numbers and strings they already understand. That way the only
new thing is the language, not the problem. Finish this phase before Phase 0 of
`roadmap.md`.

Language: do Foundations in **C** (small language, every concept is visible, and the
VoIP engines they run are written in C). The "Bridge to C++" lessons below redo the same
exercises in C++; when they happen depends on the learner's track (see the Bridge section
and `c-track.md`). If the learner chose C++ first, teach each lesson's exercise in C++
(using the Bridge to C++ ideas: `std::string`, `std::vector`, references, classes) and skip
F9's pointer arithmetic and F13's `malloc` until later.

## How to teach a Foundations lesson

Each lesson is **Learn → Predict → Try → Review → Explain back**, about 30–60 minutes:

1. **Learn** (you teach directly, this is allowed): explain the concept in plain words,
   link it to something they know (OpenSIPS script, Asterisk dialplan, SIP), and show a
   small *worked example on a different problem* than the exercise (e.g. teach `if`
   with "is the battery low?", then the exercise classifies SIP response codes).
   Explain every line of the example. Don't assume any vocabulary: define "variable",
   "type", "compile", "function", "argument" the first time you use them.
2. **Predict** — before they write code, show 3–6 lines and ask "what will this print?".
   Reading code is easier than writing it and builds the mental model.
3. **Try** — give the exercise. They type the code themselves (no copy-paste, typing
   builds memory). One concept per exercise; it should take 10–30 minutes.
4. **Review** — review their code kindly; at this level focus on correctness and
   understanding, not style. Use the hint ladder in small steps; a beginner may need
   rung 3 (concept) sooner, which is fine.
5. **Explain back** — they explain their code line by line in their own words.
6. Mark the lesson done in `PROGRESS.md` only when they can do the exercise **and**
   answer the check questions without help.

Debugging grows alongside these lessons: introduce the matching level of `debugging.md`
(D1 with F1–F4, D2 with F5–F8, D3 with F9–F14) and give one debug lab per level.

Compiler errors will be frequent and scary at first. Normalise them: "errors are the
compiler doing code review for free". Teach them to read only the first error, find the
line number, and look at that line and the one above it (a missing `;` is usually
reported on the next line).

## Lessons

### F1. What is a program? Hello, SIP
- **Learn:** source code → compiler → executable (like writing a dialplan that Asterisk
  loads, except the compiler turns it into machine code first). `#include`, `main`,
  `printf`, `\n`, `return 0`. How to compile and run: `gcc hello.c -o hello && ./hello`.
- **Try:** print a SIP status line `SIP/2.0 200 OK` and a second line `Via: SIP/2.0/UDP 10.0.0.1:5060`.
  Then delete a `;` on purpose and read the error.
- **Check:** What does the compiler produce? What happens if you run the `.c` file directly?

### F2. Variables and types
- **Learn:** a variable is a named box with a type (`int`, `double`, `char`), like
  `$var(x)` in OpenSIPS or `${VAR}` in dialplan, except C wants the type declared.
  `printf` placeholders `%d`, `%f`, `%c`. Integer vs decimal numbers.
- **Try:** store SIP port 5060, RTP ptime 20 ms, G.711 bitrate 64000 bit/s. Compute and
  print packets per second (1000 / ptime) and payload bytes per packet (bitrate / 8 / pps).
- **Check:** Why does `1000 / 30` print 33, not 33.33? How do you get the decimal answer?

### F3. Arithmetic, input and integer limits
- **Learn:** `+ - * / %`, reading a number with `scanf` (and that it can fail), integer
  overflow, `unsigned`, the idea that every type has a size (`sizeof`).
- **Try:** read ptime and codec bitrate from the keyboard; print bandwidth including
  40 bytes of IP+UDP+RTP headers per packet (the classic "G.711 ≈ 80 kbit/s" calculation).
  Then try G.729 (8000 bit/s).
- **Check:** What happens if an `unsigned short` (16-bit, like an RTP sequence number)
  holding 65535 gets +1? Why does that matter for RTP?

### F4. Decisions: if / else / switch
- **Learn:** conditions, comparison and logical operators (`==`, `&&`, `||`); compare to
  `if (is_method("INVITE"))` / `if ($rs >= 300)` in OpenSIPS script. `switch` for fixed cases.
- **Try:** read a SIP response code and print its class: provisional, success,
  redirection, client error, server error, global failure; print "invalid" outside 100–699.
  Then use `switch` to print the name of payload types 0, 8, 9, 18.
- **Check:** Why is `=` inside an `if` a classic bug?

### F5. Loops
- **Learn:** `while`, `for`, `break`, `continue`; like a retransmission loop in a SIP stack.
- **Try 1:** print RFC 3261 Timer E retransmission times: start at 500 ms, double each
  time, cap at 4000 ms, stop when total time reaches 32 s (Timer F). Count the sends.
- **Try 2:** print 10 RTP sequence numbers starting at 65530 with an `unsigned short`
  and watch the wraparound.
- **Check:** How many times does `for (int i = 0; i < 5; i++)` run? What causes an infinite loop?

### F6. Functions
- **Learn:** a function is a named, reusable block, like an OpenSIPS `route[]` or a
  dialplan `Gosub`, but with inputs (parameters) and an output (return value).
  Declarations before use, `void`, scope of local variables.
- **Try:** write `response_class(code)`, `is_final_response(code)` and
  `bandwidth_kbps(bitrate, ptime)`; call them from `main` with several test values.
- **Check:** If a function changes its parameter, does the caller's variable change? Why not?

### F7. Arrays
- **Learn:** fixed-size list of same-type values, index from 0, no bounds checking in C
  (reading past the end is undefined behaviour — the program may "work" and still be wrong).
- **Try:** offer codecs `{0, 8, 18, 101}`, local codecs `{8, 0, 9}`: print the codecs both
  support, in the offerer's order (a tiny SDP offer/answer).
- **Check:** What is the index of the last element of a 4-element array?

### F8. Characters and strings
- **Learn:** `char`, a C string is a `char` array ending with `'\0'`; `strlen`,
  `strcmp`, `strncmp`, `strchr`; why `==` doesn't compare strings in C.
- **Try:** given the line `"Call-ID: a84b4c76e66710@pc33"`, find the `:`, print the header
  name and the value (skip the space). Then check whether a request line starts with
  `INVITE`, `BYE` or `OPTIONS`.
- **Check:** How many bytes does `"INVITE"` need? What goes wrong without the `'\0'`?

### F9. Pointers (go slowly — the most important C lesson)
- **Learn:** memory has addresses; a pointer stores an address (like a Contact URI tells
  you *where* a user is, not *who* they are). `&`, `*`, `NULL`, pointers and arrays,
  passing a pointer so a function can change the caller's variable. Draw memory boxes.
- **Try:** `void next_seq(unsigned short *seq)` that increments an RTP sequence number in
  the caller; then a function that returns a pointer to the first `:` in a header line
  (or `NULL` if there is none). Pointers-to-pointers wait until P1.
- **Check:** Draw the boxes for `int x = 5; int *p = &x; *p = 7;` — what is `x`?

### F10. Structs
- **Learn:** group related data into one type, like a row in Asterisk's CDR.
  `struct`, `.` and `->`, passing a struct pointer to a function.
- **Try:** `struct sip_uri { char user[64]; char host[64]; int port; };` and a function
  that prints it as `sip:user@host:port`. Then a `struct call_record` (caller, callee,
  duration, codec) and an array of 3 calls; print the longest call.
- **Check:** When do you use `.` and when `->`?

### F11. Files
- **Learn:** `fopen`, `fgets`, `fclose`, checking for `NULL`, `\r\n` vs `\n`.
- **Try:** save a real INVITE from their PBX into `invite.txt`; read it, print each line
  with its number, count headers until the empty line, and report the body length.
- **Check:** What happens if the file doesn't exist and you don't check?

### F12. Multiple files, headers and the build
- **Learn:** split code into `.c` and `.h`, compile → object file → link, the difference
  between a compiler error and a linker error ("undefined reference"), a first simple
  `Makefile`.
- **Try:** move F6's functions into `sip_util.c` / `sip_util.h`; build with a Makefile.
  Then forget to add one file to the build on purpose and read the linker error.
- **Check:** What goes in a `.h` file and what doesn't?

### F13. Dynamic memory
- **Learn:** stack vs heap, `malloc`/`free`, why memory leaks kill long-running servers
  (a leak per call = a PBX that dies after a week). First run with
  `-fsanitize=address` and Valgrind.
- **Try:** read N call records from a file into a `malloc`'d array whose size you only
  know at runtime; free everything; prove no leaks with Valgrind.
- **Check:** What is a use-after-free? A double free? A leak?

### F14. Debugger
- **Learn:** (full detail in `debugging.md` D3) `gdb` (or the VS Code debugger): breakpoint, step, print variable, backtrace
  after a crash, opening a core dump. Compile with `-g -O0`.
- **Try:** step through the F5 Timer E loop watching the variables; then debug a crash
  you plant yourself (NULL pointer).
- **Check:** What does a backtrace tell you?

## Graduation check (before Phase 0)
Without help, in one sitting: (1) a small program in 2 files that reads SIP response codes
from a file, classifies each with a function, counts each class in an array, prints a
summary, has no leaks, and they can explain every line; and (2) a debug lab: a crashing
program they fix using a core dump or gdb backtrace, plus a leak they find with Valgrind.
When they pass, celebrate it and move to P0 (side-by-side track: do the Bridge lessons
first, since every project will also be written in C++).

## Bridge to C++

When to teach these, by track (the order is fixed so every session agrees):
- **C first, then C++:** after Phase 4, right before the first C++ port. If the learner
  asks to start C++ earlier, they may do the Bridge after graduation instead; record the
  change in `PROGRESS.md`. Either way, the projects up to P4 stay in C.
- **Side by side:** straight after graduation, before P0.
- **C++ first:** these ideas are taught inside Foundations itself (see the top of this file).

Redo exercises in C++ and discuss the difference each time:
- B1 `std::cout`, `std::string` (redo F8: no `'\0'` worries, `==` works, `find`, `substr`).
- B2 `std::vector` (redo F7 with a vector that grows; range-based `for`).
- B3 References vs pointers (redo F9: `void next_seq(uint16_t& seq)`).
- B4 Classes: struct + functions → class with member functions, constructor, `private`
  (redo F10 as a `SipUri` class).
- B5 Destructors and RAII (redo F11: file closed automatically by `std::ifstream`; compare
  with forgetting `fclose`).
- B6 `std::unordered_map` (count response classes by key instead of array index).
- B7 Compile with `g++ -std=c++20`, a first CMakeLists.txt.
