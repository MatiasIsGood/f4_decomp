// src/f4staging/f4blk_141880000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141884030
namespace f4m_141884030 {
class hkbNode
{
public:
    uint8_t pad00[0x30];
    uint64_t m_flags;
    uint8_t pad38[0xb];
    uint8_t m_type;
};

class hkbGenerator
{
public:
    uint8_t pad00[0x100];
};

class hkbBehaviorGraph : public hkbGenerator
{
};

struct BSTObjectArenaScrapAlloc;
template <class T> struct BSTScrapSet { struct Entry; };

template <class K, class V, class E, class A, int N, int M> class BSTBTreePolicy
{
public:
    uint64_t data[6];
};

template <class T, class A, int N> class BSTObjectArena
{
public:
    uint64_t data[8];
};

namespace BShkbUtils {
class GraphTraverser
{
public:
    BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> arena;
    BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> visited;
};
}

extern "C" void FUN_141705c30(BShkbUtils::GraphTraverser* traverser, int flags, hkbNode* root);
extern "C" hkbNode* FUN_141705d60(BShkbUtils::GraphTraverser* traverser);
extern "C" void FUN_1416351a0(BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>* policy);
extern "C" void FUN_141635740(BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32>* arena);

namespace AnimationSpeedInformationUtils {
void CleanUpSubgraphFromSpeedInformation(hkbBehaviorGraph& arSubGraphRoot);

// src: PC_PDB_2019 0x141884030
void CleanUpSubgraphFromSpeedInformation(hkbBehaviorGraph& arSubGraphRoot)
{
    BShkbUtils::GraphTraverser traverser;
    FUN_141705c30(&traverser, 4, (hkbNode*)&arSubGraphRoot);
    for (hkbNode* node = FUN_141705d60(&traverser); node; node = FUN_141705d60(&traverser))
    {
        if (node->m_type == 8)
            node->m_flags &= ~4ULL;
    }
    FUN_1416351a0(&traverser.visited);
    FUN_141635740(&traverser.arena);
}
}
}   // namespace f4m_141884030

// @f4 0x1418840b0
namespace f4m_1418840b0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1418840b0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1418840b0

// @f4 0x141884140
namespace f4m_141884140 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141884140 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141884140 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141884140* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry141884140* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141884140(void* context, Entry141884140** item)
{
    EntryManager141884140* manager = DAT_1438ccfd0;
    Entry141884140* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141884140

// @f4 0x141884190
namespace f4m_141884190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141884190(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141884190

// @f4 0x141884220
namespace f4m_141884220 {
bool FUN_1416ebd40(uint8_t *, uint8_t *, uint8_t *);
void FUN_141705fa0(uint8_t *, uint8_t *, uint8_t *);
bool FUN_14172aa00(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *);
uint64_t FUN_141b41d40(uint8_t *, char *);
void FUN_141b41e60(uint8_t *);

inline void decref_25(int * v1, uint64_t * home_8)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_8)(home_8,1);
    }
}

bool FUN_141884220(uint8_t *a1,uint8_t *a2, uint8_t *a3,uint8_t *a4, uint8_t *a5)
{
    int *v1;
    bool v2;
    uint8_t *v3;
    char *v4;
    uint64_t *home_8;
    uint64_t home_10;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } m_s138;

    m_s138.f1 = (char *)0x0;
    m_s138.f2 = 0;
    FUN_141705fa0 (*(uint8_t **)(a2 + 0x10),(uint8_t *)(a3 + 0x38),m_s138.f0);
    v4 = "";
    if (m_s138.f1 != (char *)0x0) {
        v4 = m_s138.f1;
    }
    home_8 = (uint64_t *)0x0;
    v3 = (uint8_t *)FUN_141b41d40((uint8_t *)(&home_10),v4);
    v2 = FUN_1416ebd40 (*(uint8_t **)(a1 + 8),v3, (uint8_t *) &home_8);
    FUN_141b41e60((uint8_t *)(&home_10));
    if (v2) {
        *(uint64_t *)(a3 + 0x30) = *(uint64_t *)(a3 + 0x30) | 4;
    }
    v2 = FUN_14172aa00(a1,a2,a3,a4,a5);
    if (home_8 != (uint64_t *)0x0) {
        v1 = (int *)(home_8 + 1);
        decref_25(v1, home_8);
    }
    return v2;
}
}   // namespace f4m_141884220

