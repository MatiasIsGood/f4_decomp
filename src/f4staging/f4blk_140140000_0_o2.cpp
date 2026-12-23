// src/f4staging/f4blk_140140000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"

// @f4 0x140140520
namespace f4m_140140520 {
struct Object_140140520
{
    bool FUN_140140520() const;

    uint8_t unk00[0x8];
    uint8_t flags; // 0x08
};

// Whether flag bit 0 is set.
bool Object_140140520::FUN_140140520() const
{
    return (flags & 1) != 0;
}
}   // namespace f4m_140140520

// @f4 0x140140530
namespace f4m_140140530 {
// Object whose two selectable state bits live in the byte at offset 8.
// Bits 0 and 1 are cleared first, then bit 0 is set for state 1.
struct StateFlags {
    uint64_t reserved;
    uint8_t flags;
};

void FUN_140140530(StateFlags* self, int state) {
    self->flags &= 0xFC;
    uint8_t flags = self->flags;
    switch (state) {
    case 1:
        flags |= 1;
        self->flags = flags;
        break;
    default:
        break;
    }
}
}   // namespace f4m_140140530

// @f4 0x1401408a0
namespace f4m_1401408a0 {
class TESIdleForm
{
public:
	bool CheckConditions(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, bool abForceTest) const;
};

class Actor : public TESObjectREFR
{
public:
	bool CanUseIdle(TESIdleForm* apIdle) const;
};

class BaseFormComponent
{
public:
	virtual ~BaseFormComponent();
};

class BGSIdleCollection : public BaseFormComponent
{
public:
	bool HasIdleForActor(Actor* apActor, TESObjectREFR* apTargetRef);

	unsigned char cIdleFlags;
	unsigned char cIdleCount;
	TESIdleForm** pIdleArray;
	float fTimerCheckForIdle;
};

// src: PC_PDB_2019 0x1401408a0
bool BGSIdleCollection::HasIdleForActor(Actor* apActor, TESObjectREFR* apTargetRef)
{
	bool bFound = (cIdleCount == 0);
	if (apActor)
	{
		for (int i = 0; i < cIdleCount && !bFound; ++i)
		{
			TESIdleForm* idle = pIdleArray[i];
			if (idle && apActor->CanUseIdle(idle))
			{
				if (idle->CheckConditions(apActor, apTargetRef, true))
				{
					bFound = true;
				}
			}
		}
	}
	return bFound;
}
}   // namespace f4m_1401408a0

// @f4 0x140140990
namespace f4m_140140990 {
// addr: 0x140140990
// src: reasoned from PC_PDB_2019 0x140140990

class Actor;
class TESObjectREFR;

struct TESIdleForm_140140990 {
    char dummy;
};

struct Actor_140140990 {
    char dummy;
};

extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_142c496c8[];

extern "C" bool FUN_140d71320(void* aActor, TESIdleForm_140140990* aIdle);
extern "C" bool FUN_1405a9450(TESIdleForm_140140990* aIdle, void* aTarget, TESObjectREFR* aSelf, bool aBool);

struct AllocatorFunctor_140140990 {
    void* vtbl;
    void* allocator;
};

extern "C" uint32_t FUN_141b10d80(void* base, AllocatorFunctor_140140990& allocator, uint32_t capacity, uint32_t itemSize);

struct ScrapArray_140140990 {
    void* allocator;
    TESIdleForm_140140990** data;
    uint32_t capacity;
    uint32_t pad014;
    uint32_t size;
};

struct BGSIdleCollection_140140990 {
    char pad00[8];
    unsigned char cIdleFlags;
    unsigned char cIdleCount;
    char pad0a[6];
    TESIdleForm_140140990** pIdleArray;
    float fTimerCheckForIdle;
    char pad1c[4];
};

unsigned int FUN_140140990(BGSIdleCollection_140140990* apCollection, void* apActor,
    TESObjectREFR* apTargetRef, ScrapArray_140140990* apOutIdleArray)
{
    unsigned int count = 0;
    while (true) {
        if (!apActor)
            break;
        for (int i = 0; i < apCollection->cIdleCount; ++i) {
            TESIdleForm_140140990* idle = apCollection->pIdleArray[i];
            if (!idle)
                continue;
            if (!FUN_140d71320(apActor, idle))
                continue;
            if (!FUN_1405a9450(idle, apActor, apTargetRef, true))
                continue;
            if (apOutIdleArray) {
                uint32_t capacity = apOutIdleArray->capacity;
                AllocatorFunctor_140140990 functor;
                functor.vtbl = DAT_142c49db8;
                functor.allocator = apOutIdleArray;
                uint32_t index = FUN_141b10d80(&apOutIdleArray->size, functor, capacity, sizeof(TESIdleForm_140140990*));
                functor.vtbl = DAT_142c496c8;
                if (index != 0xffffffff) {
                    TESIdleForm_140140990** slot = &apOutIdleArray->data[index];
                    if (slot)
                        *slot = idle;
                }
            }
            ++count;
        }
        break;
    }
    return count;
}
}   // namespace f4m_140140990

