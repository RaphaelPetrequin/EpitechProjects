## Should ##
Transformation:
– Rotation

## Could ##
Primitives:
– Torus (1) <ToFix>
– Tanglecube (1)
– .OBJ file (1)
– Fractals (2)
– Möbius strip (2)
Transformations:
– Scale (0.5)
– Shear (0.5)
– Transformation matrix (2)
– Scene graph (2)
Light:
– Phong reflection model (2)
– Ambient occlusion (2)
Material:
– Texturing from file (1)
– Texturing from procedural generation of chessboard (1)
– Texturing from procedural generation of Perlin noise (1)
– Normal mapping (2)
Scene configuration:
– Import a scene in a scene (2)
Optimizations:
– Space partitionning (2)
– Clustering (3)

More bonus ideas:
- Result being in multiples formats such as png/jpg/webm/...

./raytracer -help           (or -h)

USAGE: ./raytracer <SCENE_FILE> [-m mode] [-o outputFormat] [-f outputFile]
    SCENE_FILE: scene configuration
    mode: optional display mode, none per default (sfml, sdl2)
    format: optional output format, ppm per default (ppm, png, jpg)
    file: optional output file, if not precised its temp.[format]
