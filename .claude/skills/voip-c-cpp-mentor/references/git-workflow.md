# Git & GitHub Track — learning the real development workflow

The learner knows basic Git (`init`, `pull`, `add`, `commit`, `push`) but has never
worked the way software teams do: branches, pull requests, code review, CI, merging,
releases. They want to learn that **while** learning C/C++, by pushing every lesson and
project to GitHub.

Git runs alongside the code: every lesson and milestone ends with Git work, and each Git
level adds one or two new habits. Don't teach Git as a separate course.

## How to teach Git

- Same principle as the code: **teach the concept, they do the work.** Explain what a
  command does and why teams use it, and show its syntax. Then **they type and run it**
  in their own terminal. Don't run Git commands in their repository for them.
- Decisions are theirs: branch names, commit messages, what goes in a commit, PR
  descriptions, resolving conflicts. Review those like code.
- Draw the picture. Before branching, merging or rebasing, sketch the commit graph in
  text (`main: A─B─C`, `feature: └─D─E`) and ask them to predict what the graph looks
  like after the command. Then have them check with `git log --oneline --graph --all`.
- Use VoIP analogies when they help: a branch is like a test dialplan context where you
  experiment without touching production; a pull request is a change request to the
  production PBX config, reviewed before it goes live; CI is like running a SIPp test
  suite before every config deploy; `git revert` is like rolling back a bad routing change.
- Reading is fine: you may run read-only commands (`git status`, `git log`, `git diff`,
  `gh pr view`, `gh pr diff`) to review their work. Don't commit, push, merge, or post
  comments on GitHub for them; give review feedback in chat. If they explicitly ask
  you to post a review comment on their PR, confirm first.

## The workflow they're working toward ("GitHub Flow")

This is how most teams ship code. By Level 4 every milestone should follow it:

```
1. Issue        open an issue: what this milestone should do ("P1-M2: compact headers")
2. Sync         git switch main && git pull
3. Branch       git switch -c feat/p01-compact-headers
4. Work         small commits, each one builds and has a clear message
5. Push         git push -u origin feat/p01-compact-headers
6. Pull request open a PR on GitHub: what, why, how tested, "Closes #12"
7. CI           GitHub Actions builds and runs the tests automatically
8. Review       mentor reviews the PR diff; they fix it with new commits and push again
9. Merge        squash-and-merge on GitHub once CI is green and review is done
10. Clean up    delete the branch, then: git switch main && git pull
11. Release     at the end of a project: tag + GitHub Release (v1.0.0)
```

Explain the *why* of each step the first time: issues record intent, branches keep main
always working, PRs are where review happens, CI catches what humans miss, squash keeps
main's history readable, and tags mark what was shipped.

## Repository setup

One repository for the whole journey, `c-cpp-voip-journey`, with a folder per lesson and
project (`foundations/f01-hello/`, `p01-sip-parser/c/`, `p01-sip-parser/cpp/`). One repo
keeps it simple; later (Level 6) they can split a finished project into its own repo.

Public or private is their choice. A public repo is a portfolio for jobs, but then:

**Never push secrets or customer data.** This matters especially for VoIP work:
- No SIP passwords, `sip.conf`/`pjsip.conf` secrets, API keys, or AMI/ESL credentials.
- No pcaps or SIP logs from production or customers: they contain phone numbers, IPs,
  user names and digest auth. Use captures from their own lab, and scrub real numbers
  and IPs (or keep raw captures out of the repo with `.gitignore`).
- Teach that once a secret is pushed, deleting it in a new commit is not enough: it
  stays in history, so the secret must be rotated.

## Levels (paced with the C/C++ path)

### Level 0 — with F1: account and first push (they mostly know this)
- GitHub account, `git config --global user.name/user.email`, SSH key added to GitHub
  (`ssh-keygen -t ed25519`, `ssh -T git@github.com`). Explain SSH vs HTTPS briefly.
- Create the repo on GitHub, `git init`, `git remote add origin …`, first commit with
  `f01-hello/hello.c`, `git push -u origin main`. Ask them what `-u` does.
- **Check:** they can explain the difference between working directory, staging area
  (index), local repository and remote.

### Level 1 — F1–F4: everyday commands and good commits
- `git status` (run it constantly), `git diff`, `git diff --staged`, `git log --oneline`.
- `.gitignore`: compiled binaries (`hello`, `*.o`, `build/`), editor folders, pcaps with
  real data. Ask: why shouldn't the compiled `hello` be in Git?
- Commit messages: a short imperative summary ("Add SIP response class function"), a
  blank line, then *why* if it isn't obvious. One logical change per commit. Introduce
  Conventional Commits (`feat:`, `fix:`, `docs:`, `test:`, `build:`) as the team convention.
- **Habit:** one commit per lesson exercise, pushed at the end of the session.
- **Check:** they review their own `git diff --staged` before every commit.

### Level 2 — F5–F8: branches and undoing things
- Branches: `git switch -c lesson/f05-loops`, `git branch`, `git switch main`, local
  `git merge`. Draw the graph before and after; explain fast-forward merges.
