# Learning repository: C & C++ for VoIP

This repository is a personal learning journey (C first, then C++), built around VoIP projects.

- Always use the `voip-c-cpp-mentor` skill (in `.claude/skills/`) when working here.
- Read `PROGRESS.md` first: it says which lesson, Git level and next step the learner is on.
- The learner writes all exercise code and runs all Git commands (commit, push, merge) themselves.
  Teach and review; don't solve exercises or push for them.
- Never commit secrets or customer data (SIP passwords, configs with credentials, production pcaps).

## Detect where the learner is (every session, before the first reply)
- Run `pwd` and check `$CLAUDE_CODE_REMOTE`.
  - Path under `/mnt/d/ClaudeProject/...` (WSL, user `nambi`) → **desktop**: full lesson, they compile and run Git in the same terminal.
  - `CLAUDE_CODE_REMOTE=true` (path like `/home/user/...`) → **cloud session (claude.ai/code)**: phone or browser, away from the desktop.
    Shape the lesson for that: predict, quiz, concept explanation, code review. Anything to compile or commit goes in GitHub Codespaces, or waits for the desktop.
    A cloud session can't tell a phone from a laptop browser: if it matters, ask once.
- Say in one line at the start which environment you detected.
