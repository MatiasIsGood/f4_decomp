// src/f4staging/f4blk_141290000_7_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x141297120
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141297120 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" {
struct tagPOINT { long x; long y; };
__declspec(dllimport) int __stdcall GetCursorPos(tagPOINT *);
__declspec(dllimport) short __stdcall GetAsyncKeyState(int);
}

namespace BSStringPool { class Entry; }
class BSFixedStringCS {
public:
    unsigned int QLength() const;
    const char *QString() const;
    BSStringPool::Entry *pData;
};

class NiPoint2 {
public:
    NiPoint2(float fX, float fY) { x = fX; y = fY; }
    float x;
    float y;
};

class TESModel : public BaseFormComponent {
public:
    virtual ~TESModel();
    virtual const char *GetModel() const;
    char modelState[0x28];
};

class BGSTransform : public TESForm {
public:
    struct TransformData {
        NiPoint3 Position;
        NiPoint3 Rotation;
        float fScale;
        float MinZoom;
        float MaxZoom;
    };
    TransformData Data;
};

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO

class TESBoundObject;
class TESLoadScreen : public TESForm {
public:
    struct LoadNIFData {
        TESBoundObject *pLoadNIF;
        short sRotationMin;
        short sRotationMax;
        TESModel Model;
        BGSTransform *pTransform;
        float fMinZoom;
        float fMaxZoom;
    };

    const TESModel *GetLoadNIF() const;

    const BGSTransform *GetTransform() const { return pLoadNIFData ? pLoadNIFData->pTransform : 0; }
    float GetMinZoom() const { return pLoadNIFData ? pLoadNIFData->fMinZoom : -1.0f; }
    float GetMaxZoom() const { return pLoadNIFData ? pLoadNIFData->fMaxZoom : 1.0f; }
    const TESModel *GetModelOverride() const { return pLoadNIFData ? &pLoadNIFData->Model : 0; }
    float GetMinRotation() const { return pLoadNIFData ? (float)pLoadNIFData->sRotationMin : -180.0f; }
    float GetMaxRotation() const { return pLoadNIFData ? (float)pLoadNIFData->sRotationMax : 180.0f; }
    bool GetAllowRotation() const { return !((iFormFlags >> 15) & 1); }

    void *Conditions;
    LoadNIFData *pLoadNIFData;
};

class IMenu {
public:
    virtual ~IMenu();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    char menuState[0xd8];
};
class GameMenuBase : public IMenu {
public:
    virtual ~GameMenuBase();
};

class BGSLocation;
class LoadingMenu : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

protected:
    void InitModel();
    void SetForegroundModel(const TESModel *, float, NiPoint3, NiPoint3, const char *, float, float);
    void RotateModel(float afDelta);
    void UpdateSounds(unsigned __int64 aTime, bool aAutoRotating);
    void AdjustZoom(float aDelta);
    void AdjustPan(const NiPoint2 &arDelta);
    void ToggleHoloMode();

    BGSLocation *pLoadLocation;             // 0xe0
    TESLoadScreen *pArtScreen;              // 0xe8
    char loadState[0xb0];                   // 0xf0
    float fModelMinAggregateRotation;       // 0x1a0
    float fModelMaxAggregateRotation;       // 0x1a4
    float fFrameTimeDelta;                  // 0x1a8
    float CurrentZoom;                      // 0x1ac
    float MinZoom;                          // 0x1b0
    float MaxZoom;                          // 0x1b4
    char panState[0x58];                    // 0x1b8
    unsigned __int64 LastAdvanceMovieTime;  // 0x210
    unsigned __int64 LastUserInteractTime;  // 0x218
    char soundState[0x4c];                  // 0x220
    unsigned int NumFrames;                 // 0x26c
    bool bLoadingIntoInterior;              // 0x270
    bool bMenuAdded;
    bool LeftButtonDown;
    bool RightButtonDown;
    bool AllowRotation;                     // 0x274
    bool AutoRotate;
    bool AutoRotateInvert;
    bool HoloMode;
    bool bLoadScreenShown;                  // 0x278
    bool LeftStickReady;
    bool RightStickReady;
    bool LeftStickWasPreviouslyActive;
    bool RightStickWasPreviouslyActive;     // 0x27c
    bool ModelRequested;
    bool PCKeysDebounced;                   // 0x27e
};