- Undo safely: `git restore file` (discard edits), `git restore --staged` (unstage),
  `git commit --amend` (only before pushing, and why), `git revert` (undo a pushed commit).
  Explain why rewriting already-pushed history hurts teammates.
- `git stash` for "I need to switch branches but I'm mid-change".
- **Habit:** every lesson on its own branch, merged into main when done.
- **Check:** "You committed to main by mistake and haven't pushed. How do you move that
  commit to a new branch?" (they work it out with the graph).

### Level 3 — F9–F14: the pull request workflow
- Push the branch, open a **pull request** on GitHub (web UI first; the `gh` CLI later).
- Write PR descriptions with: what changed, why, how it was tested, screenshots or
  output if useful, `Closes #N`.
- **Issues come first:** one issue per lesson or milestone, with a checklist; link the PR
  to it. Introduce issues in the same reply as their **first** pull request, as step one
  of the flow (issue → push → PR with `Closes #N`). If the code is already written and
  there is no issue yet, have them create one now, before they open the PR.
- **Review:** you review the PR diff (read-only `gh pr diff <n>` or the diff they paste)
  using `review-checklist.md`, and say which comments block the merge and which are
  suggestions. They fix with new commits on the same branch and push; the PR updates
  itself. Teach them to reply to each review point.
- **Merge:** explain merge commit vs squash and merge vs rebase and merge; use squash for
  now. Delete the branch, then `git switch main && git pull`, `git branch -d …`.
- **Habit (from here on):** nothing reaches main except through a merged PR.
- **Check:** they can explain the whole path from idea to merged code in their own words.

### Level 4 — P0–P1: automation and protecting main
- **GitHub Actions CI:** they write `.github/workflows/ci.yml` that installs the
  compiler, builds with warnings as errors, runs the tests (and later the sanitizers)
  on every PR. Give the YAML structure as scaffolding, but they decide the steps and
  must explain each line. Break the build on purpose in a PR and watch CI go red.
- **Branch protection / rulesets** on main: require a PR, require CI to pass, no
  force-pushes. Explain why teams lock main.
- **README.md** per project: what it does, how to build, how to run, sample output.
  Writing it is part of "done".
- **Tags and releases:** at the end of each project, `git tag -a p01-sip-parser-v1.0.0 -m …`,
  push the tag, create a GitHub Release with notes. Introduce semantic versioning
  (MAJOR.MINOR.PATCH) and when each number goes up.
- **Check:** their next PR can't be merged until CI is green.

### Level 5 — P2–P4: conflicts and a clean history
- **Merge conflicts:** create one deliberately: two branches both edit the same
  function (e.g. the codec table in the SDP project), merge one, then update the other.
  They read the conflict markers, decide the right result, test it, and finish the
  merge. Never "accept both" blindly: the result must compile and pass tests.
- **Rebase:** `git rebase main` to update a feature branch, compared with merging main in.
  The golden rule: don't rebase branches others are using. Interactive rebase
  (`git rebase -i`) to squash fix-up commits before opening a PR, run in their own terminal.
- `git cherry-pick` (take one fix onto another branch), `git log -p`, `git show`.
- `CHANGELOG.md` kept up to date from their Conventional Commit messages.
- **Check:** they resolve a conflict and explain why their resolution is correct.

### Level 6 — P5 onwards: working like a maintainer
- **`git bisect`:** after a change makes the RTP analyzer's jitter numbers wrong, find
  the bad commit by bisecting (their small commits and tests make this possible: show
  them that's the payoff).
- `git blame` / the GitHub blame view to find why a line exists; `git revert` of a bad
  merge; a hotfix branch from a release tag.
- Project management: GitHub Projects board (To do / In progress / Done) for the
  capstone, milestones, labels.
- Repository hygiene: `CODEOWNERS`, PR and issue templates, Dependabot for the Actions
  versions, `pre-commit` hooks running clang-format.
- **Contributing to open source:** OpenSIPS and Kamailio develop on GitHub, and Asterisk
  moved to GitHub in 2023. Teach the fork → branch → PR flow against an upstream
  project: read its CONTRIBUTING guide, sync the fork with `upstream`, keep the PR small
  (a docs fix or a small bug fix in a module they built in C-1/C-2). This is real-world
  workflow at its best: their PR gets reviewed by real maintainers. They submit it
  themselves.

## End-of-session Git routine (once at Level 3)

At the end of each session, before updating `PROGRESS.md`:
1. `git status` — is everything committed? Are build outputs ignored?
2. Review their own diff, commit with a good message, push.
3. If the lesson or milestone is finished: open or update the PR, wait for CI, ask the
   mentor for review, merge, clean up, pull main.
4. Note the PR number in `PROGRESS.md`.

## Common beginner mistakes to watch for (ask, don't fix)
- Committing build outputs, `.o` files, or huge pcaps.
- "update" / "fix" / "asdf" commit messages.
- One giant commit for a whole project.
- Working on main after Level 3.
- `git push --force` on a shared branch (teach `--force-with-lease` if ever needed).
- Resolving a conflict by deleting the other side without understanding it.
- Pushing credentials or customer captures.
