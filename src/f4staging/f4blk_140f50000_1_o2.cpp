// src/f4staging/f4blk_140f50000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x140f51020
namespace f4m_140f51020 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
};
int FUN_140f51020(const UnknownRecord* record)
{
    return record->unk6c;
}
}   // namespace f4m_140f51020

// @f4 0x140f51030
namespace f4m_140f51030 {
extern const void* const DAT_142d4a128[];
extern uint8_t* FUN_140717820(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeAlarmPackage(uint8_t* fields) {
    FUN_140717820(fields);
    *reinterpret_cast<const void* const**>(fields) = DAT_142d4a128;
    *reinterpret_cast<uint64_t*>(fields + 0xc8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0xd0) = 0;
    return fields;
}
}   // namespace f4m_140f51030

// @f4 0x140f51070
namespace f4m_140f51070 {
extern void FUN_140717820(void *package);
extern const void *const DAT_142d4a128[];

// src: RTTI AlarmPackage; reasoned initialization of its optional reference.
void *InitializeAlarmPackage(void *package, void *reference) {
  FUN_140717820(package);
  uint8_t *data = static_cast<uint8_t *>(package);
  *reinterpret_cast<const void *const **>(data) = DAT_142d4a128;
  *reinterpret_cast<void **>(data + 0xC8) = 0;
  *reinterpret_cast<void **>(data + 0xD0) = 0;
  if (reference)
    *reinterpret_cast<void **>(data + 0xC8) = reference;
  data[0xD8] = 0;
  return package;
}
}   // namespace f4m_140f51070

// @f4 0x140f510d0
namespace f4m_140f510d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct AlarmEntry;

struct AlarmList
{
    AlarmEntry* value;
    AlarmList* next;

    void FUN_1400aa840();
};

struct AlarmPackage
{
    const void* const* dispatch;
    std::aligned_storage<0xc0, 8>::type packageState;
    AlarmList alarms;
};

extern const void* const DAT_142d4a128[];
void FUN_140717890(AlarmPackage* package);

inline void ReleaseListNode(AlarmList* node)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, node, false);
}

void FUN_140f510d0(AlarmPackage* package)
{
    package->dispatch = DAT_142d4a128;
    AlarmList& alarms = package->alarms;
    while (alarms.next)
    {
        AlarmList* remaining = alarms.next->next;
        alarms.next->next = 0;
        AlarmList* detached = alarms.next;
        if (detached)
        {
            detached->FUN_1400aa840();
            ReleaseListNode(detached);
        }
        alarms.next = remaining;
    }
    alarms.value = 0;
    alarms.FUN_1400aa840();
    FUN_140717890(package);
}
}   // namespace f4m_140f510d0

// @f4 0x140f511a0
namespace f4m_140f511a0 {
typedef uint64_t vfunc_t(...);

class AlarmPackage;
class MemoryManager;
class TESForm;
class AlarmPackage {
public:
    virtual void Copy(TESForm * apCopy);
};
class MemoryManager {
    friend class AlarmPackage;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESForm {
public:
    virtual void Copy(TESForm *);
};

extern uint8_t DAT_1436cb140;
extern uint8_t DAT_143794be8;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1400b4ae0(uint8_t *, vfunc_t *, uint8_t *);

int64_t FUN_142936c62(uint8_t *, uint64_t, uint8_t * *, uint8_t * *, uint32_t);

// src: PC_PDB_2019 0x140f511a0
void AlarmPackage::Copy(TESForm * apCopy)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apCopy;
    int64_t *v1;
    uint8_t *this_00;
    uint64_t v2;
    int64_t v3;
    uint64_t *v4;
    uint64_t *v5;

