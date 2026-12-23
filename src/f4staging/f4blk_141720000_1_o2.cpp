// src/f4staging/f4blk_141720000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1417210c0
namespace f4m_1417210c0 {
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
struct hkRefPtr_1417210c0 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_1417210c0& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// An object with a table of reference-counted Havok objects at +0x10.  src: reasoned
struct HavokReferenceSlots_1417210c0 {
    uint8_t unk00[0x10];
    hkRefPtr_1417210c0 slots[1];
};

// src: reasoned name (stores a reference to object in slot index)
void SetHavokReferenceSlot_1417210c0(HavokReferenceSlots_1417210c0* owner, hkReferencedObject& object, int index)
{
    object.addReference();
    hkRefPtr_1417210c0& slot = owner->slots[index];
    if (slot.object)
        slot.object->removeReference();
    slot.object = &object;
}
}   // namespace f4m_1417210c0

// @f4 0x141721160
namespace f4m_141721160 {
unsigned __int64 FUN_141721160(const unsigned __int64* values, int index)
{
    return values[static_cast<__int64>(index) + 2];
}
}   // namespace f4m_141721160

// @f4 0x141721170
namespace f4m_141721170 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141721170(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141721170

// @f4 0x1417211c0
namespace f4m_1417211c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// TLS slot holding the thread's memory router.
extern unsigned long DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    hkMemoryAllocator& heap() { return *m_heap; }
};

class hknpCharacterState;

class hknpCharacterStateManager {
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
    uint32_t unk0C;
    hknpCharacterState* m_states[11];

    virtual ~hknpCharacterStateManager();
    void* FUN_1417211c0(unsigned int flags);
};

// Scalar deleting destructor: runs the destructor, then returns the block to the thread's heap.
void* hknpCharacterStateManager::FUN_1417211c0(unsigned int flags)
{
    this->hknpCharacterStateManager::~hknpCharacterStateManager();
    if (flags & 1) {
        int size = sizeof(hknpCharacterStateManager);
        if (m_memSizeAndFlags != static_cast<uint16_t>(0xffff))
            size = m_memSizeAndFlags;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->heap().blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_1417211c0

// @f4 0x141721220
namespace f4m_141721220 {
extern int DAT_145b067f0;
extern void* DAT_145b067e8;

void FUN_141721220(void* apArg1, int apArg2)
{
    DAT_145b067e8 = apArg1;
    DAT_145b067f0 = apArg2;
}
}   // namespace f4m_141721220

// @f4 0x141721240
namespace f4m_141721240 {
extern "C" unsigned __int64 DAT_145b067e8;
extern "C" unsigned DAT_145b067f0;

namespace BSAnimationGraphVariableCacheNS
{
    void KillSDM() // src: PC_PDB_2019 0x141721240
    {
        DAT_145b067e8 = 0;
        DAT_145b067f0 = 0;
    }
}
}   // namespace f4m_141721240

// @f4 0x141721260
namespace f4m_141721260 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    void* m30; // +0x30
    void* m38; // +0x38
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);

void* FUN_141721260(Object* apArg1, void* apArg2, int apArg3)
{
    StackObj20 tmp;
    FUN_141b10fd0(apArg1);
    FUN_141b10d00(&apArg1->m10);
    tmp.m0 = DAT_142c4a948;
    tmp.m8 = apArg1;
    FUN_141b10d50(&apArg1->m10, &tmp, apArg3, 0x10);
    FUN_141b10fd0(&apArg1->m18);
    FUN_141b10d00(&apArg1->m28);
    apArg1->m30 = apArg2;
    apArg1->m38 = 0;
    return apArg1;
}
}   // namespace f4m_141721260

// @f4 0x1417212f0
namespace f4m_1417212f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct BSAnimationGraphVariableCache;
struct Object2_1417212f0;

struct BSAnimationGraphVariableCache
{
    ~BSAnimationGraphVariableCache();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
    uint8_t pad2c[0xc];
    Object2_1417212f0* m38; // +0x38
};

struct Object2_1417212f0
{
    virtual void* vf0(int);
    int m8; // +0x8
};


void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);
void* FUN_141b41e60(void*);

