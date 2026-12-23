// src/f4staging/f4blk_140e20000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <stddef.h>

// @f4 0x140e22180
namespace f4m_140e22180 {
extern "C" {
extern unsigned __int64 DAT_1458cf080;
extern unsigned __int64 DAT_145a73360;
}

struct BGSLoadFormBuffer;
struct TESPackage;
struct ActorPackageData;

extern "C" {
uint32_t FUN_140cde2a0(unsigned __int64 saveLoadGame, uint32_t formId);
void* FUN_140152c90(uint32_t formId);
bool FUN_14011b060(unsigned __int64 dataHandler, uint32_t formId);
void FUN_14071c830(TESPackage* package, void* context);
int FUN_140f02c80(int procedureType);
void FUN_140e22b90(void* buffer, BGSLoadFormBuffer* loadBuffer, TESPackage* package);
}

struct TESForm {
    char pad0[0x1a];
    uint8_t cFormType;                // 0x1a
    char pad1[0xc4 - 0x1b];
    volatile long uiRefCount;         // 0xc4
};

struct TESPackage {
    void** vtable;                    // 0x00
    char pad0[0x14 - 0x08];
    uint32_t iFormID;                 // 0x14
    char pad1[0xc0 - 0x18];
    int32_t ePROCEDURE_TYPE;          // 0xc0
};

struct ActorPackageData {
    void** vtable;
};

struct ActorPackageLoadFormBuffer {
    char storage[0x10];
};

struct ActorPackage {
    BSSpinLock PackageLock;           // 0x00
    TESPackage* pPackage;             // 0x08
    ActorPackageData* pData;          // 0x10
    uint32_t hTarget;                 // 0x18
    int32_t iCurrentProcedureIndex;   // 0x1c
    float fPackageStartTime;          // 0x20
    uint32_t iModifiedPackageFlag;    // 0x24
    uint16_t iModifiedInterruptFlag;  // 0x28
    uint8_t ucActorPackageFlags;      // 0x2a
    uint8_t ucPreferredSpeed;         // 0x2b
};

// ActorPackage::InitLoadGame  // src: PDB 1.10.155
void FUN_140e22180(ActorPackage* thisPtr, BGSLoadFormBuffer* loadBuffer)
{
    thisPtr->PackageLock.Lock();

    if ((thisPtr->ucActorPackageFlags & 1) != 0) {
        uint32_t changedId = FUN_140cde2a0(DAT_145a73360, (uint32_t)thisPtr->pPackage);
        TESForm* form = (TESForm*)FUN_140152c90(changedId);
        if (form != nullptr && form->cFormType == 0x52) {
            thisPtr->pPackage = (TESPackage*)form;
            _InterlockedIncrement(&form->uiRefCount);
        } else {
            thisPtr->pPackage = nullptr;
        }
    } else {
        TESPackage* package = thisPtr->pPackage;
        if (package != nullptr && FUN_14011b060(DAT_1458cf080, package->iFormID)) {
            ((void (**)(TESPackage*, BGSLoadFormBuffer*))thisPtr->pPackage->vtable)[0x13](thisPtr->pPackage, loadBuffer);
        }
    }

    TESPackage* package = thisPtr->pPackage;
    if (package != nullptr) {
        if (package->ePROCEDURE_TYPE == -1)
            FUN_14071c830(package, nullptr);
        int procedureCount = FUN_140f02c80(thisPtr->pPackage->ePROCEDURE_TYPE);
        if (thisPtr->iCurrentProcedureIndex >= procedureCount)
            thisPtr->iCurrentProcedureIndex = procedureCount - 1;
    }

    if (thisPtr->pData != nullptr) {
        ActorPackageLoadFormBuffer loadGameBuffer;
        FUN_140e22b90(&loadGameBuffer, loadBuffer, thisPtr->pPackage);
        ((void (**)(ActorPackageData*, ActorPackageLoadFormBuffer*))thisPtr->pData->vtable)[7](thisPtr->pData, &loadGameBuffer);
    }

    thisPtr->PackageLock.Unlock();
}
}   // namespace f4m_140e22180

