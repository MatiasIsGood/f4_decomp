// src/f4staging/f4blk_140090000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140098000
namespace f4m_140098000 {
struct TagEntry_140090600;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern uint32_t DAT_1438cce04;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* FUN_1400436a0(void* owner, char tag);
void FUN_140043ea0(void* owner, char tag);

// src: RTTI
class BSExtraData {
public:
    BSExtraData(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 0x08
    uint16_t flags;      // 0x10
    uint8_t type;        // 0x12
};

struct TargetHandle_140098000 {
    uint32_t value;
    TargetHandle_140098000(const TargetHandle_140098000& o) : value(o.value) {}
};

// src: RTTI
class ExtraForcedTarget : public BSExtraData {
public:
    ExtraForcedTarget(TargetHandle_140098000 h) : BSExtraData(0x9d), hTarget(h) {}
    virtual ~ExtraForcedTarget();
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*) {}

    TargetHandle_140098000 hTarget;     // 0x18  // src: PC_PDB_2019 ExtraForcedTarget
};
void FUN_140042fa0(void*,TagEntry_140090600*);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_140098000 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

// src: PC_PDB_2019 0x140098000
void FUN_140098000(void* owner, const TargetHandle_140098000& ahRef)
{
    AllocationContext_140098000 scope;
    scope.Enter(0x5e);
    if (ahRef.value == DAT_1438cce04) {
        FUN_140043ea0(owner, (char)0x9d);
    } else {
        ExtraForcedTarget* extra = (ExtraForcedTarget*)FUN_1400436a0(owner, (char)0x9d);
        if (!extra) {
            ExtraForcedTarget* created = new ExtraForcedTarget(ahRef);
            FUN_140042fa0(owner, (TagEntry_140090600*)created);
        } else {
            extra->hTarget = ahRef;
        }
    }
    scope.Leave();
}
}   // namespace f4m_140098000

// @f4 0x140098100
namespace f4m_140098100 {
extern "C" {
const uint8_t* FUN_1400436a0(void* owner, uint8_t type);
extern uint32_t DAT_1438cce04;
}

// src: reasoned name
uint32_t* CopyExtraDataValue9D(void* owner, uint32_t* result)
{
    const uint8_t* extra = FUN_1400436a0(owner, 0x9D);
    const uint32_t* value = extra
        ? reinterpret_cast<const uint32_t*>(extra + 0x18)
        : &DAT_1438cce04;
    *result = *value;
    return result;
}
}   // namespace f4m_140098100

// @f4 0x140098140
namespace f4m_140098140 {
// Under memory context 0x5E and the owner's lock: finds the owner's entry of
// kind 0x98, creating and adding a new one when it is missing, then passes
// the key and value on to that entry.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern uint32_t DAT_1436d12e8;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Lock_FUN_140098140 { uint32_t pad[2]; };
void FUN_141b109b0(Lock_FUN_140098140* lock);
void FUN_141b10c00(Lock_FUN_140098140* lock);

struct Owner_FUN_140098140
{
    void* vtbl;
    char list[0x18];
    Lock_FUN_140098140 lock;
};

struct ContextSave_FUN_140098140
{
    explicit ContextSave_FUN_140098140(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct LockGuard_FUN_140098140
{
    explicit LockGuard_FUN_140098140(Lock_FUN_140098140* l) : lock(l) { FUN_141b109b0(lock); }
    void Release() { if (lock) FUN_141b10c00(lock); }
    Lock_FUN_140098140* lock;
};

void* FUN_1400436a0(Owner_FUN_140098140* owner, uint8_t kind);
void* FUN_1400a8e10(void* memory, uint32_t id);
void FUN_140080410(void* list, void* entry);
void FUN_1400c1670(void* entry, void* key, void* value);

void FUN_140098140(Owner_FUN_140098140* owner, void** key, void* value)
{
    ContextSave_FUN_140098140 save(0x5e);
    LockGuard_FUN_140098140 guard(&owner->lock);
    void* entry = FUN_1400436a0(owner, 0x98);
    if (!entry)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false);
        if (memory)
            entry = FUN_1400a8e10(memory, DAT_1436d12e8);
        else
            entry = 0;
        FUN_140080410(owner->list, entry);
    }
    FUN_1400c1670(entry, *key, value);
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140098140

// @f4 0x140098260
namespace f4m_140098260 {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned) throw();
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(NULL), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;  // 0x08
    uint16_t     flags; // 0x10
    uint8_t      type;  // 0x12
};

// src: RTTI
class ExtraAlphaCutoff : public BSExtraData
{
public:
    ExtraAlphaCutoff() : BSExtraData(0x9A), cutoff(0), enabled(0) {}
    virtual ~ExtraAlphaCutoff();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void  operator delete(void*) {}

