// src/f4staging/f4blk_140090000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140097000
namespace f4m_140097000 {
// src: PC_PDB_2019 0x140097000
class BGSSoundOutput { public: char pad[80]; };
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void* FUN_1400436a0(void* self, unsigned char type);
    void* FUN_140042fa0(void* self, void* extra);
    void* FUN_141b0efd0(void* self, unsigned __int64 size, int align, bool init);
    void FUN_141b0f450(char* buf, unsigned int* fence);
}

class BSExtraData {
public:
    BSExtraData() : next(0), field10(0), type(0x9e) {}
    virtual ~BSExtraData() {}
    void* next;
    unsigned short field10;
    unsigned char type;
    char pad14[5];
};
class ExtraSoundOutputOverride : public BSExtraData {
public:
    ExtraSoundOutputOverride() : sound(0) {}
    void* sound;
    void* operator new(unsigned __int64 size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
    }
};

class ExtraDataList {
    char pad0[8];
    void* BaseExtraList;
    char pad1[0x18];
public:
    void AddSoundOutputOverrideExtra(BGSSoundOutput* apSound);
};
void ExtraDataList::AddSoundOutputOverrideExtra(BGSSoundOutput* apSound)
{
    void* existing = FUN_1400436a0(this, 0x9e);
    if (!existing) {
        ExtraSoundOutputOverride* p = new ExtraSoundOutputOverride();
        FUN_140042fa0(this, p);
        p->sound = apSound;
    } else
        ((ExtraSoundOutputOverride*)existing)->sound = apSound;
}
}   // namespace f4m_140097000

// @f4 0x1400970d0
namespace f4m_1400970d0 {
extern "C" void* FUN_1400436a0(void*, uint8_t);

void* FUN_1400970d0(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x9e);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace f4m_1400970d0

// @f4 0x1400971c0
namespace f4m_1400971c0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kDismemberedLimbs and the locked ExtraDataList lookup.
BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* list)
{
    const unsigned char dismemberedLimbsType = 0x5c;
    return FUN_1400436a0(list, dismemberedLimbsType);
}
}   // namespace f4m_1400971c0

// @f4 0x1400971d0
namespace f4m_1400971d0 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kDismemberedLimbs type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveDismemberedLimbsExtraData(ExtraDataList* list)
{
    const unsigned char dismemberedLimbsType = 0x5c;
    return FUN_140043ea0(list, dismemberedLimbsType);
}
}   // namespace f4m_1400971d0

// @f4 0x1400971e0
namespace f4m_1400971e0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kActorCause and the locked ExtraDataList lookup.
BSExtraData* GetActorCauseExtraData(const ExtraDataList* list)
{
    const unsigned char actorCauseType = 0x5d;
    return FUN_1400436a0(list, actorCauseType);
}
}   // namespace f4m_1400971e0

// @f4 0x140097380
namespace f4m_140097380 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
void* FUN_140097380(void* a) { void* r = FUN_1400436a0(a, 0x65); if (r) return *(void**)((char*)r + 0x18); else return nullptr; }
}   // namespace f4m_140097380

