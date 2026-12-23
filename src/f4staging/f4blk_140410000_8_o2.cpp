// src/f4staging/f4blk_140410000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140418060
namespace f4m_140418060 {
// src: PC_PDB_2019 0x140418060 (declaration types; members are read and written at byte offsets)

struct TESForm140418060
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (formType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

struct TESBoundObject140418060 : TESForm140418060
{
};

struct TESObjectMISC140418060 : TESBoundObject140418060
{
    enum { kFormType = 0x23 };

    uint8_t unk1b[0x158 - 0x1b];
    void* componentData;  // 158: BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>*
};

struct BGSInventoryItem140418060
{
    TESBoundObject140418060* object;  // 00
    void* stackData;                  // 08

    // BGSInventoryItem::SumStackCounts
    uint32_t FUN_1401a61d0() const;
};

// BGSTypedFormValuePair::GetFormValue
uint32_t FUN_140154f60(void* array, const TESForm140418060* form);

// Lambda: add up how many of the captured component the inventory's misc items hold.
struct CountComponent140418060
{
    TESForm140418060*& component;
    bool& countAll;
    uint32_t& total;

    uint32_t FUN_140418060(const BGSInventoryItem140418060& item);
};

uint32_t CountComponent140418060::FUN_140418060(const BGSInventoryItem140418060& item)
{
    TESForm140418060* form = item.object;
    TESObjectMISC140418060* misc = (form && form->formType == TESObjectMISC140418060::kFormType)
        ? form->As<TESObjectMISC140418060>() : 0;
    if (misc) {
        uint32_t value = FUN_140154f60(misc->componentData, component);
        uint32_t count = countAll ? value : (value < 1 ? value : 1);
        total += item.FUN_1401a61d0() * count;
    }
    return 1;  // continue
}
}   // namespace f4m_140418060

// @f4 0x1404180e0
namespace f4m_1404180e0 {
// src: PC_PDB_2019 0x1404180e0
// `anonymous namespace'::GetActorValueStorage

class ActorValueStorage {
public:
    char data[8];
};

class BSExtraData {
public:
    void* vtable;
    void* field08;
    void* field10;
    ActorValueStorage storage;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t readers;
};

struct LockRef {
    BSReadWriteLock* pLock;
    void ReadLock() const { pLock->LockForRead(); }
    void ReadUnlock() const { if (pLock) pLock->UnlockRead(); }
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    char entries[0x18];
};

class ExtraDataList {
public:
    void* vtable;
    BaseExtraList base;
    BSReadWriteLock lock;
};

class TESObjectREFR {
public:
    char earlierFields[0x100];
    ExtraDataList* spExtraList;
};

ActorValueStorage* FUN_1404180e0(const TESObjectREFR& arReference)
{
    ExtraDataList* pExtraList = arReference.spExtraList;
    LockRef ref = { &pExtraList->lock };
    ref.ReadLock();
    BSExtraData* pExtra = pExtraList->base.GetExtraData(0xc2);
    ref.ReadUnlock();
    return pExtra ? &pExtra->storage : nullptr;
}
}   // namespace f4m_1404180e0

// @f4 0x140418290
namespace f4m_140418290 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

struct BSAutoReadLock
{
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock)
    {
        pLock = &arLock;
        pLock->LockForRead();
    }

    void Leave()
    {
        if (pLock)
            pLock->UnlockRead();
    }
};

class BGSKeyword;

struct LinkedRefEntry
{
    BGSKeyword* pKeyword;
    uint64_t pRef;
};

struct LinkedRefArray
{
    uint32_t uiCapacityAndFlags;
    uint32_t uiPad04;
    union
    {
        LinkedRefEntry* pHeap;
        LinkedRefEntry aLocal[1];
    };
    uint32_t uiSize;

    LinkedRefEntry* begin()
    {
        if (!uiSize)
            return 0;
        if (uiCapacityAndFlags & 0x80000000u)
            return aLocal;
        return pHeap;
    }

    LinkedRefEntry* end()
    {
        if (!uiSize)
            return 0;
        LinkedRefEntry* pBase = (uiCapacityAndFlags & 0x80000000u) ? aLocal : pHeap;
        return pBase + uiSize;
    }
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cType;
};

class ExtraLinkedRef : public BSExtraData
{
public:
    LinkedRefArray kLinkedRefs;
};

class BaseExtraList
{
public:
    bool HasExtra(uint8_t acType) const;
    BSExtraData* GetExtraData(uint8_t acType) const;

    void* pHead;
    void* pPresenceBitfield;
    uint64_t unk10;
};

class ExtraDataList
{
public:
    uint64_t unk00;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;

