# VoIP C & C++ Project Roadmap

Six project phases, from "SIP message viewer" to "mini SIP proxy". They start only after
the learner passes the Foundations graduation check in `foundations.md`. Each project lists the VoIP goal,
the C++ concepts it teaches, milestones, "done when" checks, stretch goals and the
questions to ask while they build. Projects inside a phase build on each other;
skip ahead only if their code shows they already know it.

The end goal is the learner's own VoIP stack (Phase 7, `own-stack.md`). So from Phase 1 on,
build each project as a **reusable library** (e.g. `libsip`, `libsdp`, `librtp`, `libg711`,
an event loop and timer module) with a small command-line tool on top, with a clean public
header and tests. Phase 7 is assembled from these libraries, not rewritten from scratch.

Language note: the concepts listed per project are the C++ ones. For the C version of
each project, and for C-only projects (Asterisk, OpenSIPS/Kamailio, FreeSWITCH modules),
see `c-track.md`. Target standard for C: **C17**.

Target standard: **C++20** (mention C++23 features like `std::expected` and `std::print`
when the compiler supports them).

## Contents
- Phase 0 — First real tool: SIP message viewer
- Phase 1 — Text protocols: SIP parser, SDP offer/answer
- Phase 2 — Binary protocols: RTP header decoder, pcap reader, RTP stream analyzer, RTCP
- Phase 3 — Media: G.711 codec + WAV, RTP-to-WAV call recorder
- Phase 4 — Networking: UDP SIP OPTIONS pinger, SIP transaction state machine
- Phase 5 — Concurrency & performance: jitter buffer, mini load tester
- Phase 6 — Capstone: stateless → stateful SIP proxy / B2BUA
- Phase 7 — Your own stack: RTP relay, SIP proxy, media server, tools (see `own-stack.md`)
- Cross-cutting habits (apply in every project)

---

## Phase 0 — First real tool

### P0. SIP message viewer
**VoIP goal:** read a raw SIP message from a text file and pretty-print the request
line/status line, each header on its own line, and the body.
**C++ concepts** (C version: see `c-track.md`): `std::string`, `std::getline`,
`std::ifstream`, functions, `const&` parameters, CMake basics, using the debugger on real input.
**Milestones:**
1. Set up the project folder and build it with CMake for the first time (they used a
   plain Makefile in F12; now explain what each CMake line does and why projects use it).
2. Read a file line by line, print line numbers. Handle a missing file gracefully.
3. Detect request vs response from the first line; print method/Request-URI or status code/reason.
4. Split headers from body at the empty line; handle `\r\n` line endings (real SIP uses CRLF!).
**Done when:** it prints an INVITE and a 200 OK captured from their own Asterisk/FreeSWITCH
(`sip set debug on` / `sofia loglevel all 9`) correctly.
**Ask them:** Why does the program print weird characters at line ends? What is the
difference between passing `std::string` by value and by `const&`? What happens at
runtime if you index past the end of a string?

---

## Phase 1 — Text protocols

### P1. SIP message parser library
**VoIP goal:** a reusable `sip::Message` type with parsed headers, usable by later projects.
**C++ concepts:** `struct`/`class`, constructors, member functions, `enum class`,
`std::vector`, `std::unordered_map`/`std::multimap`, `std::string_view` (and its lifetime
trap), `std::optional`, error handling (exceptions vs `std::expected`/error codes),
header/source split, a static library target in CMake, unit tests (Catch2 or GoogleTest).
**Milestones:**
1. Design first: they write down the types (Message, RequestLine, StatusLine, Header)
   before coding. Discuss why a header can appear multiple times (Via, Record-Route).
2. Case-insensitive header names; compact forms (`i`=Call-ID, `f`=From, `t`=To, `v`=Via,
   `m`=Contact, `l`=Content-Length, `c`=Content-Type).
3. Header line folding (continuation lines starting with SP/HTAB) and comma-separated
   multi-values.
4. Parse `From`/`To` tags, `CSeq` number+method, top `Via` branch parameter.
5. Validate: Content-Length vs actual body size, missing mandatory headers → error, not crash.
6. Serialize back to wire format; round-trip test (parse → serialize → parse == same).
**Done when:** ≥15 unit tests pass, including malformed inputs (empty, no CRLF, huge
Content-Length, header with no colon) and it runs clean under ASan/UBSan.
**Stretch:** fuzz it with libFuzzer (`-fsanitize=fuzzer`) — great lesson on why parsers
facing the internet must be robust.
**Ask them:** Should `getHeader("Via")` return a copy, a reference, a `string_view`, or an
optional? What happens to a `string_view` if the `std::string` it points into is
destroyed? Why does SIP need a multimap but a simple config file doesn't? Exception or
error code for a malformed packet from the network — which, and why?

