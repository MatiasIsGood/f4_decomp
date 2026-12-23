// src/f4staging/f4blk_140b30000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140b3d7a0
namespace f4m_140b3d7a0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        void ObjectRelease(Value* value, void* data);
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
    };

    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        bool BValue;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name)
enum UI_MESSAGE_RESULTS {
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

class TESObjectREFR;

// The face generation helpers.  src: PC_PDB_2019 (namespace name)
namespace BSFaceGenUtils {
    // src: PC_PDB_2019 (bound name)
    void AddBoneTint(TESObjectREFR* ref, int tint);
}

// Builds and caches the game's faces.  src: PC_PDB_2019 (class name)
class BSFaceGenManager {
public:
    // src: PC_PDB_2019 (bound name)
    void ClearModelCache();
};
// The face generation manager.  src: PC_PDB_2019 (BSFaceGenManager* pinstanceS)
extern BSFaceGenManager* DAT_1458d0880;

// The character being edited, which of two it is, and whether the face changed.  src: reasoned
extern TESObjectREFR* DAT_145a67400;
extern TESObjectREFR* DAT_145a67408;
extern int DAT_145a67440;
extern bool DAT_145a5d210;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;    // +20
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The character look editor.  src: PC_PDB_2019 (class name)
class LooksMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// Handles a message to the look editor: reopening it clears the movie's close confirmation; closing it resets the
// edited character's bone tint and the face model cache. The base menu then handles every message.
// src: PC_PDB_2019 0x140b3d7a0
UI_MESSAGE_RESULTS LooksMenu::ProcessMessage(UIMessage& arMessage)
{
    switch (arMessage.eType) {
    case kMessage_Reshow: {
        Scaleform::GFx::Value confirmClose(false);
        menuObj.SetMember("confirmClose", confirmClose);
        break;
    }
    case kMessage_Hide:
        BSFaceGenUtils::AddBoneTint(DAT_145a67440 == 0 ? DAT_145a67400 : DAT_145a67408, 0x7fffffff);
        DAT_1458d0880->ClearModelCache();
        DAT_145a5d210 = false;
        break;
    }
    return IMenu::ProcessMessage(arMessage);
}
}   // namespace f4m_140b3d7a0

