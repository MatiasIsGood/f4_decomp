// src/f4staging/f4blk_140090000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1400952f0
namespace f4m_1400952f0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_1400952f0(void* a)
{
    void* p = FUN_1400436a0(a, 4);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_1400952f0

// @f4 0x140095320
namespace f4m_140095320 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140095320
{
    explicit ScopedMemoryContext_140095320(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140095320() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class BGSMusicType;

struct BSExtraData
{
    char pad00[0x18];
    BGSMusicType* musicType;            // 0x18
};

class ExtraCellMusicType : public BSExtraData
{
public:
    ExtraCellMusicType(BGSMusicType* type) throw();
    char pad20[8];
};

class ExtraDataList;
void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    bool RemoveExtra(uint8_t type) throw();

    // src: PC_PDB_2019 0x140095320
    void SetMusicType(BGSMusicType* apType);
};

void ExtraDataList::SetMusicType(BGSMusicType* apType)
{
    ScopedMemoryContext_140095320 scope(0x5e);
    if (apType)
    {
        BSExtraData* extra = GetByType(7);
        if (extra)
        {
            extra->musicType = apType;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraCellMusicType(apType) : 0;
            FUN_140042fa0(this, extra);
        }
    }
    else
    {
        RemoveExtra(7);
    }
}
}   // namespace f4m_140095320

// @f4 0x140095400
namespace f4m_140095400 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_140095400(void* a)
{
    void* p = FUN_1400436a0(a, 7);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140095400

// @f4 0x140095430
namespace f4m_140095430 {
struct MemoryManager;
struct ExtraDataList;
struct BGSAcousticSpace;

struct ExtraCellAcousticSpace
{
    const void* dispatch;
    ExtraCellAcousticSpace* next;
    uint16_t linkFlags;
    uint8_t type;
    BGSAcousticSpace* acousticSpace;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraCellAcousticSpace* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_140043ea0(ExtraDataList* list, uint8_t type);
void FUN_140042fa0(ExtraDataList* list, ExtraCellAcousticSpace* extra);
ExtraCellAcousticSpace* FUN_14007f2b0(void* storage, BGSAcousticSpace* acousticSpace);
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

void FUN_140095430(ExtraDataList* list, BGSAcousticSpace* acousticSpace)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (acousticSpace)
    {
        ExtraCellAcousticSpace* extra = FUN_1400436a0(list, 0x7d);
        if (extra)
        {
            extra->acousticSpace = acousticSpace;
        }
        else
        {
            void* storage = AllocateExtra(sizeof(ExtraCellAcousticSpace));
            FUN_140042fa0(list, storage ? FUN_14007f2b0(storage, acousticSpace) : 0);
        }
    }
    else
    {
        FUN_140043ea0(list, 0x7d);
    }
    scope.Leave();
}
}   // namespace f4m_140095430

// @f4 0x140095510
namespace f4m_140095510 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_140095510(void* a)
{
    void* p = FUN_1400436a0(a, 0x7d);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140095510

// @f4 0x140095620
namespace f4m_140095620 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_140095620(void* a)
{
    void* p = FUN_1400436a0(a, 8);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140095620

// @f4 0x140095650
namespace f4m_140095650 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140095650
{
    explicit ScopedMemoryContext_140095650(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140095650() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class TESImageSpace;

struct BSExtraData
{
    char pad00[0x18];
    TESImageSpace* imageSpace;      // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    bool RemoveExtra(uint8_t type) throw();
    void SetImageSpace(TESImageSpace* apImageSpace);
};

class ExtraCellImageSpace : public BSExtraData
{
public:
    ExtraCellImageSpace(TESImageSpace* imageSpace) throw();
};

BSExtraData* FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList::SetImageSpace(TESImageSpace* apImageSpace)
{
    ScopedMemoryContext_140095650 scope(0x5e);
    if (apImageSpace)
    {
        BSExtraData* extra = GetByType(0x56);
        if (extra)
        {
            extra->imageSpace = apImageSpace;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraCellImageSpace(apImageSpace) : 0;
            FUN_140042fa0(this, extra);
        }
    }
    else
    {
        RemoveExtra(0x56);
    }
}
}   // namespace f4m_140095650

// @f4 0x140095730
namespace f4m_140095730 {
extern void* FUN_1400436a0(void*, uint8_t);

void* FUN_140095730(void* self)
{
    void* p = FUN_1400436a0(self, 0x56);
    void* result = nullptr;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_140095730

// @f4 0x140095760
namespace f4m_140095760 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140095760
{
    explicit ScopedMemoryContext_140095760(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140095760() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Target_140095760;

struct BSExtraData
{
    char pad00[0x18];
    Target_140095760* target;       // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

BSExtraData* FUN_14007f4c0(void* memory, Target_140095760* target) throw();
void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();
void FUN_140043ea0(ExtraDataList* list, uint8_t type) throw();

void FUN_140095760(ExtraDataList* list, Target_140095760* target)
{
    ScopedMemoryContext_140095760 scope(0x5e);
    if (target)
    {
        BSExtraData* extra = list->GetByType(0x76);
        if (extra)
        {
            extra->target = target;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? FUN_14007f4c0(memory, target) : 0;
            FUN_140042fa0(list, extra);
        }
    }
    else
    {
        FUN_140043ea0(list, 0x76);
    }
}
}   // namespace f4m_140095760

// @f4 0x140095840
namespace f4m_140095840 {
extern void* FUN_1400436a0(void*, uint8_t);

void* FUN_140095840(void* self)
{
    void* p = FUN_1400436a0(self, 0x76);
    void* result = nullptr;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_140095840

// @f4 0x140095870
namespace f4m_140095870 {
struct ExtraDataList;
struct MemoryManager;
struct ModelSwapVTable;
struct Model;
struct MaterialSwap;

struct ExtraModelSwap
{
    const ModelSwapVTable* vtable;
    ExtraModelSwap* next;
    uint16_t flags;
    uint8_t type;
    Model* model;
    MaterialSwap* materialSwap;

    void SetModels(Model* replacement, MaterialSwap* materials)
    {
        model = replacement;
        materialSwap = materials;
    }
};

extern const ModelSwapVTable DAT_142c52508;
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraModelSwap* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_140042fa0(ExtraDataList* list, ExtraModelSwap* extra);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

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

inline ExtraModelSwap* AllocateModelSwap()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<ExtraModelSwap*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(ExtraModelSwap), 0, false));
}

inline ExtraModelSwap* InitializeModelSwap(ExtraModelSwap* extra, Model* model, MaterialSwap* materials)
{
    extra->next = 0;
    extra->flags = 0;
    extra->vtable = &DAT_142c52508;
    extra->type = 0x58;
    extra->SetModels(model, materials);
    return extra;
}

void FUN_140095870(ExtraDataList* list, Model* model, MaterialSwap* materials)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    ExtraModelSwap* extra = FUN_1400436a0(list, 0x58);
    if (!extra)
    {
        ExtraModelSwap* memory = AllocateModelSwap();
        FUN_140042fa0(list, memory ? InitializeModelSwap(memory, model, materials) : 0);
    }
    else
    {
        extra->SetModels(model, materials);
    }
    scope.Leave();
}
}   // namespace f4m_140095870

// @f4 0x140095970
namespace f4m_140095970 {
extern void* FUN_1400436a0(void*, uint8_t);

void* FUN_140095970(void* self)
{
    void* p = FUN_1400436a0(self, 0x58);
    void* result = nullptr;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_140095970

// @f4 0x1400959a0
namespace f4m_1400959a0 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kModelSwap type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveModelSwapExtraData(ExtraDataList* list)
{
    const unsigned char modelSwapType = 0x58;
    return FUN_140043ea0(list, modelSwapType);
}
}   // namespace f4m_1400959a0

// @f4 0x1400959b0
namespace f4m_1400959b0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kNavmeshPortal and the locked ExtraDataList lookup.
BSExtraData* GetNavmeshPortalExtraData(const ExtraDataList* list)
{
    const unsigned char navmeshPortalType = 0x57;
    return FUN_1400436a0(list, navmeshPortalType);
}
}   // namespace f4m_1400959b0

// @f4 0x140095aa0
namespace f4m_140095aa0 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kNavmeshPortal type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveNavmeshPortalExtraData(ExtraDataList* list)
{
    const unsigned char navmeshPortalType = 0x57;
    return FUN_140043ea0(list, navmeshPortalType);
}
}   // namespace f4m_140095aa0

// @f4 0x140095bb0
namespace f4m_140095bb0 {
extern void* FUN_1400436a0(void*, uint8_t);

void* FUN_140095bb0(void* self)
{
    void* p = FUN_1400436a0(self, 0x41);
    void* result = nullptr;
    if (p)
        result = (char*)p + 0x18;
    return result;
}
}   // namespace f4m_140095bb0

// @f4 0x140095be0
namespace f4m_140095be0 {
extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread

class TESForm;
class TESObjectREFR;

class BGSLoadGameSubBuffer
{
public:
    void* pBuffer;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint8_t ucType;
};

// Extra data holding a saved animation graph state.
class ExtraAnimGraphPreload : public BSExtraData
{
public:
    BGSLoadGameSubBuffer kBuffer;
};

class ExtraDataList;

BSExtraData* FUN_1400436a0(ExtraDataList* pList, uint8_t ucType);
bool FUN_140043ea0(ExtraDataList* pList, uint8_t ucType);
void FUN_140d07290(BGSLoadGameSubBuffer* pBuffer, TESObjectREFR* pRef);

// Swaps the thread's allocation context while the extra list is edited.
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

class ExtraDataList
{
public:
    bool RestoreSavedAnimation(TESObjectREFR* apRef);

