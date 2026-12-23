// src/f4staging/f4blk_140bc0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140bcd1a0
namespace f4m_140bcd1a0 {
struct TerminalWord {
  const char *text;
  unsigned position;
  bool removed;
};
extern TerminalWord *DAT_145a68e98;
extern unsigned DAT_145a68ea8;
extern unsigned DAT_145a68d50;
extern unsigned DAT_145a68d54;
extern unsigned DAT_143782938, DAT_14378293c;
extern unsigned *DAT_145a68ec8;
extern unsigned DAT_145a68ed8;
extern unsigned DAT_14378290c;
extern const char *DAT_145a68ee0;
extern unsigned FUN_140bcddc0(unsigned);

void FUN_140bcd1a0() {
  unsigned position = DAT_145a68d50;
  int found = -1;
  bool onWord = false;
  if (DAT_145a68ea8 == 0) {
    found = 0;
  } else {
    int low = 0;
    int high = DAT_145a68ea8 - 1;
    TerminalWord *words = DAT_145a68e98;
    while (low <= high && found == -1) {
      unsigned mid = low + ((high - low) >> 1);
      const TerminalWord &word = words[mid];
      int order =
          position < word.position
              ? -1
              : (position >= word.position + (word.removed ? 0 : DAT_145a68d54)
                     ? 1
                     : 0);
      if (order > 0)
        low = mid + 1;
      else if (order < 0)
        high = mid - 1;
      else {
        found = mid;
        onWord = true;
      }
    }
    if (found == -1)
      found = low;
  }
  DAT_143782938 = onWord ? found : -1;
  DAT_14378293c = -1;
  if (DAT_143782938 < DAT_145a68ea8)
    return;

  unsigned used = -1;
  for (unsigned i = 0; i < DAT_145a68ed8 && used == -1; ++i)
    if (DAT_145a68ec8[i] == position)
      used = i;
  if (used != -1)
    return;

  bool available = false;
  for (unsigned i = 0; !available && i < DAT_145a68ea8; ++i)
    available = i != DAT_14378290c && !DAT_145a68e98[i].removed;
  if (!available)
    return;

  const char *openings = "([{<";
  const char *text = DAT_145a68ee0 ? DAT_145a68ee0 : "";
  const char *open = strchr(openings, text[FUN_140bcddc0(position)]);
  if (open) {
    char close = ")]}>"[open - openings];
    if (close) {
      unsigned end = (DAT_145a68d50 / 12 + 1) * 12;
      const char *data = DAT_145a68ee0;
      bool valid = true;
      for (unsigned next = DAT_145a68d50 + 1;
           valid && DAT_14378293c == -1 && next < end; ++next) {
        const char *line;
        if (data)
          line = data;
        else
          line = "";
        char c = line[FUN_140bcddc0(next)];
        if (c == close)
          DAT_14378293c = next;
        else {
          if (!strchr("!@#$%^*()_+=-`[]{}|;':,./<>?\\\"", c))
            valid = false;
          data = DAT_145a68ee0;
        }
      }
    }
  }
}
}   // namespace f4m_140bcd1a0

// @f4 0x140bcdd40
namespace f4m_140bcdd40 {
extern "C" float DAT_142d2727c;   // 0.025f
extern "C" float DAT_142c49180;   // 2.0f
extern "C" uint8_t DAT_145a68d46;
extern "C" int32_t DAT_145a68d50;

// Updates the cached grid value when the position falls in the next window.
// src: reasoned name
void FUN_140bcdd40(int32_t a, int32_t b)
{
    int32_t x = a - b * 40;
    uint32_t k = (uint32_t)((float)x * DAT_142d2727c * DAT_142c49180);

    int32_t low = k * 20 + 7;
    if (x - low < 0)
        return;
    if (low - x + 11 < 0)
        return;

    int32_t value = (a - 7) + (k * 172 - b * 28);
    if (value == a)
        return;
    if (DAT_145a68d50 == value)
        return;

    DAT_145a68d46 |= 2;
    DAT_145a68d50 = value;
}
}   // namespace f4m_140bcdd40

// @f4 0x140bcddc0
namespace f4m_140bcddc0 {
// addr: 0x140bcddc0
// src: PC_PDB_2019 0x140bcddc0
// src: public symbol name, PC_PDB_2019 0x140bcddc0
extern "C" float DAT_142d27274, DAT_142c49180, DAT_142d27278, DAT_142c4b1bc;

// HackingGame
struct HackingGame_140bcddc0
{
    // column of a character index, or -1 when out of range
    static uint32_t GetColumn(uint32_t auiIndex)
    {
        uint32_t uiResult = 0xffffffff;
        if (auiIndex < 0x180)
            uiResult = (uint32_t)((float)auiIndex * DAT_142d27274 * DAT_142c49180);
        return uiResult;
    }