// src: PC_PDB_2019 0x1417212f0
BSAnimationGraphVariableCache::~BSAnimationGraphVariableCache()
{
    void* value8 = this->m0;
    if (this->m0 != 0)
    {
        void* value6 = this->m0;
        if (this->m10 != 0)
        {
            void* value = this->m0;
            int value2 = this->m10;
            void* cur = value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                FUN_141b41e60(cur);
                cur = (uint8_t*)cur + 0x10;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(this);
        this->m10 = 0;
        value8 = value6;
    }
    if (this->m38 != 0)
    {
        Object2_1417212f0* value9 = this->m38;
        this->m38 = 0;
        if (_InterlockedDecrement((long*)&value9->m8) == 0)
        {
            value9->vf0(1);
        }
    }
    if (this->m38 != 0)
    {
        Object2_1417212f0* value11 = this->m38;
        if (_InterlockedDecrement((long*)&this->m38->m8) == 0)
        {
            value11->vf0(1);
        }
    }
    if (this->m18 != 0)
    {
        FUN_141b111f0(&this->m18);
        this->m28 = 0;
    }
    FUN_141b10fc0(&this->m28);
    FUN_141b11250(&this->m18);
    void* value23 = this->m0;
    if (this->m0 != 0)
    {
        void* value21 = this->m0;
        if (this->m10 != 0)
        {
            void* value16 = this->m0;
            int value17 = this->m10;
            void* cur3 = value16;
            unsigned __int64 cur4 = (unsigned int)value17;
            do
            {
                FUN_141b41e60(cur3);
                cur3 = (uint8_t*)cur3 + 0x10;
                cur4 = cur4 - 1;
            } while ((cur4) != 0);
            value21 = cur3;
        }
        FUN_141b111f0(this);
        this->m10 = 0;
        value23 = value21;
    }
    FUN_141b10fc0(&this->m10);
    FUN_141b11250(this);
}
}   // namespace f4m_1417212f0

// @f4 0x1417216f0
namespace f4m_1417216f0 {
extern void FUN_141721eb0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1417216f0(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  FUN_141721eb0((uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument1), (uint64_t)(argument1 + 0x38), (uint64_t)(*(uint64_t *)(argument1 + 0x30)));
  return;
}
}   // namespace f4m_1417216f0

// @f4 0x141721720
namespace f4m_141721720 {
extern void FUN_141721b10(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141721720(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  FUN_141721b10((uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument1), (uint64_t)(argument1 + 0x38), (uint64_t)(*(uint64_t *)(argument1 + 0x30)));
  return;
}
}   // namespace f4m_141721720

// @f4 0x141721750
namespace f4m_141721750 {
extern void FUN_141721ce0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141721750(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  FUN_141721ce0((uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument1), (uint64_t)(argument1 + 0x38), (uint64_t)(*(uint64_t *)(argument1 + 0x30)));
  return;
}
}   // namespace f4m_141721750

// @f4 0x141721780
namespace f4m_141721780 {
// src: PC_PDB_2019 0x141721780

// One cached animation graph variable and its current value.
class BSAnimationGraphVariable
{
public:
    int m_value; // 0x00
};

class BSAnimationGraphVariableCache
{
public:
    bool GetGraphVariable(unsigned int index, bool& out) const;

private:
    unsigned char unknown_00[0x18];          // 0x00: cache state
    BSAnimationGraphVariable** m_pVariables; // 0x18
};

// Reads the variable at an index; false when the cache has no entry there.
bool BSAnimationGraphVariableCache::GetGraphVariable(unsigned int index, bool& out) const
{
    BSAnimationGraphVariable* pVariable = m_pVariables[index];
    if (pVariable)
    {
        out = pVariable->m_value != 0;
        return true;
    }
    return false;
}
}   // namespace f4m_141721780

// @f4 0x1417217b0
namespace f4m_1417217b0 {
struct hkbVariableValue
{
    int m_value;
};

struct VariableArray
{
    hkbVariableValue** m_data;
    int m_size;
    int m_capacityAndFlags;
};

class BSAnimationGraphVariableCache
{
public:
    bool GetGraphVariable(unsigned int aGraphVarId, float& arOut);

private:
    __int64 m_gap0;
    __int64 m_gap8;
    __int64 m_gap16;
    VariableArray VariableQuickLookupA;
};

// src: PC_PDB_2019 0x1417217b0
bool BSAnimationGraphVariableCache::GetGraphVariable(unsigned int aGraphVarId, float& arOut)
{
    hkbVariableValue* value = VariableQuickLookupA.m_data[aGraphVarId];
    if (value)
    {
        arOut = *reinterpret_cast<float*>(&value->m_value);
        return true;
    }
    return false;
}
}   // namespace f4m_1417217b0

// @f4 0x1417217d0
namespace f4m_1417217d0 {
struct BSAnimationGraphVariableCache;

struct BSAnimationGraphVariableCache
{
    bool GetGraphVariable(uint32_t, uint32_t*);

