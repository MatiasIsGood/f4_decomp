// src/f4staging/f4blk_140c00000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include "Setting.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140c01420
namespace f4m_140c01420 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140c01420: notify the optional object, then report success.
int FUN_140c01420(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140c01420

// @f4 0x140c01450
namespace f4m_140c01450 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140c01450(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140c01450

// @f4 0x140c01830
namespace f4m_140c01830 {

class BGSLocation;
class HandleManager;

template <class TRefObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TRefObject* pObject) : m_pObject(pObject) {}

    operator TRefObject*() const { return m_pObject; }
    TRefObject* operator->() const { return m_pObject; }
    TRefObject& operator*() const { return *m_pObject; }

    TRefObject* m_pObject;
};

template <class TRef, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<TRef, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<TRef>& pointer) throw();  // Q14: declared nothrow; the game has no exception frame here
};

// src: PC_PDB_2019 (the handle smart pointer the lookup fills; it drops its reference on destruction)
template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    ~BSPointerHandleSmartPointer() throw()  // Q14: declared nothrow; the game has no exception frame here
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

namespace Workshop
{
    bool IsWorkshopActi(const TESObjectREFR& arRef);
    const BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& QAllWorkshopsArray();
}

extern const float DAT_143730f28;    // the distance below which another workshop counts as near
extern const __m128 DAT_142c4a520;   // the zero vector the length is masked against

// src: PC_PDB_2019 0x140c01830
struct lambda_68481d895b0608c25fd6435dd0ff3933
{
    unsigned int& count;

    bool operator()(TESObjectREFR*, BGSLocation*, TESObjectREFR* apScriptRef) const;
};

bool lambda_68481d895b0608c25fd6435dd0ff3933::operator()(TESObjectREFR*, BGSLocation*, TESObjectREFR* apScriptRef) const
{
    if (!Workshop::IsWorkshopActi(*apScriptRef)) {
        ++count;
    } else {
        const BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& rWorkshops = Workshop::QAllWorkshopsArray();
        typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > WorkshopHandle;
        const WorkshopHandle* pBegin = rWorkshops.size == 0 ? 0 : static_cast<const WorkshopHandle*>(rWorkshops.data);
        const WorkshopHandle* pEnd = rWorkshops.size == 0 ? 0 : static_cast<const WorkshopHandle*>(rWorkshops.data) + rWorkshops.size;
        bool bFound = false;
        for (const WorkshopHandle* pWorkshop = pBegin; pWorkshop != pEnd; ++pWorkshop) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcheckWorkshop;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*pWorkshop, spcheckWorkshop);
            if (spcheckWorkshop != apScriptRef) {
                __m128 vDelta = _mm_sub_ps(_mm_load_ps(&spcheckWorkshop->data.Location.x), _mm_load_ps(&apScriptRef->data.Location.x));
                __m128 vSaved;   // Q14: the saved position difference, kept for the bytes (no such local is listed)
                _mm_store_ps((float*)&vSaved, vDelta);
                __m128 vSum = _mm_mul_ps(vDelta, vDelta);
                __m128 vPart = _mm_shuffle_ps(vSum, vSum, 0x66);
                vSum = _mm_add_ss(vSum, vPart);
                vPart = _mm_shuffle_ps(vPart, vPart, 0x55);
                vSum = _mm_add_ss(vSum, vPart);
                vSum = _mm_shuffle_ps(vSum, vSum, 0);
                __m128 vLength = _mm_sqrt_ps(vSum);
                vLength = _mm_and_ps(_mm_cmpneq_ps(DAT_142c4a520, vLength), vLength);
                float fDistance = _mm_cvtss_f32(vLength);
                if (!(fDistance >= DAT_143730f28)) {
                    bFound = true;
                    break;
                }
            }
        }
        if (bFound)
            ++count;
    }
    return true;
}
}   // namespace f4m_140c01830

