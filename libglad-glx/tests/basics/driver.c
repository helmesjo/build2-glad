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
#include <string.h>

#ifdef GLAD_OPTION_GLX_ON_DEMAND
// A fake glXGetCurrentContext() and a load function that resolves only it.
static GLXContext GLAD_API_PTR
fake_get_current_context (void)
{
  return NULL;
}

static GLADapiproc
get_current_context_proc (const char* name)
{
  return strcmp (name, "glXGetCurrentContext") == 0
    ? (GLADapiproc) fake_get_current_context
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
#ifdef GLAD_OPTION_GLX_ON_DEMAND
  // An entry point is resolved with the on-demand loader on its first call.
  gladSetGLXOnDemandLoader (get_current_context_proc);
  assert (glXGetCurrentContext () == NULL);
  assert ((GLADapiproc) glad_glXGetCurrentContext ==
          (GLADapiproc) fake_get_current_context);
#else
  // With nothing resolved no version is reported as loaded.
  assert (gladLoadGLX (NULL, 0, null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_glXQueryVersion == NULL);
#endif

#ifdef GLAD_OPTION_GLX_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadGLX ();
#endif

  return 0;
}