// @f4 0x140140ab0
namespace f4m_140140ab0 {
class TESIdleForm;

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t size, size_t alignment) throw();
        ~AutoScrapBuffer() throw();

        void* GetBuffer() const throw() { return buffer; }

    private:
        void* buffer;
    };
};

class TESFile
{
public:
    bool GetChunkData(void* buffer, uint32_t size) throw();

    char pad00[0x2b8];
    uint32_t m_actualChunkSize;     // 0x2b8
};

namespace LoadBGSIdleCollectionHelper
{
    void LoadIdleArray(TESFile* apFile, unsigned char acIdleCountC, TESIdleForm**& arpIdleArray);
}

// src: PC_PDB_2019 0x140140ab0
void LoadBGSIdleCollectionHelper::LoadIdleArray(TESFile* apFile, unsigned char acIdleCountC, TESIdleForm**& arpIdleArray)
{
    if (!arpIdleArray)
        return;
    MemoryManager::AutoScrapBuffer buf((size_t)acIdleCountC * 4, 8);
    uint32_t* ids = (uint32_t*)buf.GetBuffer();
    if (apFile->m_actualChunkSize == (uint32_t)acIdleCountC * 4)
    {
        apFile->GetChunkData(ids, (uint32_t)acIdleCountC * 4);
        for (uint32_t i = 0; i < acIdleCountC; ++i)
            arpIdleArray[i] = (TESIdleForm*)(uint64_t)ids[i];
    }
}
}   // namespace f4m_140140ab0

// @f4 0x140140b70
namespace f4m_140140b70 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140140b70(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140140b70

// @f4 0x140140bf0
namespace f4m_140140bf0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140140bf0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140140bf0

// @f4 0x140140c80
namespace f4m_140140c80 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140140c80(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140140c80

// @f4 0x140140ca0
namespace f4m_140140ca0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140140ca0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140140ca0

// @f4 0x140140cf0
namespace f4m_140140cf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140140cf0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140140cf0

// @f4 0x140140d40
namespace f4m_140140d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140140d40(ManagedObject* const& object)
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
}   // namespace f4m_140140d40

// @f4 0x140140dd0
namespace f4m_140140dd0 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c581d8[];
    extern char DAT_142c4bf38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_14013fed0(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_140140dd0 {
    void* vptr;

    FUN_140140dd0(int flag);
};

FUN_140140dd0::FUN_140140dd0(int flag)
{
    vptr = DAT_142c581d8;
    FUN_14013fed0(this);
    vptr = DAT_142c4bf38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_140140dd0

// @f4 0x140140e40
namespace f4m_140140e40 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_140140e40(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_140140e40

// @f4 0x140140ea0
namespace f4m_140140ea0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_140140ea0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140140ea0()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140140ea0

// @f4 0x140140ee0
namespace f4m_140140ee0 {
// Object whose vtable is installed here (src: RTTI IKeywordFormBase).
struct IKeywordFormBase {
    const void* const* vtable;
};

// vtable of IKeywordFormBase (src: RTTI .?AVIKeywordFormBase@@)
extern const void* const DAT_142c58250[];

// src: RTTI (constructor of IKeywordFormBase with nothing to do but install its vtable)
void ConstructIKeywordFormBase(IKeywordFormBase* object)
{
    object->vtable = DAT_142c58250;
}
}   // namespace f4m_140140ee0

// @f4 0x140140f00
namespace f4m_140140f00 {
struct Object
{
	void** pVtable;
	void** pVtable8;
	unsigned __int64 u10;
	unsigned int u18;
};
extern void* DAT_142c58278[];
extern void* DAT_142c582c0[];

Object* FUN_140140f00(Object* apThis)
{
	apThis->pVtable = DAT_142c58278;
	apThis->pVtable8 = DAT_142c582c0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140140f00

// @f4 0x140140f30
namespace f4m_140140f30 {
struct Object;

struct Object
{
	void** pVtable;
	void** pVtable8;
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c58278[];
extern void* DAT_142c582c0[];
extern void* DAT_142c58250[];
extern void* DAT_142c4bf38[];
void FUN_141b0f450(void*, void*);

void FUN_140140f30(Object* apThis)
{
	unsigned __int64 v0 = apThis->u10;
	apThis->pVtable = DAT_142c58278;
	apThis->pVtable8 = DAT_142c582c0;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	apThis->pVtable8 = DAT_142c58250;
	apThis->pVtable = DAT_142c4bf38;
}
}   // namespace f4m_140140f30

// @f4 0x140140fb0
namespace f4m_140140fb0 {
// Does nothing (an empty override or callback).
void FUN_140140fb0()
{
}
}   // namespace f4m_140140fb0

// @f4 0x140140fc0
namespace f4m_140140fc0 {
class BGSKeyword;

// src: PC_PDB_2019 0x140140fc0
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual void ClearDataComponent() override;
    void ClearAllKeywords();

    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

// src: PC_PDB_2019 0x140140fc0
void BGSKeywordForm::ClearDataComponent()
{
    ClearAllKeywords();
}
}   // namespace f4m_140140fc0
