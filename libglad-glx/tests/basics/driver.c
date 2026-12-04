#include <glad/glx.h>

// By default the loader is generated with all extensions (see buildfile).
#ifdef ALL_EXTENSIONS
#  ifndef GLX_ARB_create_context
#    error GLX_ARB_create_context is not defined
#  endif
#endif

#undef NDEBUG
#include <assert.h>
#include <stddef.h>

// A load function that resolves every entry point to NULL, so this test
// needs no context.
static GLADapiproc
null_proc (const char* name)
{
  (void) name;
  return NULL;
}

int main (void)
{
  // With nothing resolved no version is reported as loaded.
  assert (gladLoadGLX (NULL, 0, null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_glXQueryVersion == NULL);

#ifdef GLAD_OPTION_GLX_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadGLX ();
#endif

  return 0;
}
