#include <glad/gles2.h>

// The built-in loader requires the EGL loader, which comes with this
// library as an interface dependency.
#ifdef GLAD_OPTION_GLES2_LOADER
#  include <glad/egl.h>
#endif

// By default the loader is generated with all extensions (see buildfile).
#ifdef ALL_EXTENSIONS
#  ifndef GL_KHR_debug
#    error GL_KHR_debug is not defined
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
#ifdef GLAD_OPTION_GLES2_MX
  GladGLES2Context ctx = {0};

  // With nothing resolved no version is reported as loaded.
  assert (gladLoadGLES2Context (&ctx, null_proc) == 0);
  assert (ctx.Clear == NULL);

#  ifdef GLAD_OPTION_GLES2_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadGLES2Context (&ctx);
#  endif
#else
  // With nothing resolved no version is reported as loaded.
  assert (gladLoadGLES2 (null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_glClear == NULL);

#  ifdef GLAD_OPTION_GLES2_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadGLES2 ();
#  endif
#endif

#ifdef GLAD_OPTION_GLES2_LOADER
  // Referencing the EGL loader entry point checks that its header is
  // available and its data is imported from libglad-egl.
  assert (glad_eglGetProcAddress == NULL);
#endif

  return 0;
}