// @f4 0x140b3d880
namespace f4m_140b3d880 {
namespace BSStringPool {
class Entry;
}
class BSFixedString {
public:
    BSFixedString(const char *apString);
    ~BSFixedString();
    BSStringPool::Entry *pData;
};

template <class T> class NiPointer {
public:
    T *pObject;
    NiPointer(T *apObject) : pObject(apObject) {
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    T *operator->() const { return pObject; }
};

namespace BSGraphics {
class Texture;
enum Usage { kUsage_Staging = 3 };
enum Format { kFormat_R8 = 0x3d };
enum Map { kMap_Read = 1 };
class TextureAccess {
public:
    void *pData;
    unsigned __int64 layout[2];
};
class Renderer {
public:
    void GetTextureDimensions(Texture *apTexture, unsigned &arWidth, unsigned &arHeight);
    Texture *CreateTextureFromBuffer(unsigned auiWidth, unsigned auiHeight, char *apData, bool abSRGB,
                                     bool abSupportUnorderedAccess, Usage aeUsage, Format aeFormat, bool abMipMaps);
    void CopyTexture(Texture *apSourceTexture, Texture *apDestTexture, unsigned auiX, unsigned auiY, unsigned auiWidth,
                     unsigned auiHeight);
    bool MapTexture(Texture *apTexture, Map aeMap, TextureAccess &arTextureAccess);
    void UnmapTexture(Texture *apTexture);
};
} // namespace BSGraphics
extern void FUN_141d0b390(BSGraphics::Renderer *self); // takes the renderer lock (the PDB folds its name with Unlock)
extern void FUN_141d0b3b0(BSGraphics::Renderer *self); // BSGraphics::Renderer::Unlock
extern BSGraphics::Renderer DAT_1461e0900;

class NiTexture : public NiRefObject {
public:
    static NiTexture *CreateEmpty(const BSFixedString &kFileName, bool abIsSRGB, bool);
    char textureData[0x28];
    BSGraphics::Texture *pRendererTexture;
};

namespace BSResource {
struct TextureEntry {
    char entryKey[0xc];
    volatile unsigned uiCtrl;
    char entryData[0x10];
    NiTexture *pTexture;
    bool IsLoaded() const {
        unsigned stage = uiCtrl & 0x70000000;
        return stage == 0x30000000 || stage == 0x40000000;
    }
};
} // namespace BSResource
struct TextureHandle {
    BSResource::TextureEntry *pEntry;
    operator bool() const { return pEntry != 0; }
    unsigned QCtrl() const { return pEntry ? pEntry->uiCtrl : 0; }
    bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }
    NiTexture *QTexture() const { return pEntry->pTexture; }
};
extern int FUN_141c97460(const TextureHandle &arHandle, bool abFlush);                       // BSTextureDB::WaitFor
extern TextureHandle &FUN_140125320(TextureHandle *self, BSResource::TextureEntry *apRhs); // RHandleType::operator=

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value *val, void *pobj);
        bool SetMember(void *pdata, const char *name, const Value &value, bool isdobj);
    };
    enum ValueType { VT_Undefined = 0, VT_Boolean = 2, VT_UInt = 4, VT_DisplayObject = 10, VT_TypeMask = 0x8f };
    ObjectInterface *pObjectInterface;
    unsigned Type;
    union ValueUnion {
        unsigned UValue;
        bool BValue;
        void *pData;
    } mValue;
    size_t DataAux;
    Value(unsigned v) : pObjectInterface(0), Type(VT_UInt) { mValue.UValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }
    unsigned GetType() const { return Type & VT_TypeMask; }
    bool SetMember(const char *name, const Value &value) {
        return pObjectInterface->SetMember(mValue.pData, name, value, GetType() == VT_DisplayObject);
    }
};
} // namespace GFx
} // namespace Scaleform

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual bool GetGraphVariableImpl(const BSFixedString &arVariable, bool &arbOut) const;
    bool GetGraphVariableBool(const BSFixedString &arVariable, bool &arbOut) const {
        return GetGraphVariableImpl(arVariable, arbOut);
    }
};
class TESForm {
public:
    virtual ~TESForm();
    char formData[0x40];
};
class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {
public:
    char referenceData[0xc0];
};
class Actor;
class AIProcess {
public:
    bool QFaceGenLoadPending() const;
    void SetProcedureHeadTrackTarget(Actor *apForActor, TESObjectREFR *apRef);
};
enum SEX { SEX_MALE, SEX_FEMALE };
class Actor : public TESObjectREFR {
public:
    char actorData[0x1f0];
    AIProcess *pCurrentProcess;
    AIProcess *GetCurrentProcess() const { return pCurrentProcess; }
    SEX GetSex() const;
};
class PlayerCharacter : public Actor {};

class BGSHeadPart {
public:
    enum HeadPartType { kHeadPartType_Eyes = 2 };
};
class BGSChargenUtils {
public:
    enum UndoType { kUndoType_None = 8 };
    char eventSource[0x58];
    Actor *pActor;
    Actor *GetActor() const { return pActor; }
    unsigned GetFacialRegionFromTextureValue(unsigned auiTextureVal) const;
    unsigned GetFacialRegionFromHeadPartType(BGSHeadPart::HeadPartType aeType) const;
    void SetHairColor(unsigned auiIndex);
    void SetSkinToneColorIndex(unsigned auiIndex);
    void CreateSavePoint(UndoType aeType, unsigned auiTargetRegion);
    void DoUpdate();
};
namespace BSFaceGenUtils {
void AddBoneTint(TESObjectREFR *apRefObject, int aiRegion);
void RemoveHairHighlight(TESObjectREFR *apRefObject);
void HighlightHair(TESObjectREFR *apRefObject);
} // namespace BSFaceGenUtils

