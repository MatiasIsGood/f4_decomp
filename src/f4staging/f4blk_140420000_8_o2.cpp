// src/f4staging/f4blk_140420000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>

// @f4 0x140428020
namespace f4m_140428020 {
struct Owner_140428020 {
    void* unk00;                     
    uint32_t unk08;                  
    uint8_t unk0c;                   
    uint8_t unk0d;                   
};

struct Source_140428020 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    void* unk18;                     
    uint32_t unk20;                  
    uint8_t unk24;                   
};

void* FUN_14008a430(void* value);
bool FUN_14042ba40(Owner_140428020* owner, void* effect, void* computed);

int FUN_140428020(Owner_140428020* owner, Source_140428020* source)
{
    if (owner->unk0c != 0)
    {
        void* computed = FUN_14008a430(source->unk18);
        if (!FUN_14042ba40(owner, owner->unk00, computed))
            return 1;
    }

    if (owner->unk0d == 0 || (source->unk24 & 7) != 0)
    {
        uint32_t amount = source->unk20;
        if (amount < 1)
            amount = 1;
        owner->unk08 += amount;
        return 1;
    }

    return 1;
}
}   // namespace f4m_140428020

// @f4 0x140428090
namespace f4m_140428090 {
struct RuntimeType
{
    const char* name;
    const RuntimeType* base;
};

struct SceneObject;
struct SceneDispatch
{
    const void* destroy;
    const void* deleteThis;
    const RuntimeType* (*getRuntimeType)(const SceneObject* object);
    const void* inheritedSlots[42];
    void (*setFlag)(SceneObject* object, bool enabled);
};

struct SceneObject
{
    const SceneDispatch* dispatch;
};

extern const RuntimeType DAT_145fff100;

struct FlagVisitor
{
    bool enabled;

    uint32_t FUN_140428090(SceneObject* object) const;
};

uint32_t FlagVisitor::FUN_140428090(SceneObject* object) const
{
    if (object)
    {
        const RuntimeType* type = object->dispatch->getRuntimeType(object);
        if (type)
        {
            do
            {
                if (type == &DAT_145fff100)
                {
                    object->dispatch->setFlag(object, enabled);
                    return 2;
                }
                type = type->base;
            } while (type);
        }
    }
    return 0;
}
}   // namespace f4m_140428090

// @f4 0x140428100
namespace f4m_140428100 {
extern void* DAT_1459d7480; // the wanted type

// src: reasoned (an object with its type at 0x10)
struct Object_140428100
{
    uint8_t unk00[0x10];
    void*   type; // 0x10
};

// src: modding community (BSScrapArray<Object*>)
class BSScrapArray_140428100 : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    int32_t FUN_140428100(Object_140428100* object);
};

// Collects objects of the wanted type: returns 2 after adding one, 0 for others.
int32_t BSScrapArray_140428100::FUN_140428100(Object_140428100* object)
{
    if (object->type == DAT_1459d7480)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        if (index != 0xFFFFFFFF)
            new (&static_cast<Object_140428100**>(data)[index]) Object_140428100*(object);
        return 2;
    }
    return 0;
}
}   // namespace f4m_140428100

// @f4 0x1404281f0
namespace f4m_1404281f0 {
struct RefObj_1404281f0
{
    virtual ~RefObj_1404281f0() throw();
    long refCount;      // 0x8
};

struct Target_1404281f0
{
    char pad[0x1a];
    uint8_t type;       // 0x1a
};

struct Holder_1404281f0
{
    uint64_t pad;
    RefObj_1404281f0* obj;      // 0x8
};

struct Owner_1404281f0
{
    Target_1404281f0* expected;     // 0x00
    uint32_t index;                 // 0x08
    uint32_t type;                  // 0x0c
    void* result;                   // 0x10

