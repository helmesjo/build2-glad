# glad - Vulkan/GL/GLES/EGL/GLX/WGL loader generator

This is a `build2` package repository for [`glad`](https://github.com/Dav1dde/glad),
a Vulkan, OpenGL, OpenGL ES, EGL, GLX, and WGL loader generator based on the
official Khronos specifications. The `glad` package provides the generator and
each `libglad-*` package builds the C loader for one API with it.

This file contains setup instructions and other details that are more
appropriate for development rather than consumption. If you want to use
`glad` in your `build2`-based project, then instead see the accompanying
`PACKAGE-README.md` files:

* [`glad/PACKAGE-README.md`](glad/PACKAGE-README.md): generator
* [`libglad-gl/PACKAGE-README.md`](libglad-gl/PACKAGE-README.md): OpenGL
* [`libglad-gles1/PACKAGE-README.md`](libglad-gles1/PACKAGE-README.md): OpenGL ES 1
* [`libglad-gles2/PACKAGE-README.md`](libglad-gles2/PACKAGE-README.md): OpenGL ES 2 and 3
* [`libglad-glsc2/PACKAGE-README.md`](libglad-glsc2/PACKAGE-README.md): OpenGL SC 2
* [`libglad-egl/PACKAGE-README.md`](libglad-egl/PACKAGE-README.md): EGL
* [`libglad-glx/PACKAGE-README.md`](libglad-glx/PACKAGE-README.md): GLX
* [`libglad-wgl/PACKAGE-README.md`](libglad-wgl/PACKAGE-README.md): WGL
* [`libglad-vulkan/PACKAGE-README.md`](libglad-vulkan/PACKAGE-README.md): Vulkan

The `glad` package runs the glad generator in the `upstream/` submodule,
using the Jinja2 and MarkupSafe packages from the `upstream-jinja/` and
`upstream-markupsafe/` submodules. Building requires Python 3.9 or later.

The development setup for `glad` uses the standard `bdep`-based workflow.
For example:

```
git clone --recurse-submodules https://github.com/build2-packaging/glad.git
cd glad

bdep init -C @gcc cc config.c=gcc
bdep update
bdep test
```
