// src/f4staging/f4blk_141110000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x141110010
namespace f4m_141110010 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* FUN_141110010(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_141110010

// @f4 0x141110bb0
namespace f4m_141110bb0 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_141110bb0(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_141110bb0

// @f4 0x141110c10
namespace f4m_141110c10 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_141110c10(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_141110c10

// @f4 0x141110c70
namespace f4m_141110c70 {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>
class ScrapHeap;

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSScrapArrayAllocator>
struct BSTTupleBGSWorldLocationFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSWorldLocationFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<BGSWorldLocation,float>) */);
}
}   // namespace f4m_141110c70

// @f4 0x141110cb0
namespace f4m_141110cb0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141110cb0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 56;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141110cb0

// @f4 0x141110fc0
namespace f4m_141110fc0 {
// src: reasoned name

void* FUN_141110d50(void*, void*);

void* FUN_141110fc0(char* rcx)
{
    return FUN_141110d50(rcx + 208, rcx);
}
}   // namespace f4m_141110fc0

// @f4 0x141110fd0
namespace f4m_141110fd0 {
// src: reasoned name

void* FUN_141110d50(void*, void*);

void* FUN_141110fd0(char* rcx)
{
    return FUN_141110d50(rcx + 152, rcx);
}
}   // namespace f4m_141110fd0

// @f4 0x141110fe0
namespace f4m_141110fe0 {
// src: reasoned name

void* FUN_141110d50(void*, void*);

void* FUN_141110fe0(char* rcx)
{
    return FUN_141110d50(rcx + 120, rcx);
}
}   // namespace f4m_141110fe0

// @f4 0x141110ff0
namespace f4m_141110ff0 {
// src: reasoned name

void* FUN_141110d50(void*, void*);

void* FUN_141110ff0(char* rcx)
{
    return FUN_141110d50(rcx + 64, rcx);
}
}   // namespace f4m_141110ff0
