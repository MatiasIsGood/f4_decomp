// src/f4staging/f4blk_1403f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1403f7040
namespace f4m_1403f7040 {
class BGSKeyword;
class TBO_InstanceData;

class ExtraDataList {
public:
    void AddKeywordOverride(const BGSKeyword& arKeyword, bool abAdd);
    void RemoveKeywordOverride(const BGSKeyword& arKeyword);
    bool GetKeywordOverride(const BGSKeyword& arKeyword, bool& arbAdded) const;
    // Inline in the game; the helper's name is assumed.
    bool HasRemovableKeywordOverride(const BGSKeyword& arKeyword) const {
        bool bAdded = false;
        return GetKeywordOverride(arKeyword, bAdded) && !bAdded;
    }
};

// TESForm and the bases of TESObjectREFR before IKeywordFormBase (0x50 bytes, primary vtable).
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void AddChange(unsigned int auiChangeFlags);   // 0x68

    char pad08[0x48];
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;   // 0x08
};

class TESObjectREFR : public TESForm, public IKeywordFormBase {
public:
    void AddKeyword(const BGSKeyword* apKeyword);
    void PostKeywordsModified();

    char pad58[0xa8];
    ExtraDataList* spExtraList;   // 0x100
};

// src: PC_PDB_2019 0x1403f7040
void TESObjectREFR::AddKeyword(const BGSKeyword* apKeyword)
{
    if (!apKeyword)
        return;
    if (!HasKeyword(apKeyword, 0)) {
        spExtraList->AddKeywordOverride(*apKeyword, true);
        AddChange(0x80000000);
        return PostKeywordsModified();
    }
    if (spExtraList->HasRemovableKeywordOverride(*apKeyword)) {
        spExtraList->RemoveKeywordOverride(*apKeyword);
        PostKeywordsModified();
    }
}
}   // namespace f4m_1403f7040

// @f4 0x1403f70e0
namespace f4m_1403f70e0 {
// addr: 0x1403f70e0
// src: reasoned (keyword override toggle on a reference)

struct Keyword_1403f70e0;
struct ExtraList_1403f70e0;

struct KeywordSource_1403f70e0 {
    virtual void v00();
    virtual bool HasKeyword(const Keyword_1403f70e0* kw, void* extra);
};

struct Ref_1403f70e0 {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void MarkChanged(uint32_t flags);

    uint8_t pad08[0x48];
    KeywordSource_1403f70e0 src50;
    uint8_t pad58[0xa8];
    ExtraList_1403f70e0* extra100;
};

void FUN_1400899e0(ExtraList_1403f70e0* list, const Keyword_1403f70e0& kw, bool flag);
bool FUN_140089bc0(ExtraList_1403f70e0* list, const Keyword_1403f70e0& kw, bool& out);
void FUN_140089b00(ExtraList_1403f70e0* list, const Keyword_1403f70e0& kw);
void FUN_1403f71a0(Ref_1403f70e0* ref);

void FUN_1403f70e0(Ref_1403f70e0* self, const Keyword_1403f70e0* kw)
{
    if (kw) {
        if (self->src50.HasKeyword(kw, 0)) {
            FUN_1400899e0(self->extra100, *kw, false);
            self->MarkChanged(0x80000000);
        } else {
            bool v = false;
            if (!FUN_140089bc0(self->extra100, *kw, v) || !v)
                return;
            FUN_140089b00(self->extra100, *kw);
        }
        FUN_1403f71a0(self);
    }
}
}   // namespace f4m_1403f70e0

// @f4 0x1403f7180
namespace f4m_1403f7180 {
// Reasoned: picks one of two implementations by the flag.
struct FUN_1403f7180_Owner
{
    void FUN_1403f7040(void* value);
    void FUN_1403f70e0(void* value);
    void FUN_1403f7180(void* value, bool flag);
};

void FUN_1403f7180_Owner::FUN_1403f7180(void* value, bool flag)
{
    if (flag)
        FUN_1403f7040(value);
    else
        FUN_1403f70e0(value);
}
}   // namespace f4m_1403f7180