extern bool DAT_146732e05;
extern Setting DAT_1438082f8;   // auto rotate speed
extern Setting DAT_143808310;   // idle time before auto rotate
extern Setting DAT_143808280;   // mouse rotate speed
extern Setting DAT_143808298;   // mouse zoom speed
extern Setting DAT_143808268;   // key pan speed
extern tagPOINT DAT_145adbea0;  // last cursor position
extern bool DAT_145adbea8;      // holo key was down
extern BSFixedStringCS DAT_145adbe48, DAT_145adbe50, DAT_145adbe58, DAT_145adbe60, DAT_145adbe68;

// src: PC_PDB_2019 0x141297120
void LoadingMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    InitModel();
    fFrameTimeDelta = afTimeDelta;
    DAT_146732e05 = false;
    if (pArtScreen) {
        const BGSTransform *transform = pArtScreen->GetTransform();
        NiPoint3 rotation = transform ? transform->Data.Rotation : DAT_145c08da0;
        NiPoint3 translation = transform ? transform->Data.Position : DAT_145c08da0;
        float scale = transform ? transform->Data.fScale : 1.0f;
        MinZoom = pArtScreen->GetMinZoom();
        MaxZoom = pArtScreen->GetMaxZoom();
        const char *model = pArtScreen->GetModelOverride() ? pArtScreen->GetModelOverride()->GetModel() : "";
        SetForegroundModel(pArtScreen->GetLoadNIF(), scale, rotation, translation, model,
                           pArtScreen->GetMinRotation(), pArtScreen->GetMaxRotation());
        AllowRotation = pArtScreen->GetAllowRotation();
        fModelMinAggregateRotation = pArtScreen->GetMinRotation();
        fModelMaxAggregateRotation = pArtScreen->GetMaxRotation();
        pArtScreen = 0;
    }
    if (AllowRotation && AutoRotate) {
        RotateModel(-(DAT_1438082f8.uValue.f * afTimeDelta * (AutoRotateInvert ? -1.0f : 1.0f)));
    } else if (auiTime - LastUserInteractTime > DAT_143808310.uValue.u) {
        AutoRotate = true;
    }
    LastAdvanceMovieTime = auiTime;
    UpdateSounds(auiTime, AutoRotate);
    GameMenuBase::AdvanceMovie(afTimeDelta, auiTime);
    if (NumFrames++ == 1) {
        LeftStickReady = !LeftStickWasPreviouslyActive;
        RightStickReady = !RightStickWasPreviouslyActive;
    }
    tagPOINT cursorPos;
    GetCursorPos(&cursorPos);
    if (DAT_145adbea0.x != cursorPos.x || DAT_145adbea0.y != cursorPos.y) {
        if (GetAsyncKeyState(1)) {
            RotateModel(-((float)(cursorPos.x - DAT_145adbea0.x) * afTimeDelta * DAT_143808280.uValue.f));
            LastUserInteractTime = auiTime;
            int zoomDelta = cursorPos.y - DAT_145adbea0.y;
            AutoRotate = false;
            AdjustZoom((float)zoomDelta * afTimeDelta * DAT_143808298.uValue.f);
        }
        DAT_145adbea0 = cursorPos;
    }
    bool keyDown = false;
    if (!PCKeysDebounced && DAT_145adbe48.QLength() && GetAsyncKeyState(*DAT_145adbe48.QString())) {
        AdjustPan(NiPoint2(0.0f, DAT_143808268.uValue.f));
        keyDown = true;
    }
    if (!PCKeysDebounced && DAT_145adbe50.QLength() && GetAsyncKeyState(*DAT_145adbe50.QString())) {
        AdjustPan(NiPoint2(0.0f, -DAT_143808268.uValue.f));
        keyDown = true;
    }
    if (!PCKeysDebounced && DAT_145adbe58.QLength() && GetAsyncKeyState(*DAT_145adbe58.QString())) {
        AdjustPan(NiPoint2(-DAT_143808268.uValue.f, 0.0f));
        keyDown = true;
    }
    if (!PCKeysDebounced && DAT_145adbe60.QLength() && GetAsyncKeyState(*DAT_145adbe60.QString())) {
        AdjustPan(NiPoint2(DAT_143808268.uValue.f, 0.0f));
        keyDown = true;
    }
    if (!PCKeysDebounced && DAT_145adbe68.QLength()) {
        keyDown = GetAsyncKeyState(*DAT_145adbe68.QString()) != 0;
        if (DAT_145adbea8 && !keyDown)
            ToggleHoloMode();
        DAT_145adbea8 = keyDown;
    } else if (!keyDown) {
        PCKeysDebounced = false;
    }
}
}   // namespace f4m_141297120
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
