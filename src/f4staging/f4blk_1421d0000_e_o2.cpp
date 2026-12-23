// src/f4staging/f4blk_1421d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1421de410
namespace f4m_1421de410 {
struct Object_1421de410
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(int flag, void* out);
};

void FUN_14210ec90(void* ptr);

bool FUN_1421de410(Object_1421de410* object, int flag)
{
    if (flag != 0)
    {
        struct Holder_1421de410
        {
            void* unk00;
            void* ptr;
        };

        Holder_1421de410 holder;
        holder.ptr = 0;
        object->unk20(flag, &holder);

        void* ptr = holder.ptr;
        bool result = ptr != 0;
        if (ptr != 0)
            FUN_14210ec90(ptr);
        return result;
    }
    return false;
}
}   // namespace f4m_1421de410

// @f4 0x1421deb70
namespace f4m_1421deb70 {
struct Object_1421deb70 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Container_1421deb70 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Object_1421deb70* entries;
    uint64_t count;
};

bool FUN_1421dc830(Container_1421deb70* container, Object_1421deb70* entry);

void FUN_1421deb70(Container_1421deb70* container)
{
    for (uint64_t i = 0; i < container->count; ++i) {
        Object_1421deb70* entry = &container->entries[i];
        if (entry->unk0c == 0) {
            if (FUN_1421dc830(container, entry))
                entry->unk10 = 1;
        }
    }
}
}   // namespace f4m_1421deb70

// @f4 0x1421debe0
namespace f4m_1421debe0 {
namespace Scaleform
{

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
    virtual void* Realloc(void* oldPtr, size_t newSize);
};

namespace Render
{

class BitSet
{
public:
    void resize(unsigned int newSize);

    unsigned int Size;      // 0x00
    unsigned long Local;    // 0x04
    unsigned long* pData;   // 0x08
    MemoryHeap* pHeap;      // 0x10
};

// src: PC_PDB_2019 0x1421debe0
void BitSet::resize(unsigned int newSize)
{
    unsigned int oldWords = (Size + 31) >> 5;
    unsigned int newWords = (newSize + 31) >> 5;
    if (newWords < oldWords * 2)
        newWords = oldWords * 2;
    if (newWords > oldWords)
    {
        if (pData == &Local)
        {
            pData = (unsigned long*)pHeap->Alloc((size_t)newWords * 4, 0);
            pData[0] = Local;
        }
        else
        {
            pData = (unsigned long*)pHeap->Realloc(pData, (size_t)newWords * 4);
        }
        memset(pData + oldWords, 0, (size_t)(newWords - oldWords) * 4);
        Size = newWords << 5;
    }
}

}
}
}   // namespace f4m_1421debe0