// @f4 0x140e222a0
namespace f4m_140e222a0 {
// addr: 0x140e222a0
// src: public PDB 2019 name ActorPackage::FinishLoadGame at 0x140e222a0
class TESDataHandler_140e222a0;
extern TESDataHandler_140e222a0* DAT_1458cf080;
bool FUN_14011b060(TESDataHandler_140e222a0* h, uint32_t id);
class BGSLoadFormBuffer_140e222a0;
class ActorPackageData_140e222a0 { public: virtual void v0(); virtual int GetType(); };
class TESPackage_140e222a0 {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void LoadGame(BGSLoadFormBuffer_140e222a0* buf);
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual const char* GetEditorID();
  char pad0[0x14 - 8]; uint32_t formID; char pad1[0x24 - 0x18]; char type;
  uint32_t GetFormID() const { return formID; }
  char GetPackType() const { return type; }
};
extern const char* DAT_143742e80[];
extern char DAT_142d41b50[];
void FUN_140cd9da0(const char* fmt, ...);
class ActorPackage_140e222a0;
ActorPackageData_140e222a0* FUN_140e228f0(TESPackage_140e222a0* p);
void FUN_140e22530(ActorPackage_140e222a0* self, ActorPackageData_140e222a0* d);
class ActorPackage_140e222a0 {
public:
  char PackageLock[8]; TESPackage_140e222a0* pPackage; ActorPackageData_140e222a0* pData; char pad[0x2a - 0x18]; unsigned char ucActorPackageFlags;
  void FUN_140e222a0(BGSLoadFormBuffer_140e222a0* apLoadGameBuffer);
};
void ActorPackage_140e222a0::FUN_140e222a0(BGSLoadFormBuffer_140e222a0* apLoadGameBuffer)
{
  if (ucActorPackageFlags & 1) {
    ucActorPackageFlags &= 0xfe;
  } else if (pPackage && FUN_14011b060(DAT_1458cf080, pPackage->formID)) {
    pPackage->LoadGame(apLoadGameBuffer);
  }
  if (pData && pPackage && pPackage->GetPackType() != pData->GetType()) {
    FUN_140cd9da0(DAT_142d41b50, pPackage->GetEditorID(), pPackage->GetFormID(), DAT_143742e80[pData->GetType()], DAT_143742e80[pPackage->GetPackType()]);
    FUN_140e22530(this, FUN_140e228f0(pPackage));
  }
}
}   // namespace f4m_140e222a0

// @f4 0x140e223b0
namespace f4m_140e223b0 {
void FUN_140e218b0();

void FUN_140e223b0(void)
{
    FUN_140e218b0();
    return;
}
}   // namespace f4m_140e223b0

// @f4 0x140e223c0
namespace f4m_140e223c0 {
uint64_t FUN_140718fc0(uint64_t);

uint64_t FUN_140e223c0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value2;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(value1 + 0x28);
    *reinterpret_cast<uint16_t*>(arg1 + 0x28) = static_cast<uint16_t>(static_cast<uint32_t>(value4));
    const uint64_t callResult1 = FUN_140718fc0(value1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x2b) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_140e223c0

// @f4 0x140e223f0
namespace f4m_140e223f0 {
struct FlagSource_140e223f0
{
    uint32_t flags;      
    uint32_t mask;       
    uint16_t flags16;    
    uint16_t unk0a;      
    uint8_t value;       
};

struct FlagTarget_140e223f0
{
    uint8_t unk00[0x24];
    uint32_t flags;      
    uint16_t flags16;    
    uint8_t unk2a;
    uint8_t value;       
};

void FUN_140e223f0(FlagTarget_140e223f0* target, FlagSource_140e223f0* source)
{
    if (source == 0)
        return;

    target->flags &= ~source->mask;
    target->flags16 &= (uint16_t)~source->unk0a;
    target->flags |= source->flags;
    target->flags16 |= source->flags16;

    if (source->flags & 0x2000)
        target->value = source->value;
}
}   // namespace f4m_140e223f0

// @f4 0x140e22430
namespace f4m_140e22430 {
extern "C" void FUN_140e22470(void* self);

struct FUN_140e22430_Struct {
    uint64_t unk00;
    void* unk08;
};

struct FUN_140e22430_Ref {
    uint8_t unk00[0xC4];
    volatile long refCount;
};

extern "C" void FUN_140e22430(FUN_140e22430_Struct* self, void* rdx, void* r8, void* r9)
{
    FUN_140e22430_Ref* obj = static_cast<FUN_140e22430_Ref*>(r9);
    if (obj != self->unk08) {
        FUN_140e22470(self);
        _InterlockedIncrement(&obj->refCount);
        self->unk08 = obj;
    }
}
}   // namespace f4m_140e22430

// @f4 0x140e22470
namespace f4m_140e22470 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Process_140e22470 {
    char pad[0x9f8];
    void* pCurrentPackage;
};
extern Process_140e22470* DAT_145aa4388;

struct PackageOwner_140e22470 {
    virtual void dummy0();
    virtual void Notify(void* arg);
};

struct TESPackage {
    virtual ~TESPackage();
    char pad[0xbc];
    volatile long refCount;
    bool GetIsCreated();
    long DecRefCount() { long count = AtomicDecrement(&refCount); return count; }
};

struct ActorPackage_140e22470 {
    BSSpinLock lock;
    TESPackage* pPackage;

