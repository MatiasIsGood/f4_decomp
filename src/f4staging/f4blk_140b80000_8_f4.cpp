// src/f4staging/f4blk_140b80000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140b88120
namespace f4m_140b88120 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* object, const char* name, Value* result, bool displayObject) const;
        void ObjectRelease(Value* value, void* object);
    };

    Value() : objectInterface(0), type(kUndefined) {}
    ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, value.object);
        }
    }

    bool GetMember(const char* name, Value* result) const {
        return objectInterface->GetMember(value.object, name, result, (type & kTypeMask) == kDisplayObject);
    }

    bool IsInt() const { return (type & kTypeMask) == kInt; }
    int GetInt() const { return value.integer; }

    bool IsManagedValue() const { return ((type >> kManagedBit) & 1) != 0; }

private:
    enum Type {
        kUndefined = 0,
        kInt = 4,
        kDisplayObject = 10,
        kManagedBit = 6,
        kTypeMask = 0x8f
    };

    ObjectInterface* objectInterface;
    uint32_t type;
    union {
        void* object;
        int integer;
    } value;
    uintptr_t auxiliaryData;
};
}
}

class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formData[0x18];
};

class TESObjectCELL : public TESForm {};

class TESWorldSpace : public TESForm {
public:
    void AdjustMapMarkerCoord(NiPoint3& position, bool toWorld);

    unsigned char worldData[0x68];
    uint8_t worldFlags;
};

class TESObjectREFR : public TESForm {
public:
    TESWorldSpace* GetWorldspace();

    unsigned char referenceData[0x98];
    TESObjectCELL* parentCell;
};

class PlayerCharacter : public TESObjectREFR {
public:
    void SetPlayerMapMarker(const NiPoint3& position, TESForm* area);
};

class WorldCameraMode {
public:
    static TESWorldSpace* DetermineMapWorld();
};

class PipboySubMenu {
public:
    virtual ~PipboySubMenu();

protected:
    Scaleform::GFx::Value* root;
    Scaleform::GFx::Value* menuPage;
};

class PipboyMapMenu : public PipboySubMenu {
public:
    void SetPlayerMarker(float x, float y);
};

extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x140b88120
void PipboyMapMenu::SetPlayerMarker(float x, float y) {
    bool localMap = false;
    Scaleform::GFx::Value currentTab;
    root->GetMember("CurrentTab", &currentTab);
    if (currentTab.IsInt()) {
        localMap = currentTab.GetInt() == 1;
    }
    TESForm* area;
    if (localMap) {
        if (DAT_145aa4388->GetWorldspace()) {
            area = DAT_145aa4388->GetWorldspace();
        } else {
            area = DAT_145aa4388->parentCell;
        }
    } else {
        area = WorldCameraMode::DetermineMapWorld();
    }
    if (area) {
        NiPoint3 position(x, y, 0.0f);
        if (!localMap && (static_cast<TESWorldSpace*>(area)->worldFlags & 0x40) == 0) {
            static_cast<TESWorldSpace*>(area)->AdjustMapMarkerCoord(position, true);
        }
        DAT_145aa4388->SetPlayerMapMarker(position, area);
    }
}
}   // namespace f4m_140b88120

// @f4 0x140b88260
namespace f4m_140b88260 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern float DAT_145b5b6d4;
extern const float DAT_143781420;

class MemoryContextScope {
public:
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

private:
    unsigned previous;
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    Value(double number) : objectInterface(nullptr), type(VT_Number) { data.number = number; }
    ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Undefined;
    }

    bool IsDisplayObject() const { return (type & VTF_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* method, Value* result, const Value* args, uint64_t count) const {
        return objectInterface->Invoke(data.object, result, method, args, count, IsDisplayObject());
    }

private:
    class ObjectInterface {
    public:
        bool Invoke(void*, Value*, const char*, const Value*, uint64_t, bool);
        void ObjectRelease(Value*, void*);
    };
    enum ValueType { VT_Undefined = 0, VT_Number = 5, VT_DisplayObject = 10, VTF_Managed = 0x40, VTF_TypeMask = 0x8f };
    bool IsManagedValue() const { return (type & VTF_Managed) != 0; }

    ObjectInterface* objectInterface;
    ValueType type;
    union {
        double number;
        void* object;
    } data;
    uint64_t auxiliary;
};
}
}

