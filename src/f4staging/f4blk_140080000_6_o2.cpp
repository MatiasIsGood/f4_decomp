// src/f4staging/f4blk_140080000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140086040
namespace f4m_140086040 {
typedef uint64_t vfunc_t(...);

class BSExtraData;
class BSFixedString;
class BSReadWriteLock;
class BaseExtraList;
class ExtraCulledBone;
class ExtraDataList;
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};
class BaseExtraList {
public:
    BSExtraData * UnlinkExtra(unsigned char);
};
class ExtraCulledBone {
public:
    void RemoveCulledBonesForParent(BSFixedString const &);
};
class ExtraDataList {
public:
    bool HasExtra(unsigned char) const;
    BSExtraData * GetExtraData(unsigned char) const;
    void RemoveCulledBonesForParent(BSFixedString const & arParentBoneC);
};

// src: PC_PDB_2019 0x140086040
void ExtraDataList::RemoveCulledBonesForParent(BSFixedString const & arParentBoneC)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arParentBoneC;
    struct { uint8_t *v; } w_this_00;
    bool v1;
    uint8_t *v2;

    v1 = ((ExtraDataList *)(self))->HasExtra(0xc1);
    if (((v1) && (v2 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData(0xc1))), v2 != (uint8_t *)0x0)) && (((ExtraCulledBone *)((uint8_t *)v2))->RemoveCulledBonesForParent(*(BSFixedString const *)(a1)), *(int *)(v2 + 0x28) == 0)) {
        w_this_00.v = (uint8_t *)(self + 0x20);
        ((BSReadWriteLock *)(w_this_00.v))->LockForWrite();
        v2 = ((uint8_t *)(((BaseExtraList *)((uint8_t *)(self + 8)))->UnlinkExtra((uint8_t)v2[0x12])));
        if (v2 != (uint8_t *)0x0) {
            ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)v2))(v2,1);
        }
        if (w_this_00.v != (uint8_t *)0x0) {
            ((BSReadWriteLock *)(w_this_00.v))->UnlockWrite();
        }
    }
    return;
}
}   // namespace f4m_140086040

// @f4 0x1400861c0
namespace f4m_1400861c0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1400861c0
{
    explicit ScopedMemoryContext_1400861c0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1400861c0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData;
struct REFR_LIGHT;

struct ExtraLight
{
    char header[0x18];
    char LightData[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    ExtraLight* SetLight(const REFR_LIGHT& arLightData);
};

ExtraLight* FUN_1400b7c20(void* memory, const REFR_LIGHT* light) throw();
void FUN_1400acfa0(void* dest, const REFR_LIGHT* src) throw();
void FUN_140042fa0(ExtraDataList* list, ExtraLight* extra) throw();

// src: PC_PDB_2019 0x1400861c0
ExtraLight* ExtraDataList::SetLight(const REFR_LIGHT& arLightData)
{
    ScopedMemoryContext_1400861c0 scope(0x5e);
    ExtraLight* extra = (ExtraLight*)GetByType(0x29);
    if (extra)
    {
        FUN_1400acfa0(extra->LightData, &arLightData);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
        extra = memory ? FUN_1400b7c20(memory, &arLightData) : 0;
        FUN_140042fa0(this, extra);
    }
    return extra;
}
}   // namespace f4m_1400861c0

// @f4 0x140086890
namespace f4m_140086890 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140086890
{
    explicit ScopedMemoryContext_140086890(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140086890() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};
class BSExtraData
{
public:
    BSExtraData(uint8_t t) throw() : pNext(0), flags(0), type(t) {}
    virtual ~BSExtraData() throw();
    BSExtraData* pNext;
    uint16_t flags;
    uint8_t type;
};
// ownership payload of ExtraOwnership (neutral stand-in name)
struct OwnershipData
{
    OwnershipData() throw() : pOwner(0), uiOwner(0), bNoCrime(false) {}

