// src/f4staging/f4blk_140bf0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <type_traits>

// @f4 0x140bf5a60
namespace f4m_140bf5a60 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool FUN_1420b1d20(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c30(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->FUN_1420b9c30(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->FUN_1420b1d20(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->FUN_1420a8060(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The workshop build menu.  src: RTTI
class WorkshopMenu {
public:
    // WorkshopMenu::SetItemCount  // src: modding community (Buffout 4 PDB)
    void FUN_140bf5a60(uint32_t count);

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
};

// Tells the menu movie how many items to show.  src: modding community (Buffout 4 PDB)
void WorkshopMenu::FUN_140bf5a60(uint32_t count)
{
    Scaleform::GFx::Value arg(count);
    menuObj.Invoke("SetItemCount", 0, &arg, 1);
}
}   // namespace f4m_140bf5a60

// @f4 0x140bf5ef0
namespace f4m_140bf5ef0 {
class BSHandleRefObject
{
public:
    void DecRef()
    {
        if ((_InterlockedDecrement(&handleRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
    virtual ~BSHandleRefObject();

protected:
    virtual void DeleteThis();

private:
    long handleRefCount;
};

class TESObjectREFR
{
public:
    unsigned char formData[0x20];
    BSHandleRefObject handleRefObject;

    void DecRef() { handleRefObject.DecRef(); }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : object(nullptr) {}
    NiPointer(NiPointer&& other) : object(other.object) { other.object = nullptr; }
    static NiPointer Adopt(T* object) { return NiPointer(object); }
    ~NiPointer()
    {
        if (object) {
            object->DecRef();
        }
    }
    T* get() const { return object; }

private:
    explicit NiPointer(T* object) : object(object) {}
    T* object;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
    uint32_t value;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
    Storage handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};

template <class Interface>
class BSPointerHandleSmartPointer
{
public:
    explicit BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR>& handle) : pointer(Acquire(handle)) {}

    TESObjectREFR* get() const { return pointer.get(); }

private:
    static NiPointer<TESObjectREFR> Acquire(BSPointerHandle<TESObjectREFR>& handle)
    {
        // The lookup hands ownership of its reference to this smart pointer.
        typedef NiPointer<TESObjectREFR> Reference;
        std::aligned_storage<sizeof(Reference), __alignof(Reference)>::type storage;
        Reference* result = new (&storage) Reference;
        Interface::GetSmartPointer(handle, *result);
        return Reference::Adopt(result->get());
    }

    NiPointer<TESObjectREFR> pointer;
};

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool SetMember(void* object, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* object);
    };

    Value(bool value) : objectInterface(nullptr), type(kBoolean) { data.boolean = value; }
    Value(int value) : objectInterface(nullptr), type(kInt) { data.integer = value; }
    Value(unsigned int value) : objectInterface(nullptr), type(kUInt) { data.unsignedInteger = value; }
    Value(double value) : objectInterface(nullptr), type(kNumber) { data.number = value; }

    ~Value()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
        }
    }

    bool SetMember(const char* name, const Value& value) const
    {
        return objectInterface->SetMember(data.object, name, value, (type & kTypeMask) == kDisplayObject);
    }

private:
    bool IsManagedValue() const { return (type & kManagedFlag) != 0; }

    enum ValueType
    {
        kBoolean = 2,
        kInt = 3,
        kUInt = 4,
        kNumber = 5,
        kDisplayObject = 10,
        kTypeMask = 0x8f,
        kManagedFlag = 0x40
    };

    ObjectInterface* objectInterface;
    ValueType type;
    union
    {
        bool boolean;
        int integer;
        unsigned int unsignedInteger;
        double number;
        void* object;
    } data;
    void* dataAux;
};
}
}

enum HUDColorTypes
{
    kHUDColorGameplay = 2,
    kHUDColorWarning = 6
};

class BSGFxShaderFXTarget
{
public:
    void SetToHUDColor(bool warning);
    void CreateAndSetFiltersToHUD(HUDColorTypes color, float multiplier);
};

class WorkshopMenu
{
protected:
    void UpdateHappinessBar();

private:
    class FXWorkshopMenu
    {
    public:
        unsigned char displayData[0x110];
        BSGFxShaderFXTarget* foodIndicator;
        BSGFxShaderFXTarget* waterIndicator;
        BSGFxShaderFXTarget* powerIndicator;
        BSGFxShaderFXTarget* safetyIndicator;
        BSGFxShaderFXTarget* bedsIndicator;
        unsigned char otherIndicators[0x18];
        BSGFxShaderFXTarget* happinessTargetIndicator;
        BSGFxShaderFXTarget* sizeIndicator;
    };

    unsigned char menuHeader[0x20];
    Scaleform::GFx::Value menuObject;
    unsigned char menuData[0x3e0];
    double lastBudgetFraction;
    unsigned char budgetData[0x10];
    FXWorkshopMenu* fxMenu;
};

namespace Workshop
{
int GetFoodRating(const TESObjectREFR& workshop);
int GetWaterRating(const TESObjectREFR& workshop);
int GetSafetyRating(const TESObjectREFR& workshop);
int GetBedsRating(const TESObjectREFR& workshop);
int GetHappinessTarget(const TESObjectREFR& workshop);
int GetPowerRating(const TESObjectREFR& workshop);
float GetBudgetFraction();
bool ShouldHideHappinessBar(TESObjectREFR& workshop);
}

namespace SendHUDMessage
{
void ShowHUDMessage(const char* message, const char* sound, bool, bool);
}

extern "C" {
extern BSPointerHandle<TESObjectREFR> DAT_1458dfdbc;
extern unsigned int DAT_1437836c0;
extern unsigned int DAT_1437836c4;
extern unsigned int DAT_1437836c8;
extern unsigned int DAT_1437836cc;
extern unsigned int DAT_1437836d0;
extern unsigned int DAT_1437836d4;
extern unsigned int DAT_1437836d8;
extern int DAT_1437836dc;
extern int DAT_1437836e0;
extern int DAT_1437836e4;
extern int DAT_1437836e8;
extern int DAT_1437836ec;
extern bool DAT_1437836f0;
extern const char* DAT_1437323c8;

unsigned int FUN_1401ee7d0(const TESObjectREFR& workshop); // Power count.
unsigned int FUN_1401ee810(const TESObjectREFR& workshop); // Food count.
unsigned int FUN_1401ee850(const TESObjectREFR& workshop); // Water count.
unsigned int FUN_1401ee890(const TESObjectREFR& workshop); // Beds count.
unsigned int FUN_1401ee8d0(const TESObjectREFR& workshop); // Safety count.
unsigned int FUN_1401ee910(const TESObjectREFR& workshop); // Population.
unsigned int FUN_1401ee950(const TESObjectREFR& workshop); // Happiness.
}

// src: shared symbol map
void WorkshopMenu::UpdateHappinessBar()
{
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > workshopPointer(
        DAT_1458dfdbc);
    TESObjectREFR* const workshop = workshopPointer.get();
    if (!workshop) {
        return;
    }

    const unsigned int power = FUN_1401ee7d0(*workshop);
    const unsigned int food = FUN_1401ee810(*workshop);
    const unsigned int water = FUN_1401ee850(*workshop);
    const unsigned int beds = FUN_1401ee890(*workshop);
    const unsigned int safety = FUN_1401ee8d0(*workshop);
    const unsigned int people = FUN_1401ee910(*workshop);
    const unsigned int happiness = FUN_1401ee950(*workshop);
    const int foodRating = Workshop::GetFoodRating(*workshop);
    const int waterRating = Workshop::GetWaterRating(*workshop);
    const int safetyRating = Workshop::GetSafetyRating(*workshop);
    const int bedsRating = Workshop::GetBedsRating(*workshop);
    const int happinessTarget = Workshop::GetHappinessTarget(*workshop);

    if (DAT_1437836f0 || DAT_1437836c0 != power) {
        menuObject.SetMember("powerCount", power);
    }
    if (DAT_1437836f0 || DAT_1437836c4 != food) {
        menuObject.SetMember("foodCount", food);
    }
    if (DAT_1437836f0 || DAT_1437836c8 != water) {
        menuObject.SetMember("waterCount", water);
    }
    if (DAT_1437836f0 || DAT_1437836cc != beds) {
        menuObject.SetMember("bedsCount", beds);
    }
    if (DAT_1437836f0 || DAT_1437836d0 != safety) {
        menuObject.SetMember("safetyCount", safety);
    }
    if (DAT_1437836f0 || DAT_1437836d4 != people) {
        menuObject.SetMember("peopleCount", people);
    }
    if (DAT_1437836f0 || DAT_1437836d8 != happiness) {
        menuObject.SetMember("happyCount", happiness);
    }
    if (DAT_1437836f0 || DAT_1437836e8 != happinessTarget) {
        menuObject.SetMember("happyTarget", happinessTarget);
        fxMenu->happinessTargetIndicator->SetToHUDColor(happinessTarget <= 0);
    }
    if (DAT_1437836f0 || DAT_1437836dc != foodRating) {
        fxMenu->foodIndicator->SetToHUDColor(foodRating < 0);
    }
    if (DAT_1437836f0 || DAT_1437836e0 != waterRating) {
        fxMenu->waterIndicator->SetToHUDColor(waterRating < 0);
    }
    if (DAT_1437836f0 || DAT_1437836d0 != safety || DAT_1437836d4 != people) {
        fxMenu->safetyIndicator->SetToHUDColor(safety < people);
    }
    if (DAT_1437836f0 || DAT_1437836ec != bedsRating) {
        fxMenu->bedsIndicator->SetToHUDColor(bedsRating < 0);
    }

    double budgetFraction = Workshop::GetBudgetFraction();
    if (budgetFraction > 1.0) {
        budgetFraction = 1.0;
    } else if (!(budgetFraction >= 0.0)) {
        budgetFraction = 0.0;
    }
    menuObject.SetMember("size", budgetFraction);

    if (budgetFraction >= 1.0) {
        if (lastBudgetFraction < 1.0) {
            SendHUDMessage::ShowHUDMessage(DAT_1437323c8, "UIMenuCancel", true, true);
        }
        fxMenu->sizeIndicator->CreateAndSetFiltersToHUD(kHUDColorWarning, 1.0f);
    } else if (budgetFraction >= 0.9) {
        fxMenu->sizeIndicator->CreateAndSetFiltersToHUD(kHUDColorWarning, 1.0f);
    } else {
        fxMenu->sizeIndicator->CreateAndSetFiltersToHUD(kHUDColorGameplay, 1.0f);
    }
    lastBudgetFraction = budgetFraction;
    BSGFxShaderFXTarget* powerIndicator = fxMenu->powerIndicator;
    powerIndicator->SetToHUDColor(Workshop::GetPowerRating(*workshop) < 0);
    menuObject.SetMember("happinessBarVisible", !Workshop::ShouldHideHappinessBar(*workshop));

    DAT_1437836c0 = power;
    DAT_1437836c4 = food;
    DAT_1437836c8 = water;
    DAT_1437836cc = beds;
    DAT_1437836d0 = safety;
    DAT_1437836d4 = people;
    DAT_1437836d8 = happiness;
    DAT_1437836dc = foodRating;
    DAT_1437836e0 = waterRating;
    DAT_1437836e4 = safetyRating;
    DAT_1437836e8 = happinessTarget;
    DAT_1437836ec = bedsRating;
    DAT_1437836f0 = false;
}
}   // namespace f4m_140bf5ef0