class PipboyMapMenu {
public:
    void OnLeftStickInput(float x, float y);

private:
    char menuData[0x30];
    Scaleform::GFx::Value mapPage;
};

// src: PC_PDB_2019 0x140b88260
void PipboyMapMenu::OnLeftStickInput(float x, float y) {
    MemoryContextScope context(0x44);
    if (mapPage.IsDisplayObject()) {
        const float stickSpeed = DAT_143781420;
        const float panX = stickSpeed * x * DAT_145b5b6d4;
        const float panY = stickSpeed * y * DAT_145b5b6d4;
        Scaleform::GFx::Value args[2] = { panX, panY };
        mapPage.Invoke("OnLeftStickInput", nullptr, args, 2);
    }
}
}   // namespace f4m_140b88260

// @f4 0x140b883b0
namespace f4m_140b883b0 {
extern const char DAT_142d1fe68[];
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class ScrapHeapContextScope
{
public:
    ScrapHeapContextScope(uint32_t context) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScrapHeapContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace Scaleform {
namespace GFx {

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Boolean = 0x02,
        VT_Number = 0x05,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* pthis, const char* name, const Value* args, size_t nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    union ValueUnion
    {
        double NValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;  // +0x00
    ValueType Type;                     // +0x08
    ValueUnion mValue;                  // +0x10
    size_t DataAux;                     // +0x18
};

}  // namespace GFx
}  // namespace Scaleform

class PipboyMapMenu
{
public:
    void OnRightStickInput(float a2, float a3);

    char pad00[0x30 - 0x00];
    Scaleform::GFx::Value::ObjectInterface* pInterface;  // 30
    volatile uint32_t uiState;                           // 38
    Scaleform::GFx::Value* pValue;                       // 40
};

// src: PC_PDB_2019 0x140b883b0
void PipboyMapMenu::OnRightStickInput(float a2, float a3)
{
    ScrapHeapContextScope scope(0x44);
    if ((uiState & 0x8f) == 0x0a)
    {
        Scaleform::GFx::Value args[2] = { Scaleform::GFx::Value(a2), Scaleform::GFx::Value(a3) };
        pInterface->Invoke(pValue, 0, DAT_142d1fe68, args, 2, (uiState & 0x8f) == 0x0a);
    }
}
}   // namespace f4m_140b883b0

// @f4 0x140b88e30
namespace f4m_140b88e30 {
class LocalMapRenderer;
namespace nsPipboy_LocalMap {
    LocalMapRenderer* InitRenderer(bool a_arg);
    void CreateRenderer();
}
namespace LocalMapCameraUpdate { struct Event {}; }

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
};

class BSTEventSource_140b88540 : public BSTEventSource<LocalMapCameraUpdate::Event> {};
BSTEventSource_140b88540* GetEventSource_140b88540();

extern BSSpinLock DAT_145a67ee8;
extern LocalMapRenderer* DAT_145a67eb0;

// Creates the local map renderer once, under its lock, and tells the camera-update listeners.
// src: PC_PDB_2019 0x140b88e30
void nsPipboy_LocalMap::CreateRenderer()
{
    BSAutoLock<BSSpinLock> guard(DAT_145a67ee8);
    if (!DAT_145a67eb0) {
        DAT_145a67eb0 = nsPipboy_LocalMap::InitRenderer(false);
        GetEventSource_140b88540()->Notify(LocalMapCameraUpdate::Event());
    }
}
}   // namespace f4m_140b88e30
