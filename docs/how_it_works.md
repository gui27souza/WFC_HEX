# How it works

The ideas behind the map generation. Values, tiles and rules live in the code, which is always the source of truth.

A map is generated in two passes over the same hexagonal grid: rivers first, then WFC fills in everything else.

## Rivers

The original idea was to give water a "direction", so it would look like a river instead of random puddles:

<p align="center">
    <img src="./assets/how_it_works/water_rs_example.png" width="300" alt="Sketch of a river crossing the map">
</p>

Adjacency rules alone can't do that, so rivers come from **ridged noise**: Perlin noise folded at zero, which creates thin, connected ridges. Keeping only the values close to the top of the ridge leaves river-like paths, and the cells just outside them become the river margin.

| Ridged noise | With a threshold |
|---|---|
| <img src="./assets/how_it_works/ridged-multifractal-no-threshold.png" alt="Ridged noise without threshold"> | <img src="./assets/how_it_works/ridged-multifractal-high-threshold.png" alt="Ridged noise with a threshold"> |

## Wave Function Collapse

Every cell starts open, able to become any of several tiles. WFC repeats these steps until all of them are decided:

1. Pick the open cell with the fewest options left (lowest entropy).
2. Choose one of its tiles at random, respecting the weights in the ruleset.
3. Remove from its neighbors the tiles that can't be next to the chosen one.

This way, simple rules about who can touch whom end up shaping the whole map.

## Height

Heights use **Perlin noise**, because random values would make neighboring cells jump up and down. With noise, the terrain changes smoothly:

<p align="center">
    <img src="./assets/how_it_works/perlin_noise_example.png" width="500" alt="Perlin noise seen as a height profile">
</p>

Each tile defines its base height and how much the noise can change it, so a forest can be hilly while water stays almost flat.

## Seeds

All the randomness comes from seeds, so a map can be generated again by reusing them with the same settings.

## References

- [How does procedural generation work? | Bitwise](https://youtu.be/-POwgollFeY): idea and noise images used here.
- [Red Blob Games - Hexagonal Grids](https://www.redblobgames.com/grids/hexagons/)
- [WFC Explained](https://blog.ptidej.net/procedural-generation-using-wave-function-collapse/)