    ((TESForm *)((uint8_t *)self))->TESForm::Copy((TESForm *)(a1));
    v3 = *(int64_t *)(self + 0xd0);
    while (v3 != 0) {
        v3 = *(int64_t *)(*(int64_t *)(self + 0xd0) + 8);
        *(uint64_t *)(*(int64_t *)(self + 0xd0) + 8) = 0;
        this_00 = *(uint8_t **)(self + 0xd0);
        if (this_00 != (uint8_t *)0x0) {
            FUN_1400b4ae0(this_00,(vfunc_t *)0x0, (uint8_t *)0x0);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
        }
        *(int64_t *)(self + 0xd0) = v3;
    }
    *(uint64_t *)(self + 200) = 0;
    v3 = FUN_142936c62(a1,0,(uint8_t **)(&DAT_1436cb140), (uint8_t **)(&DAT_143794be8),0);
    if (v3 != 0) {
        for (v1 = (int64_t *)(v3 + 200); (v1 != (int64_t *)0x0 && (v3 = *v1, v3 != 0)); v1 = (int64_t *)v1[1]) {
            if (*(int64_t *)(self + 200) != 0) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                }
                v4 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x10, 0, false))));
                if (v4 != (uint64_t *)0x0) {
                    v2 = *(uint64_t *)(self + 200);
                    v4[1] = 0;
                    *v4 = v2;
                    v5 = v4;
                }
                else {
                    v5 = (uint64_t *)0x0;
                }
                v5[1] = *(uint64_t *)(self + 0xd0);
                *(uint64_t **)(self + 0xd0) = v5;
                v3 = *v1;
            }
            *(int64_t *)(self + 200) = v3;
        }
    }
    return;
}
}   // namespace f4m_140f511a0

// @f4 0x140f51320
namespace f4m_140f51320 {
struct Object;
struct Result1;

struct Object
{
	char pad00[0xc8];
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_140f51320(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1)
	{
	if (apThis->uc8)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	Result1* v1;
	if (r1)
	{
	unsigned __int64 v0 = apThis->uc8;
	r1->u8 = 0;
	r1->u0 = (unsigned __int64)v0;
	v1 = (Result1*)r1;
	}
	else
	{
	v1 = 0;
	}
	unsigned __int64 v2 = apThis->ud0;
	v1->u8 = v2;
	apThis->ud0 = (unsigned __int64)v1;
	apThis->uc8 = auiArg1;
	return;
	}
	apThis->uc8 = auiArg1;
	}
}
}   // namespace f4m_140f51320

// @f4 0x140f513d0
namespace f4m_140f513d0 {
struct PendingPairStorage
{
    void* first;
    void* second;
};

extern void FUN_140e6d710(PendingPairStorage* pair, void** value, void* context, void* flags);
extern void FUN_140d892e0(void* receiver, void* value);

// src: reasoned name; processes a pending pair and clears the receiver once both entries are empty.
void ProcessPendingPairAndClearReceiver(void* owner, void* value, void* receiver)
{
    PendingPairStorage* pair = reinterpret_cast<PendingPairStorage*>(
        static_cast<char*>(owner) + 0xc8);
    FUN_140e6d710(pair, &value, 0, 0);
    if (!pair->second && !pair->first)
        FUN_140d892e0(receiver, 0);
}
}   // namespace f4m_140f513d0

// @f4 0x140f51430
namespace f4m_140f51430 {
struct FUN_140f51430_Node
{
    void*               item; // 0x00
    FUN_140f51430_Node* next; // 0x08
};

// Reasoned: whether the list at 0xc8 contains the item.
struct FUN_140f51430_Object
{
    bool FUN_140f51430(void* item) const;

    uint8_t            unk00[0xc8];
    FUN_140f51430_Node list; // 0xc8
};

bool FUN_140f51430_Object::FUN_140f51430(void* item) const
{
    const FUN_140f51430_Node* node = &list;
    while (node && node->item != item)
        node = node->next;
    return node != NULL;
}
}   // namespace f4m_140f51430