// @f4 0x1400973b0
namespace f4m_1400973b0 {
struct BSExtraDataVtbl;

struct ExtraCombatStyle
{
    BSExtraDataVtbl* __vftable; // 0x00
    void* pNext;               // 0x08
    unsigned __int16 usFlags;  // 0x10
    unsigned __int8 cEtype;    // 0x12
    char pad[5];               // 0x13
    void* pCombatStyle;        // 0x18
};

extern "C" {
extern const unsigned char DAT_142c525a8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned DAT_1467347b4;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int DAT_146a8c9c0;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern ExtraCombatStyle* FUN_1400436a0(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void FUN_140042fa0(void* aList, ExtraCombatStyle* aExtra);
// ExtraDataList::RemoveExtra  // src: PDB 1.10.155
extern void FUN_140043ea0(void* aList, unsigned char aType);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* FUN_141b0efd0(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(void* aBuffer, void* aFence);
}

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x5e; }
};

// FUN_1400973b0 - ExtraDataList::SetCombatStyle  // src: PDB 1.10.155
void FUN_1400973b0(void* aList, void* apCombatStyle)
{
    Marker marker;

    if (apCombatStyle == nullptr)
    {
        FUN_140043ea0(aList, 0x65);
    }
    else
    {
        ExtraCombatStyle* extra = FUN_1400436a0(aList, 0x65);
        if (extra != nullptr)
        {
            extra->pCombatStyle = apCombatStyle;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            ExtraCombatStyle* created = (ExtraCombatStyle*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
            if (created != nullptr)
            {
                extra = created;
                extra->pNext = nullptr;
                extra->usFlags = 0;
                extra->cEtype = 101;
                extra->pCombatStyle = apCombatStyle;
                extra->__vftable = (BSExtraDataVtbl*)DAT_142c525a8;
            }
            else
            {
                extra = nullptr;
            }
            FUN_140042fa0(aList, extra);
        }
    }

    DAT_146a8c9c0 = marker.saved;
}
}   // namespace f4m_1400973b0

// @f4 0x140097490
namespace f4m_140097490 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
uint32_t FUN_140097490(void* a) { void* r = FUN_1400436a0(a, 0x6a); if (r) return *(uint32_t*)((char*)r + 0x18); else return 0; }
}   // namespace f4m_140097490

// @f4 0x1400977e0
namespace f4m_1400977e0 {
struct ExtraData
{
    virtual ~ExtraData();
    ExtraData* next;
    uint16_t recordFlags;
    uint8_t type;
};
struct ExtraDataReadLock
{
    uint32_t ownerThread;
    uint32_t state;
};
struct ExtraDataList
{
    void* vtable;
    ExtraData* head;
    ExtraData** tailLink;
    uint8_t* presence;
    ExtraDataReadLock lock;
};
struct RecordContext;
struct RecordVisitor;

ExtraData* FUN_1400b6a30(ExtraDataList* list, uint8_t type);
void FUN_1400be3c0(ExtraData* records, RecordContext* context, RecordVisitor* visitor);
void FUN_141b10930(ExtraDataReadLock* lock);
void FUN_141b10bf0(ExtraDataReadLock* lock);

inline bool HasExtraData(const uint8_t* presence, uint8_t type)
{
    if (!presence || type / 8 >= 0x1b)
        return false;
    const uint8_t bit = static_cast<uint8_t>(1u << (type % 8));
    return (presence[type / 8] & bit) != 0;
}

inline ExtraData* FindExtraData(const ExtraDataList* list, uint8_t type)
{
    ExtraData* found = 0;
    if (HasExtraData(list->presence, type))
    {
        for (ExtraData* entry = list->head; entry && !found; entry = entry->next)
        {
            if (entry->type == type)
                found = entry;
        }
    }
    return found;
}

struct ExtraDataReadScope
{
    ExtraDataReadLock* lock;