    bool HasType(uint8_t acType) const
    {
        BSAutoReadLock kLock;
        kLock.Enter(ExtraRWLock);
        bool bHas = ExtraData.HasExtra(acType);
        kLock.Leave();
        return bHas;
    }

    BSExtraData* GetByType(uint8_t acType) const
    {
        BSAutoReadLock kLock;
        kLock.Enter(ExtraRWLock);
        BSExtraData* pExtra = ExtraData.GetExtraData(acType);
        kLock.Leave();
        return pExtra;
    }
};

struct SafeLinkVisitor
{
    bool* pRetval;
    BGSKeyword** ppLodLink;
};

struct SafeLinkVisitContext
{
    SafeLinkVisitor* pVisitor;
    ExtraLinkedRef* pExtra;
    bool* pContinue;
};

void FUN_14041be80(LinkedRefArray* apArray, SafeLinkVisitContext* apContext);

extern BGSKeyword* DAT_1459d7038;

namespace {

// src: PC_PDB_2019 0x140418290
bool HasSafeLinkData(const ExtraDataList& arExtra)
{
    bool bretval = true;
    if (!arExtra.HasType(0x50) && !arExtra.HasType(0x51))
        return bretval;

    BGSKeyword* plodlink = DAT_1459d7038;
    if (plodlink)
    {
        SafeLinkVisitor kVisitor = { &bretval, &plodlink };
        ExtraLinkedRef* pLinkedRef = static_cast<ExtraLinkedRef*>(arExtra.GetByType(0x50));
        if (pLinkedRef)
        {
            bool bContinue = true;
            SafeLinkVisitContext kContext = { &kVisitor, pLinkedRef, &bContinue };
            FUN_14041be80(&pLinkedRef->kLinkedRefs, &kContext);
        }

        if (bretval)
        {
            ExtraLinkedRef* pLinkedRefChildren = static_cast<ExtraLinkedRef*>(arExtra.GetByType(0x51));
            if (pLinkedRefChildren)
            {
                LinkedRefEntry* it = pLinkedRefChildren->kLinkedRefs.begin();
                LinkedRefEntry* end = pLinkedRefChildren->kLinkedRefs.end();
                for (; it != end; ++it)
                {
                    if (it->pKeyword != plodlink)
                    {
                        bretval = false;
                        break;
                    }
                }
            }
        }
    }
    else
    {
        bretval = false;
    }

    return bretval;
}

} // namespace
}   // namespace f4m_140418290

// @f4 0x140418490
namespace f4m_140418490 {
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

class NiTimeController;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class NiParticles;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void* IsNode();
    virtual const void* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeom();
    virtual void* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->pBaseRTTI)
        {
            if (rtti == apRTTI)
                return true;
        }
        return false;
    }

    unsigned int m_uiRefCount;
};

class NiObjectNET : public NiObject
{
public:
    bool HasControllers() const
    {
        bool bResult = false;
        if (m_spControllers)
            bResult = true;
        return bResult;
    }

    const char* m_kName;
    NiTimeController* m_spControllers;
    void* pExtra;
};

class NiProperty : public NiObjectNET
{
};

class NiAVObject : public NiObjectNET
{
};

class BSTriShape : public NiAVObject
{
public:
    char pad28[0x130 - 0x28];
    NiProperty* spProperties[2];
};

extern const NiRTTI DAT_145c0a1f8;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

inline bool NiIsKindOf(const NiRTTI* apRTTI, const NiObject* apObject)
{
    return apObject && apObject->IsKindOf(apRTTI);
}

struct HideCheckClosure
{
    bool& bCanHide;
    bool& bHasTriShape;
};

// <lambda_1c3e61f1d25eb475644b6bdcfd859f32>::operator() in TESObjectREFR.cpp
BSVisit::BSVisitControl FUN_140418490(HideCheckClosure* closure, NiAVObject* ap3D)
{
    closure->bCanHide = closure->bCanHide && !ap3D->IsParticlesGeom();
    closure->bCanHide = closure->bCanHide && !ap3D->IsSwitchNode();
    closure->bCanHide = closure->bCanHide && !NiIsKindOf(&DAT_145c0a1f8, ap3D);
    closure->bCanHide = closure->bCanHide && !ap3D->m_spControllers;

    BSTriShape* triShape = ap3D->IsTriShape();
    if (closure->bCanHide && triShape)
    {
        closure->bHasTriShape |= true;
        NiProperty* effect = triShape->spProperties[1];
        if (effect)
            closure->bCanHide = !effect->HasControllers();
        if (closure->bCanHide)
        {
            NiProperty* shader = triShape->spProperties[0];
            if (shader)
                closure->bCanHide = !shader->HasControllers();
        }
    }

    closure->bHasTriShape = closure->bHasTriShape || ap3D->IsTriShape();

    return closure->bCanHide ? BSVisit::BSVISIT_CONTINUE : BSVisit::BSVISIT_STOP;
}
}   // namespace f4m_140418490

