// src/f4staging/f4blk_1400d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1400d50c0
namespace f4m_1400d50c0 {
// A 128-bit key: the primary field at 8 and the secondary at 0.
struct CompareKey
{
    uint64_t field0;
    uint64_t field8;
};

// Unsigned lexicographic comparison of two keys, primary field first.
inline bool IsGreater(const CompareKey* a, const CompareKey* b)
{
    return a->field8 == b->field8 ? a->field0 > b->field0 : a->field8 > b->field8;
}

// Stateless comparator object.
struct KeyComparator
{
    int FUN_1400d50c0(const CompareKey* a, const CompareKey* b);
};

// src: reasoned name; three-way comparison built from the greater-than test.
int KeyComparator::FUN_1400d50c0(const CompareKey* a, const CompareKey* b)
{
    int result = 0;
    if (IsGreater(a, b))
        return 1;
    if (IsGreater(b, a))
        result = -1;
    return result;
}
}   // namespace f4m_1400d50c0

// @f4 0x1400d5160
namespace f4m_1400d5160 {
// src: reasoned name (from the "BaseName" key). Answers a "BaseName" lookup with the string's text when it is not
// empty; any other key, or an empty string, gives null.

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* lhs, const char* rhs);

extern const char DAT_142c4bb83[];   // ""

// src: reasoned name (BSStringT-style string: data pointer, 16-bit length with 0xffff = not cached)
struct BaseNameString1400d5160
{
    uint32_t length() const { return size == 0xffff ? (uint32_t)strlen(data) : size; }
    const char* c_str() const { return data ? data : DAT_142c4bb83; }

    const char* GetBaseName(const char* key) const;

    char* data;       // 00
    uint16_t size;    // 08
};

const char* BaseNameString1400d5160::GetBaseName(const char* key) const
{
    if (key && length() && !_stricmp(key, "BaseName"))
        return c_str();
    return 0;
}
}   // namespace f4m_1400d5160

// @f4 0x1400d51d0
namespace f4m_1400d51d0 {
extern "C" void FUN_1400c21f0(void* a, void* b);
int FUN_1400d51d0(void** self, void* p) { FUN_1400c21f0(p, *self); return 1; }
}   // namespace f4m_1400d51d0

// @f4 0x1400d5370
namespace f4m_1400d5370 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400d29f0(void* object);

void* FUN_1400d5370(void* object, unsigned int flags)
{
    FUN_1400d29f0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5370

// @f4 0x1400d53d0
namespace f4m_1400d53d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    void* m108; // +0x108
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, Object*, int);
void FUN_141b0f450(void*, void*);

