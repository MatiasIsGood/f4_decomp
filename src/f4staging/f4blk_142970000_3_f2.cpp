// src/f4staging/f4blk_142970000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x142973890
namespace f4m_142973890 {
extern const char DAT_1430a3058[];

class NiString {
public:
    static const unsigned int INVALID_INDEX = (unsigned int)-1;

    unsigned int FindOneOf(const char* pcSet, unsigned int uiStart = 0) const {
        if (!m_kHandle)
            return INVALID_INDEX;
        const char* pcFound = strpbrk(m_kHandle + uiStart, pcSet);
        if (!pcFound)
            return INVALID_INDEX;
        int iIndex = (int)(pcFound - m_kHandle);
        if (iIndex < 0)
            return INVALID_INDEX;
        return (unsigned int)iIndex;
    }

    bool ToFloat(float& f);

    char* m_kHandle;
};

// src: PC_PDB_2019 0x142973890
bool NiString::ToFloat(float& f)
{
    const char* pcString = m_kHandle;
    if (pcString == 0)
        return false;

    f = (float)atof(pcString);
    if (f == 0.0f) {
        if (FindOneOf(DAT_1430a3058) == INVALID_INDEX)
            return false;
    }
    return true;
}
}   // namespace f4m_142973890

// @f4 0x142973980
namespace f4m_142973980 {
struct StringHeader {
  size_t capacity;
  __int64 references;
  size_t length;
};

extern char *FUN_142974ff0(const char *) throw();
extern char *FUN_142975070(const char *);
extern void FUN_141b3d920(void *) throw();

extern const char DAT_1430a305c[6]; // Space, tab, parentheses and comma.
class NiString {
  char *handle;
  StringHeader *header() const {
    return reinterpret_cast<StringHeader *>(handle) - 1;
  }

public:
  NiString(const char *text) : handle(FUN_142974ff0(text)) {
    if (handle)
      header()->length = strlen(handle);
  }
  static void freeBuffer(char *&data) {
    if (data) {
      FUN_141b3d920(reinterpret_cast<StringHeader *>(data) - 1);
      data = 0;
    }
  }
  static void release(char *&data) {
    if (data) {
      StringHeader *info = reinterpret_cast<StringHeader *>(data) - 1;
      _InterlockedDecrement64(&info->references);
      if (info->references == 0)
        freeBuffer(data);
      data = 0;
    }
  }
  ~NiString() { release(handle); }
  unsigned findOneOf(const char *chars) const {
    if (!chars || !*chars || !handle)
      return ~0u;
    const char *found = strpbrk(handle, chars);
    if (found) {
      int index = static_cast<int>(found - handle);
      if (index >= 0)
        return index;
    }
    return ~0u;
  }
  bool FUN_142973890(float &result) const {
    if (!handle)
      return false;
    result = static_cast<float>(atof(handle));
    if (result == 0.0f && findOneOf("-0") == ~0u)
      return false;
    return true;
  }
  bool ToPoint3(NiPoint3 &color);
};

// src: NiString conversion family and three consecutive coordinate outputs
bool NiString::ToPoint3(NiPoint3 &point) {
  char separators[sizeof(DAT_1430a305c)];
  memcpy(separators, DAT_1430a305c, sizeof(separators));
  char *buffer = FUN_142975070(handle);
  char *context;
  NiString x(strtok_s(buffer, separators, &context));
  if (!x.FUN_142973890(point.x)) {
    freeBuffer(buffer);
    return false;
  }
  NiString y(strtok_s(0, separators, &context));
  if (!y.FUN_142973890(point.y)) {
    freeBuffer(buffer);
    return false;
  }
  NiString z(strtok_s(0, separators, &context));
  if (!z.FUN_142973890(point.z)) {
    freeBuffer(buffer);
    return false;
  }
  freeBuffer(buffer);
  return true;
}
}   // namespace f4m_142973980

