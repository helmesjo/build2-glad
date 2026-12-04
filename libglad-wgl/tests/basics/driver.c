#include <glad/wgl.h>

// By default the loader is generated with all extensions (see buildfile).
#ifdef ALL_EXTENSIONS
#  ifndef WGL_ARB_create_context
#    error WGL_ARB_create_context is not defined
#  endif
#endif

#undef NDEBUG
#include <assert.h>
#include <stddef.h>
#include <string.h>

#ifdef GLAD_OPTION_WGL_ON_DEMAND
// A fake wglGetExtensionsStringARB() and a load function that resolves only
// it.
static const char* GLAD_API_PTR
fake_get_extensions_string (HDC hdc)
{
  (void) hdc;
  return "";
}

static GLADapiproc
get_extensions_string_proc (const char* name)
{
  return strcmp (name, "wglGetExtensionsStringARB") == 0
    ? (GLADapiproc) fake_get_extensions_string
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
#ifdef GLAD_OPTION_WGL_ON_DEMAND
  // An entry point is resolved with the on-demand loader on its first call.
  gladSetWGLOnDemandLoader (get_extensions_string_proc);
  assert (strcmp (wglGetExtensionsStringARB (NULL), "") == 0);
  assert ((GLADapiproc) glad_wglGetExtensionsStringARB ==
          (GLADapiproc) fake_get_extensions_string);
#else
  // With nothing resolved no version is reported as loaded.
  assert (gladLoadWGL (NULL, null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_wglGetExtensionsStringARB == NULL);
#endif

  return 0;
}