    uint8_t cutoff;  // 0x18
    uint8_t enabled; // 0x19
};

// src: Bethesda's ExtraDataList
class ExtraDataList
{
public:
    BSExtraData* FUN_1400436a0(uint8_t type) throw(); // GetByType
    void         FUN_140042fa0(BSExtraData* data) throw(); // Add
    void         FUN_140098260(uint8_t cutoff, uint8_t enabled);
};

// Sets the alpha cutoff extra data, adding it when missing (in memory context 0x5E).
void ExtraDataList::FUN_140098260(uint8_t cutoff, uint8_t enabled)
{
    MemoryContextScope context(0x5E);
    ExtraAlphaCutoff* extra = static_cast<ExtraAlphaCutoff*>(FUN_1400436a0(0x9A));
    if (!extra)
    {
        extra = new ExtraAlphaCutoff;
        FUN_140042fa0(extra);
    }
    extra->cutoff = cutoff;
    extra->enabled = enabled;
}
}   // namespace f4m_140098260

// @f4 0x140098350
namespace f4m_140098350 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

uint8_t FUN_140098350(void* a)
{
    void* p = FUN_1400436a0(a, 0x9a);
    if (p)
        return *(uint8_t*)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_140098350

// @f4 0x140098380
namespace f4m_140098380 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

uint8_t FUN_140098380(void* a)
{
    void* p = FUN_1400436a0(a, 0x9a);
    if (p)
        return *(uint8_t*)((char*)p + 0x19);
    return 0;
}
}   // namespace f4m_140098380

// @f4 0x140098530
namespace f4m_140098530 {
struct BSExtraData {
    void* vtable;
    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad13[5];
    uint32_t flags;
};

struct BaseExtraList {
    BSExtraData* pHead;
    BSExtraData** ppTail;
    uint8_t* pFlags;

    bool HasType(uint8_t aType) const {
        if (!pFlags) return false;
        const uint8_t ucBits = pFlags[aType >> 3];
        return (ucBits & (1 << (aType & 7))) != 0;
    }
};

struct BSReadWriteLock {
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
    void LockForRead();
    void UnlockRead();
};

struct BSIntrusiveRefCounted { uint32_t uiRefCount; };

struct BSAutoLockRead {
    BSReadWriteLock* pLock;
    explicit BSAutoLockRead(BSReadWriteLock& aLock) : pLock(&aLock) { pLock->LockForRead(); }
    ~BSAutoLockRead() { if (pLock) pLock->UnlockRead(); }
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BaseExtraList Extra;
    BSReadWriteLock ExtraRWLock;
    bool GetExtraFlag(int aeFlag) const;
};

// src: PC_PDB_2019 0x140098530
bool ExtraDataList::GetExtraFlag(int aeFlag) const {
    BSAutoLockRead lock(const_cast<ExtraDataList*>(this)->ExtraRWLock);
    bool bResult;
    BSExtraData* pFound = 0;
    if (Extra.HasType(0xA0)) {
        for (BSExtraData* pCur = Extra.pHead; pCur && !pFound; pCur = pCur->next) {
            if (pCur->type == 0xA0) pFound = pCur;
        }
        if (pFound) bResult = (pFound->flags & (uint32_t)aeFlag) != 0;
        else bResult = false;
    }
    else { bResult = false; }
    return bResult;
}
}   // namespace f4m_140098530

