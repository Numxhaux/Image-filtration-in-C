# Contributing

Thanks for helping. This is a small project, so the process is light.

1. Open an issue first for anything bigger than a bug fix, so we can agree on the approach.
2. Fork, create a branch, and make your change.
3. Run `make check`. It must pass with no sanitizer errors.
4. If you changed a filter's output on purpose, run `make golden` and commit the updated `tests/golden.sha256`. Say why in the pull request.
5. Open a pull request with a short description and, for visual changes, a before/after image.

Guidelines:
- Plain C11, no external libraries.
- Keep the code readable; this project is also used as a reference.
- Compile cleanly with `-Wall -Wextra -Werror`.
- Add a sample under `samples/` only if it covers a new case, and keep it small (< 100 KB).