// @f4 0x1403f71a0
namespace f4m_1403f71a0 {
class Actor;
class TESFurniture;
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 0 };

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BaseExtraList
{
public:
    bool RemoveExtra(unsigned char aucType) throw();
    void* pHead;
    void* pTail;
    void* pFlags;
};

class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char aucType)
    {
        BSAutoWriteLock lock(ExtraRWLock);
        return BaseList.RemoveExtra(aucType);
    }
    void CreateFurnitureEntryData(const IKeywordFormBase& arKeywords, IO_TASK_PRIORITY aePriority);

    uint64_t uiRefCount;
    BaseExtraList BaseList;
    BSReadWriteLock ExtraRWLock;
};

class RefBases20 { public: virtual ~RefBases20(); char pad[0x28]; };

class TESObjectREFR : public TESForm, public RefBases20, public IKeywordFormBase
{
public:
    void PostKeywordsModified();
    bool IsFurniture() const;
    char pad58[0xa8];
    ExtraDataList* spExtraList;
    char pad108[8];
};

class Actor : public TESObjectREFR
{
public:
    bool QFlag1() const { return (uiFlags >> 1) & 1; }
    char pad110[0x32c];
    uint32_t uiFlags;
};

class FurnitureBases { public: virtual ~FurnitureBases(); char pad[0xd0]; };
class TESFurniture : public FurnitureBases, public IKeywordFormBase {};

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
    TESFurniture* GetDefaultFrameFurniture();
}

// src: PC_PDB_2019 0x1403f71a0
// After a keyword change: drop the reference's furniture entry data when it is furniture, a flagged actor or an actor
// in power armor, rebuild it from the power armor frame's keywords or its own, then mark the form changed.
void TESObjectREFR::PostKeywordsModified()
{
    Actor* pActor = (cFormType == 0x41) ? static_cast<Actor*>(this) : 0;
    bool bPowerArmor = pActor && PowerArmor::QActorInPowerArmor(*pActor);
    if (IsFurniture() || (pActor && (pActor->QFlag1() || bPowerArmor)))
    {
        spExtraList->RemoveExtra(0xd4);
        const IKeywordFormBase* pKeywords = bPowerArmor ? static_cast<const IKeywordFormBase*>(PowerArmor::GetDefaultFrameFurniture()) : static_cast<const IKeywordFormBase*>(this);
        if (pKeywords)
            spExtraList->CreateFurnitureEntryData(*pKeywords, IO_TASK_PRIORITY_DEFAULT);
    }
    AddChange((int)0x80000000);
}
}   // namespace f4m_1403f71a0

// @f4 0x1403f7280
namespace f4m_1403f7280 {
struct FUN_1403f7280_Part;
void FUN_14009b670(FUN_1403f7280_Part* part, void* value);
void FUN_14009b5d0(FUN_1403f7280_Part* part, void* value);

// Reasoned: one of two operations on the part at 0x100, chosen by the flag.
struct FUN_1403f7280_Owner
{
    void FUN_1403f7280(void* value, bool flag);

    uint8_t             unk000[0x100];
    FUN_1403f7280_Part* part; // 0x100
};

void FUN_1403f7280_Owner::FUN_1403f7280(void* value, bool flag)
{
    if (flag)
        FUN_14009b670(part, value);
    else
        FUN_14009b5d0(part, value);
}
}   // namespace f4m_1403f7280

// @f4 0x1403f7380
namespace f4m_1403f7380 {
extern "C" {
    extern void* DAT_1459d70a8;
}

struct TargetStruct {
    uint64_t unk00[0x70];
    void* ptr_e0;
};

struct OtherStruct {
    uint64_t unk00[0xe0 / 8];
    void* ptr_e0;
};

extern "C" bool FUN_1403f7380(OtherStruct* self) {
    void* target = self->ptr_e0;
    bool result = (DAT_1459d70a8 == target);
    return result;
}
}   // namespace f4m_1403f7380