struct HeadPartChangeEntry {
    BGSHeadPart::HeadPartType Key;
    unsigned Value;
    HeadPartChangeEntry *pNext;
};
extern void FUN_140b44eb0(const BGSHeadPart::HeadPartType &, const unsigned &); // BSTScatterTableKernel::NoOpFunctor
class HeadPartChangeMap {
public:
    struct iterator {
        HeadPartChangeEntry *pEntry;
        HeadPartChangeEntry *pEnd;
        explicit iterator(HeadPartChangeEntry *apEnd) : pEntry(apEnd), pEnd(apEnd) {}
        iterator(HeadPartChangeEntry *apEntries, unsigned auiCapacity) : pEntry(0), pEnd(0) {
            if (apEntries) {
                pEntry = apEntries;
                pEnd = apEntries + auiCapacity;
                while (AtEmpty())
                    ++pEntry;
            }
        }
        bool AtEmpty() const { return pEntry < pEnd && !pEntry->pNext; }
        iterator &operator++() {
            do
                ++pEntry;
            while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const iterator &arRhs) const { return pEntry != arRhs.pEntry; }
        HeadPartChangeEntry *operator->() const { return pEntry; }
    };
    unsigned __int64 pad00;
    unsigned pad08;
    unsigned uiCapacity;
    unsigned uiFree;
    unsigned uiGood;
    const HeadPartChangeEntry *pSentinel;
    unsigned __int64 allocPad;
    HeadPartChangeEntry *pEntries;
    void clear() {
        if (pEntries) {
            HeadPartChangeEntry *pentry = pEntries;
            unsigned uicount = uiCapacity;
            while (uicount) {
                --uicount;
                if (pentry->pNext) {
                    FUN_140b44eb0(pentry->Key, pentry->Value);
                    pentry->pNext = 0;
                }
                ++pentry;
            }
        } else
            uiCapacity = 0;
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }
};
extern void FUN_140b433b0(const HeadPartChangeMap *self, HeadPartChangeMap &arRhs); // BSTHashMapBase::CopyTo

class LooksMenuEvent {
public:
    int eType;
    LooksMenuEvent(int aeType) : eType(aeType) {}
};
template <class Event> class BSTEventSource;
extern void FUN_140b44ec0(BSTEventSource<LooksMenuEvent> *self, const LooksMenuEvent &arEvent); // BSTEventSource::Notify
struct LooksMenuEventSource {
    void *pSingletonData;
    char eventSource[0x58];
    void Notify(const LooksMenuEvent &arEvent) {
        FUN_140b44ec0(reinterpret_cast<BSTEventSource<LooksMenuEvent> *>(eventSource), arEvent);
    }
};

class UcharArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned aiNewSize);
};

class IMenu {
public:
    virtual ~IMenu();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    char handlerData[0x18];
    Scaleform::GFx::Value MenuObj;
    char menuData[0x30];
};
extern void FUN_14210eed0(IMenu *self, float afTimeDelta, unsigned __int64 auiTime); // IMenu::AdvanceMovie
class GameMenuBase : public IMenu {
public:
    char gameMenuData[0x70];
    void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) { FUN_14210eed0(this, afTimeDelta, auiTime); }
};
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct ChargenCharacterUpdateEvent;
class LooksInputRepeatHandler {
public:
    virtual ~LooksInputRepeatHandler();
    char repeatData[0x3b];
    bool bRepeating; // our name: the PDB facts carry no layout for this class
    char repeatPad[4];
};

