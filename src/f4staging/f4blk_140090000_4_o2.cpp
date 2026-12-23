// src/f4staging/f4blk_140090000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140094050
namespace f4m_140094050 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_140094050(void* a)
{
    void* r = FUN_1400436a0(a, 0x71);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_140094050

// @f4 0x140094080
namespace f4m_140094080 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_140094080(void* a)
{
    void* r = FUN_1400436a0(a, 0x71);
    if (r) return *(void**)((char*)r + 0x20);
    return nullptr;
}
}   // namespace f4m_140094080

// @f4 0x1400940b0
namespace f4m_1400940b0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_1400940b0(void* a)
{
    void* r = FUN_1400436a0(a, 0x71);
    if (r) {
        void* p = *(void**)((char*)r + 0x20);
        if (p) return *(void**)((char*)p + 0x18);
    }
    return nullptr;
}
}   // namespace f4m_1400940b0

// @f4 0x1400940e0
namespace f4m_1400940e0 {
struct MemoryManager;
struct ExtraDataList;

struct DialogueTopic;
struct DialogueTopicInfo;
struct Actor;

struct ExtraSayToTopicInfo {
    const void* dispatch;
    ExtraSayToTopicInfo* next;
    uint16_t extraFlags;
    uint8_t type;
    uint64_t dialogueState;
    DialogueTopic* topic;
    void* response;
    int32_t responseIndex;
    uint16_t responseFlags;
    DialogueTopicInfo* topicInfo;
    Actor* speaker;
    Actor* listener;
    bool started;
    bool enabled;
    uint32_t playbackState;
    void* voice;
    void* subtitle;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraSayToTopicInfo* FUN_1400436a0(ExtraDataList*, uint8_t);
void FUN_140042fa0(ExtraDataList*, ExtraSayToTopicInfo*);
ExtraSayToTopicInfo* FUN_1400be910(void*);
void FUN_141b0f450(MemoryManager*, int32_t*);
void* FUN_141b0efd0(MemoryManager*, size_t, uint32_t, bool);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() const { DAT_146a8c9c0 = previous; }
};

void FUN_1400940e0(ExtraDataList* list, uint32_t state)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    ExtraSayToTopicInfo* extra = FUN_1400436a0(list, 0x71);
    if (!extra) {
        void* memory = AllocateExtra(sizeof(ExtraSayToTopicInfo));
        ExtraSayToTopicInfo* added = memory ? FUN_1400be910(memory) : nullptr;
        FUN_140042fa0(list, added);
        added->playbackState = state;
    } else {
        extra->playbackState = state;
    }
    scope.Leave();
}
}   // namespace f4m_1400940e0

// @f4 0x1400943f0
namespace f4m_1400943f0 {
extern uint32_t _tls_index;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

extern void FUN_141b0f450(void* pool, int* initFlag) throw();
extern void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned) throw();

class ExtraDataList;
class BSExtraData;
class ExtraFollowerSwimBreadcrumbs;

extern BSExtraData* FUN_1400436a0(ExtraDataList* list, uint8_t type) throw();
extern ExtraFollowerSwimBreadcrumbs* FUN_1400beae0(void* storage) throw();
extern BSExtraData* FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

class ExtraDataList {
public:
    ExtraFollowerSwimBreadcrumbs* GetOrCreateExtraFollowerSwimBreadcrumbs();
};

struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 0x1400943f0
ExtraFollowerSwimBreadcrumbs* ExtraDataList::GetOrCreateExtraFollowerSwimBreadcrumbs()
{
    ScopedMemoryContext context(0x5e);

    BSExtraData* result = FUN_1400436a0(this, 0x87);
    if (result == nullptr) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        void* storage = FUN_141b0efd0(DAT_1438cc980, 0x40, 0, false);
        ExtraFollowerSwimBreadcrumbs* extra;
        if (storage != nullptr)
            extra = FUN_1400beae0(storage);
        else
            extra = nullptr;

        FUN_140042fa0(this, (BSExtraData*)extra);
        result = (BSExtraData*)extra;
    }

    return (ExtraFollowerSwimBreadcrumbs*)result;
}
}   // namespace f4m_1400943f0

// @f4 0x1400944c0
namespace f4m_1400944c0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);
bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 follower record types and the conditional removal call.
bool RemoveFollowerIfSwimBreadcrumbsPresent(ExtraDataList* list)
{
    const unsigned char swimBreadcrumbsType = 0x87;
    const unsigned char followerType = 0x1d;
    return FUN_1400436a0(list, swimBreadcrumbsType)
        ? FUN_140043ea0(list, followerType)
        : false;
}
}   // namespace f4m_1400944c0

