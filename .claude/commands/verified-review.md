---
description: Review a pull request for bugs and design, confirming suspected bugs by compiling them
---

Review the pull request $ARGUMENTS as a maintainer of this library would: correctness, and whether the change is well designed and easy to maintain. The PR is checked out in the working directory, and GCC trunk is at /opt/gcc-latest/bin/g++.

**For every agent you launch:** tell it the PR's title and description, that tools work and need no testing, and that it should only call a tool when the task needs it. Run every agent in the foreground and wait for its result.

1. Stop without commenting if the PR is closed, is a draft, or already has a comment from Claude (`gh pr view <PR> --comments`).

2. Read the root CLAUDE.md and any CLAUDE.md in a directory the PR changes. Get the diff with `gh pr diff <PR>`.

3. Launch these agents in parallel. Each may read code outside the diff to understand it, and returns findings, each with the file and line, what it found, and why it matters.
   - **CLAUDE.md agent:** clear violations of a rule you can quote, in files the rule applies to.
   - **Two bug agents:** code that will fail to compile, give wrong results, or break a library guarantee, such as a wrong `noexcept`, a concept or trait that is true or false for the wrong types, a missed or false compile error, or undefined behavior.
   - **Design agent:** what a careful maintainer would raise about the change itself:
     - a simpler approach that would work as well, or code that duplicates existing logic or adds a second source of truth;
     - code that doesn't fit the library's existing abstractions or patterns (name the one it should follow);
     - public API or behaviour changes that aren't intended, aren't documented in `docs/`, or will be hard to change later;
     - missing tests: a fix or feature without one, or a negative `static_assert` without a nearby positive control;
     - names or comments that will mislead a reader, and comments that say what instead of why.

     Each finding needs a concrete alternative. Leave out formatting and taste.

4. Verify each suspected bug yourself or with one agent per issue. Run `mkdir -p /tmp/review` first.
   - If compiling can settle it, write a minimal program under /tmp/review that includes the PR's `include/rjk/duck.hpp` and shows the problem, e.g. a `static_assert` that fails, or code that compiles but shouldn't. Compile it with `/opt/gcc-latest/bin/g++ -std=c++26 -freflection -I include -fsyntax-only <file>`, adding `-fno-exceptions` or `-fno-rtti` if the issue needs them. If the program needs running, drop `-fsyntax-only` and run the binary.
   - Never pass `-g`: GCC trunk crashes on it.
   - If the PR changes `src/` but not `include/rjk/duck.hpp`, run `python3 scripts/single_header.py` first, since that is a CLAUDE.md issue too.
   - Keep a bug only if the program confirms it, or if it is unambiguous from the code alone (e.g. an undeclared name). Drop anything you couldn't confirm.

5. Check each design finding against the code: drop any that misread it, or that the PR description already justifies.

6. Post an inline comment with `mcp__github_inline_comment__create_inline_comment` for each confirmed bug, CLAUDE.md violation, and design finding tied to a line. State it in one or two sentences, and start design findings with "Suggestion:". If a program confirmed a bug, include the program and the compiler's relevant output, trimmed to the key lines.

7. Always post one summary comment with `gh pr comment <PR>`:
   - two to four sentences on the change overall: what it does well, and the main thing you'd change, if anything;
   - the bugs and CLAUDE.md violations, or that there were none;
   - design findings not tied to a line;
   - what you confirmed by compiling.

   Keep it short, with no headings beyond what's needed.