// @f4 0x1400985c0
namespace f4m_1400985c0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kAliasInstanceArray and the locked ExtraDataList lookup.
BSExtraData* GetAliasInstanceArrayExtraData(const ExtraDataList* list)
{
    const unsigned char aliasInstanceArrayType = 0x88;
    return FUN_1400436a0(list, aliasInstanceArrayType);
}
}   // namespace f4m_1400985c0

// @f4 0x1400986c0
namespace f4m_1400986c0 {
struct Object;
struct ExtraDataList;
struct Object3;

struct Object
{
    uint8_t pad0[0x12];
    unsigned char m12; // +0x12
    uint8_t pad13[0x15];
    int m28; // +0x28
};

struct ExtraDataList
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void* vf0(int);
};

extern __declspec(thread) unsigned int DAT_146a8c8bc;
extern __declspec(thread) int DAT_146a8c9c0;
Object* FUN_1400436a0(void*, unsigned char);
Object3* FUN_140080530(void*, int);
void* FUN_1400bf2a0(Object*, void*);
void* FUN_141b109b0(void*);
void* FUN_141b10c00(void*);

void FUN_1400986c0(ExtraDataList* apThis, void* apAlias)
{
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x5e;
    Object* result = (Object*)(FUN_1400436a0(apThis, 0x88));
    void* value10 = apAlias;
    if (result != 0)
    {
        FUN_1400bf2a0(result, apAlias);
        void* value9 = apAlias;
        if (result->m28 == 0)
        {
            void* value8 = apAlias;
            if ((((uint8_t)(DAT_146a8c8bc >> 3) & 1)) == 0)
            {
                FUN_141b109b0(&apThis->m20);
                Object3* result4 = (Object3*)(FUN_140080530(&apThis->m8, result->m12));
                if (result4 != 0)
                {
                    result4->vf0(1);
                }
                if (&apThis->m20 != 0)
                {
                    FUN_141b10c00(&apThis->m20);
                }
                value8 = &apThis->m20;
            }
            value9 = value8;
        }
        value10 = value9;
    }
    DAT_146a8c9c0 = value;
}
}   // namespace f4m_1400986c0

// @f4 0x1400987b0
namespace f4m_1400987b0 {
class BSExtraData;
class ExtraDataList;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);
void FUN_1400bfb40(BSExtraData* instances, void* output);

// src: quest, alias and package list diagnostic strings in the output helper.
void PrintQuestAliasPackages(const ExtraDataList* list, void* output)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = FUN_1400436a0(list, aliasInstanceType);
    if (instances)
        FUN_1400bfb40(instances, output);
}
}   // namespace f4m_1400987b0

// @f4 0x1400988c0
namespace f4m_1400988c0 {
struct ReferenceCounter
{
    virtual void Destroy();
    virtual void DeleteThis();

    long references;

    void Acquire()
    {
        _InterlockedIncrement(&references);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ExtraDataList;

struct ObjectReference
{
    void* formVtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    ReferenceCounter handle;

    bool UsesReferenceData() const
    {
        return (flags & 0x20) ? true : false;
    }

    ExtraDataList* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<ExtraDataList* const*>(
            reinterpret_cast<const char*>(this) + extraDataOffset);
    }
};

struct ReferenceHandle
{
    uint32_t value;
    explicit ReferenceHandle(uint32_t handle) : value(handle) {}
};

struct ExtraReferenceHandle
{
    void* vtable;
    void* next;
    uint16_t flags;
    uint8_t type;
    uint32_t state;
    ReferenceHandle reference;
};

struct ExtraReferenceList;
struct ReferenceSearch;

void* FUN_1400436a0(ExtraDataList* list, uint8_t type);

struct OwnedReference
{
    ObjectReference* reference;

