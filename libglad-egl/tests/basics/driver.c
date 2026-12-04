#include <glad/egl.h>

// By default the loader is generated with all extensions (see buildfile).
#ifdef ALL_EXTENSIONS
#  ifndef EGL_KHR_image_base
#    error EGL_KHR_image_base is not defined
#  endif
#endif

#undef NDEBUG
#include <assert.h>
#include <stddef.h>
#include <string.h>

#ifdef GLAD_OPTION_EGL_ON_DEMAND
// A fake eglGetError() and a load function that resolves only it.
static EGLint GLAD_API_PTR
fake_get_error (void)
{
  return EGL_SUCCESS;
}

static GLADapiproc
get_error_proc (const char* name)
{
  return strcmp (name, "eglGetError") == 0
    ? (GLADapiproc) fake_get_error
    : NULL;
}
#else
// A load function that resolves every entry point to NULL, so this test
// needs no context.
static GLADapiproc
null_proc (const char* name)
{
  (void) name;
  return NULL;
}
#endif

int main (void)
{
#ifdef GLAD_OPTION_EGL_ON_DEMAND
  // An entry point is resolved with the on-demand loader on its first call.
  gladSetEGLOnDemandLoader (get_error_proc);
  assert (eglGetError () == EGL_SUCCESS);
  assert ((GLADapiproc) glad_eglGetError == (GLADapiproc) fake_get_error);
#else
  // With nothing resolved no version is reported as loaded.
  assert (gladLoadEGL (NULL, null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_eglGetDisplay == NULL);
#endif

#ifdef GLAD_OPTION_EGL_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadEGL ();
#endif

  return 0;
}