// @f4 0x1403f73a0
namespace f4m_1403f73a0 {
uint64_t FUN_14006b2a0();

bool FUN_1403f73a0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t callResult1 = FUN_14006b2a0();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0xd8);
    return value1 == value3;
}
}   // namespace f4m_1403f73a0

// @f4 0x1403f73d0
namespace f4m_1403f73d0 {
uint64_t FUN_14006b2a0();

bool FUN_1403f73d0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t callResult1 = FUN_14006b2a0();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0xe0);
    return value1 == value3;
}
}   // namespace f4m_1403f73d0

// @f4 0x1403f7400
namespace f4m_1403f7400 {
class TESObjectREFR;

bool FUN_1403f7400(const TESObjectREFR*)
{
    return false;
}
}   // namespace f4m_1403f7400

// @f4 0x1403f74a0
namespace f4m_1403f74a0 {
uint64_t FUN_1400996d0(uint64_t);

bool FUN_1403f74a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
    FUN_1400996d0(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    return value3 != static_cast<uint64_t>(0);
}
}   // namespace f4m_1403f74a0

// @f4 0x1403f74d0
namespace f4m_1403f74d0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1403f74d0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1403f74d0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1403f74d0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1403f74d0 {
    explicit ReadLockGuard1403f74d0(ReadWriteLock1403f74d0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1403f74d0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1403f74d0* lock;
};

struct ExtraData1403f74d0;
struct ExtraDataEntries1403f74d0 {
    void* head;
};
// Find the entry of a type.
ExtraData1403f74d0* FUN_140080680(ExtraDataEntries1403f74d0* entries, uint8_t type) throw();

// The extra-data list of a reference: entries, then their lock.
struct ExtraDataList1403f74d0 {
    void* vftable;                       // 00
    ExtraDataEntries1403f74d0 entries;   // 08
    char pad10[0x10];
    ReadWriteLock1403f74d0 lock;         // 20

    ExtraData1403f74d0* GetByType(uint8_t type)
    {
        ReadLockGuard1403f74d0 guard(&lock);
        return FUN_140080680(&entries, type);
    }
};

struct ObjectReference1403f74d0 {
    char pad00[0x100];
    ExtraDataList1403f74d0* extraList;  // 100

    ExtraData1403f74d0* FUN_1403f74d0();
};

// The reference's extra data of type 0xA9, if any.
ExtraData1403f74d0* ObjectReference1403f74d0::FUN_1403f74d0()
{
    return extraList->GetByType(0xa9);
}
}   // namespace f4m_1403f74d0

// @f4 0x1403f7520
namespace f4m_1403f7520 {
// src: PC_PDB_2019 0x1403f7520

class BSInputEnableLayer { public: unsigned int m_uiUserEvent; };
class ExtraDataList {};
class BSInputEnableManager {};

struct DisableLambda { char const** reason; void* self; };
struct DisableFunctor { void* vptr; DisableLambda* lambda; };

extern "C" {
    unsigned int FUN_141b22460(void* p);
    void FUN_141b0f450(void* a, unsigned int* b);
    void FUN_141b0f2e0(void* cbuf, void* p, bool clear);
    void FUN_14009aca0(ExtraDataList* self, void* out);
    void FUN_14009abb0(ExtraDataList* self, void const* in);
    bool FUN_141b22180(BSInputEnableManager* self, void* out, void const* fn);
    void FUN_141b21ea0(BSInputEnableManager* self, unsigned int, unsigned int, bool, int);
    extern void* DAT_1458d0780;
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
    extern char DAT_142c894e0[];
}

class LayerPtr {
public:
    BSInputEnableLayer* ptr;
    LayerPtr() throw() : ptr(0) {}
    ~LayerPtr() throw() {
        BSInputEnableLayer* p = ptr;
        if (p && FUN_141b22460(p) == 0) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, p, false);
        }
    }
    operator bool() const throw() { return ptr != 0; }
};