    ExtraReferenceList* FindList(ExtraDataList* fallback) const
    {
        if (reference && reference->UsesReferenceData())
            return static_cast<ExtraReferenceList*>(FUN_1400436a0(reference->GetExtraData(), 0x88));
        return static_cast<ExtraReferenceList*>(FUN_1400436a0(fallback, 0x88));
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

extern const ReferenceHandle DAT_1438cce04;

bool FUN_14000ac90(const ReferenceHandle* handle, ObjectReference** reference);
bool FUN_1400c0050(ExtraReferenceList* list, const ReferenceSearch* search);

bool FUN_1400988c0(ExtraDataList* list, const ReferenceSearch* search)
{
    const ExtraReferenceHandle* extra = static_cast<const ExtraReferenceHandle*>(FUN_1400436a0(list, 0x1c));
    const ReferenceHandle& selected = extra
        ? ReferenceHandle(extra->reference.value)
        : ReferenceHandle(DAT_1438cce04.value);
    ReferenceHandle handle = selected;
    OwnedReference resolved = { 0 };
    FUN_14000ac90(&handle, &resolved.reference);
    OwnedReference reference = resolved;

    ExtraReferenceList* references = reference.FindList(list);
    const bool found = references && FUN_1400c0050(references, search);
    reference.Release();
    return found;
}
}   // namespace f4m_1400988c0

// @f4 0x140098b40
namespace f4m_140098b40 {
class BSExtraData;
class ExtraDataList;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);
bool FUN_1400c0260(BSExtraData* instances);

// src: CommonLibF4 BGSBaseAlias::FLAGS::kEssential and the alias instance scan.
bool HasEssentialAlias(const ExtraDataList* list)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = FUN_1400436a0(list, aliasInstanceType);
    return instances ? FUN_1400c0260(instances) : false;
}
}   // namespace f4m_140098b40

// @f4 0x140098b70
namespace f4m_140098b70 {
class BSExtraData;
class ExtraDataList;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);
bool FUN_1400c0300(BSExtraData* instances);

// src: CommonLibF4 BGSBaseAlias::FLAGS::kProtected and the alias instance scan.
bool HasProtectedAlias(const ExtraDataList* list)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = FUN_1400436a0(list, aliasInstanceType);
    return instances ? FUN_1400c0300(instances) : false;
}
}   // namespace f4m_140098b70

// @f4 0x140098ba0
namespace f4m_140098ba0 {
class BSExtraData;
class ExtraDataList;
class TESQuest;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);
unsigned int FUN_1400c03a0(BSExtraData* instances, const TESQuest* quest);

// src: CommonLibF4 aliasID and the quest-keyed alias instance search.
unsigned int FindAliasIDForQuest(const ExtraDataList* list, const TESQuest* quest)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = FUN_1400436a0(list, aliasInstanceType);
    return instances ? FUN_1400c03a0(instances, quest) : 0xffffffffu;
}
}   // namespace f4m_140098ba0

// @f4 0x140098be0
namespace f4m_140098be0 {
uint64_t FUN_1400987f0(uint64_t, uint64_t);

extern unsigned char DAT_142c52e40[];

uint64_t FUN_140098be0(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c52e40);
    FUN_1400987f0(arg1, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value4 = localState1.value2;
    return value4;
}
}   // namespace f4m_140098be0

// @f4 0x140098c20
namespace f4m_140098c20 {
class BGSRefAlias;
class TESQuest;

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* next;
    unsigned short flags;
    unsigned char type;
};

struct BGSRefAliasInstanceData {
    TESQuest* quest;
    const BGSRefAlias* alias;
    void* instancedPackages;

    bool operator==(const BGSRefAlias* other) const { return alias == other; }
};

template <class T>
class AliasArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(data)[index];
    }

    template <class Key>
    unsigned int Find(const Key& key) const {
        const unsigned int count = size;
        unsigned int found = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < count && found == static_cast<unsigned int>(-1); ++i) {
            if ((*this)[i] == key)
                found = i;
        }
        return found;
    }
};

struct ExtraAliasInstanceArray : public BSExtraData {
    AliasArray<BGSRefAliasInstanceData> aliases;
};

enum { kExtraAliasInstanceArray = 0x88 };

class ExtraDataList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    bool IsInAlias(const BGSRefAlias* apAlias) const;
};