// @f4 0x141884310
namespace f4m_141884310 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVSearchAllStateMachineChildrenFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class SearchAllStateMachineChildrenFunctor : public BShkbUtils::GraphInspectionFunctor {
    public:
        virtual ~SearchAllStateMachineChildrenFunctor() {}
    };
}

// src: RTTI (.?AVStateMachineSpeedInformationInitializationFunctor@?A0xbf325e0c@@; in an anonymous namespace in the original)
class StateMachineSpeedInformationInitializationFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
public:
    virtual ~StateMachineSpeedInformationInitializationFunctor() {}
};

// src: RTTI (slot 0 of StateMachineSpeedInformationInitializationFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StateMachineSpeedInformationInitializationFunctor* object, unsigned int flags)
{
    object->StateMachineSpeedInformationInitializationFunctor::~StateMachineSpeedInformationInitializationFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141884310

// @f4 0x141884360
namespace f4m_141884360 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_141884360(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_141884360

// @f4 0x141884380
namespace f4m_141884380 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141884380 {
    hkRefPtr_141884380(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: stores it, then takes a reference)
hkRefPtr_141884380::hkRefPtr_141884380(hkReferencedObject* pointer) : object(pointer)
{
    if (pointer)
        pointer->addReference();
}
}   // namespace f4m_141884380

// @f4 0x1418843d0
namespace f4m_1418843d0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1418843d0 {
    hkRefPtr_1418843d0(const hkRefPtr_1418843d0& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: copies the pointer, then takes a reference)
hkRefPtr_1418843d0::hkRefPtr_1418843d0(const hkRefPtr_1418843d0& other) : object(other.object)
{
    if (other.object)
        other.object->addReference();
}
}   // namespace f4m_1418843d0

// @f4 0x141884410
namespace f4m_141884410 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141884410 {
    hkRefPtr_141884410(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: stores it, then takes a reference)
hkRefPtr_141884410::hkRefPtr_141884410(hkReferencedObject* pointer) : object(pointer)
{
    if (pointer)
        pointer->addReference();
}
}   // namespace f4m_141884410

// @f4 0x141884710
namespace f4m_141884710 {
// src: reasoned layout from this function
struct Object_141884710 {
    char unk00[0x28];
    float scale;      // 28
    float offset;     // 2c
    char data[8];     // 30
};

void* FUN_141884bc0(void* source, void* data);

// src: reasoned; resets scale to -1 and offset to 0, then fills the +0x30 data from the source. Name unknown.
void* FUN_141884710(Object_141884710* object, void* source)
{
    object->scale = -1.0f;
    object->offset = 0.0f;
    return FUN_141884bc0(source, object->data);
}
}   // namespace f4m_141884710

// @f4 0x141884770
namespace f4m_141884770 {
struct Self141884770 {
    void* f000; void* f008; void* f010; void* f018; void* f020;
    float value;
};

// src: reasoned - float accessor at offset 0x28
float FUN_141884770(Self141884770* self)
{
    return self->value;
}
}   // namespace f4m_141884770

// @f4 0x141884950
namespace f4m_141884950 {
// Havok types (not in shared headers - Q5 flagged, accepted)

// hkArrayBase<T>: m_data (ptr, 0), m_size (int32, 8), m_capacityAndFlags (int32, 0xC)
template<typename T>
struct hkArrayBase
{
    T*            m_data;
    int32_t       m_size;
    int32_t       m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

template<typename T, typename Alloc>
struct hkArray : hkArrayBase<T>
{
};

// hkResult enum for _reserve
struct hkResult
{
    int32_t m_enum;
};

// hkRefPtr<T> - just a raw pointer (offset 0: m_pntr)
template<typename T>
struct hkRefPtr
{
    T* m_pntr;
};

// hkpConstraintData - base of constraint data hierarchy
// vtable at offset 0, getType at vtable slot 4 (offset 0x20)
// Slots: 0=__first_virtual_table_function__, 1=~hkBaseObject, 2=getClassType, 3=~hkReferencedObject, 4=getType
struct hkpConstraintData
{
    void* __vftable;
    int16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
    // ... derived fields extend beyond here ...
    virtual void __first_virtual_table_function__() {}
    virtual ~hkpConstraintData() {}
    virtual void* getClassType() const { return nullptr; }
    virtual void __destructor_3__() {}
    virtual int getType() const = 0;
};

// hknpConstraint (PDB layout, size 56)
struct hknpConstraint
{
    char        pad0[8];       // m_bodyIdA + m_bodyIdB
    hkRefPtr<hkpConstraintData> m_data;  // offset 8
    // ... rest not needed for this function ...
};

// hknpArrayAction (base of hknpEaseConstraintsAction)
struct hknpArrayAction
{
    char pad0[40];  // base class fields up to offset 40
};

// hknpEaseConstraintsAction (PDB layout, size 80)
struct hknpEaseConstraintsAction : hknpArrayAction
{
    float  m_duration;         // offset 40
    float  m_timePassed;       // offset 44
    char   pad48[32];          // m_constraintIds + m_originalLimits

    static void _saveLimits(hkArray<float, hkContainerHeapAllocator>& dst, hknpConstraint const& constraint);
};

// hkArrayUtil::_reserve
extern "C" void FUN_1414d7140(
    hkResult* result,
    const void* allocator,
    hkArray<float, hkContainerHeapAllocator>* array,
    int newSize,
    int elementSize);

extern unsigned char DAT_14382a4d0[];

// src: PC_PDB_2019 0x141884950
void hknpEaseConstraintsAction::_saveLimits(
    hkArray<float, hkContainerHeapAllocator>& dst,
    hknpConstraint const& constraint)
{
    hkpConstraintData* m_pntr = constraint.m_data.m_pntr;
    int type = m_pntr->getType();

    if (type != 2)
    {
        if (type == 7)
        {
            __int64 m_size = dst.m_size;
            int needed = (int)m_size + 5;
            int capacity = dst.m_capacityAndFlags & 0x3FFFFFFF;
            if (capacity < needed)
            {
                int doubled = capacity * 2;
                if (needed < doubled)
                    needed = doubled;
                hkResult result;
                FUN_1414d7140(
                    &result,
                    DAT_14382a4d0,
                    &dst,
                    needed,
                    4);
            }
            dst.m_size += 5;
            float* m_data = dst.m_data;
            m_data[m_size] = *(float*)((uint8_t*)m_pntr + 0x15C);
            m_data[m_size + 1] = *(float*)((uint8_t*)m_pntr + 0x17C);
            m_data[m_size + 2] = *(float*)((uint8_t*)m_pntr + 0x178);
            m_data[m_size + 3] = *(float*)((uint8_t*)m_pntr + 0x13C);
            m_data[m_size + 4] = *(float*)((uint8_t*)m_pntr + 0x138);
        }
    }
    else
    {
        __int64 m_size = dst.m_size;
        int needed = (int)m_size + 2;
        int capacity = dst.m_capacityAndFlags & 0x3FFFFFFF;
        if (capacity < needed)
        {
            int doubled = capacity * 2;
            if (needed < doubled)
                needed = doubled;
            hkResult result;
            FUN_1414d7140(
                &result,
                DAT_14382a4d0,
                &dst,
                needed,
                4);
        }
        dst.m_size += 2;
        float* m_data = dst.m_data;
        m_data[m_size] = *(float*)((uint8_t*)m_pntr + 0x100);
        m_data[m_size + 1] = *(float*)((uint8_t*)m_pntr + 0xFC);
    }
}
}   // namespace f4m_141884950

// @f4 0x141884cc0
namespace f4m_141884cc0 {
struct Object
{
    uint8_t pad0[0xfc];
    float mfc;
    float m100;
    uint8_t pad104[0x34];
    float m138;
    float m13c;
    uint8_t pad140[0x1c];
    float m15c;
    uint8_t pad160[0x18];
    float m178;
    float m17c;
};

struct Object2
{
    void* m0;
    Object* m8;
};

struct Object3
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

struct AssertBuf
{
    uint8_t m0[0x20];
    uint8_t m20[0x200];
};

int FUN_1416de030(int, const char*, const char*, int);
void* FUN_1416de070(void*, void*, int);
void FUN_1416de130(void*);
void* FUN_14174d030(void*, const char*);

int FUN_141884cc0(Object2* apArg1, float* apArg2, float apArg3)
{
    Object* constraint = apArg1->m8;
    Object3* vtable = (Object3*)*(void**)constraint;
    int type = ((int (*)(Object*))*(void**)((uint8_t*)vtable + 0x20))(constraint);
    if (type != 2)
    {
        if (type != 7)
        {
            AssertBuf assertBuf;
            FUN_1416de070(&assertBuf.m0, &assertBuf.m20, 0x200);
            FUN_14174d030(&assertBuf.m0, "hknpEaseConstraintsAction does not handle this type of constraint.");
            int result = FUN_1416de030(0x2e7f44e3, (const char*)&assertBuf.m20, "Extensions\\Actions\\EaseConstraints\\hknpEaseConstraintsAction.cpp", 0x83);
            if (result == 0)
            {
            }
            else
            {
                __debugbreak();
            }
            FUN_1416de130(&assertBuf.m0);
            return 0;
        }
        float value = constraint->m15c;
        float target = apArg2[0];
        constraint->m15c = (target - value) * apArg3 + value;
        value = constraint->m17c;
        target = apArg2[1];
        constraint->m17c = (target - value) * apArg3 + value;
        value = constraint->m178;
        target = apArg2[2];
        constraint->m178 = (target - value) * apArg3 + value;
        value = constraint->m13c;
        target = apArg2[3];
        constraint->m13c = (target - value) * apArg3 + value;
        value = constraint->m138;
        target = apArg2[4];
        constraint->m138 = (target - value) * apArg3 + value;
        return 5;
    }
    float value = constraint->m100;
    float target = apArg2[0];
    constraint->m100 = (target - value) * apArg3 + value;
    value = constraint->mfc;
    target = apArg2[1];
    constraint->mfc = (target - value) * apArg3 + value;
    return 2;
}
}   // namespace f4m_141884cc0

// @f4 0x141884eb0
namespace f4m_141884eb0 {
class Object_141884eb0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141884eb0 DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];

struct IntBuffer_141884eb0 {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* data;
    uint32_t unk20;
    int32_t count;
};

void FUN_141884eb0(IntBuffer_141884eb0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk20 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Object_141884eb0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141884eb0

// @f4 0x141884f10
namespace f4m_141884f10 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    uint8_t pad28[0x8];
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];

void* FUN_141884f10(Object* apArg1)
{
    int value = apArg1->m4c;
    apArg1->m48 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m40, (value & 0x3fffffff) * 4);
    }
    apArg1->m40 = 0;
    apArg1->m4c = 0x80000000;
    int value2 = (&apArg1->m3c)[0];
    apArg1->m38 = 0;
    if (value2 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m30, (value2 & 0x3fffffff) * 4);
    }
    apArg1->m30 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    int value3 = apArg1->m24;
    apArg1->m20 = 0;
    if (value3 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m18, (value3 & 0x3fffffff) * 4);
    }
    apArg1->m18 = 0;
    (&apArg1->m24)[0] = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141884f10

// @f4 0x141884fe0
namespace f4m_141884fe0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141884fe0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141884fe0
