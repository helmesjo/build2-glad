#include <glad/gl.h>

// The loader is generated with all extensions.
#ifndef GL_KHR_debug
#  error GL_KHR_debug is not defined
#endif

#undef NDEBUG
#include <assert.h>
#include <stddef.h>
#include <string.h>

// A load function that resolves every entry point to NULL, so this test
// needs no OpenGL context.
static GLADapiproc
null_proc (const char* name)
{
  (void) name;
  return NULL;
}

// A fake OpenGL 4.6 implementation that advertises GL_ARB_bindless_texture
// as its only extension. The loader only calls the three query functions
// and every other entry point resolves to sentinel, which is never called.
static const GLubyte* GLAD_API_PTR
fake_get_string (GLenum name)
{
  return (const GLubyte*) (name == GL_VERSION ? "4.6.0 fake" : "");
}

static const GLubyte* GLAD_API_PTR
fake_get_stringi (GLenum name, GLuint index)
{
  (void) name;
  (void) index;
  return (const GLubyte*) "GL_ARB_bindless_texture";
}

static void GLAD_API_PTR
fake_get_integerv (GLenum pname, GLint* data)
{
  if (pname == GL_NUM_EXTENSIONS)
    *data = 1;
}

static void GLAD_API_PTR
sentinel (void)
{
}

static GLADapiproc
fake_proc (const char* name)
{
  if (strcmp (name, "glGetString") == 0)
    return (GLADapiproc) fake_get_string;

  if (strcmp (name, "glGetStringi") == 0)
    return (GLADapiproc) fake_get_stringi;

  if (strcmp (name, "glGetIntegerv") == 0)
    return (GLADapiproc) fake_get_integerv;

  return (GLADapiproc) sentinel;
}

int main (void)
{
  // With nothing resolved no version is reported as loaded.
  assert (gladLoadGL (null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_glGetError == NULL);

  // The fake implementation is detected as OpenGL 4.6 and the entry points
  // the library loads are seen here, for the core version and for the
  // advertised extension only.
  assert (gladLoadGL (fake_proc) == GLAD_MAKE_VERSION (4, 6));
  assert (GLAD_GL_VERSION_4_6 == 1);
  assert ((GLADapiproc) glad_glGetError == (GLADapiproc) sentinel);

  assert (GLAD_GL_ARB_bindless_texture == 1);
  assert ((GLADapiproc) glad_glGetTextureHandleARB == (GLADapiproc) sentinel);

  assert (GLAD_GL_NV_mesh_shader == 0);
  assert (glad_glDrawMeshTasksNV == NULL);

  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadGL ();

  return 0;
}
