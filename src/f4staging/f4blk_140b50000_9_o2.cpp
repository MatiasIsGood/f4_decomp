// src/f4staging/f4blk_140b50000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"

// @f4 0x140b59060
namespace f4m_140b59060 {
// FUN_140b59060: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140b59060 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140b59060(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140b59060* FUN_140b59060(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140b59060) < a_count ||
               (block = HeapAllocate_140b59060(a_count * sizeof(Item_140b59060))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140b59060*>(block);
}
}   // namespace f4m_140b59060

// @f4 0x140b597b0
namespace f4m_140b597b0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b597b0(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f1890(memory, first, second) : 0));
}
}   // namespace f4m_140b597b0

// @f4 0x140b59870
namespace f4m_140b59870 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b59870(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f1890(memory, first, second) : 0));
}
}   // namespace f4m_140b59870

// @f4 0x140b59930
namespace f4m_140b59930 {
// FUN_140b59930: builds a GFx shader target object (0xb0 bytes, game-shared heap with a
// one-time init guard on the DAT_1438cce00 state dword) for a named movie element, then
// delivers it through the caller's destination pointer: the previously held target is
// destroyed first (vtable slot 0 with flag 1), and the new pointer is stored. If the
// destination aliases the internal staging slot, the freshly built target is destroyed
// instead of stored.

class GfxTarget // stand-in for the 0xb0-byte GFx target object; slot 0 destroys it
{
public:
    virtual void vt00(unsigned int flags); // flags & 1 frees the object after cleanup
};

extern unsigned char DAT_1438cc980; // shared memory heap object
extern unsigned int DAT_1438cce00;  // heap init state (2 = ready)

void FUN_141b0f450(void* heap, unsigned int* state);
GfxTarget* FUN_141b0efd0(void* heap, unsigned int size, unsigned int align, unsigned int flags);
GfxTarget* FUN_1420f1890(GfxTarget* raw, void* a2, const char* a3);

void FUN_140b59930(GfxTarget** out, void* a2, const char* a3)
{
    GfxTarget* src;
    GfxTarget** staging = &src;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    GfxTarget* raw = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, 0);
    src = raw ? FUN_1420f1890(raw, a2, a3) : NULL;
    if (out != staging)
    {
        GfxTarget* old = *out;
        if (src != old)
        {
            if (old)
                old->vt00(1);
            *out = src;
        }
    }
    else if (src)
    {
        src->vt00(1);
    }
}
}   // namespace f4m_140b59930

// @f4 0x140b599f0
namespace f4m_140b599f0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b599f0(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f1890(memory, first, second) : 0));
}
}   // namespace f4m_140b599f0

// @f4 0x140b59b50
namespace f4m_140b59b50 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b59b50(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b59b50

// @f4 0x140b59b70
namespace f4m_140b59b70 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b59b70(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b59b70

// @f4 0x140b59b90
namespace f4m_140b59b90 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b59b90(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b59b90

// @f4 0x140b59cd0
namespace f4m_140b59cd0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b59cd0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b59cd0

// @f4 0x140b59cf0
namespace f4m_140b59cf0 {
namespace BSPlatform
{
    class BNetImage
    {
    public:
        char data[0x18];
    };
}

// Stand-ins for the out-of-line constructors (FUN_141b10fd0, FUN_141b10d00).
struct Alloc_FUN_141b10fd0 : BSTArrayHeapAllocator
{
    Alloc_FUN_141b10fd0();
};

struct ArrayBase_FUN_141b10d00 : BSTArrayBase
{
    ArrayBase_FUN_141b10d00();
    bool InitialReserve(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
};

bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

inline bool ArrayBase_FUN_141b10d00::InitialReserve(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize)
{
    return FUN_141b10d50(this, allocator, capacity, itemSize);
}

template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator> : public Alloc_FUN_141b10fd0, public ArrayBase_FUN_141b10d00
{
public:
    BSTArray(const BSTArray& aCopy);
    uint32_t Add(const BSPlatform::BNetImage& aItem);

    const BSPlatform::BNetImage* begin() const { return size == 0 ? 0 : (const BSPlatform::BNetImage*)data; }
    const BSPlatform::BNetImage* end() const { return size == 0 ? 0 : (const BSPlatform::BNetImage*)data + size; }
};

// src: PC_PDB_2019 0x140b59cf0
BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::BSTArray(const BSTArray& aCopy)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    InitialReserve(functor, aCopy.size, sizeof(BSPlatform::BNetImage));
    const BSPlatform::BNetImage* it = aCopy.begin();
    const BSPlatform::BNetImage* last = aCopy.end();
    for (; it != last; ++it)
        Add(*it);
}
}   // namespace f4m_140b59cf0

// @f4 0x140b59d90
namespace f4m_140b59d90 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b59d90(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b59d90

// @f4 0x140b59db0
namespace f4m_140b59db0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b59db0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b59db0

// @f4 0x140b59eb0
namespace f4m_140b59eb0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b5d190(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the CreationClubMenu creator with the UI, creating the UI on first use.  src: STRING "CreationClubMenu"
Registration* FUN_140b59eb0(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "CreationClubMenu", FUN_140b5d190, argument);
    return registration;
}
}   // namespace f4m_140b59eb0
