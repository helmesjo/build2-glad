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
#include <string.h>

#ifdef GLAD_OPTION_VULKAN_ON_DEMAND
// A fake vkCreateInstance() and a load function that resolves only it.
static VkResult GLAD_API_PTR
fake_create_instance (const VkInstanceCreateInfo* info,
                      const VkAllocationCallbacks* allocator,
                      VkInstance* instance)
{
  (void) info;
  (void) allocator;
  (void) instance;
  return VK_SUCCESS;
}

static GLADapiproc
create_instance_proc (const char* name)
{
  return strcmp (name, "vkCreateInstance") == 0
    ? (GLADapiproc) fake_create_instance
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
#if defined(GLAD_OPTION_VULKAN_MX)
  GladVulkanContext ctx = {0};

  // With nothing resolved no version is reported as loaded.
  assert (gladLoadVulkanContext (&ctx, NULL, null_proc) == 0);
  assert (ctx.CreateInstance == NULL);

#  ifdef GLAD_OPTION_VULKAN_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadVulkanContext (&ctx);
#  endif
#else
#  ifdef GLAD_OPTION_VULKAN_ON_DEMAND
  // An entry point is resolved with the on-demand loader on its first call.
  gladSetVulkanOnDemandLoader (create_instance_proc);
  assert (vkCreateInstance (NULL, NULL, NULL) == VK_SUCCESS);
  assert ((GLADapiproc) glad_vkCreateInstance ==
          (GLADapiproc) fake_create_instance);
#  else
  // With nothing resolved no version is reported as loaded.
  assert (gladLoadVulkan (NULL, null_proc) == 0);

  // Referencing an entry point checks that its data is imported from the
  // library.
  assert (glad_vkCreateInstance == NULL);
#  endif

#  ifdef GLAD_OPTION_VULKAN_LOADER
  // The built-in loader can be unloaded without having been loaded.
  gladLoaderUnloadVulkan ();
#  endif
#endif

  return 0;
}