    bool FUN_1404281f0(Target_1404281f0** src);
};

bool FUN_1401a6b10(Target_1404281f0** src, uint32_t index) throw();
void* FUN_1401a61f0(Target_1404281f0** src, int arg) throw();
Holder_1404281f0* FUN_1402f7b50(Holder_1404281f0* out, Target_1404281f0* t, void* arg) throw();
void FUN_1402f7c20(void** dst, Holder_1404281f0* src) throw();

bool Owner_1404281f0::FUN_1404281f0(Target_1404281f0** src)
{
    if (!expected || *src == expected)
    {
        if (FUN_1401a6b10(src, index))
        {
            if (!type || (*src)->type == type)
            {
                Holder_1404281f0 tmp;
                Target_1404281f0* t = *src;
                FUN_1402f7c20(&result, FUN_1402f7b50(&tmp, t, FUN_1401a61f0(src, 0)));
                RefObj_1404281f0* o = tmp.obj;
                if (o && _InterlockedDecrement(&o->refCount) == 0)
                    delete o;
            }
        }
    }
    return result == 0;
}
}   // namespace f4m_1404281f0

// @f4 0x140428290
namespace f4m_140428290 {
extern "C" void FUN_14041fb30(void* self, void* arg);

struct FUN_140428290_Other {
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct FUN_140428290_Struct {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
};

extern "C" bool FUN_140428290(FUN_140428290_Struct* self, FUN_140428290_Other** other)
{
    FUN_140428290_Other* o = *other;
    if (o->unk14 == self->unk00) {
        self->unk05 = 1;
    } else if (self->unk04 == 0) {
        FUN_14041fb30(other, self);
    }
    return self->unk05 == 0;
}
}   // namespace f4m_140428290

// @f4 0x1404282e0
namespace f4m_1404282e0 {
// FindFormIDFunctor::operator()  // src: PDB 1.10.155
struct ExtraDataList;

struct NiRefObject
{
    void* __vftable;             // +0x00
    volatile long m_uiRefCount;  // +0x08
};

struct TESObjectREFR
{
    void* __vftable;                    // +0x00
    char pad_08[0x0C];                  // +0x08
    unsigned int iFormID;               // +0x14
    char pad_18[0x08];                  // +0x18
    NiRefObject BSHandleRefObject;      // +0x20
};

struct BSPointerHandle_TESObjectREFR
{
    unsigned int iBits;
};

struct BSPointerHandleSmartPointer_TESObjectREFR
{
    TESObjectREFR* m_pObject;
};

// ExtraDataList::GetOriginalReferenceHandle  // src: PDB 1.10.155
extern "C" BSPointerHandle_TESObjectREFR* FUN_14008b620(const ExtraDataList* arExtra, BSPointerHandle_TESObjectREFR* href);
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
extern "C" void FUN_14000ac90(BSPointerHandle_TESObjectREFR* handle, BSPointerHandleSmartPointer_TESObjectREFR* spref);

struct FindFormIDFunctor
{
    unsigned int uiSearchForID;  // +0x00
    bool bSkipRefHandleCheck;    // +0x04
    bool bFound;                 // +0x05
};

unsigned int FUN_1404282e0(FindFormIDFunctor* functor, const ExtraDataList* arExtra)
{
    BSPointerHandle_TESObjectREFR handle;
    BSPointerHandleSmartPointer_TESObjectREFR spref;
    unsigned int result = 0;

    BSPointerHandle_TESObjectREFR* handlePtr = FUN_14008b620(arExtra, &handle);
    spref.m_pObject = nullptr;
    FUN_14000ac90(handlePtr, &spref);
    TESObjectREFR* object = spref.m_pObject;
    if (object != nullptr && object->iFormID == functor->uiSearchForID)
        functor->bFound = true;
    result = !functor->bFound;
    if (object != nullptr)
    {
        NiRefObject* refObj = &object->BSHandleRefObject;
        if ((_InterlockedDecrement(&refObj->m_uiRefCount) & 0x3FF) == 0)
        {
            void** vtable = (void**)refObj->__vftable;
            ((void(__fastcall*)(void*))vtable[1])(refObj);
        }
    }
    return result;
}
}   // namespace f4m_1404282e0

// @f4 0x140428360
namespace f4m_140428360 {
extern "C" void FUN_14041fbd0(void* self, void* arg);

struct Obj_140428360 {
    uint64_t unk00;
    void* unk08;
    uint8_t unk10;
};

extern "C" bool FUN_140428360(Obj_140428360* self, void** arg)
{
    void* p = self->unk08;
    if (p == nullptr || p == *arg) {
        FUN_14041fbd0(arg, self);
    }
    return self->unk10 == 0;
}
}   // namespace f4m_140428360

// @f4 0x140428430
namespace f4m_140428430 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

void FUN_14041fd20(unsigned __int64, Object*);

unsigned int FUN_140428430(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14041fd20(auiArg1, apThis);
	return apThis->u10;
}
}   // namespace f4m_140428430

