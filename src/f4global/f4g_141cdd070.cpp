#include "f4_common.h"
#include <pshpack4.h>

struct Entry
{
    uint32_t unknown000;
    uint64_t unknown004;
};

#include <poppack.h>

struct Object
{
    Entry* entries;
};

void FUN_141cdd070(Object* object, uint32_t index, uint32_t count)
{
    uint64_t elementIndex = index;
    Entry* entry = object->entries + elementIndex;
    if (count != 0)
    {
        uint64_t remaining = count;
        uint64_t zero = 0;
        do
        {
            if (entry != nullptr)
            {
                entry->unknown000 = 0xffffffff;
                entry->unknown004 = zero;
            }
            ++entry;
        } while (--remaining != 0);
    }
}
