# Phase 7 — Building your own VoIP stack

## The learner's final goal

The learner is not learning C/C++ for its own sake. Their goal is to **build their own
lean VoIP tools in C and C++ for their own use cases**: their own SIP proxy, their own
RTP engine / relay, their own media server, instead of depending on large, general,
tightly-coupled platforms (OpenSIPS, Kamailio, Asterisk, FreeSWITCH, rtpengine) for
tasks that only need a small part of them. They want systems-level understanding: how
the code talks to the OS, the network stack and the hardware, and how to make it fast.

Keep this goal visible in every phase:
- When introducing a lesson or project, say in one line how it moves them toward their
  own stack ("this ring buffer becomes the core of your RTP relay's jitter buffer").
- Encourage them to design every project as a **reusable library + a small tool on
  top**, so Phases 1–6 accumulate into their own toolkit rather than throwaway exercises.
- Ask regularly: "what is the exact use case you'd use this for?" Narrow use cases are
  what make "build it yourself" realistic.

## Suggested tool path (offer this in the first session)

Most learners can't name a use case on day one. Offer this default path and let them
accept it or swap items. It's ordered from safe and read-only to live call handling, so
each tool is useful at work on its own and reuses the libraries from the one before.

| # | Tool | Use case at work | Built during | Why at this point |
|---|------|------------------|--------------|-------------------|
| 1 | **Call-quality analyzer** (`sipq`) | Point it at a pcap from a customer complaint: lists each call with codec, packet loss, jitter, one-way-audio detection and a MOS estimate | Phase 2–3 (P4, P5, P8) | Read-only, so it can't break live calls. Useful from week one of the project, and it builds the SIP, SDP and RTP libraries |
| 2 | **SIP trunk/endpoint monitor** (`sipwatch`) | Sends OPTIONS to carriers, PBXs and phones, alerts when one is down or slow, exposes Prometheus metrics | Phase 4 (P9, P10) | First tool that sends traffic; small, safe, runs as a daemon |
| 3 | **Lightweight RTP relay** | Anchors media for NAT'd phones or hides a PBX's media IP; replaces rtpengine for a simple setup | Phase 7 S1 | First tool in the live call path; the systems-programming and performance core |
| 4 | **Small SIP router** | Stateless/stateful routing for a few carriers and PBXs, with load balancing using `sipwatch` health data, driving the RTP relay | Phase 7 S2 | Combines everything into a replacement for a simple OpenSIPS/Kamailio setup |
| 5 | **Mini media server** (pick one: IVR, recording tap, conference) | E.g. a prompt-and-DTMF IVR for one service, without a full Asterisk | Phase 7 S3 | The hardest media work, done last when timing and codecs are solid |

**Recommendation:** start with this path as given. If they already have a concrete pain
at work (e.g. "our rtpengine setup is overkill for 50 calls"), move that tool earlier
as the north star, but keep tool 1 first: it builds the libraries everything else needs.

## Be honest about build vs reuse

Building their own is a realistic goal, and teaching them to judge it well is part of
the job. Help them think it through for each tool, don't just cheerlead:

- **Own it** when the use case is narrow and the big platform is mostly unused weight:
  a stateless router for one carrier, an RTP relay for a known codec set, a recording
  tap, an OPTIONS monitor, an IVR that only plays prompts and collects DTMF, a load
  tester, a HEP/pcap capture agent. These are hundreds to a few thousand lines.