// @f4 0x1400944f0
namespace f4m_1400944f0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
float FUN_1400944f0(void* a)
{
    void* r = FUN_1400436a0(a, 0x42);
    if (r) return *(float*)((char*)r + 0x18);
    return 0.0f;
}
}   // namespace f4m_1400944f0

// @f4 0x140094600
namespace f4m_140094600 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_140094600(void* a)
{
    void* p = FUN_1400436a0(a, 5);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140094600

// @f4 0x140094750
namespace f4m_140094750 {
// src: RTTI / symbols in the executable
extern "C" void*  FUN_1400436a0(void* self, uint8_t type);
extern "C" void*  FUN_140411410(void* self, void* out);
extern "C" bool   FUN_1400c49f0(void* self, void* out);
extern "C" void   FUN_141b109b0(void* self);
extern "C" void*  FUN_140080530(void* self, uint8_t type);
extern "C" void   FUN_141b10c00(void* self);

struct Handle { uint64_t w; };

void FUN_140094750(void* list, void* refr)
{
    void* extra = FUN_1400436a0(list, 0xaf);
    if (!extra)
        return;
    Handle handle;
    FUN_140411410(refr, &handle);
    if (!FUN_1400c49f0(extra, &handle))
        return;
    void* lock = (char*)list + 0x20;
    FUN_141b109b0(lock);
    uint8_t type = *(uint8_t*)((char*)extra + 0x12);
    void* unlinked = FUN_140080530((char*)list + 8, type);
    if (unlinked) {
        void** vt = *(void***)unlinked;
        ((void(*)(void*, int))vt[0])(unlinked, 1);
    }
    if (lock)
        FUN_141b10c00(lock);
}
}   // namespace f4m_140094750

// @f4 0x140094810
namespace f4m_140094810 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLight type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveLightExtraData(ExtraDataList* list)
{
    const unsigned char lightType = 0x29;
    return FUN_140043ea0(list, lightType);
}
}   // namespace f4m_140094810

// @f4 0x140094820
namespace f4m_140094820 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kMagicLight type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveMagicLightExtraData(ExtraDataList* list)
{
    const unsigned char magicLightType = 0x3f;
    return FUN_140043ea0(list, magicLightType);
}
}   // namespace f4m_140094820

// @f4 0x140094830
namespace f4m_140094830 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLock type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveLockExtraData(ExtraDataList* list)
{
    const unsigned char lockType = 0x2a;
    return FUN_140043ea0(list, lockType);
}
}   // namespace f4m_140094830

// @f4 0x140094840
namespace f4m_140094840 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTeleport type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveTeleportExtraData(ExtraDataList* list)
{
    const unsigned char teleportType = 0x2b;
    return FUN_140043ea0(list, teleportType);
}
}   // namespace f4m_140094840

// @f4 0x140094850
namespace f4m_140094850 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kAction type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveActionExtraData(ExtraDataList* list)
{
    const unsigned char actionType = 0xd;
    return FUN_140043ea0(list, actionType);
}
}   // namespace f4m_140094850

// @f4 0x140094860
namespace f4m_140094860 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 ownership type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveOwnershipExtraData(ExtraDataList* list)
{
    const unsigned char ownershipType = 0x21;
    return FUN_140043ea0(list, ownershipType);
}
}   // namespace f4m_140094860

// @f4 0x140094870
namespace f4m_140094870 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 global type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveGlobalExtraData(ExtraDataList* list)
{
    const unsigned char globalType = 0x22;
    return FUN_140043ea0(list, globalType);
}
}   // namespace f4m_140094870

// @f4 0x140094880
namespace f4m_140094880 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 rank type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveRankExtraData(ExtraDataList* list)
{
    const unsigned char rankType = 0x23;
    return FUN_140043ea0(list, rankType);
}
}   // namespace f4m_140094880

// @f4 0x140094890
namespace f4m_140094890 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kGhost type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveGhostExtraData(ExtraDataList* list)
{
    const unsigned char ghostType = 0x1f;
    return FUN_140043ea0(list, ghostType);
}
}   // namespace f4m_140094890

// @f4 0x1400948a0
namespace f4m_1400948a0 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 health type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveHealthExtraData(ExtraDataList* list)
{
    const unsigned char healthType = 0x25;
    return FUN_140043ea0(list, healthType);
}
}   // namespace f4m_1400948a0

// @f4 0x1400948b0
namespace f4m_1400948b0 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kCount type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveCountExtraData(ExtraDataList* list)
{
    const unsigned char countType = 0x24;
    return FUN_140043ea0(list, countType);
}
}   // namespace f4m_1400948b0