    uint8_t unknown000[0x18];
    uint32_t** unknown018;
};

// src: PDB 1.10.155 (function name, parameter names, class names)
bool BSAnimationGraphVariableCache::GetGraphVariable(uint32_t graphVarId, uint32_t* out)
{
    uint32_t* object;

    object = this->unknown018[graphVarId];
    if (object != NULL)
    {
        *out = *object;
        return true;
    }
    return false;
}
}   // namespace f4m_1417217d0

// @f4 0x1417217f0
namespace f4m_1417217f0 {
extern void* DAT_145b02e50;

void* FUN_1416269a0(void* arg);
void* FUN_14161be00(void* object, void* target);

struct MatchResult_1417217f0
{
    void* value;
};

void* FUN_1417217f0(void* target, void* object)
{
    MatchResult_1417217f0* result = (MatchResult_1417217f0*)FUN_1416269a0(object);
    if (result->value == DAT_145b02e50)
        return FUN_14161be00(object, target);
    return 0;
}
}   // namespace f4m_1417217f0

// @f4 0x141721850
namespace f4m_141721850 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_141721850(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_141721850

// @f4 0x1417218e0
namespace f4m_1417218e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1417218e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1417218e0

// @f4 0x141721930
namespace f4m_141721930 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
// <lambda_4fdb9952d3dc7bf7dbe0d94d1ae437a8>::<helper_func_cdecl> in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): <lambda_4fdb9952d3dc7bf7dbe0d94d1ae437a8>::<helper_func_cdecl>)
bool FUN_141721930(ManagedObject* const& object)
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
}   // namespace f4m_141721930

// @f4 0x141721990
namespace f4m_141721990 {
extern uint8_t DAT_142c496c8;
extern uint8_t DAT_142c4a948;
uint32_t FUN_141b10d80(uint8_t *, uint8_t *, uint32_t, uint32_t);
uint8_t FUN_141b41d70(uint8_t *, uint8_t *);

uint32_t FUN_141721990(uint8_t *self,uint8_t *a1, uint8_t *a2)
{
    uint32_t v1;
    uint8_t *this_00;
    struct { uint8_t **f0; uint8_t *f1; } m_s18;

    m_s18.f0 = (uint8_t **)(&DAT_142c4a948);
    m_s18.f1 = self;
    v1 = FUN_141b10d80((uint8_t *)(self + 0x10),(uint8_t *)&m_s18.f0, *(uint32_t *)(self + 8),0x10);
    m_s18.f0 = (uint8_t **)(&DAT_142c496c8);
    if ((v1 != 0xffffffff) && (this_00 = (uint8_t *)((uint64_t)v1 * 0x10 + *(int64_t *)self), this_00 != (uint8_t *)0x0)) {
        FUN_141b41d70(this_00,a1);
        *(uint8_t **)(this_00 + 8) = a2;
    }
    return v1;
}
}   // namespace f4m_141721990

// @f4 0x141721a30
namespace f4m_141721a30 {
struct Object_141721a30
{
    void* data;
    void* unk08;
};

void FUN_141b41d70(void* destination, const Object_141721a30* source);

struct Slot_141721a30
{
    void* unk00;
    void* unk08;
};

struct Owner_141721a30
{
    Slot_141721a30* slots;
};

void FUN_141721a30(Owner_141721a30* owner, uint32_t index, uint32_t count, const Object_141721a30* source, void* value)
{
    Slot_141721a30* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
        {
            FUN_141b41d70(slot, source);
            slot->unk08 = value;
        }
        ++slot;
    }
}
}   // namespace f4m_141721a30

// @f4 0x141721aa0
namespace f4m_141721aa0 {
struct hkbVariableValue;

struct AnimVariableCacheInfo {
    BSFixedString VariableName;   // src: PDB 1.10.155
    hkbVariableValue* pVariable;  // src: PDB 1.10.155
};

template <class T, class Alloc>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    const T& operator[](unsigned int index) const {
        return ((const T*)data)[index];
    }
};

unsigned int FUN_141721aa0(
    const BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator>& arArray,
    const char* const& arValue,
    unsigned int aiStartIndex,
    bool (&arFunctor)(const AnimVariableCacheInfo&, const char*))
{
    unsigned int iSize = arArray.size;
    unsigned int found = 0xFFFFFFFF;
    for (unsigned int i = aiStartIndex; i < iSize; ++i)
    {
        if (found != 0xFFFFFFFF)
            break;
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_141721aa0