// @f4 0x140428450
namespace f4m_140428450 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* __restrict m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object3
{
    int m0; // +0x0
};

struct Handle
{
    int m0;
    Handle() {}
    Handle(int v) : m0(v) {}
    Handle(const Handle& other) : m0(other.m0) {}
    Handle& operator=(const Handle& other) { m0 = other.m0; return *this; }
};

extern "C" int DAT_1438cce04;
extern "C" void FUN_14000a8a0(void*, void*);
extern "C" void* FUN_1400892e0(void*);
extern "C" Object3* FUN_14008b620(void*, void*);

uint32_t FUN_140428450(Object* apArg1, void* apArg2)
{
    __int64 tmp2;
    int scratch;
    Handle handle;
    if (apArg1->m0 != 0 && (apArg1->m0->m28 & 0x3ff) == 0)
    {
        handle = Handle(DAT_1438cce04);
    }
    else
    {
        FUN_14000a8a0(&scratch, (apArg1->m0));
        handle = Handle(scratch);
    }
    Object3* result = (Object3*)(FUN_14008b620(apArg2, &tmp2));
    if (result->m0 == handle.m0)
    {
        void* __restrict data = FUN_1400892e0(apArg2);
        (&apArg1->m10)[0] = 0;
        apArg1->m8 = data;
    }
    return apArg1->m10;
}
}   // namespace f4m_140428450

// @f4 0x1404284d0
namespace f4m_1404284d0 {
class BGSKeyword;
template <class T, class Allocator> class BSTArray;

namespace BSContainer {
enum ForEachResult { kContinue = 1, kStop = 0 };
}

class BGSKeywordForm {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* aForm);
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        void* pRefCountOwner;   // 0x00
        void* pExtra;           // 0x08
        Stack* pNext;           // 0x10
        void* pReserved;        // 0x18
        uint32_t uiCount;       // 0x20
        uint32_t uiFlags;       // 0x24
        bool HasKeyword(const BGSKeyword* apKeyword, const BGSKeywordForm* apForm) const;
    };
    TESForm* pObject;           // 0x00
    Stack* spStackData;         // 0x08
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arItem);

namespace {
class GetKeywordItemCountFunctor {
public:
    BSTArray<TESForm*, BSScrapArrayAllocator>* pFormsSeen; // 0x00
    BGSKeywordForm* pKeywordForm;                          // 0x08
    const BGSKeyword* pKeyword;                            // 0x10
    TESForm* pCurrentForm;                                 // 0x18
    uint32_t uiCount;                                      // 0x20
    uint32_t uiFormType;                                   // 0x24
    bool bSkipUnowned;                                     // 0x28

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);
};

// src: PC_PDB_2019 0x1404284d0
BSContainer::ForEachResult GetKeywordItemCountFunctor::operator()(const BGSInventoryItem& arItem)
{
    pKeywordForm = arItem.pObject ? BGSKeywordForm::GetFormAsKeywordForm(arItem.pObject) : 0;
    if (uiFormType && (!arItem.pObject || arItem.pObject->cFormType != uiFormType))
        return BSContainer::kContinue;
    pCurrentForm = arItem.pObject;
    BGSInventoryItem::Stack* pStack = arItem.spStackData;
    for (;;) {
        if (pStack && ((!bSkipUnowned || (pStack->uiFlags & 7))) && pStack->HasKeyword(pKeyword, pKeywordForm)) {
            uiCount += pStack->uiCount;
            if (pFormsSeen)
                AddUnique(*pFormsSeen, pCurrentForm);
        }
        if (!pStack) break;
        pStack = pStack->pNext;
    }
    return BSContainer::kContinue;
}
}
}   // namespace f4m_1404284d0

// @f4 0x140428580
namespace f4m_140428580 {
struct StackArray;
struct InventoryStack;
struct ItemFilter;
struct InventoryItem;

struct StackRecord
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    InventoryStack* stack;
    uint32_t quantity;
    uint8_t flags;
};

