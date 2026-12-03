// Run the glad generator as `<python> -m glad <args>...` and provide the
// build2 metadata (see also the buildfile).
//
// GLAD_VERSION, GLAD_PYTHON, GLAD_GENERATOR, and (optionally)
// GLAD_PYTHON_HINT are defined in the buildfile and GLAD_CHECKSUM in the
// generated checksum.h.

#ifndef _WIN32
#  define _POSIX_C_SOURCE 200112L // setenv()
#endif

#include <glad/checksum.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#  include <process.h>
#else
#  include <unistd.h>
#endif

#ifdef _WIN32
// Quote an argument for the command line that _spawnv() builds by joining
// its arguments with spaces (see CommandLineToArgvW() for the rules).
//
static char*
quote (char* a)
{
  size_t n = strlen (a);

  if (n != 0 && strpbrk (a, " \t\n\v\"") == NULL)
    return a;

  char* r = malloc (n * 2 + 3);

  if (r == NULL)
    return NULL;

  char* p = r;
  *p++ = '"';

  for (;;)
  {
    size_t bs = 0;

    for (; *a == '\\'; ++a)
      ++bs;

    if (*a == '\0')
    {
      for (bs *= 2; bs != 0; --bs)
        *p++ = '\\';

      break;
    }

    if (*a == '"')
      bs = bs * 2 + 1;

    for (; bs != 0; --bs)
      *p++ = '\\';

    *p++ = *a++;
  }

  *p++ = '"';
  *p = '\0';

  return r;
}
#endif

int
main (int argc, char* argv[])
{
  // Metadata (see also the buildfile).
  //
  if (argc == 2 && strncmp (argv[1], "--build2-metadata=", 18) == 0)
  {
    printf ("# build2 buildfile glad\n"
            "export.metadata = 1 glad\n"
            "glad.name = [string] glad\n"
            "glad.version = [string] '%s'\n"
            "glad.checksum = [string] '%s'\n"
            "glad.generator = [dir_path] '%s'\n",
            GLAD_VERSION,
            GLAD_CHECKSUM,
            GLAD_GENERATOR);
    return 0;
  }

  // Use the generator from GLAD_GENERATOR unless PYTHONPATH is set and don't
  // write the bytecode cache next to it.
  //
#ifdef _WIN32
  size_t n;
  if (getenv_s (&n, NULL, 0, "PYTHONPATH") != 0 || n == 0)
    _putenv_s ("PYTHONPATH", GLAD_GENERATOR);

  _putenv_s ("PYTHONDONTWRITEBYTECODE", "1");
#else
  setenv ("PYTHONPATH", GLAD_GENERATOR, 0);
  setenv ("PYTHONDONTWRITEBYTECODE", "1", 1);
#endif

  char** args = malloc ((argc + 3) * sizeof (char*));

  if (args == NULL)
  {
    fprintf (stderr, "error: out of memory\n");
    return 1;
  }

  args[0] = GLAD_PYTHON;
  args[1] = "-m";
  args[2] = "glad";

  for (int i = 1; i < argc; ++i)
    args[i + 2] = argv[i];

  args[argc + 2] = NULL;

#ifdef _WIN32
  for (int i = 0; i < argc + 2; ++i)
  {
    if ((args[i] = quote (args[i])) == NULL)
    {
      fprintf (stderr, "error: out of memory\n");
      return 1;
    }
  }

  // Try the Python interpreter found during the build first, if any, and
  // then search for it in PATH.
  //
  intptr_t r;

#  ifdef GLAD_PYTHON_HINT
  r = _spawnv (_P_WAIT, GLAD_PYTHON_HINT, (const char* const*) args);

  if (r != -1)
    return (int) r;
#  endif

  r = _spawnvp (_P_WAIT, GLAD_PYTHON, (const char* const*) args);

  if (r != -1)
    return (int) r;
#else
  // As above.
  //
#  ifdef GLAD_PYTHON_HINT
  execv (GLAD_PYTHON_HINT, args);
#  endif

  execvp (GLAD_PYTHON, args);
#endif

  fprintf (stderr, "error: unable to execute %s: ", GLAD_PYTHON);
  perror (NULL);
  return 1;
}
