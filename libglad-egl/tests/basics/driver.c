#include <glad/egl.h>

// The loader is generated with all extensions.
#ifndef EGL_KHR_image_base
#  error EGL_KHR_image_base is not defined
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
  assert (gladLoadEGL (NULL, null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_eglGetDisplay == NULL);

  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadEGL ();

  return 0;
}
