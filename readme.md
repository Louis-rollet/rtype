# BBOC

BBOC is both the implementation of a 2D game engine written in C++ and a remake of a game called R-Type.

![](misc/readme/bboc.png)

## License

This project is licensed under the [GPLv3](/license.txt) license. Make sure to read the license before using the
project for your own purposes.

## Building the Project

This project uses CMake as its building system, which allows for a cross-platform build process that can be used on
Linux, Windows, and macOS.

Check out the [soft requirements](file:///home/alexis/Documents/Epitech/Projets/AdvancedCPP/BBOC/docs/_build/html/meta/requirements.html)
page before building the project. Once you are ready, run the following command to build the project:

```
# On Linux
./build.sh

# On Windows (make sure to enable the execution of untrusted scripts)
.\build.ps1
```

Extra details about the building process can be found in the
[CMake Building Architecture](https://alexis-belmonte.github.io/BBOC/cmake/index.html) page.

## Releases

Each commit triggers a pipeline that compiles Linux and Windows binaries that can be executed on your machine without
installing [soft external dependencies](https://alexis-belmonte.github.io/BBOC/meta/requirements.html#id1).

The latest release binaries can be found from the [Actions](https://github.com/alexis-belmonte/BBOC/actions) tab, by
browsing through the
[Compile Project on Linux](https://github.com/alexis-belmonte/BBOC/actions/workflows/compile-project-on-linux.yml)
and [Compile Project on Windows](https://github.com/alexis-belmonte/BBOC/actions/workflows/compile-project-on-windows.yml)
workflows.

### Running the Engine Binaries

To run the server on Linux, you can use the following command:

```
bboc_server -p 4242
```

To run the client on Linux, you can use the following command:

```
bboc_client -a localhost -p 4242
```

or -h for help.

## Documentation

Documentation is available [here](https://alexis-belmonte.github.io/BBOC/) and is regularly updated with the latest
changes.

### Architecture

![](misc/readme/architecture.png)

The project contains a set of subsystems and a main loop that manages the game's state. Details about this aspect can
be found in the [Architecture](https://alexis-belmonte.github.io/BBOC/meta/architecture.html) and the
[Engine](https://alexis-belmonte.github.io/BBOC/engine/index.html) pages.

## Contributing

If you want to contribute to the project, make sure to have a look at the
[Contributing to the Project](https://alexis-belmonte.github.io/BBOC/meta/contributing.html) page first.

Contributions are always welcome, whether it is for fixing a bug, adding a new feature, or even just improving the
documentation.

## Authors

- [Alexis Belmonte](https://github.com/alexis-belmonte)
- [Theodore Billotte](https://github.com/TheodoreBillotte)
- [Louis Rollet](https://github.com/Louis-Rollet)
- [Robin Glaude](https://github.com/Jay-Fynn)
- [Thomas Mas](https://github.com/Thomasmass)
