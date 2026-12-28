# Running the server with Docker Compose

Builds the core from this checkout and runs MySQL 8.0, `authserver` and `worldserver`.
Run every command from the repository root.

1. Download `playerbot-ci-database.zip` from the
   [latest playerbot build](https://github.com/1LineAtaTime/LoA-Pandaria-Playerbots/releases/tag/ci-playerbot)
   and unzip `auth.sql`, `characters.sql`, `world.sql` and `playerbots.sql` into `./dumps`.
2. Copy `.env.example` to `.env` and set the two passwords.
3. Compile the core (takes a while; lower `BUILD_JOBS` in `.env` if it runs out of memory):

   ```
   docker compose build worldserver
   ```
4. Extract the game data into `./data`, once. Set `CLIENT_DIR` in `.env` to your 5.4.8 client
   folder, or copy the client to `./client`. This takes several hours. The extractors write
   their working files into the client folder.

   ```
   docker compose --profile tools run --rm extract
   ```

   If you already have `dbc`, `maps`, `vmaps`, `mmaps` and `cameras`, put them in `./data` instead.
5. Start the database. The first start imports the dumps; `--wait` returns when it is ready:

   ```
   docker compose up -d --wait db
   ```
6. Start the servers. The first run creates the `.conf` files in `./config`:

   ```
   docker compose up -d authserver worldserver
   ```
7. Open the worldserver console to create an account (detach with Ctrl-P, Ctrl-Q):

   ```
   docker compose attach worldserver
   account create <name> <password>
   account set gmlevel <name> 3 -1
   ```

## Notes

+ The database connections, `DataDir` and `LogsDir` are set by `docker-compose.yml` and override
  the `.conf` files. Change everything else in `./config`, then
  `docker compose restart worldserver`.
+ MySQL is published on `127.0.0.1:3306` only. If that port is taken, change or remove it in
  `docker-compose.yml`; the servers do not need it.
+ The realm address is `127.0.0.1`. To connect from other machines, change it in the `realmlist`
  table of the `auth` database.
+ The database and the servers run in UTC. Set `SERVER_TZ` in `.env` to use another timezone, then
  run `docker compose up -d` to recreate the containers. On a server that already has characters,
  this can move the next raid reset to another day: the core keeps the local date of the resets
  stored in `characters.instance_reset` and only corrects the hour.
+ The dumps are imported only when the `db-data` volume is first created. Rebuilding the image
  does not update an existing database: the image holds no SQL files, so apply new files from
  `sql/updates` yourself, after a backup.
+ `docker compose down` keeps the database. `docker compose down -v` deletes it, characters
  and accounts included.