// @f4 0x140f51460
namespace f4m_140f51460 {
// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiValue, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: PC_PDB_2019
namespace PackageNS
{
    enum CRIME_TYPE
    {
        CRIME_NONE = -1,
    };
}

// src: PC_PDB_2019 (Crime; layout from the code)
class Crime
{
public:
    uint8_t pad00[0x04];
    char cCrimeType;    // 04  src: reasoned name
};

// src: PC_PDB_2019
class ProcessLists
{
public:
    uint16_t GetCrimeIndex(PackageNS::CRIME_TYPE aeType, Crime* apCrime);
};

extern ProcessLists* DAT_1458cee98;     // the process lists singleton

// src: PC_PDB_2019
class TESPackage
{
public:
    virtual ~TESPackage();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad08[0xc8 - 0x08];
};

// src: PC_PDB_2019
class AlarmPackage : public TESPackage
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSSimpleList<Crime*> Crimes;    // c8
    bool bForceGreet;               // d8
};

// src: PC_PDB_2019 0x140f51460
void AlarmPackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESPackage::SaveGame(apSaveGameBuffer);
    uint32_t uiCount = 0;
    const uint32_t uiPosition = apSaveGameBuffer->StartVariableSizedValue();
    for (const BSSimpleList<Crime*>* pNode = &Crimes; pNode; pNode = pNode->m_pkNext) {
        Crime* pCrime = pNode->m_item;
        if (pCrime) {
            const char ccrimeType = pCrime->cCrimeType;
            const uint16_t icrimeIndex = DAT_1458cee98->GetCrimeIndex((PackageNS::CRIME_TYPE)ccrimeType, pCrime);
            apSaveGameBuffer->Write(ccrimeType);
            apSaveGameBuffer->Write(icrimeIndex);
            ++uiCount;
        }
    }
    apSaveGameBuffer->SaveVariableSizedValue(uiCount, uiPosition);
    apSaveGameBuffer->Write(bForceGreet);
}
}   // namespace f4m_140f51460

// @f4 0x140f51580
namespace f4m_140f51580 {
void FUN_141b0f450(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019
namespace PackageNS
{
    enum CRIME_TYPE
    {
        CRIME_NONE = -1,
    };
}

class Crime;

// src: PC_PDB_2019
class ProcessLists
{
public:
    Crime* GetCrimeByIndex(PackageNS::CRIME_TYPE aeType, uint16_t auiIndex);
};

extern ProcessLists* DAT_1458cee98;     // the process lists singleton

// src: PC_PDB_2019
class TESPackage
{
public:
    virtual ~TESPackage();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad08[0xc8 - 0x08];
};

// src: reasoned name (the node constructor, inlined)
template <class T>
__forceinline BSSimpleList<T>* InitNode(void* apMemory, T aItem)
{
    BSSimpleList<T>* pNode = static_cast<BSSimpleList<T>*>(apMemory);
    pNode->m_item = aItem;
    pNode->m_pkNext = 0;
    return pNode;
}

// src: reasoned name (pushes an item to the front of a BSSimpleList, inlined)
template <class T>
__forceinline void AddHead(BSSimpleList<T>& arList, T aItem)
{
    if (arList.m_item) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BSSimpleList<T>), 0, false);
        BSSimpleList<T>* pNode = pMemory ? InitNode(pMemory, arList.m_item) : 0;
        pNode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pNode;
        arList.m_item = aItem;
    } else {
        arList.m_item = aItem;
    }
}

// src: PC_PDB_2019
class AlarmPackage : public TESPackage
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSSimpleList<Crime*> Crimes;    // c8
    bool bForceGreet;               // d8
};

// src: PC_PDB_2019 0x140f51580
void AlarmPackage::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESPackage::LoadGame(apLoadGameBuffer);
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uiCount; ++i) {
        char ccrimeType = 0;
        uint16_t icrimeIndex = 0;
        apLoadGameBuffer->LoadDataEndian(&ccrimeType, sizeof(ccrimeType), sizeof(ccrimeType));
        apLoadGameBuffer->LoadDataEndian(&icrimeIndex, sizeof(icrimeIndex), sizeof(icrimeIndex));
        Crime* pCrime = DAT_1458cee98->GetCrimeByIndex((PackageNS::CRIME_TYPE)ccrimeType, icrimeIndex);
        if (pCrime)
            AddHead(Crimes, pCrime);
    }
    apLoadGameBuffer->LoadDataEndian(&bForceGreet, sizeof(bForceGreet), sizeof(bForceGreet));
}
}   // namespace f4m_140f51580