class TESObjectREFR {
public:
    void** vtbl;
    char pad0[0x100 - 8];
    ExtraDataList* pExtraList;
    void DisableInputForPlayer(char const* reason, unsigned int flags) throw();
};

void TESObjectREFR::DisableInputForPlayer(char const* reason, unsigned int flags) throw()
{
    LayerPtr penableLayer;
    FUN_14009aca0(this->pExtraList, &penableLayer);

    if (!penableLayer) {
        DisableLambda lam;
        lam.reason = &reason;
        lam.self = this;
        DisableFunctor fn;
        fn.vptr = DAT_142c894e0;
        fn.lambda = &lam;
        FUN_141b22180((BSInputEnableManager*)DAT_1458d0780, &penableLayer, &fn);
        if (!penableLayer) return;
        ((void (*)(TESObjectREFR*, unsigned int))vtbl[0x68/8])(this, 0x80000000);
        FUN_14009abb0(this->pExtraList, &penableLayer);
        if (!penableLayer) return;
    }
    FUN_141b21ea0((BSInputEnableManager*)DAT_1458d0780, penableLayer.ptr->m_uiUserEvent, flags, false, 1);
}
}   // namespace f4m_1403f7520

// @f4 0x1403f7750
namespace f4m_1403f7750 {
extern "C" void FUN_1400886f0(void* self, void* arg);

struct VTable_1403f7750 {
    uint64_t unk_field_1[140];
    void* (*func460)(void* self);
};

struct Object_1403f7750 {
    VTable_1403f7750* vtable;
    uint64_t unk_field_2[31];
    void* field100;
};

extern "C" void FUN_1403f7750(Object_1403f7750* self)
{
    void* result = self->vtable->func460(self);
    if (result != nullptr) {
        FUN_1400886f0(self->field100, self);
    }
}
}   // namespace f4m_1403f7750

// @f4 0x1403f7790
namespace f4m_1403f7790 {
struct Node { void* f00; void* target; };
struct Object {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* f68;
    void* f70;
    void* f78;
    void* f80;
    void* f88;
    void* f90;
    void* f98;
    void* fA0;
    void* fA8;
    void* fB0;
    void* fB8;
    void* fC0;
    void* fC8;
    void* fD0;
    void* fD8;
    void* fE0;
    void* fE8;
    Node* node; void* fF8; void* component;
};
extern __declspec(thread) Object* DAT_146a8c720;
extern __declspec(thread) void* DAT_146a8c718;
void* FUN_14008b860(void*);
void FUN_1401e3550(void*, Object*);
void FUN_140088830(void*, void*);
void FUN_1403f7790(Object* object, void* target)
{
    void* current = object == DAT_146a8c720 ? DAT_146a8c718 : (object->node ? object->node->target : 0);
    if (current) {
        if (!target) target = FUN_14008b860(object->component);
        if (target) FUN_1401e3550(target, object);
    } else if (target) {
        FUN_140088830(object->component, target);
    }
}
}   // namespace f4m_1403f7790

// @f4 0x1403f7830
namespace f4m_1403f7830 {
class ExtraDataList;

// Stores an extra-data entry built from the three values in the list.
void FUN_1400985d0(ExtraDataList* list, void* first, void* second, void* third);

// Form with an extra-data list at +0x100; slot 13 records changed save-game data.
class ExtraDataOwner {
public:
    virtual ~ExtraDataOwner();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void AddChange(uint32_t changeFlags);

    ExtraDataList* GetExtraList() { return *reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(this) + 0x100); }

    void FUN_1403f7830(void* first, void* second, void* third);
};

