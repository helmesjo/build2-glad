#include <glad/gl.h>

// By default the loader is generated with all extensions (see buildfile).
#ifdef ALL_EXTENSIONS
#  ifndef GL_KHR_debug
#    error GL_KHR_debug is not defined
#  endif
#endif

// The fake implementation test below needs the global API (no multiple
// contexts), loading up front (not on demand), OpenGL 4.6, all the
// extensions, and no aliasing.
#if !defined(GLAD_OPTION_GL_MX) && !defined(GLAD_OPTION_GL_ON_DEMAND) && \
    !defined(GLAD_OPTION_GL_ALIAS) && defined(GL_VERSION_4_6) &&         \
    defined(ALL_EXTENSIONS)
#  define FAKE_TEST
#endif

#undef NDEBUG
#include <assert.h>
#include <stddef.h>
#include <string.h>

#ifdef GLAD_OPTION_GL_ON_DEMAND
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
// needs no OpenGL context.
static GLADapiproc
null_proc (const char* name)
{
  (void) name;
  return NULL;
}
#endif

#ifdef FAKE_TEST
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
#endif

int main (void)
{
#ifdef GLAD_OPTION_GL_MX
  GladGLContext ctx = {0};

  // With nothing resolved no version is reported as loaded.
  assert (gladLoadGLContext (&ctx, null_proc) == 0);
  assert (ctx.GetError == NULL);

#  ifdef GLAD_OPTION_GL_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadGLContext (&ctx);
#  endif
#elif defined(GLAD_OPTION_GL_ON_DEMAND)
  // An entry point is resolved with the on-demand loader on its first call.
  gladSetGLOnDemandLoader (get_error_proc);
  assert (glGetError () == GL_NO_ERROR);
  assert ((GLADapiproc) glad_glGetError == (GLADapiproc) fake_get_error);

#  ifdef GLAD_OPTION_GL_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadGL ();
#  endif
#else
  // With nothing resolved no version is reported as loaded.
  assert (gladLoadGL (null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_glGetError == NULL);

#  ifdef FAKE_TEST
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
#  endif

#  ifdef GLAD_OPTION_GL_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadGL ();
#  endif
#endif

  return 0;
}