// @f4 0x1400948c0
namespace f4m_1400948c0 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTimeLeft type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveTimeLeftExtraData(ExtraDataList* list)
{
    const unsigned char timeLeftType = 0x27;
    return FUN_140043ea0(list, timeLeftType);
}
}   // namespace f4m_1400948c0

// @f4 0x1400948d0
namespace f4m_1400948d0 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kCharge type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveChargeExtraData(ExtraDataList* list)
{
    const unsigned char chargeType = 0x28;
    return FUN_140043ea0(list, chargeType);
}
}   // namespace f4m_1400948d0

// @f4 0x1400948e0
namespace f4m_1400948e0 {
struct ExtraData
{
    const void* const* vtable;
    ExtraData* next;
    uint16_t flags;
    uint8_t type;

    void Delete()
    {
        typedef void (*DeletingDestructor)(ExtraData* record, uint32_t flags);
        reinterpret_cast<DeletingDestructor>(vtable[0])(this, 1);
    }
};

struct CountedExtraData : ExtraData
{
    uint32_t count;

    void Decrement()
    {
        if (count)
            --count;
    }
};

struct ExtraDataRecords
{
    ExtraData* head;
    ExtraData** tail;
    const uint8_t* presenceBits;
};

struct ReadWriteLock
{
    uint32_t ownerThread;
    uint32_t state;
};

struct ExtraDataList
{
    uint32_t references;
    ExtraDataRecords records;
    ReadWriteLock lock;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;

CountedExtraData* FUN_1400436a0(ExtraDataList* list, uint8_t type);
ExtraData* FUN_140080530(ExtraDataRecords* records, uint8_t type);
void FUN_141b109b0(ReadWriteLock* lock);
void FUN_141b10c00(ReadWriteLock* lock);

struct WriteScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& resource)
    {
        lock = &resource;
        FUN_141b109b0(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10c00(lock);
    }
};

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

void FUN_1400948e0(ExtraDataList* list)
{
    AllocationContextScope allocationScope;
    allocationScope.Enter(0x5e);

    CountedExtraData* record = FUN_1400436a0(list, 0x3e);
    if (record)
    {
        record->Decrement();
        if (record->count == 0)
        {
            WriteScope scope;
            scope.Enter(list->lock);
            ExtraData* removed = FUN_140080530(&list->records, record->type);
            if (removed)
                removed->Delete();
            scope.Leave();
        }
    }
    allocationScope.Leave();
}
}   // namespace f4m_1400948e0

// @f4 0x1400949e0
namespace f4m_1400949e0 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPackagesStartLoc type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemovePackagesStartLocExtraData(ExtraDataList* list)
{
    const unsigned char packagesStartLocType = 0x18;
    return FUN_140043ea0(list, packagesStartLocType);
}
}   // namespace f4m_1400949e0

// @f4 0x1400949f0
namespace f4m_1400949f0 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kReferenceHandle type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveReferenceHandleExtraData(ExtraDataList* list)
{
    const unsigned char referenceHandleType = 0x1c;
    return FUN_140043ea0(list, referenceHandleType);
}
}   // namespace f4m_1400949f0

// @f4 0x140094a00
namespace f4m_140094a00 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPackage type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemovePackageExtraData(ExtraDataList* list)
{
    const unsigned char packageType = 0x19;
    return FUN_140043ea0(list, packageType);
}
}   // namespace f4m_140094a00

// @f4 0x140094a10
namespace f4m_140094a10 {
struct Owner;

void *FUN_1400b6a30(Owner *owner, char kind);
void FUN_140717d00(void *object, char flag);

struct Entry
{
    virtual ~Entry();

    void *unk08;
    void *unk10;
    void *linked;
};

struct Owner
{
    void *unk00;
};

void FUN_140094a10(Owner *owner)
{
    Entry *entry = (Entry *)FUN_1400b6a30(owner, 0x1A);
    if (entry)
    {
        FUN_140717d00(entry->linked, 1);
        entry->linked = 0;
        delete entry;
    }
}
}   // namespace f4m_140094a10

// @f4 0x140094a60
namespace f4m_140094a60 {
struct Owner;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint32_t DAT_1438cce04;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, void* object, bool aligned);

struct Crime_140094a60;
struct CrimeNode_140094a60;
struct Object_140094a60;
struct AIProcess_140094a60;

struct CrimeNode_140094a60 {
    Crime_140094a60* crime;                
    CrimeNode_140094a60* next;             
};

struct ExtraData_140094a60 {
    virtual void unk00(uint32_t flags);  
    uint8_t unk08[0x10];                   
    CrimeNode_140094a60* crimes;           
};

