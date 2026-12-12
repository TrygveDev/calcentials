## Summary

<!-- What this changes and why, in a few plain sentences. Link the issue: Fixes #123 -->

## Testing

<!-- How you checked it: the smoke test, a test server, or both. -->

## Checklist

- [ ] `calx fmt --check calcentials.calx test/runner_main.calx` passes
- [ ] `calx check --plugin calcentials.calx` passes
- [ ] `sh test/run.sh` passes, and `test/expected.txt` is updated if the output changed on purpose
- [ ] Plugin code stays in `calcentials.calx`
- [ ] Docs in `docs/` and `CHANGELOG.md` (under Unreleased) are updated for user-facing changes
