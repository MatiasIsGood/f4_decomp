// src/f4staging/f4blk_1405e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1405ef100
namespace f4m_1405ef100 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

struct FixedString
{
    const char* text;
};

struct ScatterEntry
{
    uint32_t key;
    void* value;
    ScatterEntry* next;
};

void FUN_1405f4df0(ScatterEntry* entry, void** value);


inline void ReleaseStorage(void* storage)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, storage, false);
}

struct ScatterTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;

    void FUN_1405ef100();
};

void ScatterTable::FUN_1405ef100()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                FUN_1405f4df0(entry, &entry->value);
                entry->next = 0;

            }
        }
        ReleaseStorage(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeSlotHint = 0;
        return;
    }
    capacity = 0;
    freeCount = 0;
    freeSlotHint = 0;
}
}   // namespace f4m_1405ef100

// @f4 0x1405ef1c0
namespace f4m_1405ef1c0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1405f4e00(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1405ef1c0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1405f4e00(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1405ef1c0

// @f4 0x1405ef310
namespace f4m_1405ef310 {
// src: Fallout 4 BSTArray allocator helper; the high bit of the size dword marks
// an inline (non-heap) buffer, in which case data points at the inline storage.
extern "C" {
    void FUN_141b10fc0(void* p);
    void FUN_141b11be0(void* p);
}

struct SmallBuffer {
    uint32_t flags;     // 0x00 - high bit selects inline storage
    uint32_t pad04;     // 0x04
    void*    data;      // 0x08 - heap pointer or inline storage
    uint32_t count;     // 0x10
};

void FUN_1405ef310(SmallBuffer* a)
{
    void* p = (a->flags & 0x80000000u) ? (void*)&a->data : a->data;
    if (p)
    {
        FUN_141b11be0(a);
        a->count = 0;
    }
    FUN_141b10fc0(&a->count);
}
}   // namespace f4m_1405ef310

// @f4 0x1405ef380
namespace f4m_1405ef380 {
class TESForm;
class TESQuest;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESQuest, 80>::~ConcreteFormFactory()
{
    FUN_140151c30(80);
    FUN_140151af0(this);
}
}   // namespace f4m_1405ef380

// @f4 0x1405ef410
namespace f4m_1405ef410 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_1405ef410(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	FUN_141b10fc0(&pArray->kBase);
	FUN_141b11250(&pArray->kAlloc);
}
}   // namespace f4m_1405ef410

// @f4 0x1405ef4a0
namespace f4m_1405ef4a0 {
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b11250(BSTArrayHeapAllocator*) throw();

struct StoredArray_1405ef4a0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray_1405ef4a0() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        FUN_141b10fc0(&entries);
        FUN_141b11250(&allocator);
    }
};

// src: RTTI (vtable ??_7ILinkedReferenceFunctor@TESObjectREFRDef@@6B@)
struct TESObjectREFRDef
{
    class ILinkedReferenceFunctor
    {
    public:
        virtual ~ILinkedReferenceFunctor() throw() {}
        char pad08[0xa0 - 8];
    };
};

class Functor_1405ef4a0 : public TESObjectREFRDef::ILinkedReferenceFunctor
{
public:
    void FUN_1405ef4a0();

    StoredArray_1405ef4a0 first;        // 0xa0
    StoredArray_1405ef4a0 second;       // 0xb8
};

void Functor_1405ef4a0::FUN_1405ef4a0()
{
    second.~StoredArray_1405ef4a0();
    first.~StoredArray_1405ef4a0();
    this->TESObjectREFRDef::ILinkedReferenceFunctor::~ILinkedReferenceFunctor();
}
}   // namespace f4m_1405ef4a0

// @f4 0x1405ef5a0
namespace f4m_1405ef5a0 {
void FUN_1405eea10(uint8_t* object);
void FUN_14018b680(void* object);

struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

void FUN_1405ef5a0(Object* object)
{
    FUN_1405eea10(&object->unknown080);
    FUN_14018b680(object);
}
}   // namespace f4m_1405ef5a0