### P2. SDP parser + offer/answer negotiation
**VoIP goal:** parse SDP bodies and compute the answer for an offer given local codec
preferences (RFC 3264), like Asterisk's `allow=`/`disallow=` logic.
**C++ concepts:** composition (Message has an Sdp body), `std::vector` of structs,
algorithms (`std::find_if`, `std::ranges`, `std::sort` with comparators), lambdas,
`std::from_chars` for safe number parsing, operator overloading (`operator==`, `<<`).
**Milestones:**
1. Parse `v=`, `o=`, `c=`, `m=audio <port> RTP/AVP <pts>`, `a=rtpmap`, `a=fmtp`, `a=ptime`,
   direction attributes (`sendrecv`/`sendonly`/`recvonly`/`inactive`).
2. Static payload types (0 PCMU, 8 PCMA, 18 G729) vs dynamic ones (`telephone-event`,
   opus) that need `rtpmap`.
3. Negotiation function: offer + local prefs → answer (or "488 Not Acceptable Here").
   Handle direction mapping (offer `sendonly` → answer `recvonly`) and hold (`c=0.0.0.0`
   old style vs `a=sendonly`).
4. Generate the answer SDP text with correct `o=` version increment.
**Done when:** tests cover: common codec, no common codec, DTMF negotiated, hold/resume re-INVITE.
**Ask them:** Whose codec order wins in the answer, and why? How would you test the
negotiation without writing any SIP code? Where would a lambda make this cleaner than a loop?

---

## Phase 2 — Binary protocols

### P3. RTP header decoder
**VoIP goal:** decode an RTP header from raw bytes (given as hex strings first).
**C++ concepts:** fixed-width integers (`uint8_t`, `uint16_t`, `uint32_t`), bit masks and
shifts, network byte order (`ntohs`/`ntohl`, or manual shifts, `std::byteswap` in C++23),
`std::span<const std::byte>`, why `reinterpret_cast` onto a packed struct is dangerous
(alignment, strict aliasing, bitfield layout is implementation-defined), bounds checking.
**Milestones:**
1. Hex string → `std::vector<std::byte>` / `uint8_t`.
2. Decode V, P, X, CC, M, PT, sequence number, timestamp, SSRC.
3. Skip CSRC list and header extension (X bit) correctly; handle padding (P bit).
4. Reject truncated/invalid packets without reading out of bounds.
**Done when:** decodes packets they copy from Wireshark ("Copy as Hex Stream") and agrees
with Wireshark on every field.
**Ask them:** Why can't you just cast the buffer to a struct with bitfields? What is the
max payload offset when CC=15 and X=1? What does `-fsanitize=address` say when you read
one byte too many?

