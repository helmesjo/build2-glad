#include <glad/gles1.h>

// The built-in loader requires the EGL loader, which comes with this
// library as an interface dependency.
#ifdef GLAD_OPTION_GLES1_LOADER
#  include <glad/egl.h>
#endif

// By default the loader is generated with all extensions (see buildfile).
#ifdef ALL_EXTENSIONS
#  ifndef GL_OES_framebuffer_object
#    error GL_OES_framebuffer_object is not defined
#  endif
#endif

#undef NDEBUG
#include <assert.h>
#include <stddef.h>
#include <string.h>

#ifdef GLAD_OPTION_GLES1_ON_DEMAND
// A fake glGetError() and a load function that resolves only it. No error
// is reported, which keeps the debug post callback quiet.
static GLenum GLAD_API_PTR
fake_get_error (void)
{
  return GL_NO_ERROR;
}

static GLADapiproc
get_error_proc (const char* name)
{
  return strcmp (name, "glGetError") == 0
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
#ifdef GLAD_OPTION_GLES1_MX
  GladGLES1Context ctx = {0};

  // With nothing resolved no version is reported as loaded.
  assert (gladLoadGLES1Context (&ctx, null_proc) == 0);
  assert (ctx.Clear == NULL);

#  ifdef GLAD_OPTION_GLES1_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadGLES1Context (&ctx);
#  endif
#else
#  ifdef GLAD_OPTION_GLES1_ON_DEMAND
  // An entry point is resolved with the on-demand loader on its first call.
  gladSetGLES1OnDemandLoader (get_error_proc);
  assert (glGetError () == GL_NO_ERROR);
  assert ((GLADapiproc) glad_glGetError == (GLADapiproc) fake_get_error);
#  else
  // With nothing resolved no version is reported as loaded.
  assert (gladLoadGLES1 (null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_glClear == NULL);
#  endif

#  ifdef GLAD_OPTION_GLES1_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadGLES1 ();
#  endif
#endif

#ifdef GLAD_OPTION_GLES1_LOADER
  // Referencing the EGL loader entry point checks that its header is
  // available and its data is imported from libglad-egl. It is not loaded
  // unless on demand, where it starts as a stub that loads it.
#  ifdef GLAD_OPTION_EGL_ON_DEMAND
  assert (glad_eglGetProcAddress != NULL);
#  else
  assert (glad_eglGetProcAddress == NULL);
#  endif
#endif

  return 0;
}
