# Repository workflow

Branches, worktrees, commits, pull requests, releases and tracking.
Read this before any git, branch, commit, PR or issue operation.

## Branches

- `main` — the default and only long-lived branch, protected: no deletion,
  no force push. It receives the feature and fix branches. Releases are
  tagged on it.
- Never commit directly on `main`.
- Feature and fix branches — one per change, created from `main`, named
  `<type>/<short-description>` where `<type>` is a Conventional Commits type:
  `feat/`, `fix/`, `docs/`, `refactor/`, `perf/`, `test/`, `build/`, `ci/`,
  `chore/`, `style/`, `revert/` (e.g. `feat/vulkan-swapchain`).
- Never enable automatic deletion of merged branches on the remote. Never
  delete a branch, locally or on the remote, without asking the user first.
  `main` is permanent.

## Worktrees

All work happens in worktrees under `.worktrees/`, ignored by git, one per
branch. Name each worktree after its branch, so the path carries the
Conventional Commits type. Create it from `main`; once the branch is merged
and the user agrees, remove the worktree and its branch:

```sh
NAME="feat/my-new-feature"
git worktree add -b ${NAME} .worktrees/${NAME} main
git worktree remove .worktrees/feat/my-new-feature
git branch -d feat/my-new-feature
```

A worktree containing submodules cannot be moved with `git worktree move`:
move the directory, then run `git worktree repair`.

## GitHub protections

The repository settings and the ruleset `main` enforce the rules of this
page; read them with `gh api repos/{owner}/{repo}/rulesets`. Change
them only when the user asks.

## Commits

- Follow Conventional Commits:
  <https://www.conventionalcommits.org/en/v1.0.0/>. Read that spec when in
  doubt. Format: `type(scope): description`, with `!` after the type or
  scope, or a `BREAKING CHANGE:` footer, for a breaking change. The scope is
  the area touched (`cmake`, `core`, `deps`, `agents`, `readme`…).
- Keep commits small and atomic: one coherent change, no unrelated work
  mixed in.
- Commit a step only after the user has reviewed it.
- An agent may co-sign its commits and PRs with its own name and the model
  used, e.g. `Co-Authored-By: <agent> <model> <<email>>` as a commit trailer
  or at the end of a PR description. If the user opposes it, don't.

## Pull requests

- Feature or fix branch → `main`, merged with a squash merge. The PR title
  follows Conventional Commits: the squash keeps it as the commit message.
- Parked in-progress code (an experiment that doesn't work yet but is worth
  keeping) lives in a draft PR, with notes and findings in its description —
  not in a separate Markdown write-up.

## Releases

The project version is `VERSION` in `project()` (`CMakeLists.txt`). Before
each tag, a `chore(release): vX.Y.Z` PR into `main` sets it to the version
about to be tagged; the release is tagged by hand as semver `vX.Y.Z` on that
commit, once CI is green. Never tag unless the user asks.

Pre-releases follow semver: `vX.Y.Z-alpha.N`, then `-beta.N`, then `-rc.N`,
all before `vX.Y.Z`. `project(VERSION)` only takes numbers, so it holds the
`X.Y.Z` the pre-release leads to; the label lives in the tag only.

## Tracking

The plan is [ROADMAP.md](../../ROADMAP.md): its steps and their checkboxes
are the state of the work. No GitHub Project, no milestones. A PR that
completes a step ticks it in the same change. Steps are added one at a time,
when the next feature of the game is chosen with Xavier; do not add steps
ahead.

The ideas of the project live in [docs/ideas/](../../docs/ideas/README.md).
A new idea or the outcome of a discussion is added to the file of its
subject (the README is the index); nothing is deleted there. A PR that completes a feature documents it in
`docs/` (what was chosen, why, how it works) and updates
[docs/architecture.md](../../docs/architecture.md) so it draws the engine as
it now is. Diagrams are Mermaid only.

Issues are optional: for bugs, and for ideas to park. An issue states its
goal and how to verify it.
