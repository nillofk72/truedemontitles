# Demon Titles

Shows a coloured rank badge next to a player's username (profile page, and
leaderboards/friends/search lists) based on demons beaten.

| Demons beaten | Title |
|---|---|
| 1-2 | Starter |
| 3-4 | Medium Starter |
| 5-10 | Novice |
| 11-15 | Professional |
| 16-17 | Legend |
| 18-19 | Elder Legend |
| 20-100 | Candidate Master |
| 101-200 | Professional Master |
| 201-499 | International Master |
| 500-999 | Grandmaster |
| 1000+ | Super Grandmaster |

0 demons = no title. Edit the `TIERS` table in `src/main.cpp` to change names, ranges or colours.

## Build
Local: install Geode SDK + CLI, then run `geode build` in this folder.
No setup: push to GitHub; the Actions workflow builds a `.geode` for Windows, macOS and Android.