// @f4 0x1404185f0
namespace f4m_1404185f0 {
extern "C" bool FUN_142809e30(void* self);
extern "C" void FUN_14285c4d0(void* self);

struct Obj_1404185f0 {
    uint8_t unk00[0x17C];
    uint8_t unk17C;
};

extern "C" void FUN_1404185f0(Obj_1404185f0* self, uint8_t flag)
{
    if (self == nullptr) {
        return;
    }
    if (FUN_142809e30(self)) {
        if (self->unk17C == flag) {
            FUN_14285c4d0(self);
            self->unk17C = (flag == 0) ? 1 : 0;
        }
    }
}
}   // namespace f4m_1404185f0

// @f4 0x140418650
namespace f4m_140418650 {
extern "C" bool FUN_14014f320(void* self);
extern "C" uint32_t FUN_1401a61d0(void* self);

extern "C" uint32_t FUN_140418650(uint32_t** out, void* arg)
{
    void* obj = *reinterpret_cast<void**>(arg);
    if (FUN_14014f320(obj)) {
        uint32_t value = FUN_1401a61d0(arg);
        *(*out) = value;
        return 0;
    }
    return 1;
}
}   // namespace f4m_140418650

// @f4 0x1404186c0
namespace f4m_1404186c0 {
struct NameHolder_1404186c0
{
    const char* unk00;                  
};

struct NameProvider_1404186c0
{
    virtual void unk00(); virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual void unk20(); virtual void unk28(); virtual void unk30(); virtual void unk38();
    virtual void unk40(); virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70(); virtual void unk78();
    virtual void unk80(); virtual void unk88(); virtual void unk90(); virtual void unk98();
    virtual void unka0(); virtual void unka8(); virtual void unkb0(); virtual void unkb8();
    virtual void unkc0(); virtual void unkc8(); virtual void unkd0(); virtual void unkd8();
    virtual void unke0(); virtual void unke8(); virtual void unkf0(); virtual void unkf8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158();
    virtual void unk160(); virtual void unk168(); virtual void unk170(); virtual void unk178();
    virtual void unk180(); virtual void unk188(); virtual void unk190(); virtual void unk198();
    virtual void unk1a0(); virtual void unk1a8(); virtual void unk1b0(); virtual void unk1b8();
    virtual void unk1c0(); virtual void unk1c8();
    virtual const char* unk1d0();

    uint64_t field08;                     
    uint32_t field10;                     
    uint32_t unk14;                     
};

struct Context_1404186c0
{
    NameHolder_1404186c0* unk00;        
    NameProvider_1404186c0* field08;      
};

struct Object_1404186c0
{
    char unk00[0x100];                  
    const char* unk100;                 
    uint32_t unk108;                    
};

struct Object2_1404186c0
{
    const char* unk00;
};

extern char DAT_142c4bb83;
extern char DAT_142c894a8;

int FUN_14042e5f0(Object_1404186c0* buffer, const char* format, ...);
Object2_1404186c0* FUN_141b41e70(Object2_1404186c0* str, const char* text);

void FUN_1404186c0(Context_1404186c0* context, Object2_1404186c0* output)
{
    Object_1404186c0 buffer;
    buffer.unk100 = 0;
    buffer.unk108 = 0;

    NameProvider_1404186c0* provider = context->field08;
    const uint32_t value = provider->unk14;
    const char* name = provider->unk1d0();

    const char* subject = context->unk00->unk00;

    FUN_14042e5f0(&buffer, &DAT_142c894a8, subject, name, value);

    const char* text = buffer.unk100 != 0 ? buffer.unk100 : &DAT_142c4bb83;
    FUN_141b41e70(output, text);
}
}   // namespace f4m_1404186c0

