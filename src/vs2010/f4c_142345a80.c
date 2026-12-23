#include <stddef.h>

extern const char DAT_142efe8d0[];
extern const unsigned char DAT_142efe928[];

int FUN_142936c92(const char *, const char *, size_t);

int FUN_142345a80(const unsigned char *ptr, int len)
{
  const char *pn = DAT_142efe8d0;
  int yield = 0;
  do
  {
    if (len == DAT_142efe928[yield] &&
        FUN_142936c92((const char *)ptr, pn, len) == 0) return yield;
    pn += DAT_142efe928[yield] + 1;
    yield++;
  } while (DAT_142efe928[yield] != 0);
  return -1;
}