### P4. pcap file reader
**VoIP goal:** read a `.pcap` (classic libpcap format, not pcapng) without libpcap, and
extract UDP payloads: Ethernet → IPv4 → UDP.
**C++ concepts:** binary file I/O (`std::ifstream` in binary mode, `read`), the pcap
magic number and endianness detection, layered parsing with small functions, classes
with invariants, iterators (make the reader usable in a range-for loop), RAII for files.
**Milestones:** global header + magic/endianness → per-packet record headers → Ethernet
(and VLAN 802.1Q) → IPv4 (IHL, fragments: detect and skip) → UDP ports + payload.
Classify payloads as SIP (text starts with method or `SIP/2.0`) or RTP (V=2 heuristic).
**Done when:** for a pcap of a call from their lab, it lists SIP messages (with P1's parser)
and counts RTP packets per SSRC.
**Stretch:** support pcapng, or use libpcap and compare the design.

### P5. RTP stream analyzer (like Wireshark's "RTP Stream Analysis")
**VoIP goal:** per SSRC: packet count, expected vs received, loss %, sequence errors,
duplicates, out-of-order, interarrival jitter (RFC 3550 §6.4.1 / Appendix A.8), max
delta, and stream start/end time. Map streams to calls using the SDP from SIP (P2).
**C++ concepts:** `std::unordered_map<uint32_t, StreamStats>`, sequence number wraparound
with unsigned arithmetic (and why `int16_t` diffs are a classic trick), `std::chrono`
durations, floating-point vs integer jitter, separation of parsing and analysis,
formatted output (`std::format`).
**Done when:** numbers match Wireshark within tolerance on 3 pcaps (clean, lossy — make
one with `tc netem` on Linux — and one with SSRC change mid-call).
**Ask them:** What happens to your loss counter when seq goes 65535 → 0? Why does
RFC 3550 compute jitter in timestamp units, and where does the clock rate come from?

### P6. RTCP SR/RR parser and generator
**VoIP goal:** parse compound RTCP (SR, RR, SDES, BYE) from the pcap; generate an RR
from P5's stats; compute round-trip time from LSR/DLSR.
**C++ concepts:** inheritance vs `std::variant` for packet types (have them try both and
compare), `std::visit`, NTP timestamp conversion with `std::chrono`, writing bytes in
network order, testing generator↔parser round-trips.
**Ask them:** Virtual functions or variant — which is easier to extend with a new packet
type, which with a new operation? (The expression problem — great design discussion.)

---

## Phase 3 — Media

### P7. G.711 codec + WAV writer
**VoIP goal:** μ-law and A-law encode/decode, write 8 kHz mono 16-bit PCM WAV files.
**C++ concepts:** bit manipulation, `constexpr` lookup tables generated at compile time,
`std::array`, writing little-endian binary headers, testing with known vectors (encode
→ decode error bounds), measuring speed (table vs computation) with a micro-benchmark.
**Done when:** a 1 kHz sine they generate, encoded and decoded, plays correctly; table
decode verified against the formula for all 256 values.
**Ask them:** Why is a `constexpr` table free at runtime? Why does μ-law invert bits?

### P8. RTP-to-WAV call recorder
**VoIP goal:** from a pcap, extract both directions of a G.711 call into WAV (or stereo
WAV, one channel per direction), handling loss (insert silence/comfort noise), reordering,
and timestamp gaps — like Wireshark's "RTP Player → Export".
**C++ concepts:** integrating own libraries (P4, P5, P7) in CMake, interfaces between
modules, ownership (`std::unique_ptr`) for per-stream writers, move-only types.
**Stretch:** decode `telephone-event` (RFC 4733) and print the DTMF digits pressed.

---

## Phase 4 — Networking

Do this phase on **Linux (WSL2 is fine)** with their real Asterisk/FreeSWITCH/OpenSIPS
lab as the peer. Windows Winsock differs; mention it, but don't learn both at once.

### P9. UDP SIP OPTIONS pinger (like `sipsak` / OpenSIPS dispatcher probing)
**VoIP goal:** send OPTIONS to a list of SIP endpoints, measure response time, report
status; retransmit per RFC 3261 Timer E (T1=500ms doubling, capped at T2=4s) until
Timer F (64*T1).
**C++ concepts:** POSIX sockets (`socket`, `sendto`, `recvfrom`, `poll`), a RAII `UdpSocket`
class (destructor closes fd), rule of 0/3/5, deleting copy and implementing move,
`errno`/`std::system_error`, timeouts with `std::chrono::steady_clock`, command-line args.
**Done when:** it correctly reports up/down/latency for their PBX, retransmits on loss
(test by firewalling with iptables), and Valgrind/ASan show no fd or memory leaks.
**Ask them:** What should happen if someone copies your `UdpSocket`? Why `steady_clock`
and not `system_clock`? How do you match a response to a request (branch + CSeq)?

### P10. SIP transaction state machine (client INVITE + non-INVITE)
**VoIP goal:** implement RFC 3261 §17.1 client transactions: states
Calling/Proceeding/Completed/Terminated, Timers A, B, D, E, F, K, ACK for non-2xx.
**C++ concepts:** state machines with `enum class` + `switch`, then with `std::variant`
of state structs; a timer wheel or `std::priority_queue` of deadlines; callbacks
(`std::function`) and their lifetime pitfalls; event loop with `poll`/`epoll`;
deterministic testing by injecting a fake clock.
**Done when:** places a call to their Asterisk extension (send INVITE with SDP from P2,
handle 100/180/200, send ACK, then BYE) and survives packet loss tests.
**Ask them:** How would you test Timer B firing without waiting 32 seconds? Who owns the
transaction object when a callback is still pending?

---

## Phase 5 — Concurrency & performance

### P11. Adaptive jitter buffer
**VoIP goal:** a jitter buffer like Asterisk's/FreeSWITCH's: insert packets out of
order, play out at fixed 20 ms ticks, handle loss, late packets, duplicates; then make
it adaptive (grow/shrink based on measured jitter).
**C++ concepts:** class templates (`JitterBuffer<Packet>`), ring buffers, `std::deque`
vs a custom fixed-size buffer, producer/consumer threads, `std::mutex`, `std::scoped_lock`,
`std::condition_variable`, `std::atomic`, data races and ThreadSanitizer
(`-fsanitize=thread`), lock-free SPSC queue as stretch.
**Done when:** a simulation feeding P5-style traffic with configurable jitter/loss shows
correct playout, and TSan reports no races.
**Ask them:** Which thread owns which data? What is the difference between a data race
and a race condition? Why can't you hold a mutex while sleeping until the next tick?

### P12. Mini SIP load tester (mini-SIPp)
**VoIP goal:** generate N calls per second (INVITE → 200 → ACK → pause → BYE) against
their PBX and report success rate, setup time percentiles, failures by status code.
**C++ concepts:** scaling an event loop to thousands of transactions, memory layout and
cache-friendly containers, object pools, profiling (`perf`, flame graphs), benchmarking
correctly, `-O2` vs `-O0`, avoiding allocations in hot paths, maybe Asio (standalone)
compared to raw epoll.
**Done when:** it sustains a target CPS on their lab, and they can show a profile and
explain the top hotspot they removed.

---

## Phase 6 — Capstone

### P13. SIP proxy: stateless → stateful (→ optional B2BUA)
**VoIP goal:** a small proxy like a tiny OpenSIPS: REGISTER handling with an in-memory
location table (with expiry), routing INVITEs to registered contacts, Via/Record-Route
handling, Max-Forwards, stateless first, then transaction-stateful with forking.
Optional B2BUA mode that anchors media by relaying RTP (port allocation, symmetric RTP /
NAT latching — the reason `nat=force_rport,comedia` exists in Asterisk).
**C++ concepts:** everything together: architecture and module boundaries, ownership
graphs, `shared_ptr`/`weak_ptr` where it is genuinely shared (and why to avoid it
otherwise), configuration loading, logging, graceful shutdown with signals, integration
tests with SIPp scenarios against it, CI (GitHub Actions running tests + sanitizers).
**Done when:** two softphones (e.g. Linphone/MicroSIP) register to it and call each other
with audio; SIPp scenarios pass; it's documented in a README they wrote.

### Optional detours (offer when relevant)
- **FreeSWITCH module in C++** — a `mod_` using `extern "C"` entry points; teaches C/C++
  interop, ABI, and how real VoIP engines expose APIs.
- **Asterisk AMI/ARI client** — TCP/WebSocket client, JSON parsing (nlohmann/json),
  async I/O.
- **SRTP** — AES-CM + HMAC-SHA1 with OpenSSL; teaches using C libraries safely from C++.
- **STUN client (RFC 5389)** — binary attributes, XOR-MAPPED-ADDRESS, NAT discovery.

---

## Cross-cutting habits (bring these up in every project)

- **Warnings & sanitizers always on** in debug builds: `-Wall -Wextra -Wpedantic -Werror`
  (or MSVC `/W4`), `-fsanitize=address,undefined`; `thread` for Phase 5.
- **Tests before "done"** — every milestone ships with tests; malformed network input is
  the most important test category in VoIP.
- **Git & GitHub** — follow the learner's current level in `git-workflow.md`: from Level 3
  every milestone is an issue → branch → small commits → PR → CI → review → merge; from
  Level 4 "done when" also means CI is green and the README is updated; each finished
  project gets a tag and a GitHub Release. Review their diff and commit history, not
  just the final files.
- **Read the RFC** — before each protocol project, ask them to find the relevant RFC
  section themselves and summarize the rule they'll implement.
- **Compare with real stacks** — after they finish, show them where FreeSWITCH/PJSIP/
  Asterisk handle the same thing and ask what they would steal or avoid.
- **clang-format + clang-tidy** — introduce in Phase 1, discuss each warning instead of
  silencing it.
- **Debugging & troubleshooting** — follow the learner's level in `debugging.md` (D4 with
  P0–P1, D5 with P2–P4, D6 with P5–P6, D7 with the C engine modules). Each project phase
  includes at least one debug lab built from that project (e.g. a crashing SIP parser
  input, a leaking pcap reader, a link failure in the C/C++ mix), and every crash found
  becomes a regression test.