    uint32_t uiRefCount;
};

// src: PC_PDB_2019 0x140095be0
bool ExtraDataList::RestoreSavedAnimation(TESObjectREFR* apRef)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    ExtraAnimGraphPreload* pPreload = static_cast<ExtraAnimGraphPreload*>(FUN_1400436a0(this, 0x41));
    const bool bFound = pPreload != 0;
    if (bFound)
    {
        FUN_140d07290(&pPreload->kBuffer, apRef);
        FUN_140043ea0(this, 0x41);
    }
    scope.Leave();
    return bFound;
}
}   // namespace f4m_140095be0

// @f4 0x140095c80
namespace f4m_140095c80 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kSavedAnimation type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveSavedAnimationExtraData(ExtraDataList* list)
{
    const unsigned char savedAnimationType = 0x41;
    return FUN_140043ea0(list, savedAnimationType);
}
}   // namespace f4m_140095c80

// @f4 0x140095c90
namespace f4m_140095c90 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c52d00;

struct ScopedMemoryContext_140095c90
{
    explicit ScopedMemoryContext_140095c90(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140095c90() throw() { DAT_146a8c9c0 = saved; }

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
    uint64_t value;             // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

class ExtraSavedHavokData : public BSExtraData
{
public:
    ExtraSavedHavokData() throw();
};

void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();
void FUN_140043ea0(ExtraDataList* list, uint8_t type) throw();
void FUN_140cd9da0(void* arg) throw();
void FUN_1400bcc50(BSExtraData* extra) throw();

void FUN_140095c90(ExtraDataList* list, const uint64_t* value)
{
    ScopedMemoryContext_140095c90 scope(0x5e);
    if (*value == 0)
    {
        FUN_140043ea0(list, 0x3c);
    }
    else
    {
        BSExtraData* extra = list->GetByType(0x3c);
        if (extra)
        {
            FUN_140cd9da0(&DAT_142c52d00);
            FUN_1400bcc50(extra);
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraSavedHavokData() : 0;
            FUN_140042fa0(list, extra);
        }
        extra->value = *value;
    }
}
}   // namespace f4m_140095c90

// @f4 0x140095d90
namespace f4m_140095d90 {
extern void* FUN_1400436a0(void*, uint8_t);

extern char DAT_1458d0648;

void* FUN_140095d90(void* self)
{
    void* p = FUN_1400436a0(self, 0x3c);
    void* result = &DAT_1458d0648;
    if (p)
        result = (char*)p + 0x18;
    return result;
}
}   // namespace f4m_140095d90

// @f4 0x140095dc0
namespace f4m_140095dc0 {
struct Form;
struct FormBuffer { const void* dispatch; };

struct ExtraRecord
{
    virtual ~ExtraRecord();