// @f4 0x142973c40
namespace f4m_142973c40 {
struct StringHeader {
  size_t capacity;
  __int64 references;
  size_t length;
};

extern char *FUN_142974ff0(const char *) throw();
extern char *FUN_142975070(const char *);
extern void FUN_141b3d920(void *) throw();

extern const char DAT_1430a305c[6]; // Space, tab, parentheses and comma.
struct NiColor {
  float r, g, b;
};

class NiString {
  char *handle;
  StringHeader *header() const {
    return reinterpret_cast<StringHeader *>(handle) - 1;
  }

public:
  NiString(const char *text) : handle(FUN_142974ff0(text)) {
    if (handle)
      header()->length = strlen(handle);
  }
  static void freeBuffer(char *&data) {
    if (data) {
      FUN_141b3d920(reinterpret_cast<StringHeader *>(data) - 1);
      data = 0;
    }
  }
  static void release(char *&data) {
    if (data) {
      StringHeader *info = reinterpret_cast<StringHeader *>(data) - 1;
      _InterlockedDecrement64(&info->references);
      if (info->references == 0)
        freeBuffer(data);
      data = 0;
    }
  }
  ~NiString() { release(handle); }
  size_t length() const { if (!handle) return 0; return header()->length;
  }
  int compare(const char *text) const {
    if (!text)
      return handle ? *handle : 0;
    if (!handle)
      return -(*text);
    return strcmp(handle, text);
  }
  bool equals(const char *text) const {
    if (!text)
      return handle == 0;
    if (static_cast<unsigned>(length()) != strlen(text))
      return false;
    return compare(text) == 0;
  }
  unsigned findOneOf(const char *chars) const {
    if (!chars || !*chars || !handle)
      return ~0u;
    const char *found = strpbrk(handle, chars);
    if (found) {
      int index = static_cast<int>(found - handle);
      if (index >= 0)
        return index;
    }
    return ~0u;
  }
  bool FUN_142973890(float &result) const {
    if (!handle)
      return false;
    result = static_cast<float>(atof(handle));
    if (result == 0.0f && findOneOf("-0") == ~0u)
      return false;
    return true;
  }
  bool ToRGB(NiColor &color);
};

// src: NiString conversion family and the RGB token
bool NiString::ToRGB(NiColor &color) {
  char separators[sizeof(DAT_1430a305c)];
  memcpy(separators, DAT_1430a305c, sizeof(separators));
  char *buffer = FUN_142975070(handle);
  char *context;
  NiString prefix(strtok_s(buffer, separators, &context));
  if (!prefix.equals("#RGB")) {
    freeBuffer(buffer);
    return false;
  }
  NiString red(strtok_s(0, separators, &context));
  if (!red.FUN_142973890(color.r) || color.r < 0.0f || color.r > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  NiString green(strtok_s(0, separators, &context));
  if (!green.FUN_142973890(color.g) || color.g < 0.0f || color.g > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  NiString blue(strtok_s(0, separators, &context));
  if (!blue.FUN_142973890(color.b)) {
    freeBuffer(buffer);
    return false;
  }
  if (color.b < 0.0f || color.b > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  freeBuffer(buffer);
  return true;
}
}   // namespace f4m_142973c40

// @f4 0x142973fd0
namespace f4m_142973fd0 {
struct StringHeader {
  size_t capacity;
  __int64 references;
  size_t length;
};

extern char *FUN_142974ff0(const char *) throw();
extern char *FUN_142975070(const char *);
extern void FUN_141b3d920(void *) throw();

extern const char DAT_1430a305c[6]; // Space, tab, parentheses and comma.
struct NiColorA {
  float r, g, b, a;
};

class NiString {
  char *handle;
  StringHeader *header() const {
    return reinterpret_cast<StringHeader *>(handle) - 1;
  }

public:
  NiString(const char *text) : handle(FUN_142974ff0(text)) {
    if (handle)
      header()->length = strlen(handle);
  }
  static void freeBuffer(char *&data) {
    if (data) {
      FUN_141b3d920(reinterpret_cast<StringHeader *>(data) - 1);
      data = 0;
    }
  }
  static void release(char *&data) {
    if (data) {
      StringHeader *info = reinterpret_cast<StringHeader *>(data) - 1;
      _InterlockedDecrement64(&info->references);
      if (info->references == 0)
        freeBuffer(data);
      data = 0;
    }
  }
  ~NiString() { release(handle); }
  size_t length() const { if (!handle) return 0; return header()->length;
  }
  int compare(const char *text) const {
    if (!text)
      return handle ? *handle : 0;
    if (!handle)
      return -(*text);
    return strcmp(handle, text);
  }
  bool equals(const char *text) const {
    if (!text)
      return handle == 0;
    if (static_cast<unsigned>(length()) != strlen(text))
      return false;
    return compare(text) == 0;
  }
  unsigned findOneOf(const char *chars) const {
    if (!chars || !*chars || !handle)
      return ~0u;
    const char *found = strpbrk(handle, chars);
    if (found) {
      int index = static_cast<int>(found - handle);
      if (index >= 0)
        return index;
    }
    return ~0u;
  }
  bool FUN_142973890(float &result) const {
    if (!handle)
      return false;
    result = static_cast<float>(atof(handle));
    if (result == 0.0f && findOneOf("-0") == ~0u)
      return false;
    return true;
  }
  bool ToRGBA(NiColorA &color);
};

// src: twin of NiString::ToRGB (0x142973c40), "#RGBA" token
bool NiString::ToRGBA(NiColorA &color) {
  char separators[sizeof(DAT_1430a305c)];
  memcpy(separators, DAT_1430a305c, sizeof(separators));
  char *buffer = FUN_142975070(handle);
  char *context;
  NiString prefix(strtok_s(buffer, separators, &context));
  if (!prefix.equals("#RGBA")) {
    freeBuffer(buffer);
    return false;
  }
  NiString red(strtok_s(0, separators, &context));
  if (!red.FUN_142973890(color.r) || color.r < 0.0f || color.r > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  NiString green(strtok_s(0, separators, &context));
  if (!green.FUN_142973890(color.g) || color.g < 0.0f || color.g > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  NiString blue(strtok_s(0, separators, &context));
  if (!blue.FUN_142973890(color.b) || color.b < 0.0f || color.b > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  NiString alpha(strtok_s(0, separators, &context));
  if (!alpha.FUN_142973890(color.a) || color.a < 0.0f || color.a > 1.0f) {
    freeBuffer(buffer);
    return false;
  }
  freeBuffer(buffer);
  return true;
}
}   // namespace f4m_142973fd0
