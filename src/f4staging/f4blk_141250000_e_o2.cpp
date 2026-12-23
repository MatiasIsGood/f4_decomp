// src/f4staging/f4blk_141250000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x14125e010
namespace f4m_14125e010 {
extern uint8_t DAT_1438058e0;        // console INI files are read at startup
extern const char* DAT_1438058c8;    // folder the user INI files live in
extern void* DAT_1458e0ae0;          // log the read result goes to
extern char DAT_142d85c18;           // message written when the file was read

int FUN_141b87fa0(char* path, uint32_t size);
int FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
int FUN_14125dba0(const char* path, bool flag);
void FUN_141262e90(void* log, const char* format, ...);

inline bool IsNullOrEmpty(const char* text)
{
    return !text || !*text;
}

// Reads one console INI file: "<folder>/<name>" under the game folder, or the given path as it is.
void FUN_14125e010(const char* fileName, const char* extra, bool flag)
{
    if (!DAT_1438058e0)
        return;
    if (!fileName || !*fileName)
        return;

    char fullPath[0x104];
    char defaultPath[0x104];
    FUN_141b87fa0(defaultPath, 0x104);
    const char* folder = extra && *extra ? DAT_1438058c8 : "";
    const char* relative = IsNullOrEmpty(extra) ? defaultPath : extra;
    FUN_1400431d0(fullPath, 0x104, "%s%s/%s", folder, relative, fileName);

    int count = FUN_14125dba0(fullPath, flag);
    if (!DAT_1458e0ae0)
        return;
    if (count)
        FUN_141262e90(DAT_1458e0ae0, &DAT_142d85c18, count, fullPath);
    else
        FUN_141262e90(DAT_1458e0ae0, "Failed to read console INI file: %s", fullPath);
}
}   // namespace f4m_14125e010

// @f4 0x14125e120
namespace f4m_14125e120 {
extern uint64_t DAT_143805898;
extern uint64_t DAT_1438058b0;
extern uint64_t DAT_145adb450;
extern uint32_t DAT_145adb460;
extern uint64_t DAT_145adb468;
extern uint32_t DAT_145adb478;
extern void FUN_14125e010(uint64_t, uint64_t, uint8_t);
extern void FUN_141261860(uint64_t);
extern void FUN_141261930(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern uint64_t FUN_141b13b50(uint64_t);

void FUN_14125e120(uint8_t *argument1)
{
  char value1;
  uint64_t value2;
  int64_t value3;

  if (DAT_145adb450 != 0) {
    if (DAT_145adb460 != 0) {
      value2 = (uint64_t)DAT_145adb460;
      value3 = DAT_145adb450;
      do {
        FUN_141261930((uint64_t)(value3));
        value3 = value3 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(&DAT_145adb450));
    DAT_145adb460 = 0;
  }
  if (DAT_145adb468 != 0) {
    if (DAT_145adb478 != 0) {
      value2 = (uint64_t)DAT_145adb478;
      value3 = DAT_145adb468;
      do {
        FUN_141261860((uint64_t)(value3));
        value3 = value3 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(&DAT_145adb468));
    DAT_145adb478 = 0;
  }
  while ((argument1 != (uint8_t *)0x0 && (value1 = (char)FUN_141b13b50((uint64_t)(*argument1)), value1 != '\0'))) {
    argument1 = argument1 + 1;
  }
  FUN_14125e010((uint64_t)(DAT_1438058b0), (uint64_t)(argument1), (uint8_t)(1));
  FUN_14125e010((uint64_t)(DAT_143805898), (uint64_t)(argument1), (uint8_t)(0));
  return;
}
}   // namespace f4m_14125e120

// @f4 0x14125e210
namespace f4m_14125e210 {
struct BSFile;
struct FileMethods {
  void (*destroy)(BSFile *);
  bool (*good)(BSFile *);
  void (*streamMethods[4])();
  size_t (*write)(BSFile *, const void *, size_t);
};
struct BSFile {
  FileMethods *methods;
  size_t position;
  char streamState[0x1a0];
  void write(const char *data, size_t len) {
    position += methods->write(this, data, len);
  }
  void print(const char *text) { write(text, strlen(text)); }
};
extern int FormatTextBuffer(char *, size_t, const char *, ...);
extern void FUN_141b54c50(BSFile *, const char *, unsigned, size_t, bool);
extern bool FUN_141b55170(BSFile *, size_t, unsigned);
extern void FUN_141b54da0(BSFile *);
template <class T> struct ConsoleList : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned i) const {
    return static_cast<const T *>(data)[i];
  }
};
struct ConsoleString {
  const char *text;
  unsigned short length, capacity;
  const char *c_str() const { return text ? text : ""; }
};
struct ConsoleMacro {
  ConsoleString name;
  ConsoleString value;
  char inputState[9];
  bool hidden;
};
struct ConsoleHotkey {
  ConsoleString name;
  ConsoleString value;
  char inputState[12];
  bool hidden;
};
extern ConsoleList<ConsoleMacro> DAT_145adb450;
extern ConsoleList<ConsoleHotkey> DAT_145adb468;
extern const char DAT_142d85c78[sizeof("[Macros]\r\n")];
extern const char DAT_142d85c90[sizeof("[Hotkeys]\r\n")];
// src: console macro and hotkey INI section names
void FUN_14125e210(const char *filename) {
  char path[260];
  FormatTextBuffer(path, sizeof(path), "%s", filename);
  BSFile file;
  FUN_141b54c50(&file, path, 1, 10240, false);
  if (file.methods->good(&file) && FUN_141b55170(&file, 0, 0)) {
    if (DAT_145adb450.size) {
      char header[sizeof(DAT_142d85c78)];
      memcpy(header, DAT_142d85c78, sizeof(header));
      file.print(header);
      for (unsigned i = 0; i < DAT_145adb450.size; ++i) {

        if (!DAT_145adb450[i].hidden) {
          char line[1024];
          FormatTextBuffer(line, sizeof(line), "%s=%s\r\n",
                           DAT_145adb450[i].name.c_str(),
                           DAT_145adb450[i].value.c_str());
          file.print(line);
        }
      }
      file.write("\r\n", 2);
    }
    if (DAT_145adb468.size) {
      char header[sizeof(DAT_142d85c90)];
      memcpy(header, DAT_142d85c90, sizeof(header));
      file.print(header);
      for (unsigned i = 0; i < DAT_145adb468.size; ++i) {

        if (!DAT_145adb468[i].hidden) {
          char line[1024];
          FormatTextBuffer(line, sizeof(line), "%s=%s\r\n",
                           DAT_145adb468[i].name.c_str(),
                           DAT_145adb468[i].value.c_str());
          file.print(line);
        }
      }
      file.write("\r\n", 2);
    }
  }
  FUN_141b54da0(&file);
}
}   // namespace f4m_14125e210