    void FUN_140e22470(PackageOwner_140e22470* owner, void* arg);
};

void ActorPackage_140e22470::FUN_140e22470(PackageOwner_140e22470* owner, void* arg)
{
    if (owner)
        owner->Notify(arg);
    lock.Lock();
    if (pPackage) {
        if (DAT_145aa4388 && pPackage == DAT_145aa4388->pCurrentPackage)
            DAT_145aa4388->pCurrentPackage = 0;
        if (pPackage->DecRefCount() == 0 && pPackage->GetIsCreated()) {
            TESPackage* p = pPackage;
            pPackage = 0;
            if (p)
                delete p;
        }
    }
    pPackage = 0;
    lock.Unlock();
}
}   // namespace f4m_140e22470

// @f4 0x140e22530
namespace f4m_140e22530 {
extern "C" void FUN_1400244d0(BSSpinLock* self, uint32_t flag);

struct Cls_140e22530 {
    uint32_t unk00;
    volatile long refCount;
    uint8_t unk08[8];
    void* unk10;
};

extern "C" void FUN_140e22530(Cls_140e22530* self, void* ptr)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(self);
    FUN_1400244d0(lock, 0);
    void* old = self->unk10;
    if (ptr != old) {
        self->unk10 = ptr;
        if (old != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(old, 1);
        }
    }
    long count = self->refCount;
    long next = count - 1;
    if (next == 0) {
        self->unk00 = static_cast<uint32_t>(next);
        _mm_mfence();
        _InterlockedCompareExchange(&self->refCount, next, count);
    } else {
        _InterlockedDecrement(&self->refCount);
    }
}
}   // namespace f4m_140e22530

// @f4 0x140e225b0
namespace f4m_140e225b0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e225b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e225b0

// @f4 0x140e22630
namespace f4m_140e22630 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e22630(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e22630

// @f4 0x140e226c0
namespace f4m_140e226c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e226c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e226c0

// @f4 0x140e226e0
namespace f4m_140e226e0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e226e0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e226e0

// @f4 0x140e22730
namespace f4m_140e22730 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e22730(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e22730

// @f4 0x140e22780
namespace f4m_140e22780 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e22780(ManagedObject* const& object)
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
}   // namespace f4m_140e22780

// @f4 0x140e228d0
namespace f4m_140e228d0 {
// The destructor of ActorPackageData: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class ActorPackageData {
public:
    virtual ~ActorPackageData();
};

ActorPackageData::~ActorPackageData()
{
}
}   // namespace f4m_140e228d0

// @f4 0x140e229c0
namespace f4m_140e229c0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct Object_140e229c0;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);

Object_140e229c0* FUN_140f51ee0(void* memory, void* package);
Object_140e229c0* FUN_140724b20(void* memory);
Object_140e229c0* FUN_140f56900(void* memory);
Object_140e229c0* FUN_140f57490(void* memory);
Object_140e229c0* FUN_140f53380(void* memory);

