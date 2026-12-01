# libglad-gles2 - A C library

This is a `build2` package for the [`<UPSTREAM-NAME>`](https://<UPSTREAM-URL>)
C library. It provides <SUMMARY-OF-FUNCTIONALITY>.


## Usage

To start using `libglad-gles2` in your project, add the following `depends`
value to your `manifest`, adjusting the version constraint as appropriate:

```
depends: libglad-gles2 ^<VERSION>
```

Then import the library in your `buildfile`:

```
import libs = libglad-gles2%lib{<TARGET>}
```


## Importable targets

This package provides the following importable targets:

```
lib{<TARGET>}
```

<DESCRIPTION-OF-IMPORTABLE-TARGETS>


## Configuration variables

This package provides the following configuration variables:

```
[bool] config.libglad_gles2.<VARIABLE> ?= false
```

<DESCRIPTION-OF-CONFIG-VARIABLES>