// @f4 0x140c019b0
namespace f4m_140c019b0 {
namespace Scaleform {
namespace GFx {

class Movie;

// src: Scaleform GFx value representation and member names.
class __declspec(align(16)) Value
{
public:
    enum ValueType : unsigned int
    {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface
    {
    public:
        unsigned int GetArraySize(void* data) const;
        void ObjectRelease(Value* value, void* data);
        bool PushBack(void* data, const Value& value);
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
    };

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    void ReleaseManagedValue()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value,
                                           (Type & VTC_TypeMask) == VT_DisplayObject);
    }

    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union
    {
        void* pData;
        const char* pString;
        unsigned char BValue;
        unsigned int UValue;
    } mValue;
    size_t DataAux;
};

}
}

// src: RTTI and modding community form layout.
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned int formData;
};

// src: reasoned name for the optional form's identifier.
inline unsigned int GetFormID(const TESForm* form)
{
    if (form)
        return form->formID;
    return 0;
}

class TESObjectREFR;
class BGSLocation : public TESForm {};

// src: GetFullName and IsFormReserved symbols.
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* form);
};

class TESQuest
{
public:
    static bool IsFormReserved(unsigned int formID);
};

// src: RTTI and modding community actor value layout.
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

// src: RTTI base classes for world references.
class BSHandleRefObject : public NiRefObject {};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase
{
protected:
    ActorValueOwner actorValueOwner;
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor
{
public:
    const ActorValueOwner& GetActorValueOwner() const { return actorValueOwner; }
};

class ActorValue
{
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    ActorValueInfo* charisma;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: RTTI. Member names describe their roles when building the destination list.
class Workshop_CaravanMenu
{
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    Scaleform::GFx::Movie* movie;

private:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    TESObjectREFR* sourceWorkshop;

private:
    uint64_t : 64;
    uint64_t : 64;

public:
    BGSLocation* selectedLocation;

private:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;

public:
    bool checkReservations;
};

extern SettingT<GameSettingCollection> iWorkshopSettlerPopulationMax; // src: setting name
extern TESObjectREFR* DAT_1459d73c0;
extern PlayerCharacter* DAT_145aa4388;

extern unsigned int FUN_1401ee910(const TESForm* workshop);
extern void FUN_1420ff480(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value,
                          const char* className, const Scaleform::GFx::Value* args,
                          unsigned int argCount);

// src: PC_PDB_2019 0x140c019b0
struct lambda_830a8caa0c7b4d97ea59150812389743
{
    Workshop_CaravanMenu* menu;
    unsigned int* selectedIndex;
    Scaleform::GFx::Value* destinations;