    ExtraRecord* next;
    uint16_t recordFlags;
    uint8_t type;
};

struct FormBufferRecord : ExtraRecord
{
    FormBuffer buffer;
};

struct ExtraRecordList
{
    ExtraRecord* head;
    ExtraRecord** tailLink;
    uint8_t* presentTypes;
};

struct ExtraListLock
{
    uint32_t writerThread;
    uint32_t lockState;
};

struct ExtraDataList
{
    void* allocator;
    ExtraRecordList records;
    ExtraListLock lock;
    bool FUN_140095dc0(Form* form);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;

FormBufferRecord* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_140d07420(FormBuffer* buffer, Form* form);
void FUN_141b109b0(ExtraListLock* lock);
void FUN_141b10c00(ExtraListLock* lock);
ExtraRecord* FUN_140080530(ExtraRecordList* records, uint8_t type);

struct ExclusiveExtraListAccess
{
    ExtraListLock* lock;

    void Enter(ExtraListLock* listLock)
    {
        lock = listLock;
        FUN_141b109b0(lock);
    }

    void Leave()
    {
        if (lock)
        {
            FUN_141b10c00(lock);
        }
    }
};

inline void RemoveRecord(ExtraRecordList& list, ExtraRecord* record)
{
    if (record)
    {
        ExtraRecord* removed = FUN_140080530(&list, record->type);
        if (removed)
        {
            delete removed;
        }
    }
}

struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t tag)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

bool ExtraDataList::FUN_140095dc0(Form* form)
{
    AllocationContext context;
    context.Enter(0x5e);

    FormBufferRecord* record = FUN_1400436a0(this, 0x3c);
    const bool found = record ? true : false;
    if (found)
    {
        FUN_140d07420(&record->buffer, form);
        ExclusiveExtraListAccess access;
        access.Enter(&lock);
        RemoveRecord(records, record);
        access.Leave();
    }
    context.Leave();
    return found;
}
}   // namespace f4m_140095dc0

// @f4 0x140095e90
namespace f4m_140095e90 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kSavedHavokData type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveSavedHavokDataExtraData(ExtraDataList* list)
{
    const unsigned char savedHavokDataType = 0x3c;
    return FUN_140043ea0(list, savedHavokDataType);
}
}   // namespace f4m_140095e90

// @f4 0x140095ea0
namespace f4m_140095ea0 {
// The global memory manager instance.  src: reasoned name
extern "C" MemoryManager DAT_1438cc980;
// Its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;
// The one-time initialiser.  src: reasoned name
extern "C" void FUN_141b0f450(void* aOnce, void* aState);

// Looks the object up by kind.  src: reasoned name
extern "C" void* FUN_1400436a0(void* aSelf, unsigned char aKind);
// Constructs the object in the allocated memory.  src: reasoned name
extern "C" void* FUN_1400bd380(void* aMemory, unsigned char aValue);
// Stores the result on the target.  src: reasoned name
extern "C" void FUN_140042fa0(void* aTarget, void* aValue);

// The per-thread flag at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

// The looked-up object.
// src: reasoned name
struct FoundObject
{
    char pad0[0x18];
    unsigned char m_ucField18;  // +0x18
};

// The saved thread flag.
// src: reasoned name
struct TlsState
{
    unsigned int m_saved;  // +0x00
};

// Looks the object up and stores the value on it, creating it when absent.
// src: reasoned name
void FUN_140095ea0(void* self, unsigned char aValue)
{
    TlsState state;
    state.m_saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x5E;

    FoundObject* found = (FoundObject*)FUN_1400436a0(self, 0x54);
    if (found)
    {
        found->m_ucField18 = aValue;
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        void* memory = DAT_1438cc980.Allocate(0x20, 0, false);
        if (memory)
            memory = FUN_1400bd380(memory, aValue);
        FUN_140042fa0(self, memory);
    }

    DAT_146a8c9c0 = state.m_saved;
}
}   // namespace f4m_140095ea0

// @f4 0x140095f60
namespace f4m_140095f60 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTalkToPlayer and the locked ExtraDataList lookup.
BSExtraData* GetTalkToPlayerExtraData(const ExtraDataList* list)
{
    const unsigned char talkToPlayerType = 0x54;
    return FUN_1400436a0(list, talkToPlayerType);
}
}   // namespace f4m_140095f60

// @f4 0x140095f70
namespace f4m_140095f70 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTalkToPlayer type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveTalkToPlayerExtraData(ExtraDataList* list)
{
    const unsigned char talkToPlayerType = 0x54;
    return FUN_140043ea0(list, talkToPlayerType);
}
}   // namespace f4m_140095f70

// @f4 0x140095f80
namespace f4m_140095f80 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kEditorID type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveEditorIDExtraData(ExtraDataList* list)
{
    const unsigned char editorIDType = 0x6;
    return FUN_140043ea0(list, editorIDType);
}
}   // namespace f4m_140095f80

// @f4 0x140095f90
namespace f4m_140095f90 {
struct MemoryManager;
struct ExtraDataList;

// Pooled, reference-counted string.
struct BSFixedString
{
    BSFixedString* FUN_141b41d40(const char* text);
    void FUN_141b41e60();
    BSFixedString* FUN_141b41fc0(const BSFixedString& other);