struct StackCounter
{
    StackArray* matchingItems;
    ItemFilter* filter;
    InventoryItem* requestedItem;
    InventoryItem* currentItem;
    uint32_t quantity;
    uint32_t unidentified24;
    bool equippedOnly;
};

bool FUN_1401a5980(const StackRecord* record, InventoryItem* item, ItemFilter* filter);
uint32_t FUN_14041a1f0(StackArray* results, InventoryItem* const& item);

uint32_t FUN_140428580(StackCounter* counter, const StackRecord* record)
{
    if ((!counter->equippedOnly || (record->flags & 7))
        && FUN_1401a5980(record, counter->requestedItem, counter->filter))
    {
        counter->quantity += record->quantity;
        if (counter->matchingItems)
        {
            FUN_14041a1f0(counter->matchingItems, counter->currentItem);
        }
    }
    return 1;
}
}   // namespace f4m_140428580

// @f4 0x1404285e0
namespace f4m_1404285e0 {
bool FUN_1401a6c20(const void* stack, uint32_t index);

class ActivityObjectBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual uint32_t unknown238();
};

class ActivityObject : public ActivityObjectBase
{
public:
    uint8_t unknown008[0x12];
    uint8_t unknown01a;
};

struct ActivityStack
{
    ActivityObject* object;
};

uint32_t FUN_1404285e0(uint32_t* flags, ActivityStack* stack)
{
    if (stack->object != NULL)
    {
        if (FUN_1401a6c20(stack, 0))
        {
            ActivityObject* object = stack->object;
            uint32_t kind = object->unknown01a;
            if (kind != 0x22 && (kind < 0x2b || kind > 0x2c))
                *flags |= object->unknown238();
        }
    }
    return 1;
}
}   // namespace f4m_1404285e0

// @f4 0x140428640
namespace f4m_140428640 {
extern "C" bool FUN_1401a6d20(void* self, uint32_t size);

extern "C" int FUN_140428640(uint8_t* self, void* arg)
{
    if (FUN_1401a6d20(arg, 0x88)) {
        *self = 1;
        return 0;
    }
    return 1;
}
}   // namespace f4m_140428640

// @f4 0x140428680
namespace f4m_140428680 {
struct Object;
struct Object2;
struct HasQuestObjectFunctor;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    void* m18;
};

struct HasQuestObjectFunctor
{
    unsigned char m0;
};

unsigned char FUN_1400989a0(void*);

int FUN_140428680(HasQuestObjectFunctor* apThis, Object* arItem)
{
    unsigned int result = 0;
    void* value;
    Object2* cur;
    value = arItem->m8;
    cur = (Object2*)value;
    int value3;
    do
    {
        if (cur == 0)
        {
            goto L_45;
        }
        value3 = 1;
        if (FUN_1400989a0(cur->m18) != 0)
        {
            apThis->m0 = 1;
            value3 = result;
        }
        cur = (Object2*)cur->m10;
    } while (value3 == 1);
    L_45: ;
    result = (apThis->m0 == result);
    return result != 0;
}
}   // namespace f4m_140428680

// @f4 0x1404286f0
namespace f4m_1404286f0 {
uint64_t FUN_1400989a0(uint64_t);

uint32_t FUN_1404286f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_1400989a0(arg2);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        *reinterpret_cast<uint8_t*>(arg1) = 1;
        return 0;
    }
    return 1;
}
}   // namespace f4m_1404286f0

// @f4 0x140428720
namespace f4m_140428720 {
namespace BSContainer {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};
}

enum ENUM_FORM_ID {
    kFormType_ARMO = 0x1D,
    kFormType_LIGH = 0x22,
    kFormType_WEAP = 0x2B,
    kFormType_AMMO = 0x2C
};

class TESObjectREFR;
class TESAmmo;

class TESBoundObject {
public:
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

class TESAmmo : public TESBoundObject {};

class BipedAnim {
public:
    void SetBipedAmmo(TESAmmo* apAmmo);
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(Functor& arFunctor) const;
};

class InitWornFunctor {
public:
    TESObjectREFR& rRef;
    const BSTSmartPointer<BipedAnim>& rspBipedAnim;
    ENUM_FORM_ID eTargetFormType;
    ENUM_FORM_ID eCurrentFormType;
    TESBoundObject* pCurrentObj;
    bool bFavorites;
    bool bOK;

