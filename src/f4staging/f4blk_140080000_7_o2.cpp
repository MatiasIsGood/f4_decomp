// src/f4staging/f4blk_140080000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x140087160
namespace f4m_140087160 {
struct MemoryManager;
struct ExtraDataList;

struct ExtraCharge
{
    void* pVtable;
    ExtraCharge* pNext;
    uint8_t ucType;
    uint32_t uiFlags;
    float fCharge;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraCharge* FUN_1400436a0(ExtraDataList* apList, uint8_t aucType);
ExtraCharge* FUN_140042fa0(ExtraDataList* apList, ExtraCharge* apExtra);
ExtraCharge* FUN_1400b8880(void* apMemory, float afCharge);
void FUN_141b0f450(MemoryManager* apManager, int32_t* apState);
void* FUN_141b0efd0(MemoryManager* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* AllocateExtra(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, auiSize, 0, false);
}

struct AllocationContextScope
{
    int32_t iPrevious;

    void Enter(int32_t aiContext)
    {
        iPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }

    void Leave()
    {
        DAT_146a8c9c0 = iPrevious;
    }
};

// src: PC_PDB_2019 0x140087160
struct ExtraDataList
{
    void SetCurrentCharge(float afCharge);
};

void ExtraDataList::SetCurrentCharge(float afCharge)
{
    AllocationContextScope kScope;
    kScope.Enter(0x5e);
    ExtraCharge* pExtra = FUN_1400436a0(this, 0x28);
    if (pExtra)
    {
        pExtra->fCharge = afCharge;
    }
    else
    {
        void* pMemory = AllocateExtra(sizeof(ExtraCharge));
        FUN_140042fa0(this, pMemory ? FUN_1400b8880(pMemory, afCharge) : 0);
    }
    kScope.Leave();
}
}   // namespace f4m_140087160

// @f4 0x140087510
namespace f4m_140087510 {
struct TagEntry_14008d350;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* FUN_1400436a0(void* owner, char tag);

// The pair stored with the entry; the first word is -1 when there is nothing to keep.
struct Pair_140087510 {
    uint32_t first;
    uint32_t second;
};

// The 0x20-byte entry kept for the tag: its pair sits at 0x18.
struct TagEntry_140087510 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Pair_140087510 pair;
};

TagEntry_140087510* FUN_1400bd130(void* memory, Pair_140087510 pair);
void FUN_140042fa0(void*,TagEntry_14008d350*);
void FUN_140043ea0(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_140087510 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

void FUN_140087510(void* owner, const Pair_140087510* pair)
{
    AllocationContext_140087510 scope;
    scope.Enter(0x5e);
    if (pair->first != 0xffffffff) {
        TagEntry_140087510* entry = (TagEntry_140087510*)FUN_1400436a0(owner, (char)0x4e);
        if (entry) {
            entry->pair = *pair;
        } else {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
            TagEntry_140087510* created = memory ? FUN_1400bd130(memory, *pair) : 0;
            FUN_140042fa0(owner, (TagEntry_14008d350*)created);
        }
    } else {
        FUN_140043ea0(owner, (char)0x4e);
    }
    scope.Leave();
}
}   // namespace f4m_140087510

// @f4 0x140087810
namespace f4m_140087810 {
struct MemoryManager;
struct ExtraDataList;

struct SoundHandle
{
    uint32_t id;
    uint16_t state;
};

struct ExtraDataHeader
{
    void* dispatch;
    ExtraDataHeader* next;
    uint16_t linkFlags;
    uint8_t type;
};

struct ExtraCreatureMovementSound : ExtraDataHeader
{
    SoundHandle sound;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraCreatureMovementSound* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_140043ea0(ExtraDataList* list, uint8_t type);
void FUN_140042fa0(ExtraDataList* list, ExtraCreatureMovementSound* extra);
ExtraCreatureMovementSound* FUN_1400bd2b0(void* memory, SoundHandle sound);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, uint32_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

void FUN_140087810(ExtraDataList* list, const SoundHandle& sound)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    const uint8_t type = 0x86;
    if (sound.id != uint32_t(-1))
    {
        ExtraCreatureMovementSound* extra = FUN_1400436a0(list, type);
        if (extra)
        {
            extra->sound = sound;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraCreatureMovementSound));
            FUN_140042fa0(list, memory ? FUN_1400bd2b0(memory, sound) : 0);
        }
    }
    else
    {
        FUN_140043ea0(list, type);
    }
    scope.Leave();
}
}   // namespace f4m_140087810

// @f4 0x1400878f0
namespace f4m_1400878f0 {
struct TagEntry_14008d350;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* FUN_1400436a0(void* owner, char tag);

// The pair stored with the entry; the first word is -1 when there is nothing to keep.
struct Pair_1400878f0 {
    uint32_t first;
    uint32_t second;
};

// The 0x20-byte entry kept for the tag: its pair sits at 0x18.
struct TagEntry_1400878f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Pair_1400878f0 pair;
};