    const char* data;
};

// Common header of every extra-data record.
struct BSExtraData
{
    BSExtraData(uint8_t recordType) : next(0), linkFlags(0), type(recordType) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

// Extra-data record of type 6 holding the editor identifier of a form.
struct ExtraEditorID : BSExtraData
{
    ExtraEditorID() : BSExtraData(6) {}
    virtual ~ExtraEditorID();

    BSFixedString editorID;
};

extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

ExtraEditorID* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_140043ea0(ExtraDataList* list, uint8_t type);
void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Builds the record in the given memory and stores the name in it.
__forceinline ExtraEditorID* ConstructEditorID(void* memory, const char* name)
{
    ExtraEditorID* extra = new (memory) ExtraEditorID();
    extra->editorID.FUN_141b41d40(name);
    return extra;
}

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

// Stores the editor identifier in the list's type-6 record, creating the record when missing; a null name removes it.
void FUN_140095f90(ExtraDataList* list, const char* name)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (name)
    {
        ExtraEditorID* extra = FUN_1400436a0(list, 6);
        if (extra)
        {
            BSFixedString newID;
            extra->editorID.FUN_141b41fc0(*newID.FUN_141b41d40(name));
            newID.FUN_141b41e60();
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraEditorID));
            extra = memory ? ConstructEditorID(memory, name) : 0;
            FUN_140042fa0(list, extra);
        }
    }
    else
    {
        FUN_140043ea0(list, 6);
    }
    scope.Leave();
}
}   // namespace f4m_140095f90
