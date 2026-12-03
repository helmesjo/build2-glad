// Run the glad generator as `<python> -m glad <args>...` and provide the
// build2 metadata (see also the buildfile).
//
// GLAD_VERSION, GLAD_PYTHON, GLAD_GENERATOR, and (optionally)
// GLAD_PYTHON_HINT are defined in the buildfile and GLAD_CHECKSUM in the
// generated checksum.h.

#ifndef _WIN32
#  define _XOPEN_SOURCE 700 // setenv(), realpath()
#endif

#include <glad/checksum.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#  include <process.h>
#  define WIN32_LEAN_AND_MEAN
#  include <windows.h> // GetModuleFileNameA()
#  include <shlwapi.h> // PathIsRelativeA()
#else
#  include <unistd.h>
#endif

// Return the generator directory, which GLAD_GENERATOR specifies either as
// absolute or relative to the directory of this executable, or NULL if
// unable to determine it.
//
static const char*
generator (const char* argv0)
{
#ifdef _WIN32
  if (!PathIsRelativeA (GLAD_GENERATOR))
    return GLAD_GENERATOR;

  static char p[32768];
  DWORD n = GetModuleFileNameA (NULL, p, sizeof (p));
  (void) argv0;

  if (n == 0 || n == sizeof (p))
    return NULL;

  strrchr (p, '\\')[1] = '\0';
#else
  if (GLAD_GENERATOR[0] == '/')
    return GLAD_GENERATOR;

  // Like the shell: argv[0] if it contains a slash and otherwise search PATH
  // for it.
  //
  char* p = NULL;

  if (strchr (argv0, '/') != NULL)
    p = realpath (argv0, NULL);
  else
  {
    for (const char* d = getenv ("PATH"); d != NULL && p == NULL; )
    {
      const char* e = strchr (d, ':');
      int n = e != NULL ? (int) (e - d) : (int) strlen (d);
      char* c = malloc (n + strlen (argv0) + 3);

      if (c == NULL)
        return NULL;

      // An empty entry is the current directory.
      //
      if (n == 0)
        sprintf (c, "./%s", argv0);
      else
        sprintf (c, "%.*s/%s", n, d, argv0);

      if (access (c, X_OK) == 0)
        p = realpath (c, NULL);

      free (c);
      d = e != NULL ? e + 1 : NULL;
    }
  }

  if (p == NULL)
    return NULL;

  strrchr (p, '/')[1] = '\0';
#endif

  char* r = malloc (strlen (p) + sizeof (GLAD_GENERATOR));

  if (r != NULL)
    sprintf (r, "%s%s", p, GLAD_GENERATOR);

  return r;
}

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
  const char* gen = generator (argv[0]);

  if (gen == NULL)
  {
    fprintf (stderr, "error: unable to determine generator directory\n");
    return 1;
  }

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
            gen);
    return 0;
  }

  // Use the generator unless PYTHONPATH is set and don't write the bytecode
  // cache next to it.
  //
#ifdef _WIN32
  size_t n;
  if (getenv_s (&n, NULL, 0, "PYTHONPATH") != 0 || n == 0)
    _putenv_s ("PYTHONPATH", gen);

  _putenv_s ("PYTHONDONTWRITEBYTECODE", "1");
#else
  setenv ("PYTHONPATH", gen, 0);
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
