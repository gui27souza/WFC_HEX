# Main TO-DOs

## Tiles
- TODO - Finish TileRegistry (tiles defined in a JSON file) - in progress on `feat/ruleset-update`
    - Setup the relation between tiles and their color
    - Edit tiles in the config menu
- TODO - Implement new types of tiles

## WFC
- TODO - Handle cells left with no possible tiles - today it stops the generation, and new tiles can trigger it
- TODO - Make river cells restrict their neighbors - a forest can end up right next to a river margin
- TODO - Use the weights between different tiles - only the weight of a tile with itself counts today

## App
- TODO - use envs for configs instead of cli
- TODO - Refactor `bin/output/wfc_output` file logic output
- TODO - Implement sandbox configs in menu/config
- TODO - Export the map as PNG from inside the app - replaces the Python scripts and `make images`

# Sketched TO-DOs

- TODO - Color Gradient - Use a noise to implement a slight variation on colors for tiles of each type
- TODO - Headless mode - Generate maps without opening a window
