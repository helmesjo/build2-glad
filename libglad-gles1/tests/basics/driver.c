#include <glad/gles1.h>
#include <glad/egl.h>

// The loader is generated with all extensions.
#ifndef GL_OES_framebuffer_object
#  error GL_OES_framebuffer_object is not defined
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
  assert (gladLoadGLES1 (null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_glClear == NULL);

  // The built-in loader requires the EGL loader, which comes with this
  // library as an interface dependency. Referencing its entry point checks
  // that its header is available and its data is imported from libglad-egl.
  assert (glad_eglGetProcAddress == NULL);

  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadGLES1 ();

  return 0;
}
