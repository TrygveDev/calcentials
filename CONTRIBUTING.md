# Contributing to Calcentials

Thanks for helping. You can help with bug reports, features, docs and tests. You do not need to know Calx well to start. The plugin is one readable file, and the smoke test runs without a server.

## Ways to help

- **Report a bug or ask for a feature.** Use the [issue forms](https://github.com/TrygveDev/calcentials/issues/new/choose).
- **Port an EssentialsX feature.** [Coming from EssentialsX](docs/migrating-from-essentialsx.md#not-ported-yet) lists the features that are not ported yet. Comment on the issue, or open one, before you start, so that two people do not do the same work.
- **Improve the docs.** If something was unclear to you, it is probably unclear to others.
- **Improve the images.** The banner, logo and social preview are drawn by code in `assets/src/render.html`. [Brand](docs/brand.md) explains how to change them.

## Set up

1. Install Calx. Use the version in [`.calx-version`](.calx-version):

   ```sh
   curl -fsSL https://calxlang.com/install.sh | CALX_VERSION=$(cat .calx-version) sh
   ```

   On Windows, in PowerShell:

   ```powershell
   $env:CALX_VERSION = Get-Content .calx-version; irm https://calxlang.com/install.ps1 | iex
   ```

2. Fork the repository, clone your fork, and check that everything passes:

   ```sh
   calx check --plugin calcentials.calx
   sh test/run.sh
   ```

On Windows, run the `sh` commands in Git Bash.

## Make a change

1. Create a branch from `main`.
2. Make the change in `calcentials.calx`. Keep the plugin in that one file. That is the point of the project, and CI checks it.
3. Follow the rules in [Architecture](docs/architecture.md#rules-the-code-follows):
   - Keep no state in the plugin. Store values in host-owned records: `EssData` or `EssLive` for a player, and `ServerData` or another server record for the server.
   - Change a server-wide record that players change, such as `Bank` or `Moderation`, only in the global phase. Region code sends a message to the global instance instead.
   - Read each record once and write it once at most in each command or event.
   - To affect a player in another region, send a `@message` to their region. Do not call into it.
   - Do not subscribe to movement events.
4. Do not add a command that Calcite or vanilla already has. See [Not in Calcentials](docs/commands.md#not-in-calcentials).
5. Name a new permission node `calcentials.<command>`. Give it `default: Access.Op, level: 2` if it affects other players or the server.
6. Add the command to `test/runner_main.calx`. Then run `UPDATE=1 sh test/run.sh`, and check the diff of `test/expected.txt`.
7. Update the docs in `docs/` and add a line under **Unreleased** in [CHANGELOG.md](CHANGELOG.md).
8. Format the code and check it:

   ```sh
   calx fmt calcentials.calx test/runner_main.calx
   calx check --plugin calcentials.calx
   sh test/run.sh
   ```

## Open a pull request

- Keep pull requests small, with one feature or fix each. Several small pull requests are easier to review than one large one.
- Use a short title in the imperative mood, such as "Add /seen" or "Fix /home with no homes".
- Fill in the template. CI must pass before we merge.
- We squash-merge, so the commits in your branch do not need to be tidy.

## Code style

- `calx fmt` decides the formatting.
- Every command, message and event has a `///` doc comment that says what it does. Command comments start with the usage, for example ``/// `/home [name]`: teleports you to a home.``
- Messages to players are short and say what to do next: "No home called base. Your homes: home, mine".
- Use the `good` and `bad` helpers for green and red feedback.

## The Calcite SDK

`vendor/calcite-sdk` is a copy of Calcite's `plugins/sdk`. Do not edit it directly.

- To update it, run `sh scripts/update-sdk.sh <calcite-commit>`.
- If the SDK has a bug, fix it in [Calcite](https://github.com/ellipog/calcite) first. Until Calcite merges the fix, put the patch in `vendor/patches/`.
- If Calcentials needs a host call that the SDK does not have, open an issue or a pull request on Calcite. Then link it from the Calcentials issue.

## Code of conduct

Everyone who takes part must follow the [Code of Conduct](CODE_OF_CONDUCT.md).

## License

By contributing, you agree that your contributions are licensed under the [MIT License](LICENSE).