// @f4 0x140f516d0
namespace f4m_140f516d0 {
void FUN_140152b90();

void FUN_140f516d0(void)
{
    FUN_140152b90();
    return;
}
}   // namespace f4m_140f516d0

// @f4 0x140f516e0
namespace f4m_140f516e0 {
void* FUN_140f516e0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140f516e0

// @f4 0x140f516f0
namespace f4m_140f516f0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f516f0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140f516f0

// @f4 0x140f51720
namespace f4m_140f51720 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f51720(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140f51720

// @f4 0x140f51750
namespace f4m_140f51750 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140f51750(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f51750

// @f4 0x140f517d0
namespace f4m_140f517d0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f517d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f517d0

// @f4 0x140f51880
namespace f4m_140f51880 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f51880(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f51880

// @f4 0x140f518a0
namespace f4m_140f518a0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f518a0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f518a0

// @f4 0x140f518f0
namespace f4m_140f518f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f518f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f518f0

// @f4 0x140f51940
namespace f4m_140f51940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f51940(ManagedObject* const& object)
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
}   // namespace f4m_140f51940

// @f4 0x140f519c0
namespace f4m_140f519c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140f519c0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f519c0

// @f4 0x140f51a00
namespace f4m_140f51a00 {
void FUN_1400115b0(void* apArg1);

int FUN_140f51a00(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f51a00

// @f4 0x140f51a40
namespace f4m_140f51a40 {
struct Form_140f51a40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f51a40
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f51a40** form);

struct Functor_140f51a40
{
    const uint8_t* formType;
    Collector_140f51a40** collector;

    uint32_t operator()(Form_140f51a40** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f51a40(Functor_140f51a40* self, Form_140f51a40** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f51a40

// @f4 0x140f51a80
namespace f4m_140f51a80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*) throw();
void FUN_141b0f2e0(MemoryManager*, void*, bool) throw();
void FUN_1400b4ae0(void*, int, int) throw();

struct BSHandleRefObject {
    virtual void v0() throw();
    virtual void DeleteThis() throw();
    long count;
    __forceinline void DecRefCount() {
        if (!(_InterlockedDecrement(&count) & 0x3ff))
            DeleteThis();
    }
};

struct Actor {
    char pad[0x20];
    BSHandleRefObject refs;
};

template <class T> struct NiPointer {
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer() { if (m_pObject) m_pObject->refs.DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

struct ActorHandle { unsigned value; };

__declspec(noalias) void FUN_140023870(const ActorHandle*, NiPointer<Actor>&) throw();

template <class T> struct BSSimpleList {
    struct Node {
        T item;
        Node* next;
        __forceinline ~Node() { FUN_1400b4ae0(this, 0, 0); }
        static void* operator new(size_t);
        __forceinline static void operator delete(void* p) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
    };
    Node head;

    __forceinline bool IsEmpty() const { return !head.next && !head.item; }
    __forceinline Node* Find(const T& item) {
        for (Node* n = &head; n; n = n->next)
            if (n->item == item)
                return n;
        return 0;
    }
    __forceinline void Remove(const T& item) {
        if (!item || IsEmpty())
            return;
        Node* n = &head;
        Node* prev = &head;
        for (; n; n = n->next) {
            if (n->item == item) {
                if (n == &head) {
                    Node* next = head.next;
                    if (next) {
                        head.next = next->next;
                        head.item = next->item;
                        next->next = 0;
                        delete next;
                    } else {
                        head.item = 0;
                    }
                } else {
                    prev->next = n->next;
                    n->next = 0;
                    delete n;
                }
                return;
            }
            prev = n;
        }
    }
};

struct Crime;

struct TESPackage {
    char pad[0x24];
    unsigned char type;
    char pad2[0xc8 - 0x25];
    BSSimpleList<Crime*> crimes;
};

TESPackage* FUN_140da8e60(Actor*) throw();
void FUN_140d892e0(Actor*, bool) throw();

struct StopActorsRespondingToCrimeVisitor {
    Crime* pCrime;
    __forceinline bool operator()(Actor* a) {
        TESPackage* pkg = FUN_140da8e60(a);
        if (pkg && pkg->type == 0x15) {
            Crime* crime = pCrime;
            if (pkg->crimes.Find(crime)) {
                pkg->crimes.Remove(crime);
                if (pkg->crimes.IsEmpty())
                    FUN_140d892e0(a, false);
            }
        }
        return true;
    }
};

template <class T> struct BSTArray {
    T* data;
    unsigned capacity;
    unsigned pad;
    unsigned count;
    unsigned size() const { return count; }
    T& operator[](unsigned i) { return data[i]; }
};

struct ProcessLists {
    char pad[0xa0];
    BSTArray<ActorHandle>* AllProcessArrays[4];
    void FUN_140f51a80(StopActorsRespondingToCrimeVisitor& aVisitor) const;
};

void ProcessLists::FUN_140f51a80(StopActorsRespondingToCrimeVisitor& aVisitor) const
{
    bool bContinue = true;
    for (unsigned i = 0; i < 4 && bContinue; ++i) {
        BSTArray<ActorHandle>& arr = *AllProcessArrays[i];
        for (unsigned j = 0; j < arr.size() && bContinue; ++j) {
            NiPointer<Actor> spActor;
            FUN_140023870(&arr[j], spActor);
            if (spActor)
                { if (!aVisitor(spActor)) bContinue = false; }
        }
    }
}
}   // namespace f4m_140f51a80

// @f4 0x140f51ca0
namespace f4m_140f51ca0 {
extern "C" void FUN_140023870(void* self, void** out);
extern "C" void* FUN_140da8e60(void* self);
extern "C" void FUN_140f513d0(void* a, void* b, void* c);

struct Cls_140f51ca0 {
    void* unk00;
};

struct RefCounted_140f51ca0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_140f51ca0(Cls_140f51ca0* self, void* a)
{
    void* result = nullptr;
    FUN_140023870(a, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rax = FUN_140da8e60(ptr);
        if (rax != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x24) == 0x15) {
            void* rdx = self->unk00;
            void** node = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xc8);
            if (node != nullptr) {
                do {
                    if (node[0] == rdx) {
                        FUN_140f513d0(rax, rdx, ptr);
                        goto done;
                    }
                    node = reinterpret_cast<void**>(node[1]);
                } while (node != nullptr);
            }
        }
    done:
        RefCounted_140f51ca0* rc = reinterpret_cast<RefCounted_140f51ca0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return true;
}
}   // namespace f4m_140f51ca0

// @f4 0x140f51d40
namespace f4m_140f51d40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AlarmPackage;

void FUN_140f510d0(AlarmPackage* object);  // AlarmPackage's destructor

// src: RTTI (slot 0 of AlarmPackage's vtable, .?AVAlarmPackage@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AlarmPackage* object, unsigned int flags)
{
    FUN_140f510d0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f51d40

// @f4 0x140f51e40
namespace f4m_140f51e40 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f51e40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f51e40

// @f4 0x140f51e90
namespace f4m_140f51e90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f51e90(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f51e90

// @f4 0x140f51ee0
namespace f4m_140f51ee0 {
extern void* DAT_142d4a3b8[]; // ??_7CustomActorPackageData@@6B@

struct CustomActorPackageData_Data
{
    void FUN_1406a6b70();                                         // constructor
    void FUN_1406a6f80(const CustomActorPackageData_Data* other); // copies
    uint8_t data[0x18];
};

struct CustomActorPackageData_Source
{
    uint64_t                    unk00;
    CustomActorPackageData_Data data; // 0x08
};

struct CustomActorPackageData_Package;
CustomActorPackageData_Source* FUN_14071a080(CustomActorPackageData_Package* package); // the package's data

// src: RTTI
class CustomActorPackageData
{
public:
    CustomActorPackageData* FUN_140f51ee0(CustomActorPackageData_Package* package);

    void**                      vtable; // 0x00
    CustomActorPackageData_Data data;   // 0x08
    void*                       unk20;  // 0x20
};

// Constructor: copies the package's data when there is some.
CustomActorPackageData* CustomActorPackageData::FUN_140f51ee0(CustomActorPackageData_Package* package)
{
    vtable = DAT_142d4a3b8;
    data.FUN_1406a6b70();
    unk20 = NULL;
    if (package)
    {
        CustomActorPackageData_Source* source = FUN_14071a080(package);
        if (source)
            data.FUN_1406a6f80(&source->data);
    }
    return this;
}
}   // namespace f4m_140f51ee0

// @f4 0x140f51f50
namespace f4m_140f51f50 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142d4a3b8[];
void FUN_140f52380(Object* apThis);
void FUN_1406a6b90(void* apThis);
void FUN_140e228d0(Object* apThis);

void FUN_140f51f50(Object* apThis)
{
	apThis->pVtable = DAT_142d4a3b8;
	FUN_140f52380(apThis);
	FUN_1406a6b90(&apThis->k8);
	FUN_140e228d0(apThis);
}
}   // namespace f4m_140f51f50

// @f4 0x140f51f90
namespace f4m_140f51f90 {
struct Buffer;
struct PackageData;
struct ProcState;

struct Buffer
{
    virtual void s0();
    virtual void* s1();
    char* m8;
    unsigned int m10;
    unsigned int m14;
};

struct PackageData
{
    uint8_t pad0[0x8];
    unsigned int m8;
    uint8_t padc[0x2c];
    unsigned short m38;
};

struct ProcState
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void* s5();
    virtual void s6(void*, void*);
};

struct VersionSink
{
    volatile unsigned int value;
};

extern unsigned char DAT_142c4bb83[];

unsigned char FUN_140153cc0(void*);
void FUN_1406a7830(void*, void*, void*);
void FUN_1406a7990(void*, void*);
void* FUN_14071a080(void*);
void FUN_140d09b30(void*, const char*, unsigned int);
void FUN_140d0a110(void*, unsigned int);
void* FUN_141b41fe0(void*);

void FUN_140f51f90(char* thisPtr, Buffer* buffer)
{
    void* form = buffer->s1();
    PackageData* pkg = (PackageData*)FUN_14071a080(form);
    unsigned int uiversion = pkg->m38;
    VersionSink sink;
    sink.value = uiversion;
    unsigned int size = buffer->m14 + 4;
    if (size > buffer->m10)
    {
        FUN_140d0a110(buffer, size);
    }
    unsigned int offset = buffer->m14;
    char* data = buffer->m8;
    *(unsigned int*)(data + offset) = uiversion;
    buffer->m14 = size;
    if (FUN_140153cc0(form))
    {
        FUN_1406a7990(thisPtr + 8, buffer);
    }
    else
    {
        FUN_1406a7830(thisPtr + 8, buffer, (char*)pkg + 8);
    }
    if (*(void**)(thisPtr + 0x20) != 0)
    {
        void* name = ((ProcState*)*(void**)(thisPtr + 0x20))->s5();
        const char* str = (const char*)FUN_141b41fe0(name);
        FUN_140d09b30(buffer, str, 0);
        ((ProcState*)*(void**)(thisPtr + 0x20))->s6(buffer, thisPtr);
    }
    else
    {
        FUN_140d09b30(buffer, (const char*)DAT_142c4bb83, 0);
    }
}
}   // namespace f4m_140f51f90