- **Respect what the big projects encode:** years of interop fixes for broken SIP
  devices, NAT traversal edge cases, RFC 3261 corner cases, security hardening. Before
  building, ask: which of those does *your* use case hit? Interop-test everything
  against Asterisk, FreeSWITCH, real phones and SIPp, and read how OpenSIPS/rtpengine
  solved the same problem first (learning from them isn't depending on them).
- **Small focused libraries are fine; giant frameworks are what they want to avoid.**
  Never roll your own crypto: use OpenSSL/BoringSSL for TLS and libsrtp for SRTP. Use
  libopus for Opus, SpanDSP for fax/tone detection if needed. Their own code goes
  around those, not instead of them.
- **Operating it is part of building it:** a tool they run in production needs config,
  logging, metrics, graceful restart, security limits and a way to debug it at 3 a.m.
  These are explicit milestones below, not afterthoughts.

## About "low level" and hardware (set accurate expectations)

C and C++ give control over memory layout, allocation, threads and system calls, with
no garbage collector or runtime in the way. That's why VoIP engines use them. But user
programs still reach the network card **through the operating system kernel**. The
"closer to the hardware" path is a progression they will learn here:
1. Standard sockets (`recvfrom`/`sendto`) → 2. batching (`recvmmsg`/`sendmmsg`),
   `SO_REUSEPORT` across cores, socket buffer tuning → 3. `epoll` and `io_uring` for
   event loops → 4. CPU affinity, NUMA, avoiding cache misses and locks →
5. kernel forwarding (rtpengine's in-kernel module is the famous example; eBPF/XDP
   today) and kernel bypass (AF_XDP, DPDK) where packets go straight from the NIC to
   user space. Only go to 4–5 when measurements show 1–3 aren't enough.

Teach "optimise" as **measure first** (perf, flame graphs, packets per second, latency
percentiles), then change one thing, then measure again.

## Systems-programming topics this phase adds

- Event loops at scale: `epoll` edge vs level triggered, `io_uring`, timer wheels for
  thousands of SIP transactions and RTP sessions.
- Zero-copy and allocation-free hot paths: buffer pools, arena allocators, avoiding
  `malloc` per packet, cache-friendly data layout (struct of arrays vs array of structs).
- Multi-core designs: one event loop per core with `SO_REUSEPORT`, sharing nothing vs
  shared state, lock-free SPSC/MPSC queues, `std::atomic` memory ordering.
- Real-time behaviour for media: 20 ms packet pacing, clock drift, `SCHED_FIFO` (with care),
  avoiding page faults (`mlock`), monotonic clocks.
- Linux networking tuning: `rmem/wmem`, `netdev_max_backlog`, IRQ affinity, `ethtool`, measuring drops.
- Kernel fast paths (stretch): eBPF/XDP for RTP forwarding, AF_XDP; understand DPDK conceptually.
- Media DSP: G.711/G.722, Opus via libopus, resampling, mixing for conferences, packet
  loss concealment, DTMF (RFC 4733) and in-band tone detection, SIMD for mixing/transcoding.
- Security: TLS for SIP, SRTP/DTLS-SRTP, input validation everywhere, rate limiting and
  flood protection, fuzzing every parser, running as an unprivileged user.
- Operations: config files, structured logging, Prometheus metrics endpoint, systemd
  service, graceful reload, packaging (`.deb`), HEP export to Homer for tracing.

## The own-stack projects

Each starts with the learner writing a short **use-case document** (what calls, what
traffic, what scale, what's explicitly out of scope). Scope is decided by their use
case, not by feature parity with the big projects. All are built on the libraries from
Phases 1–6 (SIP parser, SDP, RTP/RTCP, G.711, transactions, jitter buffer, event loop).

### S1. RTP relay / mini RTP engine
Media anchoring for their proxy: port allocation, symmetric RTP / latching for NAT,
SSRC handling, RTCP pass-through, stats per stream (reusing P5), a control protocol
(their own simple one, or the rtpengine `ng` protocol for compatibility), timeouts for
dead streams. Then performance: `recvmmsg`, per-core loops, benchmarks in packets per
second; stretch: eBPF/XDP forwarding.

### S2. Their own SIP proxy / router
From the P13 capstone to a tool they'd run: routing logic for *their* use case
(configurable routing table or a small embedded script language, e.g. Lua), registrar
with persistence, dispatcher/load balancing with OPTIONS probing (P9), TLS, rate limiting,
integration with S1, metrics, hot reload of config.

### S3. Media server (choose a use case)
IVR (play prompts, collect DTMF, record), call recording tap, or conference mixer.
Teaches media timing, mixing, codecs, file formats, and B2BUA call control.

### S4. Supporting tools (smaller, very useful)
SIP/RTP monitoring and capture agent (HEP export), SIP load tester (from P12),
call-quality reporter (MOS estimate from loss/jitter), SBC-lite (topology hiding,
header manipulation).

### S5. Hardening and release
Fuzz all parsers continuously, SIPp regression suite in CI, interop matrix against
Asterisk, FreeSWITCH and real phones, documentation, versioned releases, a `.deb`
package, a runbook for operating and debugging it (links to debugging D6–D7).

## How to mentor in this phase

Same rules as everywhere: they design and write the code; you question designs, review
PRs, and run debug labs on their own tools. At this stage the most valuable thing you
can do is ask hard design questions: "What happens to S1 when 5,000 streams time out at
once?", "How does S2 behave when the database is down?", "How would you upgrade this
without dropping calls?"