TagEntry_1400878f0* FUN_1400bd2f0(void* memory, Pair_1400878f0 pair);
void FUN_140042fa0(void*,TagEntry_14008d350*);
void FUN_140043ea0(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_1400878f0 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

void FUN_1400878f0(void* owner, const Pair_1400878f0* pair)
{
    AllocationContext_1400878f0 scope;
    scope.Enter(0x5e);
    if (pair->first != 0xffffffff) {
        TagEntry_1400878f0* entry = (TagEntry_1400878f0*)FUN_1400436a0(owner, (char)0x83);
        if (entry) {
            entry->pair = *pair;
        } else {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
            TagEntry_1400878f0* created = memory ? FUN_1400bd2f0(memory, *pair) : 0;
            FUN_140042fa0(owner, (TagEntry_14008d350*)created);
        }
    } else {
        FUN_140043ea0(owner, (char)0x83);
    }
    scope.Leave();
}
}   // namespace f4m_1400878f0

// @f4 0x1400879d0
namespace f4m_1400879d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1400879d0
{
    explicit ScopedMemoryContext_1400879d0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1400879d0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData
{
    char pad00[0x18];
    uint8_t value;          // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

BSExtraData* FUN_1400b8960(void* memory, uint8_t value) throw();
void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();
void FUN_140043ea0(ExtraDataList* list, uint8_t type) throw();

void FUN_1400879d0(ExtraDataList* list, uint8_t value)
{
    ScopedMemoryContext_1400879d0 scope(0x5e);
    if (value != 0xff)
    {
        BSExtraData* extra = list->GetByType(0x30);
        if (extra)
        {
            extra->value = value;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? FUN_1400b8960(memory, value) : 0;
            FUN_140042fa0(list, extra);
        }
    }
    else
    {
        FUN_140043ea0(list, 0x30);
    }
}
}   // namespace f4m_1400879d0

// @f4 0x140087cd0
namespace f4m_140087cd0 {
struct MemoryManager;
struct ExtraDataList;

struct ReferenceHandle
{
    uint32_t value;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual bool Differs(const BSExtraData* other) const;
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;

    BSExtraData(uint8_t recordType) : next(0), flags(0), type(recordType) {}
};

class ExtraReferenceHandles : public BSExtraData
{
public:
    virtual ~ExtraReferenceHandles();
    virtual bool Differs(const BSExtraData* other) const;

    union
    {
        uint64_t bothHandles;
        struct
        {
            ReferenceHandle handle;
            ReferenceHandle auxiliaryHandle;
        };
    };

    ExtraReferenceHandles() : BSExtraData(0x1c), bothHandles(0) {}
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

bool FUN_1400a2500(ReferenceHandle* handle);
ExtraReferenceHandles* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_140042fa0(ExtraDataList* list, ExtraReferenceHandles* extra);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, uint32_t size, uint32_t alignment, bool aligned);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

inline void* AllocateExtra(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

void FUN_140087cd0(ExtraDataList* list, const ReferenceHandle& handle)
{
    ReferenceHandle candidate = handle;
    if (FUN_1400a2500(&candidate))
    {
        AllocationContext context;
        context.Enter(0x5e);

        ExtraReferenceHandles* extra = FUN_1400436a0(list, 0x1c);
        if (!extra && handle.value)
        {
            void* memory = AllocateExtra(sizeof(ExtraReferenceHandles));
            extra = memory ? new (memory) ExtraReferenceHandles : 0;
            FUN_140042fa0(list, extra);
        }
        if (extra)
            extra->handle = handle;

        context.Leave();
    }
}
}   // namespace f4m_140087cd0

// @f4 0x140087dd0
namespace f4m_140087dd0 {
class TESObjectREFR;

template <uint32_t Bits, uint32_t GenBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;

    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class BSExtraData
{
public:
    BSExtraData(uint8_t aType) : next(0), flags(0), type(aType) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class ExtraReferenceHandles : public BSExtraData
{
public:
    uint32_t refHandle;
    uint32_t containerHandle;

    ExtraReferenceHandles() : BSExtraData(0x1c), refHandle(0), containerHandle(0) {}
};

class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* extra);
    void SetContainerReferenceHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahContRef);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

bool FUN_1400a2500(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle);
BSExtraData* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_141b0f450(char* buffer, uint32_t* initFence);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

// src: PC_PDB_2019 0x140087dd0
void ExtraDataList::SetContainerReferenceHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahContRef)
{
    if (!FUN_1400a2500(ahContRef))
    {
        return;
    }

    AllocationContextScope scope;
    scope.Enter(0x5e);

    ExtraReferenceHandles* extra = static_cast<ExtraReferenceHandles*>(FUN_1400436a0(this, 0x1c));
    if (!extra && ahContRef.handle != 0)
    {
        void* memory = AllocateExtra(sizeof(ExtraReferenceHandles));
        extra = memory ? new (memory) ExtraReferenceHandles() : 0;
        AddExtra(extra);
    }

    if (extra)
    {
        extra->containerHandle = ahContRef.handle;
    }

    scope.Leave();
}
}   // namespace f4m_140087dd0