extern Actor *DAT_145a67400;
extern Actor *DAT_145a67408;
extern BGSChargenUtils *DAT_145a67420[2];
extern unsigned DAT_145a67430;
extern bool DAT_145a6743c;
extern unsigned DAT_145a67440;
extern unsigned DAT_145a67444;
extern unsigned DAT_145a67448[2];
extern unsigned DAT_145a67450[2];
extern unsigned DAT_145a67458;
extern UcharArray DAT_145a674b0[2];
extern BSFixedString DAT_145a674e0;
extern LooksMenuEventSource *DAT_145a675a0;
extern PlayerCharacter *DAT_145aa4388;
extern bool DAT_145a5d210;
extern unsigned DAT_14377e16c;
extern unsigned DAT_14377e380;
extern float DAT_146721cfc;

class LooksMenu : public GameMenuBase, public BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    struct QueuedPresetIntensityChangeData {
        unsigned uiRegionID;
        float fIntensity;
    };
    struct QueuedSaveData {
        BGSChargenUtils::UndoType eType;
        unsigned uiTargetRegion;
    };
    void *spInputLayer;
    LooksInputRepeatHandler InputRepeatHandler;
    void *pBracketExtents;
    TextureHandle hFacePickMask[2];
    unsigned uiCurrentRegionID;
    unsigned uiLastRegionID;
    QueuedPresetIntensityChangeData QueuedPresetIntensityChange[2];
    HeadPartChangeMap QueuedHeadPartChange[2];
    unsigned QueuedEyeColorChange[2];
    unsigned QueuedHairColorChange[2];
    unsigned QueuedSkinColorChange[2];
    QueuedSaveData QueuedSave;
    TESObjectREFR *spLookTarget;
    TESObjectREFR *spMirrorTarget;
    unsigned __int64 LastFaceUpdateTime;
    float fLookAtOnGain;
    bool DirtyA[2];
    bool ChangesCanceled;
    bool QueueHeadtracking;
    bool MotionBlurActive;
    bool LeftMouseDrag;
    bool RightMouseDrag;
    float OldMousePosition[2];

    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

protected:
    void ChangePresetIntensity(unsigned auiRegionID, float afNewIntensity);
    bool ChangeHeadPart(BGSHeadPart::HeadPartType aeType, unsigned aNewIndex);
};

