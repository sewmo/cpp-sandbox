# cpp-sandbox

A falling-sand simulation in C++ and SDL2.

**Created:** April 2026 or earlier  
**Last changed:** April 2026 or earlier

## About

A grid of cells where each element follows its own rules. Sand piles up, water spreads, stone stays put, smoke rises and fades, and acid eats through other elements and turns some of them into smoke. Heavier elements sink through lighter ones.

The idea comes from the game Noita. `project.md` describes the design.

## Tools and libraries

- A compiler with C++20 support
- CMake 3.16 or newer
- [SDL2](https://www.libsdl.org)

## Building

```
cmake -B build
cmake --build build
```

## Usage

```
$ ./build/main
```

| Input | Action |
|---|---|
| Mouse button | Paint |
| Z | Next element |
| X | Square or round brush |
| 1 / 2 | Bigger or smaller brush |
| Q / W | Sparser or denser brush |
| C | Temperature view |
| Tab | Clear everything |
| Esc | Quit |

## To do

- Fire. Elements already have a flammability value, but nothing uses it.
- Temperature. Every cell stays at 25 degrees for now.
- An accurate frame rate limiter and counter.
- A better way to see and pick the current element.

## Known bugs

- The round brush doesn't show a preview.

## License

MIT, see [LICENSE](LICENSE).
