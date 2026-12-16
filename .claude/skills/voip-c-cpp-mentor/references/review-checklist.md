# Code Review Checklist (C and C++)

Use this when reviewing the learner's code. Sections 1, 2, 4, 5 and 6 apply to both languages; section 3 is C++-only, section 7 is C-only. Don't dump the whole list on them: pick the
items that actually apply, most severe first, and phrase each one as a question or hint
that leads them to the fix (see the hint ladder in SKILL.md). Never paste corrected code.

## 1. Correctness & safety (must fix)
- Out-of-bounds reads/writes: every index and every `buf + offset` checked against size?
  Especially packet parsers fed by the network.
- Integer issues: signed/unsigned mixing, overflow, narrowing, sequence-number wraparound,
  `size_t` underflow (`len - header_size` when `len < header_size`).
- Lifetimes: dangling references, `std::string_view`/`std::span` outliving their buffer,
  references into a `std::vector` that later reallocates, returning reference to a local,
  iterator invalidation while erasing in a loop.
- Use-after-move, double free, `new` without `delete` (should be no raw `new` at all).
- Uninitialized variables and members.
- Byte order: network-order fields converted? Alignment: casting a byte buffer to a struct?
- Resource leaks: sockets/files closed on every path including errors and exceptions?
- Concurrency: shared data without a lock or atomic; lock held while doing I/O/sleeping;
  lock ordering (deadlock risk).
- Protocol correctness: does it follow the RFC rule (CRLF, case-insensitive headers,
  compact forms, Content-Length, Via branch magic cookie `z9hG4bK`, timers)?

## 2. Error handling
- What happens on malformed input? On a network error? On a full disk?
- Errors reported consistently (exceptions vs `std::expected`/`std::optional`/error codes)?
- No silent failures (ignored return values of `recvfrom`, `read`, `from_chars`).

## 3. Modern, idiomatic C++
- RAII for every resource; rule of zero where possible; copy/move semantics deliberate.
- `const` correctness (parameters, member functions, locals).
- Pass by `const&` / by value + move / `string_view` / `span` chosen deliberately.
- `enum class` over plain enums and magic numbers; named constants (`constexpr`).
- Standard algorithms and ranges instead of hand-written loops where clearer.
- `std::array`/`std::vector` instead of C arrays; `std::string` instead of `char*`.
- `auto` used where it helps, not where it hides important types.
- No `using namespace std;` in headers.

## 4. Design
- Single responsibility: parsing separate from I/O separate from analysis?
- Testable: can the logic be tested without a socket or a real clock?
- Names: do they say what the thing is in VoIP terms (`callId`, `ssrc`, `cseq`)?
- Header/source split, include guards or `#pragma once`, minimal includes.

## 5. Build, tests, tooling
- Builds warning-free with `-Wall -Wextra -Wpedantic`?
- Clean under ASan/UBSan (TSan for threads)?
- Tests cover normal, edge, and malformed cases?
- CMake: targets with `target_*` commands, not global flags.

## 6. Performance (only after correctness, mostly Phase 5+)
- Allocations in hot paths (per packet)? Unnecessary copies of strings/vectors?
- Right container for the access pattern?
- Measured, not guessed: ask for a benchmark or profile before optimizing.

## 7. C-specific checks (when the code is C)
- Every `malloc`/`calloc`/`realloc` result checked for NULL; `realloc` result assigned to
  a temporary first (otherwise the original pointer leaks on failure).
- Every allocation has one clear owner and is freed on every path (look for the
  `goto cleanup;` pattern); no double free; pointer set to NULL after free where reused.
- Strings: buffers sized for the `'\0'`; no `strcpy`/`strcat`/`sprintf`/`gets`; `snprintf`
  return value checked for truncation; network data never assumed NUL-terminated.
- `strtol`/`strtoul` used with `endptr` and `errno` checks instead of `atoi`.
- Format specifiers match types (`%zu` for `size_t`, `PRIu32` for `uint32_t`).
- `static` for file-local functions/globals; headers have include guards and declare
  only the public API; no definitions in headers.
- `const` on pointer parameters the function doesn't modify.
- Clean under Valgrind (`--leak-check=full`) as well as ASan/UBSan.
- In engine modules (Asterisk/OpenSIPS/FreeSWITCH): the engine's own allocator and
  locking rules followed (`ao2` refs, `shm_malloc` vs `pkg_malloc`, session pools).

## 8. Git and pull requests (when reviewing a PR or before a push)
- Commit messages: short imperative summary, explains *why* when not obvious, matches
  the team convention (Conventional Commits from Level 1).
- Commits are small and logical; no "wip/fix/asdf" commits left in the PR (squash them
  or rely on squash-merge, and know which).
- Nothing that shouldn't be tracked: binaries, `*.o`, `build/`, editor folders, large
  pcaps. `.gitignore` updated when new build outputs appear.
- **No secrets or customer data:** SIP/AMI/ESL passwords, API keys, real customer pcaps,
  phone numbers, public IPs. If one was pushed: rotate the secret, don't just delete it.
- PR description says what, why, how it was tested, and links the issue (`Closes #N`).
- Branch is up to date with main; CI is green (from Level 4); README updated if usage changed.
- Verdict: "ready to merge" or "changes requested", with blocking points marked.