Object* FUN_1400d53d0(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m108 != 0)
    {
        apArg1->m108 = 0;
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d53d0

// @f4 0x1400d5430
namespace f4m_1400d5430 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400d5430(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400d5430

// @f4 0x1400d5480
namespace f4m_1400d5480 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400d5480(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400d5480

// @f4 0x1400d54d0
namespace f4m_1400d54d0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSMaterialType*, BSTSmallArray<BSMagicShaderParticles*,5>*>: one slot of the hash table.
struct BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry {
    void* key;
    void* value;
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* FUN_1400d54d0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry::FUN_1400d54d0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1400d54d0

// @f4 0x1400d5520
namespace f4m_1400d5520 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1400d5520(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d5520

// @f4 0x1400d5580
namespace f4m_1400d5580 {
class ContainedObjectHolder {
public:
    uint32_t stateFlags;   // +0x00, bit 0x80000000 = object is inline
    void*    object;       // +0x08
    uint8_t  unknown_10[0x20];
    BSTArrayBase array;    // +0x30

    ContainedObjectHolder* FUN_1400d5580(unsigned int a2);
};

extern int  DAT_1438cce00;
extern char DAT_1438cc980;

extern void FUN_141b11be0(ContainedObjectHolder* holder);
extern void FUN_141b10fc0(BSTArrayBase* array);
extern void FUN_141b0f450(char* registry, int* state);
extern void FUN_141b0f2e0(char* registry, ContainedObjectHolder* holder, void* arg3);

ContainedObjectHolder* ContainedObjectHolder::FUN_1400d5580(unsigned int a2)
{
    void* obj;
    if ((stateFlags & 0x80000000u) != 0) {
        obj = &object;
    } else {
        obj = object;
    }
    if (obj != nullptr) {
        FUN_141b11be0(this);
        array.size = 0;
    }
    FUN_141b10fc0(&array);
    if ((a2 & 1u) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, nullptr);
    }
    return this;
}
}   // namespace f4m_1400d5580

// @f4 0x1400d5600
namespace f4m_1400d5600 {
struct MemoryManager;

struct SmallArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapData;
        uint64_t inlineData[2];
    };

    const void* Data() const
    {
        return (capacityAndFlags & 0x80000000u) ? inlineData : heapData;
    }
};

struct ArraySize
{
    uint32_t count;
};

struct SmallArray
{
    SmallArrayStorage storage;
    ArraySize size;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b11be0(SmallArrayStorage* storage);
void FUN_141b10fc0(ArraySize* size);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

SmallArray* FUN_1400d5600(SmallArray* array, uint32_t flags)
{
    if (array->storage.Data())
    {
        FUN_141b11be0(&array->storage);
        array->size.count = 0;
    }
    FUN_141b10fc0(&array->size);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, array, false);
    }
    return array;
}
}   // namespace f4m_1400d5600

// @f4 0x1400d5680
namespace f4m_1400d5680 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b41e60(void* object);

void* FUN_1400d5680(void* object, unsigned int flags)
{
    FUN_141b41e60(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5680

// @f4 0x1400d56e0
namespace f4m_1400d56e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_14016adf0(void* object);

void* FUN_1400d56e0(void* object, unsigned int flags)
{
    FUN_14016adf0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d56e0

// @f4 0x1400d5740
namespace f4m_1400d5740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1400d5740(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d5740

// @f4 0x1400d5790
namespace f4m_1400d5790 {
// FUN_1400d5790: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class PooledObject
{
public:
    virtual PooledObject* FUN_1400d5790(unsigned int a_flags);

    void FUN_1401cc5b0();
};

PooledObject* PooledObject::FUN_1400d5790(unsigned int a_flags)
{
    FUN_1401cc5b0();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1400d5790

// @f4 0x1400d57f0
namespace f4m_1400d57f0 {
struct Object_1400d57f0
{
    void* vtable;
    uint8_t unk08[0x10];
    void* member;
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b41e60(void** member);
void FUN_1400aae20(Object_1400d57f0* object);
void FUN_141b0f450(void*,int*);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Scalar deleting destructor: tears the object down and frees it when bit 0 of the flags is set.
Object_1400d57f0* FUN_1400d57f0(Object_1400d57f0* object, unsigned int deleteFlags)
{
    FUN_141b41e60(&object->member);
    FUN_1400aae20(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, (int*)&DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d57f0

// @f4 0x1400d5860
namespace f4m_1400d5860 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1400d5860(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bdf0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400d5860

// @f4 0x1400d58b0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d58b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d58b0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d58b0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5900
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5900 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d5900(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5900
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5950
namespace f4m_1400d5950 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c53530[];
extern unsigned char DAT_1438cc980[];
void* FUN_1400aa700(void*);
void* FUN_1400ba980(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1400d5950(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c53530;
    FUN_1400ba980(&apArg1->m20, apArg2);
    FUN_1400aa700(&apArg1->m20);
    apArg1->m0 = DAT_142c4bdf0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d5950

// @f4 0x1400d59e0
namespace f4m_1400d59e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c53550[];
extern unsigned char DAT_1438cc980[];
void* FUN_1400aa700(void*);
void* FUN_1400ba980(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1400d59e0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c53550;
    FUN_1400ba980(&apArg1->m18, apArg2);
    FUN_1400aa700(&apArg1->m18);
    apArg1->m0 = DAT_142c4bdf0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d59e0

// @f4 0x1400d5a70
namespace f4m_1400d5a70 {
class ExtraAliasInstanceArray {
public:
    void* FUN_1400d5a70(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400bf0a0(void* object);

void* ExtraAliasInstanceArray::FUN_1400d5a70(unsigned int flags)
{
    FUN_1400bf0a0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5a70

// @f4 0x1400d5ad0
namespace f4m_1400d5ad0 {
class ExtraAnimGraphManager {
public:
    void* FUN_1400d5ad0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400b71e0(void* object);

void* ExtraAnimGraphManager::FUN_1400d5ad0(unsigned int flags)
{
    FUN_1400b71e0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5ad0

// @f4 0x1400d5b30
namespace f4m_1400d5b30 {
class ExtraAnimGraphPreload {
public:
    void* FUN_1400d5b30(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400c8590(void* object);

void* ExtraAnimGraphPreload::FUN_1400d5b30(unsigned int flags)
{
    FUN_1400c8590(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5b30

// @f4 0x1400d5b90
namespace f4m_1400d5b90 {
class ExtraAnimationSequencer {
public:
    void* FUN_1400d5b90(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400c07f0(void* object);

void* ExtraAnimationSequencer::FUN_1400d5b90(unsigned int flags)
{
    FUN_1400c07f0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5b90

// @f4 0x1400d5bf0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5bf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d5bf0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5bf0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5c40
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5c40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d5c40(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5c40
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5c90
namespace f4m_1400d5c90 {
class ExtraBiped {
public:
    void* FUN_1400d5c90(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400b7b50(void* object);

void* ExtraBiped::FUN_1400d5c90(unsigned int flags)
{
    FUN_1400b7b50(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5c90

// @f4 0x1400d5cf0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5cf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d5cf0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5cf0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5d40
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5d40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d5d40(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5d40
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5d90
namespace f4m_1400d5d90 {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* manager, int* state);

// The BSExtraData vtable restored by the destructor.  src: RTTI
extern "C" char DAT_142c4bdf0[];

// The array helpers the destructor calls.  src: reasoned name
extern "C" void FUN_141b10fc0(void* pArray);
extern "C" void FUN_141b11250(void* pArray);

// A reference-counted object with its count at +0x30.  src: reasoned name
struct GrassRef
{
    virtual void DeleteThis(uint32_t uiFlags);
    uint8_t m_auGap08[0x28];
    volatile long m_iRefCount;   // +0x30
};

// ExtraCellGrassData: a grass reference plus a pointer array.  src: RTTI
struct ExtraCellGrassData
{
    void*                 m_pVtable;     // +0x00
    uint8_t               m_auGap08[0x10];
    BSTArrayHeapAllocator m_allocator;   // +0x18
    uint32_t              m_uiSize;      // +0x28
    uint32_t              m_uiPad2c;
    GrassRef*             m_pGrass;      // +0x30
};

// src: reasoned name — destroys the grass data and frees it when requested.
void* FUN_1400d5d90(ExtraCellGrassData* self, unsigned int flags)
{
    GrassRef* pGrass = self->m_pGrass;
    if (pGrass != NULL)
    {
        long count = _InterlockedDecrement(&pGrass->m_iRefCount);
        if (count == 0)
            pGrass->DeleteThis(1);
    }

    if (self->m_allocator.data != NULL)
    {
        self->m_allocator.Deallocate();
        self->m_uiSize = 0;
    }

    FUN_141b10fc0(&self->m_uiSize);
    FUN_141b11250(&self->m_allocator);

    *(void**)self = DAT_142c4bdf0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(self, false);
    }

    return self;
}
}   // namespace f4m_1400d5d90

// @f4 0x1400d5e40
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5e40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d5e40(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5e40
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5e90
namespace f4m_1400d5e90 {
class ExtraDecalGroup {
public:
    void* FUN_1400d5e90(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400c3b10(void* object);

void* ExtraDecalGroup::FUN_1400d5e90(unsigned int flags)
{
    FUN_1400c3b10(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5e90

// @f4 0x1400d5ef0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5ef0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d5ef0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5ef0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5f40
namespace f4m_1400d5f40 {
class ExtraDismemberedLimbs {
public:
    void* FUN_1400d5f40(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400b7350(void* object);

void* ExtraDismemberedLimbs::FUN_1400d5f40(unsigned int flags)
{
    FUN_1400b7350(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5f40

// @f4 0x1400d5fa0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5fa0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* FUN_1400d5fa0(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5fa0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5ff0
namespace f4m_1400d5ff0 {
class ExtraDroppedItemList {
public:
    void* FUN_1400d5ff0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400bc9f0(void* object);

void* ExtraDroppedItemList::FUN_1400d5ff0(unsigned int flags)
{
    FUN_1400bc9f0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5ff0
