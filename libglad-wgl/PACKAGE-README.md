# libglad-wgl - A C library

This is a `build2` package for the [`<UPSTREAM-NAME>`](https://<UPSTREAM-URL>)
C library. It provides <SUMMARY-OF-FUNCTIONALITY>.


## Usage

To start using `libglad-wgl` in your project, add the following `depends`
value to your `manifest`, adjusting the version constraint as appropriate:

```
depends: libglad-wgl ^<VERSION>
```

Then import the library in your `buildfile`:

```
import libs = libglad-wgl%lib{<TARGET>}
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
[bool] config.libglad_wgl.<VARIABLE> ?= false
```

<DESCRIPTION-OF-CONFIG-VARIABLES>