// Marks the form changed, then stores the values in its extra-data list.
void ExtraDataOwner::FUN_1403f7830(void* first, void* second, void* third)
{
    AddChange(0x80000000);
    FUN_1400985d0(GetExtraList(), first, second, third);
}
}   // namespace f4m_1403f7830

// @f4 0x1403f7890
namespace f4m_1403f7890 {
// FUN_1403f7890: hands a_value to the object's data and, when the object has a tracker, records
// a_value in the tracker under the data's current key.

struct DataKey
{
    DataKey() {}

    unsigned int value;
};

struct ObjectData
{
    void FUN_1400986c0(void* a_value);
    DataKey FUN_14008b620();
};

struct ValueTracker
{
    void FUN_1401ad4a0(const DataKey& a_key, void* a_value);
};

struct TrackedObject
{
    void FUN_1403f7890(void* a_value);

    unsigned char pad000[0xf8];
    ValueTracker* tracker;
    ObjectData* data;
};

void TrackedObject::FUN_1403f7890(void* a_value)
{
    if (a_value) {
        data->FUN_1400986c0(a_value);
        if (tracker) {
            tracker->FUN_1401ad4a0(data->FUN_14008b620(), a_value);
        }
    }
}
}   // namespace f4m_1403f7890

// @f4 0x1403f78f0
namespace f4m_1403f78f0 {
void FUN_1403fd150(void*);
void FUN_1403fda00(void*);
void FUN_1403fdc80(void*);
void FUN_140401210(void*);

void FUN_1403f78f0(void* apArg1)
{
    FUN_140401210(apArg1);
    FUN_1403fd150(apArg1);
    FUN_1403fdc80(apArg1);
    FUN_1403fda00(apArg1);
}
}   // namespace f4m_1403f78f0

// @f4 0x1403f7930
namespace f4m_1403f7930 {
extern "C" {
    struct ExtraData;
    struct ExtraDataList;

    ExtraData* FUN_1400985c0(const ExtraDataList* param_list);
}

bool FUN_1403f7930(void* param_rcx)
{
    struct UnkStruct_1403f7930 {
        uint64_t unk_field_1;
        uint64_t unk_field_2;
        uint64_t unk_field_3;
        uint64_t unk_field_4;
        uint64_t unk_field_5;
        uint64_t unk_field_6;
        uint64_t unk_field_7;
        uint64_t unk_field_8;
        uint64_t unk_field_9;
        uint64_t unk_field_10;
        uint64_t unk_field_11;
        uint64_t unk_field_12;
        uint64_t unk_field_13;
        uint64_t unk_field_14;
        uint64_t unk_field_15;
        uint64_t unk_field_16;
        uint64_t unk_field_17;
        uint64_t unk_field_18;
        uint64_t unk_field_19;
        uint64_t unk_field_20;
        uint64_t unk_field_21;
        uint64_t unk_field_22;
        uint64_t unk_field_23;
        uint64_t unk_field_24;
        uint64_t unk_field_25;
        uint64_t unk_field_26;
        uint64_t unk_field_27;
        uint64_t unk_field_28;
        uint64_t unk_field_29;
        uint64_t unk_field_30;
        uint64_t unk_field_31;
        uint64_t unk_field_32;
        ExtraDataList* extraDataList;
    };

    UnkStruct_1403f7930* self = (UnkStruct_1403f7930*)param_rcx;
    return FUN_1400985c0(self->extraDataList) != nullptr;
}
}   // namespace f4m_1403f7930

// @f4 0x1403f7960
namespace f4m_1403f7960 {
class ExtraDataList;
class IAliasFunctor;

void FUN_1400987f0(ExtraDataList* list, IAliasFunctor* functor);

// A placed object; only the extra data list (offset 0x100) is used here.  src: modding community (F4SE TESObjectREFR)
class TESObjectREFR {
public:
    void ForEachAlias(IAliasFunctor* functor);