static inline NiTexture *Retain(NiTexture *apTexture) {
    if (apTexture)
        apTexture->IncRefCount();
    return apTexture;
}
static inline bool IsCharGenMode() {
    switch (DAT_145a67430) {
    case 0:
    case 1:
    case 2:
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x140b3d880
void LooksMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
    Actor *ptarget = 0;
    if (DAT_145a67440 != 0)
        ptarget = DAT_145a67408;
    if (!ptarget)
        ptarget = DAT_145a67400;

    bool bfacePickReady = true;
    for (unsigned i = 0; i < 2; ++i) {
        if (hFacePickMask[i] && DAT_145a674b0[i].size == 0) {
            bfacePickReady = false;
            if (DAT_145a67444 == 2) {
                FUN_141c97460(hFacePickMask[i], false);
                hFacePickMask[i].QCtrl();
            }
            if (hFacePickMask[i].IsLoaded()) {
                NiTexture *spfacePickMask = hFacePickMask[i].QTexture();
                if (spfacePickMask)
                    spfacePickMask->IncRefCount();
                FUN_141d0b390(&DAT_1461e0900);
                DAT_1461e0900.GetTextureDimensions(spfacePickMask->pRendererTexture, DAT_145a67448[i],
                                                   DAT_145a67450[i]);
                NiTexture *spbuffer = Retain(NiTexture::CreateEmpty(BSFixedString("BufferedScreenshot"), false, false));
                BSGraphics::Texture *ptexture = DAT_1461e0900.CreateTextureFromBuffer(
                    DAT_145a67448[i], DAT_145a67450[i], 0, false, false, BSGraphics::kUsage_Staging,
                    BSGraphics::kFormat_R8, false);
                DAT_1461e0900.CopyTexture(spfacePickMask->pRendererTexture, ptexture, 0, 0, DAT_145a67448[i],
                                          DAT_145a67450[i]);
                spbuffer->pRendererTexture = ptexture;
                BSGraphics::TextureAccess textureAccess;
                DAT_1461e0900.MapTexture(ptexture, BSGraphics::kMap_Read, textureAccess);
                void *pdata = textureAccess.pData;
                if (pdata) {
                    DAT_145a674b0[i].SetSize(DAT_145a67448[i] * DAT_145a67450[i]);
                    memcpy_s(DAT_145a674b0[i].data, DAT_145a67448[i] * DAT_145a67450[i], pdata,
                             DAT_145a67448[i] * DAT_145a67450[i]);
                }
                DAT_1461e0900.UnmapTexture(spbuffer->pRendererTexture);
                FUN_141d0b3b0(&DAT_1461e0900);
                FUN_140125320(&hFacePickMask[i], 0);
                bfacePickReady = true;
                spbuffer->DecRefCount();
                spfacePickMask->DecRefCount();
            }
        }
    }
    if (bfacePickReady)
        MenuObj.SetMember("visible", true);

    if (DAT_14377e16c != 0xffffffff) {
        unsigned uisex = ptarget->GetSex();
        if (DAT_145a674b0[uisex].size > 0)
            uiCurrentRegionID = DAT_145a67420[DAT_145a67440]->GetFacialRegionFromTextureValue(DAT_14377e16c);
        else
            uiCurrentRegionID = DAT_14377e16c;
        DAT_14377e16c = 0xffffffff;
    }
    if (DAT_145a67444 == 0)
        uiCurrentRegionID = 0xffffffff;
    else if (DAT_145a67444 == 3) {
        DAT_145a67444 = 2;
        uiCurrentRegionID =
            DAT_145a67420[DAT_145a67440]->GetFacialRegionFromHeadPartType(BGSHeadPart::kHeadPartType_Eyes);
    }
    if (uiCurrentRegionID != uiLastRegionID) {
        uiLastRegionID = uiCurrentRegionID;
        MenuObj.SetMember("currentBoneRegionID", uiCurrentRegionID);
        BSFaceGenUtils::AddBoneTint(ptarget, uiCurrentRegionID);
        DAT_146721cfc = 0.0f;
        if (DAT_145a67444 != 1) {
            BSFaceGenUtils::RemoveHairHighlight(ptarget);
            DAT_145a6743c = false;
        }
    }
    if (DAT_145a67458 != DAT_145a67444) {
        switch (static_cast<int>(DAT_145a67444)) {
        case 1:
            BSFaceGenUtils::AddBoneTint(ptarget, -1);
            MenuObj.SetMember("menuMode", IsCharGenMode() ? 4u : 1u);
            break;
        default:
            BSFaceGenUtils::AddBoneTint(ptarget, uiCurrentRegionID);
            MenuObj.SetMember("menuMode", DAT_145a67430 == 2 ? 4u : 1u);
            break;
        }
        DAT_145a67458 = DAT_145a67444;
    }

    const bool bloading = DAT_145a67420[DAT_145a67440]->pActor->pCurrentProcess->QFaceGenLoadPending();
    if (!bloading) {
        bool bchanged = false;
        if (QueuedPresetIntensityChange[0].uiRegionID != 0xffffffff &&
            !DAT_145a67420[DAT_145a67440]->GetActor()->GetCurrentProcess()->QFaceGenLoadPending()) {
            ChangePresetIntensity(QueuedPresetIntensityChange[0].uiRegionID, QueuedPresetIntensityChange[0].fIntensity);
            QueuedPresetIntensityChange[0].uiRegionID = 0xffffffff;
            QueuedPresetIntensityChange[0].fIntensity = 0.0f;
            bchanged = true;
        }
        if (QueuedHeadPartChange[0].uiCapacity != QueuedHeadPartChange[0].uiFree) {
            // the listing walks to the first used entry twice and drops the first result
            HeadPartChangeMap::iterator(QueuedHeadPartChange[0].pEntries, QueuedHeadPartChange[0].uiCapacity);
            for (HeadPartChangeMap::iterator it(QueuedHeadPartChange[0].pEntries, QueuedHeadPartChange[0].uiCapacity),
                 itend(QueuedHeadPartChange[0].pEntries
                           ? QueuedHeadPartChange[0].pEntries + QueuedHeadPartChange[0].uiCapacity
                           : 0);
                 it != itend; ++it)
                ChangeHeadPart(it->Key, it->Value);
            QueuedHeadPartChange[0].clear();
            bchanged = true;
        }
        if (QueuedHairColorChange[0] < 0xffffffff) {
            DAT_145a67420[DAT_145a67440]->SetHairColor(QueuedHairColorChange[0]);
            QueuedHairColorChange[0] = 0xffffffff;
            bchanged = true;
        }
        if (QueuedEyeColorChange[0] < 0xffffffff) {
            ChangeHeadPart(BGSHeadPart::kHeadPartType_Eyes, QueuedEyeColorChange[0]);
            QueuedEyeColorChange[0] = 0xffffffff;
            bchanged = true;
        }
        if (QueuedSkinColorChange[0] < 0xffffffff) {
            DAT_145a67420[DAT_145a67440]->SetSkinToneColorIndex(QueuedSkinColorChange[0]);
            QueuedSkinColorChange[0] = 0xffffffff;
            bchanged = true;
        }
        if (QueueHeadtracking) {
            DAT_145a675a0->Notify(LooksMenuEvent(0xc));
            if (spLookTarget && DAT_145a67420[DAT_145a67440]) {
                bool dontInterrupt = false;
                DAT_145aa4388->GetGraphVariableBool(DAT_145a674e0, dontInterrupt);
                if (!dontInterrupt) {
                    Actor *pactor = DAT_145a67420[DAT_145a67440]->pActor;
                    if (pactor->pCurrentProcess)
                        pactor->pCurrentProcess->SetProcedureHeadTrackTarget(pactor, spLookTarget);
                    QueueHeadtracking = false;
                    DAT_145a5d210 = true;
                }
            }
        }
        if (QueuedSave.eType != BGSChargenUtils::kUndoType_None && !bchanged) {
            if (DAT_145a67420[DAT_145a67440])
                DAT_145a67420[DAT_145a67440]->CreateSavePoint(QueuedSave.eType, QueuedSave.uiTargetRegion);
            QueuedSave.eType = BGSChargenUtils::kUndoType_None;
            QueuedSave.uiTargetRegion = 0;
            QueuedPresetIntensityChange[0] = QueuedPresetIntensityChange[1];
            FUN_140b433b0(&QueuedHeadPartChange[1], QueuedHeadPartChange[0]);
            QueuedEyeColorChange[0] = QueuedEyeColorChange[1];
            QueuedHairColorChange[0] = QueuedHairColorChange[1];
            QueuedSkinColorChange[0] = QueuedSkinColorChange[1];
        }
    }
    MenuObj.SetMember("loading", bloading);

    GameMenuBase::AdvanceMovie(afTimeDelta, auiTime);

    bool bdontInterrupt = false;
    DAT_145aa4388->GetGraphVariableBool(DAT_145a674e0, bdontInterrupt);
    MenuObj.SetMember("enableControls", !bdontInterrupt);

    if (DAT_145a67420[DAT_145a67440]) {
        if (InputRepeatHandler.bRepeating || auiTime - LastFaceUpdateTime > DAT_14377e380) {
            DAT_145a67420[DAT_145a67440]->DoUpdate();
            LastFaceUpdateTime = auiTime;
        }
        if (DAT_145a6743c)
            BSFaceGenUtils::HighlightHair(DAT_145a67420[DAT_145a67440]->pActor);
    }
}
}   // namespace f4m_140b3d880
