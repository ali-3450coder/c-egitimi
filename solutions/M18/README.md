# strutil — release-ready mini-library (M18 mini-project)

The matured form of the M01 starter kit: a tiny C library with a real build, a
test suite, a coverage gate, a local CI pipeline, and semantic versioning. This
README is itself part of open-source hygiene (Bolum 10).

## Build & test (verified: make + gcc + gcov)

```sh
cd code/M18
make            # build libstrutil.a
make test       # run unit tests (fails on any assertion)
make ci         # LOCAL CI gate: verify -> test -> asan -> analyze
make coverage   # gcov line coverage
../../solutions/M18/coverage_gate.sh 80   # enforce >=80% coverage
```

`make ci` is the whole point: **CI is not magic, it is a script.** GitHub Actions
(`code/M18/ci.yml`) runs the identical `make ci` on every push — see that file.

## Alternative build systems (correct artifacts, not run here)

- `code/M18/CMakeLists.txt` — CMake (generator-agnostic). *[cmake not installed]*
- `code/M18/meson.build` — Meson + Ninja (declarative, fast). *[not installed]*

Both express the same build as the Makefile; on a machine with those tools they
build and test identically.

## Semantic versioning (verified: git)

`MAJOR.MINOR.PATCH` — MAJOR = breaking API change, MINOR = backward-compatible
feature, PATCH = backward-compatible fix. Releases are git tags:

```sh
git tag -a v1.0.0 -m "strutil 1.0.0"
git push --tags
```

## Release checklist (open-source hygiene)

- [ ] `make ci` green under gcc AND clang
- [ ] coverage gate passes
- [ ] CHANGELOG updated, version bumped (semver)
- [ ] README build/usage current
- [ ] LICENSE present; no secrets committed (Bolum 8 supply-chain)
- [ ] tagged release `vX.Y.Z`