    void* pOwner;       // 0x18
    uint32_t uiOwner;   // 0x20
    bool bNoCrime;      // 0x24
};
class ExtraOwnership : public BSExtraData
{
public:
    ExtraOwnership() throw() : BSExtraData(0x21) {}
    virtual ~ExtraOwnership() throw();
    void SetOwnerFormID(uint32_t auiOwner) throw();
    OwnershipData d;
};
class ExtraDataList
{
public:
    void SetOwnershipFormID(uint32_t auiOwner, bool abNoCrime);
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
    bool RemoveExtra(uint8_t type) throw();
};

// src: PC_PDB_2019 0x140086890
void ExtraDataList::SetOwnershipFormID(uint32_t auiOwner, bool abNoCrime)
{
    ScopedMemoryContext_140086890 scope(0x5e);
    if (auiOwner)
    {
        ExtraOwnership* extra = (ExtraOwnership*)GetExtraData(0x21);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
            extra = memory ? new (memory) ExtraOwnership() : 0;
            AddExtra(extra);
        }
        extra->SetOwnerFormID(auiOwner);
        extra->d.bNoCrime = abNoCrime;
    }
    else
    {
        RemoveExtra(0x21);
    }
}
}   // namespace f4m_140086890

// @f4 0x1400869a0
namespace f4m_1400869a0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t k);

struct S { char pad[0x24]; uint8_t f24; };

void FUN_1400869a0(void* unused, uint8_t a)
{
    uint8_t v = a;
    void* p = FUN_1400436a0(unused, 0x21);
    if (p)
        ((S*)p)->f24 = v;
}
}   // namespace f4m_1400869a0

// @f4 0x1400869d0
namespace f4m_1400869d0 {
struct MemoryManager;
class TESGlobal;

// Extra-data record of type 0x22 holding a TESGlobal pointer.
struct ExtraGlobal
{
    void* vtable;
    ExtraGlobal* next;
    uint8_t type;
    uint32_t flags;
    TESGlobal* global;
};

class ExtraDataList
{
public:
    void SetGlobal(TESGlobal* apGlobal);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraGlobal* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_140043ea0(ExtraDataList* list, uint8_t type);
void FUN_140042fa0(ExtraDataList* list, ExtraGlobal* extra);
ExtraGlobal* FUN_1400b8620(void* memory, TESGlobal* global);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Saves and restores the thread's active allocation context.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

// src: PC_PDB_2019 0x1400869d0
void ExtraDataList::SetGlobal(TESGlobal* apGlobal)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (apGlobal)
    {
        ExtraGlobal* extra = FUN_1400436a0(this, 0x22);
        if (extra)
        {
            extra->global = apGlobal;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraGlobal));
            FUN_140042fa0(this, memory ? FUN_1400b8620(memory, apGlobal) : 0);
        }
    }
    else
    {
        FUN_140043ea0(this, 0x22);
    }
    scope.Leave();
}
}   // namespace f4m_1400869d0

// @f4 0x140086ab0
namespace f4m_140086ab0 {
struct MemoryManager;
struct ExtraDataList;

// An extra-data record of type 0x23 that carries one 32-bit value.
struct ExtraValue
{
    void* vtable;
    ExtraValue* next;
    uint8_t type;
    uint32_t flags;
    int32_t value;
};

extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

ExtraValue* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_140043ea0(ExtraDataList* list, uint8_t type);
void FUN_140042fa0(ExtraDataList* list, ExtraValue* extra);
ExtraValue* FUN_1400b8670(void* memory, int32_t value);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Stores the value in the list's type-0x23 record, creating the record when it is missing; -1 removes it.
// The thread's allocation context is switched for the duration of the call.
void FUN_140086ab0(ExtraDataList* list, int32_t value)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (value != -1)
    {
        ExtraValue* extra = FUN_1400436a0(list, 0x23);
        if (extra)
        {
            extra->value = value;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraValue));
            FUN_140042fa0(list, memory ? FUN_1400b8670(memory, value) : 0);
        }
    }
    else
    {
        FUN_140043ea0(list, 0x23);
    }
    scope.Leave();
}
}   // namespace f4m_140086ab0

// @f4 0x140086e60
namespace f4m_140086e60 {
// Resolves the source object for the request.  src: reasoned name
extern "C" void* FUN_14008a430(void* owner);
// Counts the uses of the resolved object.  src: reasoned name
extern "C" uint32_t FUN_14015acb0(void* request, void* object);
// Applies the computed volume scale to the owner.  src: reasoned name
extern "C" void FUN_140086ec0(void* owner, float scale);

// Scales the requested volume by the object's use count, when it has one.
// src: reasoned name
void ScaleVolumeByUseCount(void* owner, void* request, float volume)
{
    void* object = FUN_14008a430(owner);
    uint32_t count = FUN_14015acb0(request, object);

    if (count != 0) {
        float scale = volume / (float)count;
        FUN_140086ec0(owner, scale);
    }
}
}   // namespace f4m_140086e60
