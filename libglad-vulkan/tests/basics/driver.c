#include <glad/vulkan.h>

// By default the loader is generated with all extensions (see buildfile).
#ifdef ALL_EXTENSIONS
#  ifndef VK_KHR_surface
#    error VK_KHR_surface is not defined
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
#ifdef GLAD_OPTION_VULKAN_MX
  GladVulkanContext ctx = {0};

  // With nothing resolved no version is reported as loaded.
  assert (gladLoadVulkanContext (&ctx, NULL, null_proc) == 0);
  assert (ctx.CreateInstance == NULL);

#  ifdef GLAD_OPTION_VULKAN_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadVulkanContext (&ctx);
#  endif
#else
  // With nothing resolved no version is reported as loaded.
  assert (gladLoadVulkan (NULL, null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_vkCreateInstance == NULL);

#  ifdef GLAD_OPTION_VULKAN_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadVulkan ();
#  endif
#endif

  return 0;
}
