#include <glad/glsc2.h>

// The loader is generated with all extensions.
#ifndef GL_EXT_texture_compression_s3tc
#  error GL_EXT_texture_compression_s3tc is not defined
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
  assert (gladLoadGLSC2 (null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_glClear == NULL);

  return 0;
}
