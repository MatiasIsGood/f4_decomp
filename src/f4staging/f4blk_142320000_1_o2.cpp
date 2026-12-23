// src/f4staging/f4blk_142320000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142321c20
namespace f4m_142321c20 {
// Buffered byte stream reader.
struct StreamReader
{
    void* vtable;           // 00
    uint64_t unk08;         // 08
    uint64_t unk10;         // 10
    uint64_t unk18;         // 18
    void* file;             // 20
    uint8_t currentByte;    // 28
    uint8_t unusedBits;     // 29
    uint16_t unk2A;         // 2A
    uint32_t unk2C;         // 2C
    uint64_t unk30;         // 30
    uint64_t unk38;         // 38
    uint64_t unk40;         // 40
    uint32_t unk48;         // 48
    uint32_t position;      // 4C
    uint32_t dataSize;      // 50
    uint32_t unk54;         // 54
    uint64_t unk58;         // 58
    uint8_t* buffer;        // 60

    void Align() { unusedBits = 0; }
    void FUN_1422fa580();
    void FUN_1422fa590(int size);

    void EnsureBuffer(int size)
    {
        if (static_cast<int>(dataSize - position) < size)
            FUN_1422fa590(size);
    }

    uint8_t ReadU8()
    {
        Align();
        if (static_cast<int>(dataSize - position) < 1)
            FUN_1422fa580();
        return buffer[position++];
    }

    uint16_t ReadU16()
    {
        Align();
        EnsureBuffer(2);
        uint16_t value = static_cast<uint16_t>(buffer[position]) | static_cast<uint16_t>(buffer[position + 1] << 8);
        position += 2;
        return value;
    }

    uint32_t FUN_142321c20();
};

uint32_t StreamReader::FUN_142321c20()
{
    uint32_t count = ReadU8();
    if (count == 0xFF)
        count = ReadU16();
    return count;
}
}   // namespace f4m_142321c20

// @f4 0x142321cb0
namespace f4m_142321cb0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
struct ComplexFill;

struct FillStyleType
{
    unsigned long Color;
    Scaleform::Ptr<Scaleform::Render::ComplexFill> pFill;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142321cb0
template <>
void ArrayDataBase<Scaleform::Render::FillStyleType, AllocatorGH<Scaleform::Render::FillStyleType, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Render::FillStyleType, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::FillStyleType*)Allocator::Realloc(Data, sizeof(Scaleform::Render::FillStyleType) * newCapacity);
        } else {
            Data = (Scaleform::Render::FillStyleType*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::FillStyleType) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142321cb0

// @f4 0x142321d50
namespace f4m_142321d50 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
struct ComplexFill;

struct DashArray;

struct StrokeStyleType
{
    float Width;
    float Units;
    unsigned int Flags;
    float Miter;
    unsigned long Color;
    Scaleform::Ptr<Scaleform::Render::ComplexFill> pFill;
    Scaleform::Ptr<Scaleform::Render::DashArray> pDashes;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142321d50
template <>
void ArrayDataBase<Scaleform::Render::StrokeStyleType, AllocatorGH<Scaleform::Render::StrokeStyleType, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Render::StrokeStyleType, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::StrokeStyleType*)Allocator::Realloc(Data, sizeof(Scaleform::Render::StrokeStyleType) * newCapacity);
        } else {
            Data = (Scaleform::Render::StrokeStyleType*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::StrokeStyleType) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142321d50

// @f4 0x142321df0
namespace f4m_142321df0 {
struct Element
{
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint64_t unknown020;
};

struct ElementArray
{
    Element* elements;
    uint64_t count;
};

void FUN_142321f90(ElementArray* array, ElementArray* other, uint64_t count);

void FUN_142321df0(ElementArray* array, uint64_t count)
{
    uint64_t oldCount = array->count;
    FUN_142321f90(array, array, count);
    if (count <= oldCount)
        return;
    Element* element = array->elements + oldCount;
    uint64_t remaining = count - oldCount;
    while (remaining != 0)
    {
        if (element)
        {
            element->unknown018 = 0;
            element->unknown020 = 0;
        }
        ++element;
        --remaining;
    }
}
}   // namespace f4m_142321df0

// @f4 0x142321e60
namespace f4m_142321e60 {
struct Element
{
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint64_t unknown020;
};

struct ElementArray
{
    Element* elements;
    uint64_t count;
};

void FUN_142321f90(ElementArray* array, ElementArray* other, uint64_t count);

void FUN_142321e60(ElementArray* array, uint64_t count)
{
    uint64_t oldCount = array->count;
    FUN_142321f90(array, array, count);
    if (count <= oldCount)
        return;
    Element* element = array->elements + oldCount;
    uint64_t remaining = count - oldCount;
    while (remaining != 0)
    {
        if (element)
        {
            element->unknown018 = 0;
            element->unknown020 = 0;
        }
        ++element;
        --remaining;
    }
}
}   // namespace f4m_142321e60

// @f4 0x142321ed0
namespace f4m_142321ed0 {
extern "C" void FUN_14210ec90(void* object);
extern "C" void FUN_142321cb0(void* self, void* allocator, size_t newCapacity);

// One element of the array.  src: reasoned name
struct Element
{
    void* m_pField00;  // 0x00
    void* m_pField08;  // 0x08
};

// src: reasoned name — a growable array of elements.
struct Container
{
    Element* m_pData;    // 0x00
    size_t m_uSize;      // 0x08
    size_t m_uCapacity;  // 0x10
};

// src: reasoned name — resizes the array, releasing the removed elements.
void FUN_142321ed0(Container* self, void* allocator, size_t newSize)
{
    size_t size = self->m_uSize;
    if (newSize < size)
    {
        size_t count = size - newSize;
        Element* element = &self->m_pData[count + newSize - 1];
        while (count != 0)
        {
            if (element->m_pField08)
                FUN_14210ec90(element->m_pField08);
            --element;
            --count;
        }

        if (newSize < self->m_uCapacity / 2)
            FUN_142321cb0(self, allocator, newSize);

        self->m_uSize = newSize;
    }
    else if (newSize > self->m_uCapacity)
    {
        FUN_142321cb0(self, allocator, newSize + newSize / 4);
        self->m_uSize = newSize;
    }
    else
    {
        self->m_uSize = newSize;
    }
}
}   // namespace f4m_142321ed0
