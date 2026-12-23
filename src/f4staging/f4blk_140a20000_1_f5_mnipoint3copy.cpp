// src/f4staging/f4blk_140a20000_1_f5_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "MemoryManager.h"
#include "Scaleform_GFx_Value.h"
#include <memory>

// @f4 0x140a216c0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140a216c0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace BSStringPool {
class Entry;
}
class BSFixedStringCS {
  public:
    BSStringPool::Entry *pData;
    BSFixedStringCS &operator=(const BSFixedStringCS &);
    const char *QString() const;
    unsigned QLength() const;
    ~BSFixedStringCS();
};
class HUDMarkerData {
  public:
    unsigned hMarkerTarget;
    NiPoint3 tMarkerLocation;
    NiPoint2 MovieCoords;
    float fHeading, fDistanceToPlayerSqr, fMarkerDisplayDistance;
    unsigned eMarkerIconType, eRelativeMarkerHeight, eMapMarkerSubCategories, eMapMarkerType;
    bool bShowFloatingQuestMarker, bHostile;
    const BSFixedStringCS &GetMajorFrame() const;
    const BSFixedStringCS &GetMinorFrame() const;
    const BSFixedStringCS &GetFlashSymbolNameForMapMarker() const;
    float CalculateLocationMarkerScale() const;
    float CalculateLocationMarkerAlpha() const;
    float CalculateQuestMarkerDisplayScale() const;
};
using Scaleform::GFx::Value;
extern void FUN_1420b9c30(Value::ObjectInterface *, Value *, void *);
extern void FUN_1420b9c80(Value::ObjectInterface *, Value *, void *);

class ManagedValue : public Value {
  public:
    bool IsManaged() const { return ((unsigned(Type) >> 6) & 1) != 0; }
    ManagedValue(const ManagedValue &rhs) {
        pObjectInterface = 0;
        Type = rhs.Type;
        mValue = rhs.mValue;
        DataAux = rhs.DataAux;
        if (rhs.IsManaged()) {
            pObjectInterface = rhs.pObjectInterface;
            FUN_1420b9c30(pObjectInterface, this, mValue.pData);
        }
    }
    ~ManagedValue() {
        if (IsManaged()) {
            FUN_1420b9c80(pObjectInterface, this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }
};
class BSGFxObject : public ManagedValue {
    char handler[24];

  public:
    // GetMember returns a Value whose managed object is released after display construction.
    ManagedValue FUN_1420f0dc0(const char *) const;
    void SetMemberString(const char *, const char *);
};
// The array destructor takes its member buffer and count. Its elements are opaque here.
extern void FUN_140a08eb0(void *, size_t);
class ScaleformHeap {
  public:
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void reserved4() = 0;
    virtual void reserved5() = 0;
    virtual void reserved6() = 0;
    virtual void reserved7() = 0;
    virtual void reserved8() = 0;
    virtual void reserved9() = 0;
    virtual void reserved10() = 0;
    virtual void reserved11() = 0;
    virtual void Free(void *) = 0;
};
extern ScaleformHeap *DAT_146577eb0;
class BSGFxDisplayObject : public BSGFxObject {
    BSGFxDisplayObject *pParentDisplayObject;
    unsigned __int64 InitialState;

  public:
    struct DisplayObjectInit {
        __declspec(align(16)) char initDisplayInfo[224];
        BSFixedStringCS symbolName, instanceName;
        int depth;
        void *data;
        size_t size, capacity;
        DisplayObjectInit(const char *);
        ~DisplayObjectInit() {
            FUN_140a08eb0(data, size);
            if (data)
                DAT_146577eb0->Free(data);
        }
    };
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void *);
    BSGFxDisplayObject(BSGFxDisplayObject &, const DisplayObjectInit &);
    BSGFxDisplayObject(const Value &);
    virtual ~BSGFxDisplayObject();
};
extern bool FUN_14210d620(BSGFxDisplayObject *, const char *);
extern bool FUN_14210d680(BSGFxDisplayObject *, const char *);
class BSGFxDisplayObjectScopedUpdate {
    __declspec(align(16)) char displayInfo[464];

  public:
    enum VERTICAL_ALIGNMENT { Top };
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject &);
    ~BSGFxDisplayObjectScopedUpdate();
    void ScaleToHeight(float);
    void SetAlpha(float);
    void AlignVertical(VERTICAL_ALIGNMENT, float);
    void SetYScale(float);
};
extern void FUN_14210de70(BSGFxDisplayObjectScopedUpdate *, float);
class BSGFxShaderFXTarget : public BSGFxDisplayObject {
    char shaderState[96];

  public:
    void SetToHUDColor(bool);
};
class HUDCompassMarkerBase : public BSGFxShaderFXTarget {
  protected:
    bool bShowHUDWarningColor;
};
class HUDCompassMarker : public HUDCompassMarkerBase {
    HUDMarkerData CompassMarkerData;
    BSFixedStringCS MajorFrameLabel, MinorFrameLabel;
    std::unique_ptr<BSGFxDisplayObject> spLocationIcon_mc, spMarkerShape_mc;
    float MarkerDistanceSqr;
    unsigned eMapMarkerType;