    bool ItemQualifies(const BGSInventoryItem& arItem);
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);
};

// src: PC_PDB_2019 0x140428720
BSContainer::ForEachResult InitWornFunctor::operator()(const BGSInventoryItem& arItem) {
    if (ItemQualifies(arItem)) {
        bOK = false;
        pCurrentObj = arItem.pObject;
        if (pCurrentObj) {
            ENUM_FORM_ID formType = static_cast<ENUM_FORM_ID>(pCurrentObj->formType);
            switch (formType) {
            case kFormType_ARMO:
            case kFormType_LIGH:
            case kFormType_WEAP:
                eCurrentFormType = formType;
                arItem.ForEachStack(*this);
                break;
            case kFormType_AMMO:
                rspBipedAnim.ptr->SetBipedAmmo(static_cast<TESAmmo*>(pCurrentObj));
                bOK = true;
                return BSContainer::kContinue;
            default:
                break;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140428720

// @f4 0x1404287b0
namespace f4m_1404287b0 {
struct Object;
struct InitWornFunctor;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x18];
    void* m18;
    uint8_t pad20[0x4];
    unsigned short m24;
};

struct InitWornFunctor
{
    Object3* m0;
    void* m8;
    uint8_t pad10[0x4];
    int m14;
    void* pCurrentObj;
    uint8_t pad20[0x1];
    unsigned char m21;
};

struct Object3
{
    uint8_t pad0[0xe0];
    Object6* me0;
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
    uint8_t padc[0x4a];
    unsigned short m56;
};

struct Object5
{
    uint8_t pad0[0x2a6];
    unsigned short m2a6;
};

struct Object6
{
    uint8_t pad0[0x70];
    int m70;
    uint8_t pad74[0x144];
    void* m1b8;
};

struct Object7
{
    virtual void* vf0(int);
    int m8;
};

struct StackObj30
{
    Object5* m0;
    Object4* m8;
};

struct StackObj60
{
    void* m0;
    void* m8;
};

struct StackObj50
{
    void* m0;
    void* m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    Object7* m8;
};

void* FUN_14008a430(void*);
void* FUN_1402f7b50(void*, void*, void*);
void* FUN_140332ac0(void*, void*, void*, int, unsigned short);
void* FUN_14041f340(void*, void*);
void* FUN_14041f5b0(void*, void*);

int FUN_1404287b0(InitWornFunctor* apThis, Object* arStack)
{
    StackObj40 tmp;
    StackObj50 tmp2;
    int tmp3;
    StackObj60 tmp4;
    int tmp5;
    StackObj30 tmp6;
    void* result;
    void* result2;
    int value3;
    void* result3;
    int value5;
    void* result4;
    Object6* value7;
    void* result5;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    Object7* value11;
    Object7* value12;
    result = FUN_14008a430(arStack->m18);
    result2 = FUN_1402f7b50(&tmp, apThis->pCurrentObj, result);
    if (apThis->m14 != 0x1d)
    {
        if (apThis->m14 != 0x22)
        {
            if (apThis->m14 != 0x2b)
            {
                goto L_14b;
            }
            tmp2.m0 = &tmp;
            value3 = arStack->m24;
            tmp2.m8 = apThis;
            tmp3 = value3 & 7;
            result3 = FUN_14041f340(&tmp3, &tmp2);
            goto L_14b;
        }
        tmp4.m0 = &tmp;
        value5 = arStack->m24;
        tmp4.m8 = apThis;
        tmp5 = value5 & 7;
        result4 = FUN_14041f5b0(&tmp5, &tmp4);
    }
    else
    {
        if (((*(unsigned char*)&arStack->m24) & 7) != 0)
        {
            value7 = apThis->m0->me0;
            result5 = FUN_14008a430(arStack->m18);
            result6 = FUN_1402f7b50(&tmp6, apThis->pCurrentObj, result5);
            int value10;
            if (tmp6.m8 != 0)
            {
                value10 = tmp6.m8->m56;
            }
            else
            {
                value10 = tmp6.m0->m2a6;
            }
            result7 = FUN_140332ac0(&tmp6, value7->m1b8, apThis->m8, value7->m70 & 1, value10);
            apThis->m21 = 1;
            value11 = (Object7 *)(tmp6.m8);
            if (value11 != 0)
            {
                if (_InterlockedDecrement((long*)&value11->m8) == 0)
                {
                    result8 = value11->vf0(1);
                }
            }
        }
    }
    L_14b: ;
    value12 = tmp.m8;
    if (value12 != 0)
    {
        if (_InterlockedDecrement((long*)&value12->m8) == 0)
        {
            result9 = value12->vf0(1);
        }
    }
    return 1;
}
}   // namespace f4m_1404287b0

// @f4 0x1404289e0
namespace f4m_1404289e0 {
// src: PC_PDB_2019 0x1404289e0

// The block of inline elements and capacity of a small dynamic array; the top bit of the
// capacity word says the elements live in the inline block instead of a heap block.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity : 31;   // 0x00
    uint32_t isInline : 1;    // 0x00
    union {
        void* data;           // 0x08 heap block
        int inlineItems[4];   // 0x08 inline elements
    };
};

template <unsigned N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
};

// The array base's constructor and destructor, bound to their addresses in the shared map.
void FUN_141b10d00(BSTArrayBase* self);
void FUN_141b10fc0(BSTArrayBase* self);

// A dynamic array: the allocator block first, then the element count.
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        allocator.capacity = 0;
        allocator.isInline = 1;
        FUN_141b10d00(&base);
    }

    void Add(T const& arValue) {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != 0xFFFFFFFFu) {
            T* items = allocator.isInline != 0 ? reinterpret_cast<T*>(allocator.inlineItems) : static_cast<T*>(allocator.data);
            T* slot = items + index;
            if (slot != 0) {
                *slot = arValue;
            }
        }
    }

    void Release() {
        if (allocator.isInline != 0 || allocator.data != 0) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

namespace BSContainer {
enum ForEachResult {
    kContinue = 1
};
}

class TESBoundObject;
class TESObjectREFR;
class NiPoint3;

// A handle that refers to a reference; it is returned by value through a caller buffer.
template <class T>
class BSPointerHandle {
public:
    BSPointerHandle(BSPointerHandle const& arOther);
    uint32_t handle;
};

// What a reference drops: the item, how many, why, and where it goes.
class TESObjectREFR {
public:
    typedef BSTArray<int, BSTSmallArrayHeapAllocator<16> > StackIndexArray;

    class RemoveItemData {
    public:
        RemoveItemData(TESBoundObject* apObject, int aCount, int aReason, uint32_t aStackIndex,
                       TESObjectREFR* apMoveTo, NiPoint3 const* apPos, NiPoint3 const* apRot)
            : m_stacks(), m_object(apObject), m_count(aCount), m_reason(aReason),
              m_moveTo(apMoveTo), m_pos(apPos), m_rot(apRot)
        {
            if (aStackIndex != 0xFFFFFFFFu) {
                m_stacks.Add(static_cast<int>(aStackIndex));
            }
        }

        ~RemoveItemData() {}   // the stack list frees itself through the array's own cleanup

        StackIndexArray m_stacks;      // 0x00 the inventory stacks the item is taken from
        TESBoundObject* m_object;      // 0x20
        int m_count;                   // 0x28
        int m_reason;                  // 0x2C
        TESObjectREFR* m_moveTo;       // 0x30
        NiPoint3 const* m_pos;         // 0x38
        NiPoint3 const* m_rot;         // 0x40
    };

    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108();
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& arData);

    // The reference whose outfit items are being walked, and one outfit slot of its inventory.
    class HandleOutfitItemsFunctor {
    public:
        typedef int SecondData;

        char pad00[0x28];      // 0x08
        TESObjectREFR* refr;   // 0x30
        char pad38[8];         // 0x38
    };
};