    bool operator()(const TESForm* apWorkshop, const BGSLocation* apLocation, bool) const;
};

// src: PC_PDB_2019 0x140c019b0
bool lambda_830a8caa0c7b4d97ea59150812389743::operator()(
    const TESForm* apWorkshop, const BGSLocation* apLocation, bool) const
{
    using Scaleform::GFx::Value;

    if (apLocation == menu->selectedLocation)
        *selectedIndex = destinations->GetArraySize();

    Value obj;
    obj.pObjectInterface = nullptr;
    obj.Type = Value::VT_Undefined;
    FUN_1420ff480(menu->movie, &obj, nullptr, nullptr, 0);

    {
        Value text;
        text.mValue.pString = TESFullName::GetFullName(apLocation);
        text.pObjectInterface = nullptr;
        text.Type = Value::VT_String;
        obj.SetMember("text", text);
        text.ReleaseManagedValue();
    }

    bool isReserved = false;
    if (menu->checkReservations)
        isReserved = TESQuest::IsFormReserved(apWorkshop->formID);

    unsigned int isFull;
    if (menu->sourceWorkshop == DAT_1459d73c0)
    {
        const int baseLimit = iWorkshopSettlerPopulationMax.uValue.i;
        const ActorValueOwner& owner = DAT_145aa4388->GetActorValueOwner();
        const ActorValueInfo* charisma = BSTSingletonImplicit<ActorValue>::QInstance().charisma;
        if (static_cast<float>(FUN_1401ee910(apWorkshop)) >=
            owner.GetActorValue(*charisma) + static_cast<float>(baseLimit))
        {
            isFull = 1;
            goto populationChecked;
        }
    }
    isFull = 0;

populationChecked:
    // Q14: Share the disabled field write across both population outcomes.
    {
        Value disabled;
        disabled.mValue.BValue = static_cast<unsigned char>(isFull | static_cast<unsigned int>(isReserved));
        disabled.pObjectInterface = nullptr;
        disabled.Type = Value::VT_Boolean;
        obj.SetMember("disabled", disabled);
        disabled.ReleaseManagedValue();
    }

    {
        Value formID;
        formID.mValue.UValue = GetFormID(apLocation);
        formID.pObjectInterface = nullptr;
        formID.Type = Value::VT_UInt;
        obj.SetMember("formID", formID);
        formID.ReleaseManagedValue();
    }

    destinations->PushBack(obj);
    obj.ReleaseManagedValue();
    return true;
}
}   // namespace f4m_140c019b0

// @f4 0x140c01c60
namespace f4m_140c01c60 {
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
bool FUN_140c01c60(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c01c60

// @f4 0x140c01ce0
namespace f4m_140c01ce0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c01ce0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c01ce0

// @f4 0x140c01d60
namespace f4m_140c01d60 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c01d60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c01d60

// @f4 0x140c01dd0
namespace f4m_140c01dd0 {
struct RefCounted {
    virtual void DeleteThis(uint32_t flag);

    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeDesc() {}

    explicit TypeDesc(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct VariableValue {
    TypeDesc type;
    uint64_t data;
};

struct Info {
    uint8_t field_00[0x10];
    uint8_t field_10[8];
};

struct Factory {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void* slot_07(uint32_t code, void* name);
};

struct Context {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual bool slot_09(uint32_t code, RefCounted** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual bool slot_17(void* key, RefCounted** out);
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual bool slot_1f(void* handle, void* key, void* arg, RefCounted** out, bool flag);
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual Factory* slot_33();
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

TypeDesc* FUN_1426fcb40(TypeDesc* result, RefCounted** object, int flag);
Info* FUN_1426fcc40(TypeDesc* type);
void* FUN_141b41fe0(void* key);
void FUN_140c02c10(RefCounted** object, void* name, Factory* factory, Context* context);
TypeDesc* FUN_1426fcb80(TypeDesc* result, Info* info, int flag);
void FUN_1426f0960(VariableValue* variable);
void FUN_1426ef120(Variable* variable, RefCounted** object);
int FUN_1426ed210(RefCounted* object);
void FUN_1426ebfa0(RefCounted* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Drops one reference and frees the object when it was the last.
inline void ReleaseObject(RefCounted* object)
{
    if (object != 0) {
        if (FUN_1426ed210(object) == 0) {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, false);
        }
    }
}
// Finds or builds an object for a name and stores it in a variable.
Variable FUN_140c01dd0(void* name, Context* context)
{
    Variable result;
    if (name != 0) {
        RefCounted* owner = 0;
        TypeDesc buffer;
        TypeDesc one;
        TypeDesc* source;
        if (context->slot_09(0x6b, &owner)) {
            source = FUN_1426fcb40(&buffer, &owner, 0);
        } else {
            one.Init(1);
            source = &one;
        }
        TypeDesc type = *source;
        if (owner != 0)
            owner->DecRef();
        Info* info = FUN_1426fcc40(&type);
        RefCounted* found = 0;
        void* handle = context->slot_33()->slot_07(0x6b, name);
        void* key = FUN_141b41fe0(&info->field_10);
        if (!context->slot_1f(handle, key, 0, &found, false)) {
            if (context->slot_17(&info->field_10, &found)) {
                if (found != 0)
                    FUN_140c02c10(&found, name, context->slot_33(), context);
            }
        }
        if (found != 0) {
            TypeDesc other;
            TypeDesc newType = *FUN_1426fcb80(&other, info, 0);
            VariableValue old;
            old.type = result.type;
            result.type = newType;
            old.data = result.data;
            result.data = 0;
            FUN_1426f0960(&old);
            FUN_1426ef120(&result, &found);
        }
        ReleaseObject(found);
    }
    return result;
}
}   // namespace f4m_140c01dd0
