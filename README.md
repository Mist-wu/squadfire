# Squadfire

**Made with [Meshy](https://www.meshy.ai)**

A 3v3 top-down arena shooter written in C++ with [raylib](https://www.raylib.com). Two squads of three fight over a small map: move, aim, shoot, use cover, and take out the other team.

> Status: early prototype. One player can move, aim and shoot, and walls block movement and bullets. Characters are placeholder shapes for now.

## Gameplay (planned)

- **3v3 matches**: you plus two bots against three bots, best of three rounds.
- **Twin-stick controls**: WASD to move, mouse to aim, left click to shoot.
- **Cover and bushes**: walls stop bullets; bushes hide you from the enemy.
- **Characters with roles**: a fast skirmisher, a long-range sharpshooter and a tank, each with one special ability that charges as you deal damage.
- **Win condition**: knock out the whole enemy squad before the round timer runs out.

## Art pipeline with Meshy

All 3D art is original and generated with Meshy, then rendered from a fixed top-down camera:

1. Concept sketch or text prompt for each character, weapon and prop.
2. Meshy Text to 3D / Image to 3D for the base model, then Meshy texturing for a consistent stylized look.
3. Meshy auto-rigging and animation for idle, run, shoot and knockout clips.
4. Export to glTF and load with raylib (`LoadModel`, `LoadModelAnimations`).

A short workflow post is shared each month on X: [@vertexgod](https://x.com/vertexgod).

## Build

Needs CMake 3.20+ and a C++20 compiler. raylib is fetched automatically.

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/squadfire
```

## Roadmap

- [x] Window, player movement, aiming and shooting
- [x] Wall collision for players and bullets
- [ ] Health, damage, knockouts and respawn
- [ ] Bots with simple chase / take-cover behavior
- [ ] 3v3 teams, round timer, best-of-three
- [ ] Meshy character models and animations
- [ ] Bushes, special abilities, menus and sound
- [ ] Playable build on [mistwu.com](https://mistwu.com)

## License

Code is under the [MIT License](LICENSE). 3D assets are original works made with Meshy.
