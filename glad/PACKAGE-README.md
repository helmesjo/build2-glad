# glad - Vulkan/GL/GLES/EGL/GLX/WGL loader generator

This is a `build2` package for the [`glad`](https://github.com/Dav1dde/glad)
executable. It is a Vulkan, OpenGL, OpenGL ES, EGL, GLX, and WGL loader
generator based on the official Khronos specifications.

Note that the `glad` executable in this package provides `build2` metadata.


## Usage

To start using `glad` in your project, add the following build-time
`depends` value to your `manifest`, adjusting the version constraint as
appropriate:

```
depends: * glad ^2.0.8
```

Then import the executable in your `buildfile`:

```
import! [metadata] glad = glad%exe{glad}
```

The executable runs the generator with Python 3.9 or later, found as `python3`
(`python` on Windows) in `PATH`. Unless installation is configured, it first
tries the interpreter found during the build, which can be specified with
`config.python3` (`config.python` on Windows). The generator and the Jinja2 and
MarkupSafe packages it uses are part of this package and are installed into the
`generator/` subdirectory of its data directory (for example,
`/usr/share/glad/`). In a relocatable installation
(`config.install.relocatable=true`) the executable finds this directory
relative to its own location.


## Importable targets

This package provides the following importable targets:

```
exe{glad}
```

The generator, with the same command line as upstream's `glad` command.
Besides the predefined `glad.name`, `glad.version`, and `glad.checksum`
metadata variables, it provides `glad.generator`, the directory with the
generator. When running the executable during the build, set `PYTHONPATH` to
this directory. For example:

```
env PYTHONPATH=$($glad: glad.generator) -- \
  $glad --api 'gl:core' --out-path $~ c --loader
```


## Configuration variables

This package provides no configuration variables.