    void Enter(ExtraDataReadLock* target)
    {
        lock = target;
        FUN_141b10930(lock);
    }
    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

void FUN_1400977e0(ExtraDataList* list, RecordContext* context, RecordVisitor* visitor, bool remove)
{
    const uint8_t type = 0x78;
    if (remove)
    {
        ExtraData* records = FUN_1400b6a30(list, type);
        if (records)
        {
            FUN_1400be3c0(records, context, visitor);
            delete records;
        }
    }
    else
    {
        ExtraDataReadScope scope;
        scope.Enter(&list->lock);
        ExtraData* records = FindExtraData(list, type);
        if (records)
            FUN_1400be3c0(records, context, visitor);
        scope.Leave();
    }
}
}   // namespace f4m_1400977e0

// @f4 0x1400978b0
namespace f4m_1400978b0 {
extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    BSExtraData* pNext;   // 08
    char unk10[0x8];      // 10 (fields this function does not touch)
};

// src: PC_PDB_2019 (ExtraIgnoredBySandbox)
class ExtraIgnoredBySandbox : public BSExtraData
{
public:
    ExtraIgnoredBySandbox() throw();
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kIgnoredBySandbox = 0x7c
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetIgnoredBySandbox(bool abVal);

    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    bool RemoveExtra(unsigned char aeType) throw();
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* FUN_1400436a0(ExtraDataList* apList, unsigned char aeType) throw();

// src: PC_PDB_2019 0x1400978b0
// void ExtraDataList::SetIgnoredBySandbox(bool abVal) (Shared/ExtraData/ExtraDataList.cpp): adds or removes the
// ignored-by-sandbox marker.
void ExtraDataList::SetIgnoredBySandbox(bool abVal)
{
    MemoryContextScope scope(0x5e);
    if (abVal) {
        if (!FUN_1400436a0(this, kIgnoredBySandbox))
            AddExtra(new ExtraIgnoredBySandbox);
    } else {
        RemoveExtra(kIgnoredBySandbox);
    }
}
}   // namespace f4m_1400978b0

// @f4 0x1400979a0
namespace f4m_1400979a0 {
class ExtraDataList;

bool FUN_140023f30(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kIgnoredBySandbox type and the extra-data presence test.
bool ContainsIgnoredBySandboxExtraData(const ExtraDataList* list)
{
    const unsigned char ignoredBySandboxType = 0x7c;
    return FUN_140023f30(list, ignoredBySandboxType);
}
}   // namespace f4m_1400979a0

// @f4 0x140097ac0
namespace f4m_140097ac0 {
extern float DAT_142c48d60;
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
float FUN_140097ac0(void* a) { void* r = FUN_1400436a0(a, 0x94); if (r) return *(float*)((char*)r + 0x18); else return DAT_142c48d60; }
}   // namespace f4m_140097ac0

// @f4 0x140097bf0
namespace f4m_140097bf0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
float FUN_140097bf0(void* a) { void* r = FUN_1400436a0(a, 0x97); if (r) return *(float*)((char*)r + 0x18); else return 0.0f; }
}   // namespace f4m_140097bf0

// @f4 0x140097c20
namespace f4m_140097c20 {
// Reads the two values of the list's type-0x9F extra data, or zeroes when the list has none.

class BSExtraData
{
public:
	virtual void Unk00();

	BSExtraData* next;  // 08
	uint16_t unk10;     // 10
	uint8_t type;       // 12
	uint8_t unk13;      // 13
	uint32_t unk14;     // 14
};

class ExtraValuePair : public BSExtraData
{
public:
	uint16_t first;   // 18
	uint16_t unk1A;   // 1A
	uint32_t second;  // 1C
};

class ExtraDataList
{
public:
	BSExtraData* FUN_1400436a0(uint8_t a_type);
	void FUN_140097c20(uint16_t* a_first, uint32_t* a_second);
};

void ExtraDataList::FUN_140097c20(uint16_t* a_first, uint32_t* a_second)
{
	ExtraValuePair* extra = static_cast<ExtraValuePair*>(FUN_1400436a0(0x9F));
	if (extra) {
		*a_first = extra->first;
		*a_second = extra->second;
	} else {
		*a_first = 0;
		*a_second = 0;
	}
}
}   // namespace f4m_140097c20

// @f4 0x140097e80
namespace f4m_140097e80 {
extern "C" {
const uint8_t* FUN_1400436a0(void* extraDataList, uint8_t type);
extern uint32_t DAT_1438cce04;
}

// src: reasoned name from the type 0x7B lookup and default value.
uint32_t* CopyExtraData7BValue(void* extraDataList, uint32_t* result)
{
    const uint8_t* extra = FUN_1400436a0(extraDataList, 0x7B);
    const uint32_t* value = extra
        ? reinterpret_cast<const uint32_t*>(extra + 0x18)
        : &DAT_1438cce04;
    *result = *value;
    return result;
}
}   // namespace f4m_140097e80

// @f4 0x140097fc0
namespace f4m_140097fc0 {
extern "C" {
const uint8_t* FUN_1400436a0(void* owner, uint8_t type);
extern uint32_t DAT_1438cce04;
}

// src: reasoned name
uint32_t* GetTypeA4ValueOrDefault(void* owner, uint32_t* result)
{
    const uint8_t* record = FUN_1400436a0(owner, 0xA4);
    const uint32_t* value = record
        ? reinterpret_cast<const uint32_t*>(record + 0x18)
        : &DAT_1438cce04;
    *result = *value;
    return result;
}
}   // namespace f4m_140097fc0
