// src/f4staging/f4blk_142070000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14207e580
namespace f4m_14207e580 {
void FUN_14207a930(void*, void*);

void* FUN_14207e580(void* apArg1, void* apArg2)
{
    FUN_14207a930(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14207e580

// @f4 0x14207e5a0
namespace f4m_14207e5a0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

namespace Abc
{
class HasTraits;  // src: PC_PDB_2019 0x14207e5a0
}

class VMAbcFile;  // src: PC_PDB_2019 0x14207e5a0

class CheckResult  // src: PC_PDB_2019 0x14207e5a0
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Traits  // src: PC_PDB_2019 0x14207e5a0
{
public:
    CheckResult AddSlots(const Abc::HasTraits& traits, VMAbcFile& file, unsigned int parent_size);

protected:
    void CalculateMemSize(unsigned int parent_size);  // src: PC_PDB_2019 0x142082630

private:
    CheckResult AddSlotsWithID(const Abc::HasTraits& traits, VMAbcFile& file);  // src: PC_PDB_2019 0x14207e640
    // src: PC_PDB_2019 0x14207e850
    CheckResult AddSlotsWithoutID(const Abc::HasTraits& traits, VMAbcFile& file, bool add_value_slots);
};

// src: PC_PDB_2019 0x14207e5a0
CheckResult Traits::AddSlots(const Abc::HasTraits& traits, VMAbcFile& file, unsigned int parent_size)
{
    const bool slots_added = AddSlotsWithID(traits, file) &&
                             AddSlotsWithoutID(traits, file, true) &&
                             AddSlotsWithoutID(traits, file, false);
    if (slots_added)
        CalculateMemSize(parent_size);
    return slots_added;
}

}
}
}
}   // namespace f4m_14207e5a0

// @f4 0x14207ef60
namespace f4m_14207ef60 {
namespace Scaleform {

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(unsigned __int64 size, const AllocInfo* info);
};

namespace GFx {

struct ASStringNode
{
    char pad00[0x20];
    unsigned Size;              // 0x20
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
};

class Movie
{
public:
    enum SetVarType { SV_Normal, SV_Sticky, SV_Permanent };
};

class MovieImpl
{
public:
    struct StickyVarNode
    {
        char data[0x40];
    };

    void AddStickyVariableNode(const ASString& path, StickyVarNode* node);

    char pad00[0x40];
    MemoryHeap* pHeap;          // 0x40
};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
};

class ASMovieRootBase
{
public:
    virtual void Slot0();
    char pad08[8];
    MovieImpl* pMovieImpl;      // 0x10
};

class MovieRoot : public ASMovieRootBase
{
public:
    struct StickyVarNode : public MovieImpl::StickyVarNode
    {
        StickyVarNode(const ASString& name, const Value& val, bool permanent) throw();
    };

protected:
    void AddStickyVariable(const ASString& path, const ASString& name, const Value& val, Movie::SetVarType setType);
};

// src: PC_PDB_2019 0x14207ef60
void MovieRoot::AddStickyVariable(const ASString& path, const ASString& name, const Value& val, Movie::SetVarType setType)
{
    if (name.pNode->Size != 0)
    {
        void* memory = pMovieImpl->pHeap->Alloc(0x40, 0);
        StickyVarNode* node = memory ? new (memory) StickyVarNode(name, val, setType == Movie::SV_Permanent) : 0;
        if (node)
            pMovieImpl->AddStickyVariableNode(path, node);
    }
}

} } }
}   // namespace f4m_14207ef60

// @f4 0x14207eff0
namespace f4m_14207eff0 {
struct Block_14207eff0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Array_14207eff0
{
    uint64_t* data;
    uint64_t size;
    uint64_t capacity;
};

struct Allocator_14207eff0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual Block_14207eff0* unk50(uint32_t count, uint32_t itemSize) = 0;
};

struct Field10_14207eff0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Allocator_14207eff0* allocator;
};

struct Owner_14207eff0
{
    uint64_t unk00;
    uint64_t unk08;
    Field10_14207eff0* field10;
    uint64_t unk18[0x8c];
    Array_14207eff0* array;
};

void FUN_14206f910(Array_14207eff0** array, Block_14207eff0* block);
void FUN_1420c7e60(Array_14207eff0* array, Array_14207eff0* owner, uint64_t capacity);

static inline uint64_t FindIndex_14207eff0(Array_14207eff0* array, uint64_t value)
{
    uint64_t count = array->size;
    if (count == 0)
        return (uint64_t)-1;
    uint64_t* data = array->data;
    uint64_t i = 0;
    do {
        if (*data == value)
            return i;
        ++i;
        ++data;
    } while (i < count);
    return (uint64_t)-1;
}

static inline void ResizeNoConstruct_14207eff0(Array_14207eff0* array, uint64_t newSize)
{
    if (newSize < array->size) {
        if (newSize < array->capacity / 2)
            FUN_1420c7e60(array, array, newSize);
    } else if (newSize > array->capacity) {
        FUN_1420c7e60(array, array, newSize + newSize / 4);
    }
    array->size = newSize;
}

void FUN_14207eff0(Owner_14207eff0* owner, uint64_t value)
{
    Array_14207eff0** arrayPtr = &owner->array;
    uint64_t index = 0;
    if (*arrayPtr == 0) {
        Block_14207eff0* block = owner->field10->allocator->unk50(0x18, 0);
        if (block != 0) {
            block->unk00 = index;
            block->unk08 = index;
            block->unk10 = index;
        } else {
            block = (Block_14207eff0*)index;
        }
        FUN_14206f910(arrayPtr, block);
    }
    Array_14207eff0* array = *arrayPtr;
    if (array != 0) {
        uint64_t found = FindIndex_14207eff0(array, value);
        if (found != (uint64_t)-1)
            return;
    }
    ResizeNoConstruct_14207eff0(array, array->size + 1);
    uint64_t* slot = array->data + array->size - 1;
    if (slot != 0)
        *slot = value;
}
}   // namespace f4m_14207eff0
