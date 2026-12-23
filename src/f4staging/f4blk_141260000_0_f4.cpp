// src/f4staging/f4blk_141260000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141260f60
namespace f4m_141260f60 {
class NiAVObject;

struct SplitString
{
    char* data;
    uint16_t first;
    uint16_t second;
};

struct StringArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct ArrayFunctor
{
    void* vtable;
    void* allocator;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_142c496c8;

void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b114b0(NiAVObject*);
char* FUN_140127220(char*, const char*);
void FUN_140044040(void*, void*, int);
int FUN_141b10d80(void*, void*, int, int);

extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);

void FUN_141260f60(char* apString, const char* apSubString, StringArray& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t size = static_cast<uint32_t>(strlen(apString)) + 1;
    MemoryManager::AutoScrapBuffer buff(size, 8);
    char* buffer = static_cast<char*>(buff.pPtr);
    strcpy_s(buffer, size, apString);

    SplitString* elem = static_cast<SplitString*>(arSplitStrings.data);
    if (elem != 0)
    {
        uint32_t count = arSplitStrings.size;
        if (count != 0)
        {
            uint64_t remaining = count;
            char* zero = 0;
            do
            {
                char* p = elem->data;
                if (p != 0)
                {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(DAT_1438cc980, p, 0);
                    elem->data = zero;
                }
                ++elem;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(reinterpret_cast<NiAVObject*>(&arSplitStrings));
        arSplitStrings.size = 0;
    }

    uint64_t subLen = strlen(apSubString);

    char* match = FUN_140127220(buffer, apSubString);
    if (match != 0)
    {
        uint32_t offset = static_cast<uint32_t>(subLen);
        do
        {
            *match = 0;
            if (abAllowEmptyFields || *buffer != 0)
            {
                int zero = 0;
                SplitString value;
                value.data = reinterpret_cast<char*>(static_cast<intptr_t>(zero));
                value.first = static_cast<uint16_t>(zero);
                value.second = static_cast<uint16_t>(zero);
                FUN_140044040(&value, buffer, 0);

                ArrayFunctor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &arSplitStrings;
                uint32_t index = static_cast<uint32_t>(FUN_141b10d80(&arSplitStrings.size, &functor,
                    static_cast<int>(arSplitStrings.capacity), zero + 0x10));
                functor.vtable = &DAT_142c496c8;

                SplitString* result = static_cast<SplitString*>(arSplitStrings.data) + index;
                if (result != 0)
                {
                    result->first = value.first;
                    uint16_t second = value.second;
                    value.first = 0;
                    value.second = 0;
                    result->second = second;
                    char* data = value.data;
                    value.data = 0;
                    result->data = data;
                }
                else
                {
                    char* data = value.data;
                    if (data != 0)
                    {
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(DAT_1438cc980, data, 0);
                        value.data = 0;
                    }
                }
            }

            buffer = match + offset;
            match = FUN_140127220(buffer, apSubString);
        } while (match != 0);
    }

    if (abAllowEmptyFields || *buffer != 0)
    {
        SplitString value;
        value.data = 0;
        value.first = 0;
        value.second = 0;
        FUN_140044040(&value, buffer, 0);

        ArrayFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &arSplitStrings;
        uint32_t index = static_cast<uint32_t>(FUN_141b10d80(&arSplitStrings.size, &functor,
            static_cast<int>(arSplitStrings.capacity), 0x10));

        SplitString* result = static_cast<SplitString*>(arSplitStrings.data) + index;
        if (result != 0)
        {
            result->first = value.first;
            uint16_t second = value.second;
            value.first = 0;
            value.second = 0;
            result->second = second;
            char* data = value.data;
            value.data = 0;
            result->data = data;
        }
        else
        {
            char* data = value.data;
            if (data != 0)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, data, 0);
                value.data = 0;
            }
        }
    }
}
}   // namespace f4m_141260f60
