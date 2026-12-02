---
description: Review a pull request, confirming suspected bugs by compiling them
---

Review the pull request $ARGUMENTS. The PR is checked out in the working directory, and GCC trunk is at /opt/gcc-latest/bin/g++.

**For every agent you launch:** tell it the PR's title and description, that tools work and need no testing, and that it should only call a tool when the task needs it. Run every agent in the foreground and wait for its result.

1. Stop without commenting if the PR is closed, is a draft, or already has a comment from Claude (`gh pr view <PR> --comments`).

2. Read the root CLAUDE.md and any CLAUDE.md in a directory the PR changes. Get the diff with `gh pr diff <PR>`.

3. Launch these agents in parallel. Each returns a list of suspected issues, each with the file and line, what's wrong, and why.
   - **Two CLAUDE.md agents:** clear violations of a rule you can quote, in files the rule applies to.
   - **Two bug agents:** code that will fail to compile, give wrong results, or break a library guarantee, such as a wrong `noexcept`, a concept or trait that is true or false for the wrong types, a missed or false compile error, or undefined behavior. They may read code outside the diff to understand it.

   Only high-signal issues: no style, naming, or suggestions, and nothing that depends on inputs the code never receives.

4. Verify each suspected bug yourself or with one agent per issue. Run `mkdir -p /tmp/review` first.
   - If compiling can settle it, write a minimal program under /tmp/review that includes the PR's `include/rjk/duck.hpp` and shows the problem, e.g. a `static_assert` that fails, or code that compiles but shouldn't. Compile it with `/opt/gcc-latest/bin/g++ -std=c++26 -freflection -I include -fsyntax-only <file>`, adding `-fno-exceptions` or `-fno-rtti` if the issue needs them. If the program needs running, drop `-fsyntax-only` and run the binary.
   - Never pass `-g`: GCC trunk crashes on it.
   - If the PR changes `src/` but not `include/rjk/duck.hpp`, run `python3 scripts/single_header.py` first, since that is a CLAUDE.md issue too.
   - Keep an issue only if the program confirms it, or if it is unambiguous from the code alone (e.g. an undeclared name, or a quoted CLAUDE.md rule). Drop anything you couldn't confirm.

5. For each confirmed issue, post an inline comment on the changed line with `mcp__github_inline_comment__create_inline_comment`. State the problem in one or two sentences. If a program confirmed it, include the program and the compiler's relevant output, trimmed to the key lines.

6. If nothing was confirmed, post one comment with `gh pr comment <PR>`: "No issues found. Checked for bugs and CLAUDE.md compliance, confirming suspected bugs with GCC trunk."
