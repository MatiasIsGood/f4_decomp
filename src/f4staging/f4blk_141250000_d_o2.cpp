// src/f4staging/f4blk_141250000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <type_traits>
#include "BSTArray.h"

// @f4 0x14125d6c0
namespace f4m_14125d6c0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14125d6c0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14125d6c0

// @f4 0x14125d6f0
namespace f4m_14125d6f0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14125d6f0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14125d6f0

// @f4 0x14125d710
namespace f4m_14125d710 {
bool FUN_141b13b50(char c);

bool FUN_14125d710(const char** cursor, char* out, const char* delimiters, const char* limit, bool skipSpaces)
{
    while (skipSpaces && FUN_141b13b50(**cursor))
        ++*cursor;
    const char* found = strpbrk(*cursor, delimiters);
    if (limit && (limit < found || !found))
        found = limit;
    int length;
    if (found)
        length = (int)(found - *cursor);
    else
        length = (int)strlen(*cursor);
    int count = length > 0x3ff ? 0x3ff : (length < 0 ? 0 : length);
    int64_t n = count;
    strncpy_s(out, n + 1, *cursor, n);
    out[n] = 0;
    *cursor = found ? found + 1 : *cursor + n;
    return found || count > 0;
}
}   // namespace f4m_14125d710

// @f4 0x14125d850
namespace f4m_14125d850 {
struct NamedEntry
{
    const char* name;
    std::aligned_storage<0x28, 8>::type entryData;

    const char* Name() const
    {
        return name ? name : "";
    }
};

extern NamedEntry* DAT_145adb450;
extern uint32_t DAT_145adb460;

uint32_t FUN_14125d850(const char* name)
{
    uint32_t found = UINT32_MAX;
    const uint32_t count = DAT_145adb460;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        if (_stricmp(DAT_145adb450[index].Name(), name) == 0)
            found = index;
    }
    return found;
}
}   // namespace f4m_14125d850

// @f4 0x14125d8e0
namespace f4m_14125d8e0 {
// Default comparison name when the record does not supply one.
extern char DAT_142c4bb83[];

bool FUN_14125d8e0(void* owner, const char** name, const char* compare)
{
    const char* actual = *name ? *name : DAT_142c4bb83;
    return _stricmp(actual, compare) == 0;
}
}   // namespace f4m_14125d8e0

// @f4 0x14125d910
namespace f4m_14125d910 {
extern char DAT_142c4bb83[];
extern void* DAT_142c18038;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_14125d910(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = value1 != 0 ? value1 : DAT_142c4bb83;
    uint32_t result3 = reinterpret_cast<uint32_t (*)(char*)>(DAT_142c18038)(value2);
    bool value4 = result3 == 0;
    return value4;
}
}   // namespace f4m_14125d910

// @f4 0x14125da20
namespace f4m_14125da20 {
// src: PC_PDB_2019 0x14125da20
extern const char DAT_142c4bb83[];

// One console command entry: the command name, then a flag at +0x28 that says the
// stored name carries a one-character prefix.
struct ConsoleCommand {
    const char* pName;     // +0x00
    uint8_t unk_08[0x20];  // +0x08
    bool bPrefixed;        // +0x28
};

bool FUN_14125da20(const bool* const* usePrefixPtr, const ConsoleCommand* command, const char* name) {
    return (!**usePrefixPtr && command->bPrefixed)
        ? false
        : (command->bPrefixed
            ? _stricmp((command->pName ? command->pName : DAT_142c4bb83) + 1, name) == 0
            : _stricmp(command->pName ? command->pName : DAT_142c4bb83, name) == 0);
}
}   // namespace f4m_14125da20

// @f4 0x14125daa0
namespace f4m_14125daa0 {
// Finds a console hotkey by its name, ignoring case, and answers its index in the hotkey array (-1 when there is none).
// Names from the PDB (src: PDB 1.10.155): FindHotkey, the ConsoleHotkey class and its members; the hotkey array is
// the global DAT_145adb468 (ConsoleHotkeyArray, src: PDB 1.10.155). The types are private stand-ins until include/
// has them; the string's empty fallback after CommonLibF4 BSString.h (BSStringT::c_str).

// BSStringT<char, -1, DynamicMemoryManagementPol> (src: PDB 1.10.155)
class BSString
{
public:
    const char* c_str() const { return data ? data : ""; }

    char*    data;
    uint16_t size;
    uint16_t capacity;
    uint8_t  unknown00C[0x4];
};

enum INPUT_DEVICE {};   // src: PDB 1.10.155

namespace {

// src: PDB 1.10.155 (class, member and method names)
class ConsoleHotkey
{
public:
    const char* QHotkey() const { return Hotkey.c_str(); }

    BSString     Hotkey;
    BSString     Command;
    INPUT_DEVICE eDevice;
    uint32_t     uiKey;
    uint32_t     uiFlags;
    bool         bDefault;
};

// BSTArray<ConsoleHotkey> (src: PDB 1.10.155); only what this function reads.
struct ConsoleHotkeyArray
{
    ConsoleHotkey& operator[](uint32_t index) { return static_cast<ConsoleHotkey*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

}

extern ConsoleHotkeyArray DAT_145adb468;   // ConsoleHotkeyArray (src: PDB 1.10.155)

namespace {

uint32_t FindHotkey(const char* hotkey)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = DAT_145adb468.base.size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i)
    {
        if (_stricmp(DAT_145adb468[i].QHotkey(), hotkey) == 0)
            index = i;
    }
    return index;
}

}
}   // namespace f4m_14125daa0

// @f4 0x14125db30
namespace f4m_14125db30 {
struct Name_14125db30
{
    const char* data;
};

// Case-insensitive comparison of a name (empty string when unset) against a C string.
bool FUN_14125db30(void* self, const Name_14125db30* name, const char* other)
{
    const char* text = name->data ? name->data : "";
    return _stricmp(text, other) == 0;
}
}   // namespace f4m_14125db30

// @f4 0x14125db60
namespace f4m_14125db60 {
extern char DAT_142c4bb83[];
extern void* DAT_142c18038;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_14125db60(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = value1 != 0 ? value1 : DAT_142c4bb83;
    uint32_t result3 = reinterpret_cast<uint32_t (*)(char*)>(DAT_142c18038)(value2);
    bool value4 = result3 == 0;
    return value4;
}
}   // namespace f4m_14125db60
