# Repository Guidelines

## Project Layout

The server targets Mists of Pandaria 5.4.8, client build 18414. Core gameplay lives in `src/server/game/`, encounter and quest scripts in `src/server/scripts/`, and bot AI and commands in `modules/mod_playerbots/src/`. Put core database updates in `sql/updates/` and bot module migrations in the appropriate database folder under `modules/mod_playerbots/data/sql/`.

## Build and Run

Install the dependencies listed in the [README](README.md). From the repository root, configure an out-of-source Release build with Playerbots and the data extractors, then compile it.

```sh
cmake -S . -B build -DPLAYERBOTS=ON -DTOOLS=ON -DELUNA=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
```

For a fresh local realm, import the matching release databases for auth, characters, world, and playerbots. Set database connections and `DataDir` in the server configuration files. Bots require enUS DBCs. Start `authserver` before `worldserver`.

## Testing and Contributions

Build the affected targets and exercise the change on a local realm. For a login check, run this command from `contrib/headless-client/` with a test account. [Headless client guide](contrib/headless-client/README.md)

```sh
python headless.py --account TESTACC --password PASS --cmd test
```

For gameplay changes, exercise the affected quest, encounter, or bot command in game. Include the steps and expected result in the pull request so another contributor can repeat the check.

Use four spaces, LF endings, and the naming conventions of neighboring C++ code. Write imperative commit subjects such as “Fix guild bot login permissions.” Describe the behavior and checks in the PR. Upstream PRs target `playerbot`. [Coding standards](doc/code_standards.md)
