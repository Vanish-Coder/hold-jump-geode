# Hold Jump Toggle

A Geometry Dash mod for Geode 6.1.0. Press **'** to keep player 1's jump held; press it again to release. The toggle ignores key-repeat, remains active between attempts, and clears when you leave a level. Change **Toggle Hold Jump** in the mod's keybind settings to use another key.

## Build (optional, you can use the [releases](https://github.com/Vanish-Coder/hold-jump-geode/releases) to get pre-built .geode files)

Install the [Geode SDK](https://docs.geode-sdk.org/getting-started/) and set `GEODE_SDK` to its directory. Then run:

```sh
cmake -S . -B build
cmake --build build --config Release
```

The resulting `.geode` package can be installed via Geode's mod loader. This mod targets Geometry Dash 2.2091 on Windows, macOS and Android.

**Lets you use a keybind to toggle the hold button in GD. Only available for macOS at the moment, with alpha Windows (and thus Linux) builds coming soon.**