// src: PC_PDB_2019 0x140098c20
bool ExtraDataList::IsInAlias(const BGSRefAlias* apAlias) const
{
    const ExtraAliasInstanceArray* extra =
        static_cast<const ExtraAliasInstanceArray*>(GetExtraData(kExtraAliasInstanceArray));
    bool found = false;
    if (extra)
        found = extra->aliases.Find(apAlias) != static_cast<unsigned int>(-1);
    return found;
}
}   // namespace f4m_140098c20

// @f4 0x140098c90
namespace f4m_140098c90 {
class ExtraDataList;
class BSExtraData;
class TESPackage;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);
TESPackage* FUN_1400bf3e0(BSExtraData* instances, void* context);

// src: CommonLibF4 BGSRefAliasInstanceData::instancedPackages and the package search.
TESPackage* FindMatchingAliasPackage(const ExtraDataList* list, void* context)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = FUN_1400436a0(list, aliasInstanceType);
    return instances ? FUN_1400bf3e0(instances, context) : 0;
}
}   // namespace f4m_140098c90

// @f4 0x140098e80
namespace f4m_140098e80 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);
bool FUN_1400c04c0(BSExtraData* record, const void* entry);

// src: CommonLibF4 kPromotedRef and the locked pointer membership test.
bool ContainsPromotedRefEntry(const ExtraDataList* list, const void* entry)
{
    const unsigned char promotedRefType = 0x8c;
    BSExtraData* record = FUN_1400436a0(list, promotedRefType);
    return record && FUN_1400c04c0(record, entry);
}
}   // namespace f4m_140098e80

// @f4 0x140098ec0
namespace f4m_140098ec0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140098ec0
{
    explicit ScopedMemoryContext_140098ec0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140098ec0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class EnchantmentItem;

struct BSExtraData
{
    BSExtraData(uint8_t extraType) throw() : next(0), flags(0), type(extraType) {}
    virtual ~BSExtraData() throw() {}
    BSExtraData* next;      // 0x08
    uint16_t flags;         // 0x10
    uint8_t type;           // 0x12
};

class ExtraEnchantment : public BSExtraData
{
public:
    ExtraEnchantment(EnchantmentItem* ench, uint16_t charge, bool remove) throw()
        : BSExtraData(0x9b), usCharge(charge), removeOnUnequip(remove), enchantment(ench)
    {
    }

    uint16_t usCharge;           // 0x18
    uint8_t removeOnUnequip;     // 0x1a
    EnchantmentItem* enchantment; // 0x20
};

class ExtraDataList;
void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    bool RemoveExtra(uint8_t type) throw();
    void SetEnchantmentData(EnchantmentItem* apEnchantment, unsigned short ausCharge, bool abRemoveOnUnequip);
};

// src: PC_PDB_2019 0x140098ec0
void ExtraDataList::SetEnchantmentData(EnchantmentItem* apEnchantment, unsigned short ausCharge, bool abRemoveOnUnequip)
{
    ScopedMemoryContext_140098ec0 scope(0x5e);
    if (!apEnchantment)
    {
        RemoveExtra(0x9b);
    }
    else
    {
        ExtraEnchantment* extra = (ExtraEnchantment*)GetByType(0x9b);
        if (extra)
        {
            extra->enchantment = apEnchantment;
            extra->usCharge = ausCharge;
            extra->removeOnUnequip = abRemoveOnUnequip;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
            extra = memory ? new (memory) ExtraEnchantment(apEnchantment, ausCharge, abRemoveOnUnequip) : 0;
            FUN_140042fa0(this, extra);
        }
    }
}
}   // namespace f4m_140098ec0

// @f4 0x140098fd0
namespace f4m_140098fd0 {
extern "C" { void* FUN_1400436a0(void* a1, uint8_t type); }
void* FUN_140098fd0(void* a1)
{
    void* p = FUN_1400436a0(a1, 0x9b);
    if (p) return *(void**)((char*)p + 0x20);
    return 0;
}
}   // namespace f4m_140098fd0