// @f4 0x1405ef640
namespace f4m_1405ef640 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_1405ef640(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1405ef640

// @f4 0x1405efc40
namespace f4m_1405efc40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1405ef5c0(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_1405efc40(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_1405ef5c0(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_1405efc40

// @f4 0x1405efc90
namespace f4m_1405efc90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140574810(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_1405efc90(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_140574810(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_1405efc90

// @f4 0x1405efce0
namespace f4m_1405efce0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140577380(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_1405efce0(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_140577380(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_1405efce0

// @f4 0x1405efd30
namespace f4m_1405efd30 {
class OwnedEntry;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);
void FUN_1405f8e40(OwnedEntry* entry);

// src: reasoned name (destroys the entry and returns its memory to the heap; always returns 1)
uint32_t FUN_1405efd30(void* owner, OwnedEntry* entry)
{
    if (entry) {
        FUN_1405f8e40(entry);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, entry, 0);
    }
    return 1;
}
}   // namespace f4m_1405efd30

// @f4 0x1405efde0
namespace f4m_1405efde0 {
struct Item_1405efde0;

void FUN_1406197a0(Item_1405efde0* item) throw();

struct ItemList_1405efde0
{
    Item_1405efde0** data;      // 0x00
    char pad08[8];
    uint32_t size;              // 0x10

    Item_1405efde0** begin() { return size == 0 ? 0 : data; }
    Item_1405efde0** end() { return size == 0 ? 0 : data + size; }
};

int FUN_1405efde0(void* unused0, void* unused1, ItemList_1405efde0* list)
{
    if (list)
    {
        Item_1405efde0** it = list->begin();
        Item_1405efde0** last = list->end();
        for (; it != last; ++it)
            FUN_1406197a0(*it);
    }
    return 1;
}
}   // namespace f4m_1405efde0

// @f4 0x1405efe40
namespace f4m_1405efe40 {
uint64_t FUN_1405e87b0(uint64_t, uint64_t);

uint32_t FUN_1405efe40(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg3 == 0) {
        return 1;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_1405e87b0(arg3, value1);
    return 1;
}
}   // namespace f4m_1405efe40

// @f4 0x1405efe60
namespace f4m_1405efe60 {
extern "C" {
    void FUN_1405e8820(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t FUN_1405efe60(TargetObject* self, void* param_rdx, void* param_r8) {
    if (param_r8 != nullptr) {
        FUN_1405e8820(param_r8, self->unk_field_0);
    }

    return 1;
}
}   // namespace f4m_1405efe60

// @f4 0x1405efe80
namespace f4m_1405efe80 {
extern "C" {
    void FUN_1405e88a0(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t FUN_1405efe80(TargetObject* self, void* param_rdx, void* param_r8) {
    if (param_r8 != nullptr) {
        FUN_1405e88a0(param_r8, self->unk_field_0);
    }

    return 1;
}
}   // namespace f4m_1405efe80

// @f4 0x1405eff40
namespace f4m_1405eff40 {
struct StepState {
    int32_t current;
    int32_t next;
    int32_t result;
    uint32_t field0c;
    void* source;
    void* target;
    uint8_t started;
};

int32_t FUN_1405ea560(void* item, void* source);
int32_t FUN_1405e9220(void* item, void* source, int32_t index);

// FUN_1405eff40: advances the step once the target item has been reached.
int32_t FUN_1405eff40(StepState* self, void* item)
{
    if (!self->started) {
        if (!self->target || self->target == item)
            self->started = 1;
    }
    if (self->started) {
        if (self->current == self->next)
            self->result = FUN_1405ea560(item, self->source);
        if (self->result == 1) {
            self->result = FUN_1405e9220(item, self->source, self->current);
            self->current = self->next;
        }
        return self->result;
    }
    return self->result;
}
}   // namespace f4m_1405eff40

// @f4 0x1405effc0
namespace f4m_1405effc0 {
struct BGSKeyword;
struct TESConditionItem;
struct Actor;
struct TESObjectREFR;
struct BGSStoryEvent;
struct BGSPackageDataList;

// src: reasoned
namespace BSContainer
{
enum ForEachResult
{
	kStop = 0,
	kContinue = 1
};
}

// src: PDB 1.10.155
struct TESForm
{
	void* __vftable;  // 00
};

// src: PDB 1.10.155
struct TESQuest : TESForm
{
};

// src: PDB 1.10.155
struct TESCondition
{
	TESConditionItem* pHead;
};

// src: CommonLibF4
class BSScrapArrayAllocator
{
public:
	struct ScrapHeap;

	ScrapHeap* pScrapHeap;    // 00
	void* pData;              // 08
	unsigned int uiCapacity;  // 10
};

// src: PDB 1.10.155
template <class T, class Alloc>
struct BSTArray : Alloc, BSTArrayBase
{
};

// src: PDB 1.10.155
struct TESQuestTarget
{
	struct REF_DATA;

	unsigned char cFlags;        // 00
	TESCondition objConditions;  // 08
	unsigned int uiTargetAlias;  // 10
	BGSKeyword* pKeyword;        // 18
	BSTArray<REF_DATA*, BSTArrayHeapAllocator> TargetA;  // 20
};

// src: PDB 1.10.155
struct BGSQuestObjective
{
	void* pDisplayText;            // 00
	TESQuest* pOwnerQuest;         // 08
	TESQuestTarget** pTargetsA;    // 10
	unsigned int uiNumTargets;     // 18
	unsigned short usIndex;        // 1c
	bool bInitialized;             // 1e
	char cState;                   // 1f
	unsigned int uiFlags;          // 20
};

// src: PDB 1.10.155
struct ConditionCheckParams
{
	TESObjectREFR* pActionRef;                    // 00
	TESObjectREFR* pTargetRef;                    // 08
	const TESQuest* pScopeQuest;                  // 10
	const BGSStoryEvent* pScopeEvent;             // 18
	Actor* pScopeActor;                           // 20
	const BGSPackageDataList* pRunningPackageData;  // 28
	void* pObjectTemplateItem;                    // 30
	const TESForm* pExtraForms[5];                // 38
	unsigned int uiExtraFormCount;                // 60
	bool bOutDispFailure;                         // 64
};

void FUN_14072a720(ConditionCheckParams* apParams);  // ConditionCheckParams::ConditionCheckParams  // src: PC_PDB_2019
void FUN_14072a820(ConditionCheckParams* apParams, const TESForm* apForm);  // ConditionCheckParams::InitFromForm  // src: PC_PDB_2019

// TESQuestTarget::UpdateTargetArray  // src: PC_PDB_2019
void FUN_1405fb0b0(TESQuestTarget* apTarget, TESQuest* apQuest, ConditionCheckParams* apParams, bool abForceRepath);

// IsInArray<TESQuestTarget*>, then BSTArray<TESQuestTarget*, BSScrapArrayAllocator>::Add and ::RemoveFast  // src: PC_PDB_2019
bool FUN_1405ebe50(const BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* apTargets, TESQuestTarget* const& arpTarget);
void FUN_140578e40(BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* apTargets, TESQuestTarget* const& arpTarget);
void FUN_140579930(BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* apTargets, unsigned int aiIndex, unsigned int aiCount);

// src: PDB 1.10.155
struct TargetsUpdater
{
	BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* TargetArray;  // 00
	TESQuest* pQuest;          // 08
	BGSQuestObjective* pObjective;  // 10
	bool bForceRepath;         // 18

	BSContainer::ForEachResult operator()(TESQuestTarget* apTarget);
};

// src: PC_PDB_2019 0x1405effc0
BSContainer::ForEachResult TargetsUpdater::operator()(TESQuestTarget* apTarget)
{
	BSContainer::ForEachResult eResult = BSContainer::kStop;
	TESQuestTarget* pTarget = apTarget;
	if (apTarget != nullptr && this->pObjective != nullptr)
	{
		ConditionCheckParams paramdata;
		FUN_14072a720(&paramdata);
		FUN_14072a820(&paramdata, this->pQuest);
		// An active objective refreshes the target list and keeps the target when it still has entries.
		if (this->pObjective->cState == 1 &&
			(FUN_1405fb0b0(pTarget, this->pQuest, &paramdata, this->bForceRepath), pTarget->TargetA.size != 0))
		{
			BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* pTargets = this->TargetArray;
			if (!FUN_1405ebe50(pTargets, apTarget))
				FUN_140578e40(pTargets, apTarget);
		}
		else
		{
			BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* pTargets = this->TargetArray;
			unsigned int uiIndex = 0xFFFFFFFF;
			unsigned int uiCount = pTargets->size;
			unsigned int uiPos = 0;

			// Otherwise the target leaves the list; the scan stops at the first match.
			if (uiCount != 0)
			{
				size_t uiOffset = 0;
			scan:
				if (uiIndex != 0xFFFFFFFF)
					goto remove;
				if (*(TESQuestTarget**)((char*)pTargets->pData + uiOffset) == pTarget)
					uiIndex = uiPos;
				++uiPos;
				uiOffset += sizeof(TESQuestTarget*);
				if (uiPos < uiCount)
					goto scan;
			remove:
				if (uiIndex != 0xFFFFFFFF)
					FUN_140579930(pTargets, uiIndex, 1);
			}
		}
	}
	eResult = this->pObjective != nullptr ? BSContainer::kContinue : BSContainer::kStop;
	return eResult;
}
}   // namespace f4m_1405effc0