struct Object2_140094a60 {
    uint8_t unk00[0x28];                   
    uint32_t flags;                        
    uint8_t unk2c[0x2d4];                  
    AIProcess_140094a60* aiProcess;        
};

struct AllocationContextScope_140094a60 {
    int32_t previous;                      

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};
void* FUN_1400b6a30(Owner*, char);
Crime_140094a60* FUN_140e47a90(AIProcess_140094a60* process);
void FUN_140e47a70(AIProcess_140094a60* process, Crime_140094a60* crime);
void FUN_1400229c0(uint32_t* handle, Object2_140094a60* actor);
void FUN_140f504f0(Crime_140094a60* crime, const uint32_t* handle);
void FUN_1400aa840(CrimeNode_140094a60* node);

static inline void FreeCrimeNode_140094a60(CrimeNode_140094a60* node)
{
    if (node)
    {
        FUN_1400aa840(node);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
    }
}

void FUN_140094a60(Object_140094a60* list, Object2_140094a60* actor)
{
    ExtraData_140094a60* extra = reinterpret_cast<ExtraData_140094a60*>(FUN_1400b6a30(reinterpret_cast<Owner*>(list), 0x34));
    if (extra)
    {
        if (extra->crimes)
        {
            AllocationContextScope_140094a60 scope;
            scope.Enter(0x5e);

            CrimeNode_140094a60* node = extra->crimes;
            while (node)
            {
                Crime_140094a60* crime = node->crime;
                if (!crime)
                    break;
                if (actor)
                {
                    if (actor->aiProcess && FUN_140e47a90(actor->aiProcess) == crime)
                        FUN_140e47a70(actor->aiProcess, 0);
                    uint32_t handle;
                    if ((actor->flags & 0x3ff) == 0)
                        handle = DAT_1438cce04;
                    else
                        FUN_1400229c0(&handle, actor);
                    FUN_140f504f0(crime, &handle);
                }
                node = node->next;
            }

            CrimeNode_140094a60* head = extra->crimes;
            while (head->next != 0)
            {
                CrimeNode_140094a60* after = head->next->next;
                head->next->next = 0;
                FreeCrimeNode_140094a60(head->next);
                head->next = after;
            }
            head->crime = 0;
            FreeCrimeNode_140094a60(extra->crimes);
            extra->crimes = 0;

            scope.Leave();
        }
        extra->unk00(1);
    }
}
}   // namespace f4m_140094a60

// @f4 0x140094c30
namespace f4m_140094c30 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLevelItem type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveLevelItemExtraData(ExtraDataList* list)
{
    const unsigned char levelItemType = 0x2e;
    return FUN_140043ea0(list, levelItemType);
}
}   // namespace f4m_140094c30

// @f4 0x140094c40
namespace f4m_140094c40 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kOutfitItem type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveOutfitItemExtraData(ExtraDataList* list)
{
    const unsigned char outfitItemType = 0x8e;
    return FUN_140043ea0(list, outfitItemType);
}
}   // namespace f4m_140094c40

// @f4 0x140094c50
namespace f4m_140094c50 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kRunOncePackages type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveRunOncePackagesExtraData(ExtraDataList* list)
{
    const unsigned char runOncePackagesType = 0x1b;
    return FUN_140043ea0(list, runOncePackagesType);
}
}   // namespace f4m_140094c50

// @f4 0x140094c60
namespace f4m_140094c60 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kCannotWear type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveCannotWearExtraData(ExtraDataList* list)
{
    const unsigned char cannotWearType = 0x3d;
    return FUN_140043ea0(list, cannotWearType);
}
}   // namespace f4m_140094c60

// @f4 0x140094c70
namespace f4m_140094c70 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLastFinishedSequence type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveLastFinishedSequenceExtraData(ExtraDataList* list)
{
    const unsigned char lastFinishedSequenceType = 0x40;
    return FUN_140043ea0(list, lastFinishedSequenceType);
}
}   // namespace f4m_140094c70

// @f4 0x140094c80
namespace f4m_140094c80 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kSayToTopicInfo type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveSayToTopicInfoExtraData(ExtraDataList* list)
{
    const unsigned char sayToTopicInfoType = 0x71;
    return FUN_140043ea0(list, sayToTopicInfoType);
}
}   // namespace f4m_140094c80

// @f4 0x140094c90
namespace f4m_140094c90 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void FUN_140094c90(void* a, void* key)
{
    void* p = FUN_1400436a0(a, 0x1a);
    if (p && *(void**)((char*)p + 0x18) == key)
        *(void**)((char*)p + 0x18) = nullptr;
}
}   // namespace f4m_140094c90
