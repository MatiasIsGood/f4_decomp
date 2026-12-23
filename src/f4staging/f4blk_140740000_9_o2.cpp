// src/f4staging/f4blk_140740000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140749000
namespace f4m_140749000 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// BSTArray of 12-byte elements.
struct Element12Array : BSTArrayHeapAllocator, BSTArrayBase
{
    bool FUN_140749000(uint32_t newSize);
};

// Sets the element count, growing the block first when needed; returns false when the allocation fails.
bool Element12Array::FUN_140749000(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (newSize == size)
    {
        ok = true;  // already the right size
    }
    else if (newSize > capacity)
    {
        if (capacity == 0)
            ok = FUN_141b10ff0(this, newSize, 12);
        else
            ok = FUN_141b11070(this, newSize, size, 0, 0, 12);
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_140749000

// @f4 0x140749090
namespace f4m_140749090 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class BSNavmeshObstacleUndoData : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x140749090
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = FUN_141b10ff0(this, newSize, sizeof(T));
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<BSNavmeshObstacleUndoData> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_140749090

// @f4 0x1407491c0
namespace f4m_1407491c0 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1407491c0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1407491c0(PointerArray_1407491c0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1407491c0

// @f4 0x140749500
namespace f4m_140749500 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140749500(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140749500

// @f4 0x140749cb0
namespace f4m_140749cb0 {
// src: RTTI .?AVNavMesh@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class NavMesh {
public:
    virtual void FUN_140749cb0();  // vtable slot 74
    virtual bool FUN_140749de0();  // vtable slot 75
    virtual bool FUN_140749dd0();  // vtable slot 76
    virtual bool FUN_140749f70();  // vtable slot 77
};

// Does nothing in this class.
void NavMesh::FUN_140749cb0()
{
}
}   // namespace f4m_140749cb0

// @f4 0x140749cc0
namespace f4m_140749cc0 {
extern "C" void* FUN_140153690(void* self, int a);
extern "C" uint8_t FUN_140131f50(const uint8_t* p);
extern "C" void FUN_140153d20(void* self, uint32_t a);
extern "C" void* FUN_1424acdf0(void* self);
extern "C" void FUN_14073f110(void* self);
extern "C" void* FUN_1400fde70(void* self);
extern "C" void FUN_14074f7d0(void* self, uint32_t a);
extern "C" void* DAT_145aa4288;

struct Cls_140749cc0 {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint32_t unk14;
    uint8_t unk18[0x10];
};

extern "C" void FUN_140749cc0(Cls_140749cc0* self, uint8_t flag)
{
    uint32_t bit = (self->flags >> 5) & 1;
    if (flag != (uint8_t)bit) {
        uint8_t sil = 1;
        void* file = FUN_140153690(self, 0);
        if (flag != 0) {
            if (file == nullptr || FUN_140131f50(static_cast<const uint8_t*>(file)) == 0) {
                sil = 0;
            }
        }
        FUN_140153d20(self, flag);
        void** vtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x29])(self, sil);
    }
    if (flag != 0) {
        void* p = FUN_1424acdf0(&self->unk18[0x10]);
        FUN_14073f110(p);
        uint32_t v = self->unk14;
        void* q = FUN_1400fde70(DAT_145aa4288);
        FUN_14074f7d0(q, v);
    }
}
}   // namespace f4m_140749cc0

// @f4 0x140749d70
namespace f4m_140749d70 {
// The object that carries the behaviour.  src: reasoned name
struct Actor {
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Do(bool enable);  // slot 0x148
};

// The owner whose flags word lives at +0x10.  src: reasoned name
struct ActorOwner {
    char pad00[0x10];
    uint32_t flags;  // +0x10
};

// Sets the owner's active bit.  src: reasoned name
extern "C" void FUN_140153d90(ActorOwner* self, bool active);

// Returns the owner's actor, or NULL.  src: reasoned name
extern "C" Actor* FUN_14073dab0(ActorOwner* self);

// Applies the active state to the owner's actor.  src: reasoned name
void FUN_140749d70(ActorOwner* self, bool active)
{
    FUN_140153d90(self, active);

    uint32_t flags = self->flags;
    uint8_t high = (uint8_t)(flags >> 14);
    if ((high & 1) != 0)
        return;

    if (!active)
        return;

    if (FUN_14073dab0(self) != NULL)
        FUN_14073dab0(self)->Do(true);
}
}   // namespace f4m_140749d70

// @f4 0x140749dd0
namespace f4m_140749dd0 {
class NavMesh;

bool FUN_140749dd0(const NavMesh*)
{
    return false;
}
}   // namespace f4m_140749dd0

// @f4 0x140749de0
namespace f4m_140749de0 {
class NavMesh;

bool FUN_140749de0(const NavMesh*)
{
    return false;
}
}   // namespace f4m_140749de0

// @f4 0x140749ea0
namespace f4m_140749ea0 {
struct Context_140749ea0;

struct Info_140749ea0
{
    uint8_t unk00[0x14];         
    uint32_t unk14;              
};

struct Result_140749ea0
{
    uint32_t unk00;              
    uint32_t unk04;              
    uint32_t unk08;              
    uint32_t unk0c;              
    uint32_t unk10;              
};

struct Input_140749ea0
{
    uint8_t unk00[8];            
    uint32_t unk08;              
    uint32_t unk0c;              
};

extern Info_140749ea0* FUN_14073dab0(Context_140749ea0* context);
extern uint32_t FUN_1403ae7b0(Info_140749ea0* info);
extern uint32_t DAT_1436d6810;

void FUN_140749ea0(Context_140749ea0* context, Result_140749ea0* result, Input_140749ea0* input)
{
    if (!result)
        return;
    result->unk00 = 0;
    if (!input)
        return;

    Info_140749ea0* first = FUN_14073dab0(context);
    Info_140749ea0* second = FUN_14073dab0(context);
    uint32_t type = input->unk0c;
    uint32_t wanted = second->unk14;

    switch (type)
    {
    case 3:
    case 5:
        if (input->unk08 == FUN_1403ae7b0(first))
        {
            result->unk00 = DAT_1436d6810;
            result->unk0c = 6;
            result->unk10 = 0;
            result->unk08 = wanted;
            result->unk04 = 0;
        }
        break;
    case 6:
        if (input->unk08 == wanted)
        {
            result->unk00 = DAT_1436d6810;
            result->unk0c = 9;
            result->unk08 = FUN_14073dab0(context)->unk14;
            result->unk10 = 0;
            result->unk04 = 0;
        }
        break;
    }
}
}   // namespace f4m_140749ea0

// @f4 0x140749f70
namespace f4m_140749f70 {
class NavMesh;

bool FUN_140749f70(const NavMesh*)
{
    return false;
}
}   // namespace f4m_140749f70