// @f4 0x140418760
namespace f4m_140418760 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140418760(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140418760

// @f4 0x1404187e0
namespace f4m_1404187e0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404187e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404187e0

// @f4 0x140418860
namespace f4m_140418860 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140418860(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140418860

// @f4 0x1404188e0
namespace f4m_1404188e0 {
extern void* DAT_1458d0800;

void FUN_14010d0b0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404188e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14010d0b0(static_cast<char*>(DAT_1458d0800) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404188e0

// @f4 0x140418960
namespace f4m_140418960 {
extern void* DAT_1458cf070;

void FUN_14010ced0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140418960(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14010ced0(static_cast<char*>(DAT_1458cf070) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140418960

// @f4 0x1404189f0
namespace f4m_1404189f0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1404189f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404189f0

// @f4 0x140418a40
namespace f4m_140418a40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140418a40(ManagedObject* const& object)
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
}   // namespace f4m_140418a40

// @f4 0x140418ac0
namespace f4m_140418ac0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140418ac0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140418ac0

// @f4 0x140418ae0
namespace f4m_140418ae0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140418ae0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140418ae0

// @f4 0x140418b70
namespace f4m_140418b70 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140418b70(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140418b70

// @f4 0x140418bc0
namespace f4m_140418bc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140418bc0(ManagedObject* const& object)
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
}   // namespace f4m_140418bc0

// @f4 0x140418c20
namespace f4m_140418c20 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140418c20(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140418c20

// @f4 0x140418c40
namespace f4m_140418c40 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140418c40(void* object) {
    FUN_1400ee6d0(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_140418c40

// @f4 0x140418c70
namespace f4m_140418c70 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140418c70(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140418c70

// @f4 0x140418c90
namespace f4m_140418c90 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140418c90(void* object) {
    FUN_140109b50(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_140418c90

// @f4 0x140418d30
namespace f4m_140418d30 {
class TESForm;
class FormEntryArray;

struct FormEntry140418d30 {
    TESForm* form;
};

struct FormTypeCollector140418d30 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140418d30* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140418d30(FormTypeCollector140418d30* collector, const FormEntry140418d30& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140418d30

// @f4 0x140418d70
namespace f4m_140418d70 {
void FUN_1400115b0(void* apArg1);

int FUN_140418d70(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140418d70

// @f4 0x140418db0
namespace f4m_140418db0 {
struct InventoryItem;
struct InventoryCandidate
{
    uint32_t quantity;
    InventoryItem* item;
};

struct InventoryCriteria
{
    void* filter;
    InventoryCriteria* next;
    void* fallbackFilter;
    void* owner;
    uint32_t quantity;
};

struct InventorySearch
{
    InventoryItem* item;
    InventoryCriteria* criteria;
};

struct InventoryResult
{
    void* reference;
    void* match;
    uint32_t status;
};

struct InventoryVisitor
{
    InventorySearch* search;
    InventoryResult* result;
};

void FUN_14041fd20(InventorySearch* search, InventoryResult* result);

uint32_t FUN_140418db0(InventoryVisitor* visitor, const InventoryCandidate* candidate)
{
    uint32_t status = 1;
    if (candidate)
    {
        InventorySearch* search = visitor->search;
        InventoryItem* item = candidate->item;
        const uint32_t quantity = candidate->quantity;
        search->item = item;
        InventoryCriteria* criteria = search->criteria;
        if (criteria)
            criteria->quantity = quantity < status ? status : quantity;

        InventoryResult* result = visitor->result;
        FUN_14041fd20(visitor->search, result);
        status = result->status;
    }
    return status;
}
}   // namespace f4m_140418db0

// @f4 0x140418e80
namespace f4m_140418e80 {
struct MemoryManager;
struct BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSXFlags* FUN_141cade40(void* storage);

BSXFlags* FUN_140418e80()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
    return storage ? FUN_141cade40(storage) : 0;
}
}   // namespace f4m_140418e80

// @f4 0x140418ee0
namespace f4m_140418ee0 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* FUN_141cade40(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* FUN_140418ee0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_141cade40(storage);
    }
    return nullptr;
}
}   // namespace f4m_140418ee0

// @f4 0x140418f70
namespace f4m_140418f70 {
extern "C" uint8_t FUN_14041fbd0(int64_t a1, int64_t *a2);

static inline void Help_1(uint64_t * slot, uint64_t form, uint32_t count, uint32_t result)
{
    int64_t node;
        *slot = form;
        node = (int64_t)slot[1];
        if (node != 0) {
            if (count < result)
                count = result;
            *(uint32_t *)(node + 0x20) = count;
        }
}

uint32_t FUN_140418f70(int64_t *a1, int *a2)
{
    uint32_t result = 1;
    if (a2 != (int *)0x0) {
        {
          uint64_t form = *(uint64_t *)(a2 + 2);
          uint64_t *slot = (uint64_t *)*a1;
          {
            uint32_t count = (uint32_t)*a2;
            
            Help_1(slot, form, count, result);
          }
        }
        int64_t *item = (int64_t *)*a1;
        int64_t owner = a1[1];
        if (*((int64_t *)((int64_t *)(owner + 8))) == 0 || *((int64_t *)((int64_t *)(owner + 8))) == *item) {
            FUN_14041fbd0((int64_t)item, (((int64_t *)owner)));
        }
        result = (*(uint8_t *)(owner + 0x10) == 0);
    }
    return result;
}
}   // namespace f4m_140418f70
