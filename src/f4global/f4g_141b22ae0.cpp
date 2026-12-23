#pragma warning(disable: 4291)
#include "f4_common.h"

struct BSFixedString {
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
    uint32_t length;
};

struct BSFixedStringStorage {
    uint64_t unk00;
    uint64_t unk08;
};

struct FlagNameEntry {
    uint32_t mask;
    uint32_t unk04;
    const char* name;
};

extern FlagNameEntry DAT_142e0b550[];
extern BSFixedString DAT_145b5bda8;
extern uint32_t DAT_145b5bdb0;
extern uint8_t DAT_142bfd410;

void FUN_141b41ca0(BSFixedString* str);
void FUN_141b41ed0(BSFixedString* dest, const BSFixedString* src);
void FUN_142936bcc(void* arg);
void* FUN_140036a00(void* arg);

// Raw-symbol declarations for the two BSFixedString methods the target calls
// by address. Declaring them extern "C" makes the relocation bind to the
// exact symbol names carried by the original object.
extern "C" void FUN_141b41e70(BSFixedString* dest, const char* text);
extern "C" void FUN_141b41d70(BSFixedString* dest, const BSFixedString* src);

inline void* operator new(size_t, void* ptr) throw() { return ptr; }

void FUN_141b22ae0(uint32_t bits, bool invert, void* unused, void* output)
{
    BSFixedStringStorage storage;
    BSFixedString* name = (BSFixedString*)&storage;

    for (uint8_t index = 0; index < 32; ++index)
    {
        uint32_t mask = 1u << index;
        uint8_t cond = invert ? (bits & mask) != 0 : (bits & mask) == 0;
        if (cond)
        {
            FUN_141b41ca0(name);

            uint32_t flags = DAT_145b5bdb0;
            if ((flags & 1) == 0)
            {
                DAT_145b5bdb0 = flags | 1;
                new (&DAT_145b5bda8) BSFixedString("<UNKNOWN>");
                FUN_142936bcc(&DAT_142bfd410);
            }

            FUN_141b41ed0(name, &DAT_145b5bda8);

            uint8_t found = 0;
            uint32_t entryIndex = 0;
            do
            {
                if (entryIndex >= 11)
                    break;
                found = (DAT_142e0b550[entryIndex].mask == mask);
                if (found)
                    FUN_141b41e70(name, DAT_142e0b550[entryIndex].name);
                ++entryIndex;
            } while (!found);

            if (found)
            {
                void* slot = FUN_140036a00(output);
                if (slot != 0)
                    FUN_141b41d70((BSFixedString*)slot, name);
            }

            name->~BSFixedString();
        }
    }
}
