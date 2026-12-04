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
#ifdef GLAD_OPTION_GLSC2_MX
  GladGLSC2Context ctx = {0};

  // With nothing resolved no version is reported as loaded.
  assert (gladLoadGLSC2Context (&ctx, null_proc) == 0);
  assert (ctx.Clear == NULL);
#else
  // With nothing resolved no version is reported as loaded.
  assert (gladLoadGLSC2 (null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_glClear == NULL);
#endif

  return 0;
}
