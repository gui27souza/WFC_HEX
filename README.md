# WFC_HEX

A procedural world generator on a hexagonal grid, written in C++17. Noise carves the rivers, Wave Function Collapse fills in the rest, and OpenGL shows the map being built in real time.

Curious about the ideas behind it? See [How it works](./docs/how_it_works.md).

## Setup

**Linux (Debian/Ubuntu)**

```bash
sudo apt install build-essential libglfw3-dev libgl1-mesa-dev libx11-dev libxi-dev libxrandr-dev
```

**macOS (Apple Silicon)**

```bash
xcode-select --install
brew install glfw
```

All other C++ libraries are already in the repository.

## Usage

```bash
make run
```

This builds the project and opens a menu to configure the map before generating it. To skip the menu and set things directly:

```bash
make run menu=false radius=60
```

Run `make help` for all commands and variables, and `./bin/wfc --help` for the application flags, such as seeds.

### Controls

| Key | Action |
|---|---|
| Mouse | Look around |
| `W` `A` `S` `D` | Move |
| `Space` / `Left Shift` | Move up / down |
| `Esc` or `Q` | Quit |

### Exporting images (optional)

After generating a map, Python scripts can render it to `img/`:

```bash
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt
make images
```

## What's next

Plans and ideas are in [TODOs.md](./TODOs.md).

## Origin & Credits

This project started as a college group assignment, originally hosted at [GuilhermeSantosGabriel/WFC_HEX](https://github.com/GuilhermeSantosGabriel/WFC_HEX). This repository is an independent continuation, maintained by [gui27souza](https://github.com/gui27souza) as a personal project. The original commit history and authorship are preserved.

**Original team:**

- [Guilherme Santos Gabriel](https://github.com/GuilhermeSantosGabriel): project creator, initial hex grid, first WFC implementation and OpenCV visualization.
- Vitor Yabiku: 3D hexmap rendering, camera controls, Phong lighting and day/night cycle.
- [Guilherme Souza](https://github.com/gui27souza): core refactor, noise and river generation, initial OpenGL rendering, CLI and build tooling.

Licensed under the [Apache License 2.0](./LICENSE). See [NOTICE](./NOTICE) for attribution.