Object_140e229c0* FUN_140e229c0(int type)
{
    Object_140e229c0* result = 0;

    switch (type)
    {
    case 2:
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false))
            result = FUN_140f53380(memory);
        break;

    case 13:
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, false))
            result = FUN_140f57490(memory);
        break;

    case 14:
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x48, 0, false))
            result = FUN_140f56900(memory);
        break;

    case 16:
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false))
            result = FUN_140724b20(memory);
        break;

    case 18:
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, false))
            result = FUN_140f51ee0(memory, 0);
        break;
    }

    return result;
}
}   // namespace f4m_140e229c0

// @f4 0x140e22b70
namespace f4m_140e22b70 {
struct Link_140e22b70
{
    void* target;           // 0x00
    void* next;             // 0x08
};

Link_140e22b70* FUN_140e22b70(Link_140e22b70* self, void* target)
{
    self->target = target;
    self->next = 0;
    return self;
}
}   // namespace f4m_140e22b70

// @f4 0x140e22b90
namespace f4m_140e22b90 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140e22b90(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140e22b90

// @f4 0x140e22bb0
namespace f4m_140e22bb0 {
// mov eax, dword ptr [rdx]. // src: reasoned name

void* FUN_140e22bb0(void* self, void* a2, void* a3, void* a4)
{
    *(int*)((char*)self + 0) = *(int*)((char*)a2 + 0);
    return self;
}
}   // namespace f4m_140e22bb0

// @f4 0x140e22bc0
namespace f4m_140e22bc0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e22bc0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e22bc0

// @f4 0x140e22c40
namespace f4m_140e22c40 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e22c40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e22c40

// @f4 0x140e22cd0
namespace f4m_140e22cd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e22cd0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e22cd0

// @f4 0x140e22d20
namespace f4m_140e22d20 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry;
struct AssetManager
{
    uint8_t managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* DAT_1438ccfd0;
void FUN_1400041b0(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        FUN_1400041b0(&manager->registry, asset);
        (void)asset->referenceState;
    }
}

bool FUN_140e22d20(Asset* const& entry)
{
    NotifyChangedAsset(entry, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_140e22d20

// @f4 0x140e22da0
namespace f4m_140e22da0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e22da0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e22da0

// @f4 0x140e22dc0
namespace f4m_140e22dc0 {
struct ResourceRegistry;
struct ResourceHandle;

extern ResourceRegistry* DAT_1438ccfd8;

bool FUN_140004050(ResourceRegistry* registry, const ResourceHandle& handle);

bool FUN_140e22dc0(const ResourceHandle& handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e22dc0

// @f4 0x140e22df0
namespace f4m_140e22df0 {
// Marks the actor's weapon drawn (3) or sheathed (0), unless it already wants the other state (4 or 1).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 Actor.h
enum class WEAPON_STATE : uint32_t
{
    kSheathed,
    kWantToDraw,
    kDrawing,
    kDrawn,
    kWantToSheathe,
    kSheathing
};

// src: RTTI (IMovementState)
class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: RTTI (ActorState), members after CommonLibF4 Actor.h
class ActorState : public IMovementState
{
public:
    bool SetWeaponMagicDrawn(bool drawn);   // src: CommonLibF4 Actor.h (ActorState slot 21; vtable from the f4decomp symbol map)

    uint32_t moveMode : 14;           // 08:00
    uint32_t flyState : 3;            // 08:14
    uint32_t lifeState : 4;           // 08:17
    uint32_t knockState : 4;          // 08:21
    uint32_t meleeAttackState : 3;    // 08:25
    uint32_t talkingToPlayer : 1;     // 08:28
    uint32_t forceRun : 1;            // 08:29
    uint32_t forceSneak : 1;          // 08:30
    uint32_t headTracking : 1;        // 08:31
    uint32_t reanimating : 1;         // 0C:00
    WEAPON_STATE weaponState : 3;     // 0C:01
};

bool ActorState::SetWeaponMagicDrawn(bool drawn)
{
    if (weaponState != (drawn ? WEAPON_STATE::kWantToSheathe : WEAPON_STATE::kWantToDraw))
        weaponState = drawn ? WEAPON_STATE::kDrawn : WEAPON_STATE::kSheathed;
    return true;
}
}   // namespace f4m_140e22df0

// @f4 0x140e22e40
namespace f4m_140e22e40 {
// Reasoned: a 3-bit mode in bits 1-3 of the word at 0x0c.
struct FUN_140e22e40_Object
{
    bool FUN_140e22e40(uint32_t mode);

    uint8_t  unk00[0xc];
    uint32_t unk0C_0 : 1; // 0x0c
    uint32_t mode : 3;
    uint32_t unkHigh : 28;
};

bool FUN_140e22e40_Object::FUN_140e22e40(uint32_t value)
{
    mode = value;
    return true;
}
}   // namespace f4m_140e22e40

// @f4 0x140e22e60
namespace f4m_140e22e60 {
struct FlagsHolder_140e22e60
{
    uint64_t unk00;
    uint16_t flags;  
};

uint16_t FUN_140e22e60(FlagsHolder_140e22e60* holder, uint8_t mode)
{
    uint16_t flags = holder->flags & 0x0f3f;

    switch (mode)
    {
    case 1:
        flags |= 0x1000;
        break;
    case 2:
        flags |= 0x0080;
        break;
    case 3:
        flags |= 0x2000;
        break;
    default:
        flags |= 0x0040;
        break;
    }

    return flags;
}
}   // namespace f4m_140e22e60

// @f4 0x140e22eb0
namespace f4m_140e22eb0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc;
    void FUN_140e22eb0(int apArg2, unsigned char apArg3);
};

void Object::FUN_140e22eb0(int apArg2, uint8_t apArg3)
{
    if (apArg3)
    {
        if (apArg2 == 7)
        {
            unsigned int old = this->mc;
            int diff = (int)((old >> 0xe) & 0xf) - 6;
            bool b = diff == 0 || diff == 2;
            int v;
            v = (b != 0);
            v += 7;
            this->mc = (old ^ (v << 0xe)) & 0x3c000 ^ old;
            return;
        }
        if (apArg2 == 6)
        {
            unsigned int old = this->mc;
            unsigned int gun = (old >> 0xe) & 0xf;
            this->mc = (((gun - 7) <= 1 ? 8 : 6) * 0x4000 ^ old) & 0x3c000 ^ old;
            return;
        }
        this->mc &= -0x3c001;
        this->mc |= (apArg2 & 0xf) * 0x4000;
        return;
    }
    if (apArg2 == 7)
    {
        if ((this->mc & 0x3c000) != 0x20000)
        {
            goto L_d3;
        }
        (&this->mc)[0] = (this->mc & 0xfffdbfff) | 0x18000;
        return;
    }
    if (apArg2 == 6)
    {
        if ((this->mc & 0x3c000) == 0x20000)
        {
            this->mc = (this->mc & 0xfffdffff) | 0x1c000;
            return;
        }
        L_d3: ;
    }
    if (apArg2 == (int)(0xf & ((unsigned int)this->mc >> 0xe)))
    {
        auto t1 = this->mc;
        (&this->mc)[0] = t1 & 0xfffc3fff;
    }
}
}   // namespace f4m_140e22eb0

// @f4 0x140e22fb0
namespace f4m_140e22fb0 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	unsigned int uc;
};

extern void* DAT_142d41bb8[];

Object* FUN_140e22fb0(Object* apThis)
{
	apThis->uc = apThis->uc & 0xfff00100;
	apThis->uc = apThis->uc | 0x100100;
	apThis->pVtable = DAT_142d41bb8;
	apThis->u8 = 0x80000000;
	return apThis;
}
}   // namespace f4m_140e22fb0

// @f4 0x140e22fe0
namespace f4m_140e22fe0 {
// Sets the move mode.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (IMovementState)
class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: RTTI (ActorState), members after CommonLibF4 Actor.h
class ActorState : public IMovementState
{
public:
    bool FUN_140e22fe0(uint16_t mode);

    uint32_t moveMode : 14;           // 08:00
    uint32_t flyState : 3;            // 08:14
    uint32_t lifeState : 4;           // 08:17
    uint32_t knockState : 4;          // 08:21
    uint32_t meleeAttackState : 3;    // 08:25
    uint32_t talkingToPlayer : 1;     // 08:28
    uint32_t forceRun : 1;            // 08:29
    uint32_t forceSneak : 1;          // 08:30
    uint32_t headTracking : 1;        // 08:31
};

bool ActorState::FUN_140e22fe0(uint16_t mode)
{
    moveMode = mode;
    return true;
}
}   // namespace f4m_140e22fe0