    ExtraDataList* GetExtraDataList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
};

// Calls the functor for every quest alias that holds this reference.  src: modding community (F4SE 0.6.23)
void TESObjectREFR::ForEachAlias(IAliasFunctor* functor)
{
    FUN_1400987f0(GetExtraDataList(), functor);
}
}   // namespace f4m_1403f7960

// @f4 0x1403f7980
namespace f4m_1403f7980 {
// Callee: looks up one extra-data entry and returns its payload pointer.
void* FUN_14008fb90(void* extraData);

// Reads one extra-data entry from the list owned by this reference.
void* FUN_1403f7980(void* self)
{
    return FUN_14008fb90(*(void**)((uint8_t*)self + 0x100));
}
}   // namespace f4m_1403f7980

// @f4 0x1403f79a0
namespace f4m_1403f79a0 {
struct HandleRefObject_1403f79a0
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

class TESObjectREFR;
struct Ref_1403f79a0;
struct RefData_1403f79a0 { char pad[1]; };

bool FUN_1402c21f0(RefData_1403f79a0* data);
void FUN_140438460(TESObjectREFR** ref);
void FUN_14008faa0(void* a, TESObjectREFR* b);

class TESObjectREFR
{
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
    virtual void v20();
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
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void FUN_1403f79a0(TESObjectREFR* other);

    char pad08[0x20 - 0x08];
    HandleRefObject_1403f79a0 handleRef;   // 0x20
    char pad30[0xb0 - 0x30];
    RefData_1403f79a0* data;               // 0xb0
    uint32_t flags;                        // 0xb8
    char padbc[0x100 - 0xbc];
    void* owner;                           // 0x100
};

struct RefPtr_1403f79a0 { TESObjectREFR* ptr; };
void TESObjectREFR::FUN_1403f79a0(TESObjectREFR* other)
{
    if (other)
    {
        bool ok;
        if (other->data)
            ok = FUN_1402c21f0(other->data);
        else
            ok = (other->flags >> 5) & 1;
        if (ok)
        {
            RefPtr_1403f79a0 sp;
            sp.ptr = this;
            if (sp.ptr)
                _InterlockedIncrement(&sp.ptr->handleRef.refCount);
            FUN_140438460(&sp.ptr);
            TESObjectREFR* p = sp.ptr;
            if (p)
            {
                HandleRefObject_1403f79a0* r = &p->handleRef;
                if ((_InterlockedDecrement(&r->refCount) & 0x3ff) == 0)
                    r->DeleteThis();
            }
        }
    }
    FUN_14008faa0(owner, other);
}
}   // namespace f4m_1403f79a0

// @f4 0x1403f7a40
namespace f4m_1403f7a40 {
extern "C" void FUN_14058e450(void* self, void* obj, uint32_t arg);

extern "C" void FUN_1403f7a40(void* self, uint32_t arg)
{
    void* result = reinterpret_cast<void*(*)(void*)>((*reinterpret_cast<void***>(self))[0x2E0 / 8])(self);
    if (result != nullptr) {
        FUN_14058e450(result, self, arg);
    }
}
}   // namespace f4m_1403f7a40

// @f4 0x1403f7a80
namespace f4m_1403f7a80 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual unsigned __int64 V92();
};

void FUN_14058e450(unsigned __int64, Object*, unsigned int);

void FUN_1403f7a80(Object* apThis)
{
	unsigned __int64 r0 = apThis->V92();
	if (r0)
	{
	FUN_14058e450(r0, apThis, 0);
	}
	unsigned __int64 r2 = apThis->V92();
	if (r2)
	{
	FUN_14058e450(r2, apThis, 5);
	}
	unsigned __int64 r4 = apThis->V92();
	if (r4)
	{
	FUN_14058e450(r4, apThis, 6);
	}
	unsigned __int64 r6 = apThis->V92();
	if (r6)
	{
	FUN_14058e450(r6, apThis, 3);
	return;
	}
}
}   // namespace f4m_1403f7a80
