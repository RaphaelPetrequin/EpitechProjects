# How to Write raytracer scenes

## Contents of the File

### Camera

The configuration file needs to contain one `Camera`

```toml
[[camera]]
size = [500, 500]       # Size of the windows
position = [0, 0, 0]    # Position of the camera
target = [0, 0, -1]     # Point where the camera look
fov = 90                # Fov of the camera (default = 90)
aperture = 1.0          # Aperture of the camera (default = 0.0)
focus_distance = 3.0    # Focus distance of the camera (default = 5.0)
ambient = Sky           # Natural light of the scene (default = None)
SkyColors = ([255, 0, 200], [0, 0, 0]) # Gradients of color
```

### Hittables

The configuration file also contains many hittable objets

#### Cone

```toml
[[Cone]]
position = [0, 0, 0]       # Position of the cone
material = Metal           # Material of the cone
radius = 1.0               # Radius of the cone (default = 1.0)
height = 1.0               # Height of the cone (default = 1.0)
```

#### Cube

```toml
[[Cube]]
position = [0, 0, 0]       # Position of the center
material = Metal           # Material of the cube
size = 1.0                 # Size of the cube (default = 1.0)
```

#### Cylinder

```toml
[[Cylinder]]
position = [0, 0, 0]       # Position of the cylinder
material = Metal           # Material of the cylinder
radius = 1.0               # Radius of the cylinder (default = 1.0)
height = 1.0               # Height of the cylinder (default = 1.0)
```

#### Plane

```toml
[[Plane]]
position = [0, 0, 0]       # Position of the plane
normal = [0, 1, 0]         # Normal vector of the plane
material = Lambertian      # Material of the plane (default = Lambertian)
```

#### Sphere

```toml
[[Sphere]]
position = [0, 0, 0]       # Position of the center
material = Metal           # Material of the sphere
radius = 1.0               # Radius of the sphere (default = 1.0)
```

#### Triangle

```toml
[[Triangle]]
vertex1 = [0, 0, 0]        # First vertex of the triangle
vertex2 = [1, 0, 0]        # Second vertex of the triangle
vertex3 = [0, 1, 0]        # Third vertex of the triangle
material = Metal           # Material of the triangle
```

#### Obj

``` toml
[[Obj]]
filename = test.obj        # Path to the object filename
material = Metal           # Material that will compose all the subtriangles
scale = [0.5, 0.2, 1]      # First way to setup scale
scale = 0.5                # Second way to setup scale
```

### Materials

Every object need to also have all the params for the material they are

#### Dielectric

To define a cube with the dielectric material, you can use the following configuration:

```toml
[[Cube]]
position = [1, 1, 1]
material = Dielectric      # Material of the cube
size = 2.0
refractIndex = 1.5         # Refractive index of the dielectric material
```

#### Lambertian

To define a cube with the lambertian material, you can use the following configuration:

```toml
[[Cube]]
position = [1, 1, 1]
material = Lambertian      # Material of the cube
size = 2.0
color = [204, 204, 204]    # Color of the lambertian objects (albedo)
```

#### Light

To define a cube with the light material, you can use the following configuration:

```toml
[[Cube]]
position = [1, 1, 1]
material = Light           # Material of the cube
size = 2.0
color = [255, 255, 255]    # Color of the light
emission = 1.0             # Emission power of the light (default = 0.0)
```

#### Metal

To define a cube with the metal material, you can use the following configuration:

```toml
[[Cube]]
position = [1, 1, 1]
material = Metal           # Material of the cube
size = 2.0
color = [255, 255, 255]    # Color of the metal (albedo again)
blurr = 1.0                # Blurr of the metal (between 0 and 1, default = 0.0)
```