  public:
    void SetCompassMarkerData(const HUDMarkerData &);
};
extern float DAT_14375fca8;
class PowerArmorGeometry;
extern PowerArmorGeometry *DAT_145a601b0;
extern bool FUN_14127aa80(const PowerArmorGeometry *);
extern const char DAT_142c50118[], DAT_142c4bb83[];
struct DistanceText {
    char buffer[32];
    const char *text;
    unsigned short length, capacity;
    DistanceText() : text(0), length(0), capacity(0) {}
};
// The formatter uses a 32-byte fixed string with two adjacent 16-bit fields.
extern int FUN_140a22630(DistanceText *, const char *, ...);

template <class T> inline bool UpdateMarkerField(T &field, const T &value) {
    if (!(field == value)) {
        field = value;
        return true;
    }
    return false;
}
inline bool operator==(const BSFixedStringCS &lhs, const BSFixedStringCS &rhs) { return lhs.pData == rhs.pData; }

// src: PC_PDB_2019 0x140a216c0
void HUDCompassMarker::SetCompassMarkerData(const HUDMarkerData &arMarkerData) {
    HUDMarkerData &marker = CompassMarkerData;
    marker = arMarkerData;
    bool major = UpdateMarkerField(MajorFrameLabel, CompassMarkerData.GetMajorFrame());
    bool distance = UpdateMarkerField(MarkerDistanceSqr, CompassMarkerData.fDistanceToPlayerSqr) || major;
    bool color = UpdateMarkerField(bShowHUDWarningColor, CompassMarkerData.bHostile);
    bool type = UpdateMarkerField(eMapMarkerType, CompassMarkerData.eMapMarkerType);
    bool minor = UpdateMarkerField(MinorFrameLabel, CompassMarkerData.GetMinorFrame()) || major || type;
    if (major)
        FUN_14210d620(this, MajorFrameLabel.QString());
    if (type) {
        spLocationIcon_mc = std::unique_ptr<BSGFxDisplayObject>(
            eMapMarkerType == 90 ? 0
                                 : new BSGFxDisplayObject(
                                       *this, BSGFxDisplayObject::DisplayObjectInit(
                                                  CompassMarkerData.GetFlashSymbolNameForMapMarker().QString())));
    }
    BSGFxDisplayObject MarkerIcon_mc(spLocationIcon_mc ? ManagedValue(*spLocationIcon_mc)
                                                       : FUN_1420f0dc0("MarkerIcon_mc"));
    if (major) {
        spMarkerShape_mc = std::unique_ptr<BSGFxDisplayObject>(
            marker.eMarkerIconType >= 1 && marker.eMarkerIconType <= 3
                ? new BSGFxDisplayObject(MarkerIcon_mc.FUN_1420f0dc0("MarkerShape_mc"))
                : 0);
    }
    if (minor && MinorFrameLabel.QLength())
        FUN_14210d620(&MarkerIcon_mc, MinorFrameLabel.QString());
    if (spLocationIcon_mc && (type || distance)) {
        {
            BSGFxDisplayObjectScopedUpdate displayInfo(*spLocationIcon_mc);
            displayInfo.ScaleToHeight(CompassMarkerData.CalculateLocationMarkerScale());
            displayInfo.SetAlpha(CompassMarkerData.CalculateLocationMarkerAlpha());
        }
        {
            BSGFxDisplayObjectScopedUpdate displayInfo(*spLocationIcon_mc);
            displayInfo.AlignVertical(BSGFxDisplayObjectScopedUpdate::Top, DAT_14375fca8);
        }
    }
    if (distance && marker.eMarkerIconType >= 1 && marker.eMarkerIconType <= 3) {
        BSGFxDisplayObject Distance_tf(MarkerIcon_mc.FUN_1420f0dc0("Distance_tf"));
        Distance_tf.SetMemberString("autoSize", "center");
        unsigned meters = static_cast<unsigned>(CompassMarkerData.fMarkerDisplayDistance);
        if (meters <= 99 && !FUN_14127aa80(DAT_145a601b0)) {
            DistanceText distanceText;
            FUN_140a22630(&distanceText, "%02u", meters);
            FUN_14210d680(&Distance_tf, distanceText.text ? distanceText.text : DAT_142c4bb83);
        } else
            FUN_14210d680(&Distance_tf, DAT_142c50118);
        float scale = CompassMarkerData.CalculateQuestMarkerDisplayScale();
        BSGFxDisplayObjectScopedUpdate displayInfo(*spMarkerShape_mc);
        FUN_14210de70(&displayInfo, scale);
        displayInfo.SetYScale(scale);
    }
    if (color)
        SetToHUDColor(bShowHUDWarningColor);
}
}   // namespace f4m_140a216c0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
