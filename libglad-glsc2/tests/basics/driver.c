#include <glad/glsc2.h>

// By default the loader is generated with all extensions (see buildfile).
#ifdef ALL_EXTENSIONS
#  ifndef GL_EXT_texture_compression_s3tc
#    error GL_EXT_texture_compression_s3tc is not defined
#  endif
#endif

#undef NDEBUG
#include <assert.h>
#include <stddef.h>
#include <string.h>

#ifdef GLAD_OPTION_GLSC2_ON_DEMAND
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
#if defined(GLAD_OPTION_GLSC2_MX)
  GladGLSC2Context ctx = {0};

  // With nothing resolved no version is reported as loaded.
  assert (gladLoadGLSC2Context (&ctx, null_proc) == 0);
  assert (ctx.Clear == NULL);
#elif defined(GLAD_OPTION_GLSC2_ON_DEMAND)
  // An entry point is resolved with the on-demand loader on its first call.
  gladSetGLSC2OnDemandLoader (get_error_proc);
  assert (glGetError () == GL_NO_ERROR);
  assert ((GLADapiproc) glad_glGetError == (GLADapiproc) fake_get_error);
#else
  // With nothing resolved no version is reported as loaded.
  assert (gladLoadGLSC2 (null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_glClear == NULL);
#endif

  return 0;
}