    // row of a character index within its column, or -1 when out of range
    static uint32_t GetRow(uint32_t auiIndex)
    {
        uint32_t uiResult = 0xffffffff;
        if (auiIndex < 0x180)
            uiResult = (uint32_t)((float)(auiIndex % 0xc0) * DAT_142d27278 * DAT_142c4b1bc);
        return uiResult;
    }

    // ConvertCharIndex
    static uint32_t FUN_140bcddc0(uint32_t auiIndex);
};

uint32_t HackingGame_140bcddc0::FUN_140bcddc0(uint32_t auiIndex)
{
    uint32_t uiColumn = GetColumn(auiIndex);
    uint32_t uiRow = GetRow(auiIndex);
    return auiIndex + 7 + (uiRow * 0x1c - uiColumn * 0xac);
}
}   // namespace f4m_140bcddc0

// @f4 0x140bcde50
namespace f4m_140bcde50 {
extern float DAT_142c49180;
extern float DAT_142d2727c;

int FUN_140bcde50(int argument1,int argument2)
{
  int value1;
  int value2;
  int value3;

  value3 = argument1 + argument2 * -0x28;
  value2 = (int)(int64_t)((float)value3 * DAT_142d2727c * DAT_142c49180);
  value1 = value2 * 0x14 + 7;
  if ((value3 - value1 < 0) || ((value1 - value3) + 0xb < 0)) {
    return argument1;
  }
  return argument1 + -7 + value2 * 0xac + argument2 * -0x1c;
}
}   // namespace f4m_140bcde50

// @f4 0x140bcdec0
namespace f4m_140bcdec0 {
extern float DAT_142d27278;
extern float DAT_142c4b1bc;

int FUN_140bcdec0(uint32_t index)
{
    if (index < 0x180)
    {
        uint32_t remainder = index % 0xC0;
        float value = (float)remainder;
        value = value * DAT_142d27278;
        value = value * DAT_142c4b1bc;
        return (uint32_t)value;
    }
    return -1;
}
}   // namespace f4m_140bcdec0

// @f4 0x140bcdf10
namespace f4m_140bcdf10 {
extern float DAT_142d27274;
extern float DAT_142c49180;

int FUN_140bcdf10(uint32_t value)
{
    if (value < 0x180)
    {
        float scaled = static_cast<float>(value);
        scaled = scaled * DAT_142d27274;
        scaled = scaled * DAT_142c49180;
        return static_cast<int64_t>(scaled);
    }
    return -1;
}
}   // namespace f4m_140bcdf10

// @f4 0x140bcdf50
namespace f4m_140bcdf50 {
extern "C" int FUN_140bcdf50(const char* str1, const char* str2)
{
    int count = 0;
    if (str1 != nullptr && str2 != nullptr) {
        uint32_t i = 0;
        if (*str1 != '\0') {
            do {
                char c = str2[i];
                if (c == '\0') {
                    break;
                }
                count += (str1[i] == c) ? 1 : 0;
                ++i;
            } while (str1[i] != '\0');
        }
    }
    return count;
}
}   // namespace f4m_140bcdf50

// @f4 0x140bcdfa0
namespace f4m_140bcdfa0 {
// FUN_140bcdfa0: 8 bytes.
// Difference of two 32-bit fields (byte offset 8) held in two pointers;
// the first argument is not read by the body.
int FUN_140bcdfa0(void* a, int* b, int* c)
{
    return b[2] - c[2];
}
}   // namespace f4m_140bcdfa0

// @f4 0x140bcdfb0
namespace f4m_140bcdfb0 {
// FUN_140bcdfb0: compares two objects by the value at +0x08 (difference of the two).
// src: reasoned (name unknown)
struct Object_140bcdfb0 {
    uint64_t unk00;  // 00
    int32_t  key;    // 08
};

int32_t FUN_140bcdfb0(const Object_140bcdfb0* a_lhs, const Object_140bcdfb0* a_rhs)
{
    return a_lhs->key - a_rhs->key;
}
}   // namespace f4m_140bcdfb0

// @f4 0x140bcdfc0
namespace f4m_140bcdfc0 {
void FUN_140bcdfb0();

// Returns the callback.
void (*FUN_140bcdfc0())()
{
    return FUN_140bcdfb0;
}
}   // namespace f4m_140bcdfc0

// @f4 0x140bcdfd0
namespace f4m_140bcdfd0 {
uint32_t FUN_141b42a90(void*);

uint32_t FUN_140bcdfd0(void*, void* object, void* object2)
{
    uint32_t result = FUN_141b42a90(object);
    return result - FUN_141b42a90(object2);
}
}   // namespace f4m_140bcdfd0