// The pair the outfit walk yields: the item and the inventory stack it sits in.
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class RemoveOutfitItemsFunctor : public TESObjectREFR::HandleOutfitItemsFunctor {
public:
    virtual BSContainer::ForEachResult operator()(BSTTuple<TESBoundObject*, SecondData> const& arTuple);
};

BSContainer::ForEachResult RemoveOutfitItemsFunctor::operator()(BSTTuple<TESBoundObject*, SecondData> const& arTuple)
{
    TESObjectREFR::RemoveItemData data(arTuple.first, 1, 0, static_cast<uint32_t>(arTuple.second), 0, 0, 0);
    BSPointerHandle<TESObjectREFR> dropped = refr->RemoveItem(data);
    (void)dropped;
    data.m_stacks.Release();
    return BSContainer::kContinue;
}
}   // namespace f4m_1404289e0

// @f4 0x140428ae0
namespace f4m_140428ae0 {
struct Entry_140428ae0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
    uint32_t unk24;
    void* data;
};

void FUN_14041fdc0(Entry_140428ae0* source, Entry_140428ae0* entry);

int FUN_140428ae0(Entry_140428ae0* entry, Entry_140428ae0* source)
{
    void* data = *reinterpret_cast<void**>(&source->unk00);

    entry->count = 0;
    entry->data = data;

    FUN_14041fdc0(source, entry);

    return 1;
}
}   // namespace f4m_140428ae0

// @f4 0x140428b60
namespace f4m_140428b60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140428b60(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140428b60

// @f4 0x140428bb0
namespace f4m_140428bb0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c87a98;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140428bb0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c87a98;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140428bb0

// @f4 0x140428c00
namespace f4m_140428c00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c879f0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140428c00(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c879f0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140428c00

// @f4 0x140428c50
namespace f4m_140428c50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c87ab0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140428c50(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c87ab0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140428c50

// @f4 0x140428ca0
namespace f4m_140428ca0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<ushort, bool>: one slot of the hash table.
struct UshortBoolEntry {
    uint16_t key;
    bool value;
    UshortBoolEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UshortBoolEntry* FUN_140428ca0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UshortBoolEntry* UshortBoolEntry::FUN_140428ca0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140428ca0

// @f4 0x140428cf0
namespace f4m_140428cf0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

Object* FUN_140428cf0(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m8;
    apArg1->m10 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140428cf0

// @f4 0x140428d90
namespace f4m_140428d90 {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void FUN_1401bdc10(void* ptr);
void FUN_141b0f450(void* tracker, void* state);
void FUN_141b0f2e0(void* tracker, void* ptr, void* tag);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* FUN_140428d90(unsigned int flags);
};

ManagedPointer* ManagedPointer::FUN_140428d90(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            FUN_1401bdc10(object);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140428d90

// @f4 0x140428e30
namespace f4m_140428e30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c894e0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140428e30(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c894e0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140428e30

// @f4 0x140428e80
namespace f4m_140428e80 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpEventHandlerInputConstHknpEventConstGlobalSlotVoidCdeclHknpEventHandlerInputConstHknpEventConst; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpEventHandlerInputConstHknpEventConstGlobalSlotVoidCdeclHknpEventHandlerInputConstHknpEventConst(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_140428e80

// @f4 0x140428ec0
namespace f4m_140428ec0 {
void FUN_14042def0(void* map);
void FUN_141b3d920(void* storage);
extern const void* const DAT_142c89338[];
extern const void* const DAT_142c892f8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSPointerHandleTESObjectREFRBSUntypedPointerHandle215; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c89338;
    FUN_14042def0(object);
    *static_cast<const void* const**>(object) = DAT_142c892f8;
    FUN_14042def0(object);
    FUN_141b3d920(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140428ec0

// @f4 0x140428f40
namespace f4m_140428f40 {
void FUN_14042def0(void* map);
void FUN_141b3d920(void* storage);
extern const void* const DAT_142c892f8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBase; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBase(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c892f8;
    FUN_14042def0(object);
    FUN_141b3d920(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140428f40

// @f4 0x140428fb0
namespace f4m_140428fb0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner() {}
    ActorValueOwner* FUN_140428fb0(uint32_t deleteFlags);
};

ActorValueOwner* ActorValueOwner::FUN_140428fb0(uint32_t deleteFlags)
{
    this->ActorValueOwner::~ActorValueOwner();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140428fb0
