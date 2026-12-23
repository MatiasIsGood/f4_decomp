// src/f4staging/f4blk_142260000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14226d1a0
namespace f4m_14226d1a0 {
namespace Scaleform {
namespace GFx {

enum FocusMovedType { FMT_Unknown = 0, FMT_Keyboard = 1, FMT_Mouse = 2 };
class InteractiveObject;

class Sprite {
public:
    uint8_t unk00[0x18];
    void* pDef;
    uint8_t unk28[0x45];
    uint8_t FocusFlag;
    virtual bool OnLosingKeyboardFocus(InteractiveObject* __formal, unsigned int controllerIdx, FocusMovedType fmt);
};

}
}

struct FocusController140226d1a0 {
    uint8_t unk00[0x2f54];
    uint8_t table[0x2c];
    uint32_t flags;
};

struct FocusEvent140226d1a0 {
    uint64_t value;
    uint32_t f08;
    uint8_t f0c;
    uint8_t pad0d;
    uint8_t pad0e;
    uint8_t pad0f;
    uint8_t f10;
    uint8_t f11;
    uint16_t f12;
    uint8_t f14[0xc];
};

// src: PC_PDB_2019 0x14226d1a0
bool Scaleform::GFx::Sprite::OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject* __formal,
    unsigned int controllerIdx, Scaleform::GFx::FocusMovedType fmt)
{
    if (fmt != Scaleform::GFx::FMT_Mouse)
        return true;
    if (!FocusFlag)
        return true;

    void* focusObj = (uint8_t*)this + (unsigned __int64)FocusFlag * 4;
    void* focusNode = ((void* (*)(void*))((void**)*(void**)focusObj)[1])(focusObj);
    if (!((bool (*)(void*))((void**)*(void**)focusNode)[12])(focusNode))
        return true;

    FocusController140226d1a0* controller = *(FocusController140226d1a0**)((uint8_t*)pDef + 0x10);
    uint64_t index = (uint64_t)controller->table[controllerIdx] + 0x6f;
    uint64_t tableIndex = (index + index * 2) * 32;
    if (!*(uint8_t*)((uint8_t*)controller + tableIndex))
        return true;

    unsigned int state = (controller->flags >> 28) & 3;
    state = (state == 3) ? 0xffffffffu : state;
    if (state == 1)
        return true;

    FocusEvent140226d1a0 event;
    event.f08 = 0;
    event.f0c = 0;
    event.f10 = 0;
    event.f12 = 0;
    event.value = 0x4000;
    event.f11 = (uint8_t)controllerIdx;
    ((void (__fastcall*)(void*, void*))(*(void***)this)[100])(this, &event);
    return true;
}
}   // namespace f4m_14226d1a0

// @f4 0x14226d260
namespace f4m_14226d260 {
// src: PC_PDB_2019 0x14226d260
namespace Scaleform
{
namespace GFx
{

class String;

class EventId
{
public:
    unsigned long Id;
    unsigned long WcharCode;
    unsigned long KeyCode;
    unsigned char AsciiCode;
    unsigned int  TouchID;
    unsigned char RollOverCnt;
    char          MouseIndex;
    char          KeysState;
    char          MouseWheelDelta;
};

class InteractiveObject;

// VM-specific part of a display object, reached through DisplayObjectBase::AvmObjOffset.
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmDisplayObjContainerBase;

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase() { }
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() { return 0; }
    virtual AvmSpriteBase* ToAvmSpriteBase() { return 0; }
    virtual AvmButtonBase* ToAvmButttonBase() { return 0; }
    virtual AvmTextFieldBase* ToAvmTextFieldBase() { return 0; }
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() { return 0; }
    virtual const char* GetAbsolutePath(String* ppath) const { (void)ppath; return 0; }
    virtual bool HasEventHandler(const EventId& id) const { (void)id; return false; }
    virtual bool OnEvent(const EventId& id) { (void)id; return false; }
    virtual void OnEventLoad() { }
    virtual void OnEventUnload() { }
    virtual bool OnUnloading(bool mayRemove) { (void)mayRemove; return false; }
};

class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
    virtual bool ActsAsButton() const { return false; }
    virtual unsigned GetCursorType() const { return 0; }
    virtual void CloneInternalData(const InteractiveObject* src) { (void)src; }
    virtual void CopyPhysicalProperties(const InteractiveObject* poldChar) { (void)poldChar; }
    virtual void OnFocus(void* event, InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, void* fmt)
    { (void)event; (void)oldOrNewFocusCh; (void)controllerIdx; (void)fmt; }
    virtual void OnGettingKeyboardFocus(unsigned controllerIdx, void* fmt) { (void)controllerIdx; (void)fmt; }
    virtual bool OnKeyEvent(const EventId& id, int* pkeyMask) { (void)id; (void)pkeyMask; return false; }
    virtual bool OnLosingKeyboardFocus(InteractiveObject* newFocusCh, unsigned controllerIdx, void* fmt)
    { (void)newFocusCh; (void)controllerIdx; (void)fmt; return false; }
    virtual bool IsFocusEnabled(void* fmt) const { (void)fmt; return false; }
    virtual bool IsTabable() const { return false; }
};

class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
{
public:
    virtual void FillTabableArray(void* params) { (void)params; }
};

class AvmSpriteBase : public AvmDisplayObjContainerBase
{
public:
    virtual void* AddDisplayObject() { return 0; }
    virtual void AdvanceFrame(bool nextFrame, float framePos) { (void)nextFrame; (void)framePos; }
    virtual void CloneInternalData(const InteractiveObject* src) { (void)src; }
    virtual void ExecuteFrame0Events() { }
    virtual void ExecuteFrameTags(unsigned frame) { (void)frame; }
    virtual void ExecuteInitActionFrameTags(unsigned frame) { (void)frame; }
    virtual void ForceShutdown() { }
    virtual int GetLevel() const { return -1; }
    virtual bool IsLevelMovie() const { return false; }
    virtual bool MustBeInPlaylist() const { return false; }
    virtual void SetHitAreaNotify(void* phitArea) { (void)phitArea; }
};

// Display-list object; only the virtual slots the sprite's event path uses are declared.
class InteractiveObject
{
public:
    virtual void CreateRenderNode() { }
    virtual void GetMatrix() { }
    virtual void SetMatrix() { }
    virtual void GetMatrix3D() { }
    virtual void SetMatrix3D() { }
    virtual void GetProjectionMatrix3D() { }
    virtual void SetProjectionMatrix3D() { }
    virtual void GetViewMatrix3D() { }
    virtual void SetViewMatrix3D() { }
    virtual void UpdateViewAndPerspective() { }
    virtual void UpdateTransform3D() { }
    virtual void Has3D() { }
    virtual void GetBlendMode() { }
    virtual void SetBlendMode() { }
    virtual void GetRatio() { }
    virtual void SetRatio() { }
    virtual void SetScale9Grid() { }
    virtual void PropagateScale9GridExists() { }
    virtual void SetX() { }
    virtual void GetX() { }
    virtual void SetY() { }
    virtual void GetY() { }
    virtual void SetZ() { }
    virtual void GetZ() { }
    virtual void SetXScale() { }
    virtual void GetXScale() { }
    virtual void SetYScale() { }
    virtual void GetYScale() { }
    virtual void SetZScale() { }
    virtual void GetZScale() { }
    virtual void SetRotation() { }
    virtual void GetRotation() { }
    virtual void SetXRotation() { }
    virtual void GetXRotation() { }
    virtual void SetYRotation() { }
    virtual void GetYRotation() { }
    virtual void SetFOV() { }
    virtual void GetFOV() { }
    virtual void SetFocalLength() { }
    virtual void GetFocalLength() { }
    virtual void SetProjectionCenter() { }
    virtual void GetProjectionCenter() { }
    virtual void SetWidth() { }
    virtual void GetWidth() { }
    virtual void SetHeight() { }
    virtual void GetHeight() { }
    virtual void GetMouseX() { }
    virtual void GetMouseY() { }
    virtual void GetName() { }
    virtual void GetOriginalName() { }
    virtual void GetAcceptAnimMoves() { }
    virtual void GetContinueAnimationFlag() { }
    virtual void SetAcceptAnimMoves() { }
    virtual void GetCacheAsBitmap() { }
    virtual void SetCacheAsBitmap() { }
    virtual void SetFilters() { }
    virtual void GetFilters() { }
    virtual void SetVisible() { }
    virtual void GetVisible() { }
    virtual void ForceShutdown() { }
    virtual void SetName() { }
    virtual void SetOriginalName() { }
    virtual void GetBounds() { }
    virtual void GetRectBounds() { }
    virtual void PointTestLocal() { }
    virtual void GetTopMostMouseEntity() { }
    virtual void GetCharacterDef() { }
    virtual void GetResourceMovieDef() { }
    virtual void GetFontManager() { }
    virtual void GetLevelMovie() { }
    virtual void GetTopParent() { }
    virtual void GetRenderContainer() { }
    virtual void Restart() { }
    virtual void AdvanceFrame() { }
    virtual void OnEvent(const EventId& id) { (void)id; }
    virtual void OnEventLoad() { }
    virtual void OnUnloading() { }
    virtual void OnEventUnload() { }
    virtual void GetLog() { }
    virtual void IsVerboseAction() { }
    virtual void IsVerboseActionErrors() { }
    virtual void GetObjectType() { }
    virtual void IsInteractiveObject() { }
    virtual void IsUsedAsMask() { }
    virtual void SetStateChangeFlags() { }
    virtual void GetStateChangeFlags() { }
    virtual void GetType() { }
    virtual void CreateNewInstanceName() { }
    virtual void GetDrawingContext() { }
    virtual void DoDisplayCallback() { }
    virtual void IsFocusAllowed() { }
    virtual void IsTabable() { }
    virtual void IsFocusRectEnabled() { }
    virtual void IsFocusEnabled() { }
    virtual void OnFocus() { }
    virtual void OnGettingKeyboardFocus() { }
    virtual void OnLosingKeyboardFocus() { }
    virtual void GetFocusRect() { }
    virtual void CloneInternalData() { }
    virtual void SetPause() { }
    virtual bool OnMouseEvent(const EventId& id) { (void)id; return false; }
};

// Sprite: a display-list container that can handle its own mouse events.
class Sprite : public InteractiveObject
{
public:
    virtual bool OnMouseEvent(const EventId& id);

    bool HasAvmObject() const { return AvmObjOffset != 0; }

    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<uint32_t*>(this) + AvmObjOffset);
    }
    const AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<const AvmDisplayObjBase*>(reinterpret_cast<const uint32_t*>(this) + AvmObjOffset);
    }
    AvmSpriteBase* GetAvmSprite() { return GetAvmObjImpl()->ToAvmSpriteBase(); }
    const AvmSpriteBase* GetAvmSprite() const
    {
        return const_cast<const AvmSpriteBase*>(
            const_cast<AvmDisplayObjBase*>(GetAvmObjImpl())->ToAvmSpriteBase());
    }

    InteractiveObject* GetParent() const { return pParent; }

    // Level movies (loaded with loadMovie) do not handle button events.
    bool IsLevelMovie() const
    {
        if (HasAvmObject())
            return GetAvmSprite()->IsLevelMovie();
        return false;
    }

private:
    void*             unk08;
    void*             unk10;
    void*             unk18;
    void*             unk20;
    void*             unk28;
    void*             unk30;
    InteractiveObject* pParent;      // 0x38
    void*             unk40;
    void*             unk48;
    void*             unk50;
    void*             unk58;
    void*             unk60;
    unsigned int      unk68;
    unsigned char     unk6c;
    unsigned char     AvmObjOffset;  // 0x6d: offset * 4 from the object start to the AVM part
};

bool Sprite::OnMouseEvent(const EventId& id)
{
    if (IsLevelMovie()) // level movies should not handle button events
        return false;

    // Handle it ourself?
    bool handled = false;
    if (HasAvmObject())
        handled = GetAvmSprite()->OnEvent(id);
    InteractiveObject* pparent;

    if (!handled && ((pparent = GetParent()) != 0))
    {
        // We could not handle it ourself, so pass it up to our parent.
        return pparent->OnMouseEvent(id);
    }
    return false;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14226d260

// @f4 0x14226d2f0
namespace f4m_14226d2f0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint64_t FUN_142208230(uint64_t, uint64_t);

void FUN_14226d2f0(int64_t argument1)
{
  int64_t *value1;
  uint8_t value2;

  value2 = (uint8_t)FUN_142208230((uint64_t)(argument1 + 0xd8), (uint64_t)(argument1));
  if (*(uint8_t *)(argument1 + 0x6d) == 0) {
    return;
  }
  value1 = (int64_t *)(argument1 + (uint64_t)*(uint8_t *)(argument1 + 0x6d) * 4);
                     ((Callback2V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(value2));
  return;
}
}   // namespace f4m_14226d2f0

// @f4 0x14226d430
namespace f4m_14226d430 {
namespace Scaleform {
namespace GFx {
class InteractiveObject;

class DisplayObjectBase {
    unsigned char characterState[0x62];
    signed char characterFlags;

public:
    virtual ~DisplayObjectBase();
    bool IsInteractiveObject() const
    {
        return (static_cast<unsigned char>(static_cast<unsigned short>(characterFlags) >> 7) & 1) != 0;
    }
    InteractiveObject* CharToInteractiveObject();
};

class InteractiveObject : public DisplayObjectBase {
    struct VTable {
        void* inheritedSlots[0x67];
        int (*CheckAdvanceStatus)(InteractiveObject*, bool);
        void (*PropagateNoAdvanceGlobalFlag)(InteractiveObject*);
    };

    const VTable& Dispatch() const { return **reinterpret_cast<const VTable* const*>(this); }

    unsigned char playListState[0x48];
    unsigned flags;
    enum Flag {
        NoAdvanceGlobal = 1 << 3,
        InOptimizedPlayListBit = 21,
        MarkedForRemovalBit = 22,
        MarkedForRemoval = 1 << MarkedForRemovalBit
    };

public:
    void SetNoAdvanceGlobalFlag(bool value)
    {
        if (value)
            flags |= NoAdvanceGlobal;
        else
            flags &= ~NoAdvanceGlobal;
    }
    bool GetNoAdvanceGlobalFlag() const { return (flags & NoAdvanceGlobal) != 0; }

    void PropagateChildNoAdvanceGlobalFlag() { Dispatch().PropagateNoAdvanceGlobalFlag(this); }
    void AddToOptimizedPlayList();

    void ModifyOptimizedPlayList()
    {
        const bool listed = (static_cast<unsigned char>(flags >> InOptimizedPlayListBit) & 1) != 0;
        const bool removing = (static_cast<unsigned char>(flags >> MarkedForRemovalBit) & 1) != 0;
        switch (Dispatch().CheckAdvanceStatus(this, listed && !removing)) {
        case -1: flags |= MarkedForRemoval; break;
        case 1: AddToOptimizedPlayList(); break;
        }
    }
};

inline InteractiveObject* DisplayObjectBase::CharToInteractiveObject()
{
    return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
}

class Sprite : public InteractiveObject {
    struct DisplayEntry {
        DisplayObjectBase* character;
        unsigned entryState[2];
    };

    unsigned char spriteState[0x18];
    DisplayEntry* displayEntries;
    size_t displayCount;

public:
    virtual void PropagateNoAdvanceGlobalFlag();
};

// src: reasoned; propagates the inherited no-advance flag and updates the optimized playlist.
void Sprite::PropagateNoAdvanceGlobalFlag()
{
    const bool noAdvance = GetNoAdvanceGlobalFlag();
    size_t count = displayCount;
    for (size_t i = 0; count; ++i, --count) {
        InteractiveObject* child = displayEntries[i].character->CharToInteractiveObject();
        if (child) {
            child->SetNoAdvanceGlobalFlag(GetNoAdvanceGlobalFlag() || noAdvance);
            child->PropagateChildNoAdvanceGlobalFlag();
            child->ModifyOptimizedPlayList();
        }
    }
}
}
}
}   // namespace f4m_14226d430

// @f4 0x14226d530
namespace f4m_14226d530 {
// src: PC_PDB_2019 0x14226d530 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, base classes, enum values, virtual slots, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class T, int Id, class Policy>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class)
    struct ArrayDefaultPolicy
    {
    };

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (members, Mask_InteractiveObject, IsInteractiveObject, CharToInteractiveObject)
        class DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_InteractiveObject = 0x80
            };

            virtual ~DisplayObjectBase();

            bool IsInteractiveObject() const { return (Flags & Mask_InteractiveObject) != 0; }
            inline InteractiveObject* CharToInteractiveObject();

            uint8_t unknown008[0x62];
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, slots, members, flag masks and their helpers, ModifyOptimizedPlayList)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FlagMasks
            {
                Mask_NoAdvanceLocal = 0x4,
                Mask_OptAdvList = 0x200000,
                Mask_MarkedToRemoveFromOptAdvList = 0x400000
            };

            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void unknownVirtual1a8();
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void unknownVirtual1c0();
            virtual void unknownVirtual1c8();
            virtual void unknownVirtual1d0();
            virtual void unknownVirtual1d8();
            virtual void unknownVirtual1e0();
            virtual void unknownVirtual1e8();
            virtual void unknownVirtual1f0();
            virtual void unknownVirtual1f8();
            virtual void unknownVirtual200();
            virtual void unknownVirtual208();
            virtual void unknownVirtual210();
            virtual void unknownVirtual218();
            virtual void unknownVirtual220();
            virtual void unknownVirtual228();
            virtual void unknownVirtual230();
            virtual void unknownVirtual238();
            virtual void unknownVirtual240();
            virtual void unknownVirtual248();
            virtual void unknownVirtual250();
            virtual void unknownVirtual258();
            virtual void unknownVirtual260();
            virtual void unknownVirtual268();
            virtual void unknownVirtual270();
            virtual void unknownVirtual278();
            virtual void unknownVirtual280();
            virtual void unknownVirtual288();
            virtual void unknownVirtual290();
            virtual void unknownVirtual298();
            virtual void unknownVirtual2a0();
            virtual void unknownVirtual2a8();
            virtual void unknownVirtual2b0();
            virtual void unknownVirtual2b8();
            virtual void unknownVirtual2c0();
            virtual void unknownVirtual2c8();
            virtual void unknownVirtual2d0();
            virtual void unknownVirtual2d8();
            virtual void unknownVirtual2e0();
            virtual void unknownVirtual2e8();
            virtual void unknownVirtual2f0();
            virtual void unknownVirtual2f8();
            virtual void unknownVirtual300();
            virtual void unknownVirtual308();
            virtual void unknownVirtual310();
            virtual void unknownVirtual318();
            virtual void unknownVirtual320();
            virtual void unknownVirtual328();
            virtual void unknownVirtual330();
            virtual int CheckAdvanceStatus(bool);
            virtual void PropagateNoAdvanceGlobalFlag();
            virtual void PropagateNoAdvanceLocalFlag();

            void SetNoAdvanceLocalFlag(bool value)
            {
                if (value)
                {
                    Flags |= Mask_NoAdvanceLocal;
                }
                else
                {
                    Flags &= ~Mask_NoAdvanceLocal;
                }
            }
            bool IsNoAdvanceLocalFlagSet() const { return (Flags & Mask_NoAdvanceLocal) != 0; }
            bool IsOptAdvListFlagSet() const { return (Flags & Mask_OptAdvList) != 0; }
            void MarkToRemoveFromOptimizedPlayList() { Flags |= Mask_MarkedToRemoveFromOptAdvList; }
            bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & Mask_MarkedToRemoveFromOptAdvList) != 0; }

            void AddToOptimizedPlayList();

            // the node joins the optimized list (1) or is marked to leave it (-1)
            void ModifyOptimizedPlayList()
            {
                switch (CheckAdvanceStatus(IsOptAdvListFlagSet() && !IsMarkedToRemoveFromOptimizedPlayList()))
                {
                case 1:
                    AddToOptimizedPlayList();
                    break;
                case -1:
                    MarkToRemoveFromOptimizedPlayList();
                    break;
                }
            }

            uint8_t unknown090[0x28];
            unsigned long Flags;
            uint8_t unknown0bc[0x1c];
        };

        InteractiveObject* DisplayObjectBase::CharToInteractiveObject()
        {
            return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
        }

        // src: PDB 1.10.155 (DisplayEntry, members, GetCount, GetDisplayObject)
        class DisplayList
        {
        public:
            class DisplayEntry
            {
            public:
                DisplayObjectBase* GetDisplayObject() const { return pCharacter; }

                DisplayObjectBase* pCharacter;
                unsigned int TreeIndex;
                unsigned int MaskTreeIndex;
            };

            unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }
            DisplayObjectBase* GetDisplayObject(unsigned __int64 index) const { return DisplayObjectArray[index].GetDisplayObject(); }

            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
            uint8_t unknown018[0x18];
        };

        // src: PDB 1.10.155 (base, member)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            DisplayList mDisplayList;
            uint8_t unknown108[0x8];
        };

        // src: PDB 1.10.155 (base, PropagateNoAdvanceLocalFlag)
        class Sprite : public DisplayObjContainer
        {
        public:
            virtual void PropagateNoAdvanceLocalFlag();
        };

        void Sprite::PropagateNoAdvanceLocalFlag()
        {
            // the children inherit this sprite's local no-advance state
            bool localValue = IsNoAdvanceLocalFlagSet();
            const unsigned __int64 count = mDisplayList.GetCount();
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                InteractiveObject* child = mDisplayList.GetDisplayObject(i)->CharToInteractiveObject();
                if (child)
                {
                    child->SetNoAdvanceLocalFlag(IsNoAdvanceLocalFlagSet() || localValue);
                    child->PropagateNoAdvanceLocalFlag();
                    child->ModifyOptimizedPlayList();
                }
            }
        }
    }
}
}   // namespace f4m_14226d530

// @f4 0x14226d640
namespace f4m_14226d640 {
// src: PC_PDB_2019 0x14226d640
// Scaleform::GFx::Sprite::Restart (Scaleform/GFx/GFx_Sprite.cpp): marks every child for removal, rewinds to the
// first frame in the playing state, lets the AVM side react to the frame, re-runs the frame tags and unloads
// the children the first frame no longer places.

namespace Scaleform { namespace GFx {

    class DisplayObjectBase;

    // src: PC_PDB_2019 (Scaleform::GFx::DisplayList)
    class DisplayList
    {
    public:
        void MarkAllEntriesForRemoval(DisplayObjectBase* powner, unsigned int ignoreDepth);
        void UnloadMarkedObjects(DisplayObjectBase* powner);
    };

    // src: Scaleform GFx 4 (AvmSpriteBase, AVM-specific half of a sprite)
    class AvmSpriteBase
    {
    public:
        virtual ~AvmSpriteBase();
        virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
        virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08();
        virtual void Unk09(); virtual void Unk10(); virtual void Unk11(); virtual void Unk12();
        virtual void Unk13(); virtual void Unk14(); virtual void Unk15(); virtual void Unk16();
        virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20();
        virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
        virtual void Unk25(); virtual void Unk26();
        virtual void ExecuteInitActionFor(unsigned int frame);    // slot 27
    };

    // src: Scaleform GFx 4 (AvmDisplayObjBase)
    class AvmDisplayObjBase
    {
    public:
        virtual ~AvmDisplayObjBase();
        virtual void* ToAvmInteractiveObjBase();
        virtual AvmSpriteBase* ToAvmSpriteBase();
    };

    enum PlayState
    {
        State_Playing,
        State_Stopped
    };

    // src: PC_PDB_2019 (Scaleform::GFx::DisplayObjectBase, reduced)
    class DisplayObjectBase
    {
    public:
        AvmDisplayObjBase* GetAvmObjImpl() const { return (AvmDisplayObjBase*)((const unsigned int*)this + AvmObjOffset); }
        bool HasAvmObject() const { return AvmObjOffset != 0; }

        virtual ~DisplayObjectBase();

        char unk08[0x6d - 0x08];
        unsigned char AvmObjOffset;    // 6d
        char unk6e[0xc0 - 0x6e];
        unsigned char RollOverCnt;     // c0
        char unkc1[0xd8 - 0xc1];
        DisplayList mDisplayList;      // d8
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Sprite, reduced)
    class Sprite : public DisplayObjectBase
    {
    public:
        enum
        {
            Flags_UpdateFrame = 0x1,
            Flags_JustLoaded = 0x2
        };

        AvmSpriteBase* GetAvmSprite() const { return GetAvmObjImpl()->ToAvmSpriteBase(); }

        void SetUpdateFrame(bool v = true) { Flags = (unsigned char)(v ? (Flags | Flags_UpdateFrame) : (Flags & ~Flags_UpdateFrame)); }
        void SetJustLoaded(bool v) { Flags = (unsigned char)(v ? (Flags | Flags_JustLoaded) : (Flags & ~Flags_JustLoaded)); }
        void ExecuteFrameTags(unsigned int frame);
        virtual void Restart();

        char unke0[0x118 - 0xe0];
        PlayState PlayStatePriv;       // 118
        unsigned int CurrentFrame;     // 11c
        char unk120[0x138 - 0x120];
        unsigned char Flags;           // 138
    };

    void Sprite::Restart()
    {
        mDisplayList.MarkAllEntriesForRemoval(this, 0);
        CurrentFrame = 0;
        RollOverCnt = 0;
        SetUpdateFrame();
        SetJustLoaded(false);
        PlayStatePriv = State_Playing;
        if (HasAvmObject())
            GetAvmSprite()->ExecuteInitActionFor(CurrentFrame);
        ExecuteFrameTags(CurrentFrame);
        mDisplayList.UnloadMarkedObjects(this);
    }

} }
}   // namespace f4m_14226d640

// @f4 0x14226d6e0
namespace f4m_14226d6e0 {
namespace Scaleform
{
namespace GFx
{

class Sprite
{
public:
    void SetDirtyFlag();
};

// src: PC_PDB_2019 0x14226d6e0
void Sprite::SetDirtyFlag()
{
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14226d6e0

// @f4 0x14226d6f0
namespace f4m_14226d6f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{

class Sprite
{
public:
    uint8_t unknown000[0x138];
    uint8_t Flags;
};

}
}

void FUN_14226d6f0(Scaleform::GFx::Sprite* object, bool value)
{
    if (value)
        object->Flags |= 2;
    else
        object->Flags &= 0xfd;
}
}   // namespace f4m_14226d6f0

// @f4 0x14226d710
namespace f4m_14226d710 {
namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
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
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace GFx {

class Sprite;

// src: Scaleform SDK (CharacterHandle: plain reference count first, freed from the global heap)
class CharacterHandle
{
public:
    ~CharacterHandle();

    void AddRef() { RefCount++; }
    __forceinline void Release()   // SF_INLINE
    {
        if (--RefCount <= 0)
        {
            this->~CharacterHandle();
            DAT_146577eb0->Free(this);
        }
    }

    int RefCount;   // 00
};

// src: Scaleform SDK (Ptr<T>)
template <class C>
class Ptr
{
public:
    __forceinline Ptr& operator=(C* p)   // SF_INLINE
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }

    C* pObject;
};

// src: Scaleform SDK (AvmSpriteBase: the AVM side of a sprite)
class AvmSpriteBase
{
public:
    virtual void Unk00();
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
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void SetHitArea(Sprite* phitArea);   // slot 32
};

// src: Scaleform SDK (AvmDisplayObjBase)
class AvmDisplayObjBase
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual AvmSpriteBase* ToAvmSpriteBase();   // slot 2
};

// src: Scaleform SDK (DisplayObjectBase / DisplayObject, reduced to what SetHitArea needs)
class DisplayObject
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();

    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() const { return (AvmDisplayObjBase*)((const unsigned int*)this + AvmObjOffset); }

    CharacterHandle* GetCharacterHandle() const
    {
        if (!pNameHandle)
            return CreateCharacterHandle();
        return pNameHandle;
    }

protected:
    CharacterHandle* CreateCharacterHandle() const;

public:
    char unk08[0x6d - 0x08];
    unsigned char AvmObjOffset;          // 6d
    char unk6e[0x70 - 0x6e];
    CharacterHandle* pNameHandle;        // 70
};

// src: PC_PDB_2019 (Scaleform::GFx::Sprite, reduced; the DisplayObjContainer part is not needed here)
class Sprite : public DisplayObject
{
public:
    virtual Sprite* GetHitArea() const;   // slot 120

    void SetHitAreaHolder(Sprite* pholder) { pHitAreaHolder = pholder; }
    AvmSpriteBase* GetAvmSprite() const { return GetAvmObjImpl()->ToAvmSpriteBase(); }

    void SetHitArea(Sprite* phitArea);

    char unk78[0x128 - 0x78];
    Ptr<CharacterHandle> pHitAreaHandle;   // 128
    Sprite* pHitAreaHolder;                // 130
};

// src: PC_PDB_2019 0x14226d710
void Sprite::SetHitArea(Sprite* phitArea)
{
    Sprite* oldHitArea = GetHitArea();
    if (oldHitArea)
        oldHitArea->SetHitAreaHolder(0);
    if (phitArea)
    {
        pHitAreaHandle = phitArea->GetCharacterHandle();
        phitArea->SetHitAreaHolder(this);
    }
    else
        pHitAreaHandle = 0;
    if (HasAvmObject())
        GetAvmSprite()->SetHitArea(phitArea);
}

} }
}   // namespace f4m_14226d710

// @f4 0x14226d820
namespace f4m_14226d820 {
namespace Scaleform { namespace GFx {
class FontHandle;
class FontManager { public: void SetIMECandidateFont(FontHandle* pfont); };
class MovieDefRootNode {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    FontManager* pFontManager;   // 38
};
class Sprite {
public:
    void SetIMECandidateListFont(FontHandle* pfontHandle);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    MovieDefRootNode* pRootNode;   // 108
};
}}

// src: PC_PDB_2019 0x14226d820
void Scaleform::GFx::Sprite::SetIMECandidateListFont(FontHandle* pfontHandle) {
    if (pfontHandle)
        pRootNode->pFontManager->SetIMECandidateFont(pfontHandle);
}
}   // namespace f4m_14226d820

// @f4 0x14226da00
namespace f4m_14226da00 {
struct Object_14226da00
{
    uint8_t unk00[0x138];
    uint8_t flags;
};

void FUN_142208a60(Object_14226da00* object, uint8_t value);

void FUN_14226da00(Object_14226da00* object, uint8_t enable)
{
    uint32_t flags = object->flags;
    if (enable)
        flags |= 0x10;
    else
        flags &= 0xffffffef;
    object->flags = (uint8_t)flags;

    if (enable)
        FUN_142208a60(object, 0);
}
}   // namespace f4m_14226da00

// @f4 0x14226da30
namespace f4m_14226da30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class Sprite
{
public:
    uint8_t unknown000[0x138];
    uint8_t Flags;
    uint8_t unknown139[0x7];
};

}
}

void FUN_14226da30(Scaleform::GFx::Sprite* object, bool value)
{
    if (value)
        object->Flags |= 0x10;
    else
        object->Flags &= 0xef;
}
}   // namespace f4m_14226da30

// @f4 0x14226da50
namespace f4m_14226da50 {
struct Object;

struct Object
{
    uint8_t pad0[0xf8];
    void* mf8; // +0xf8
};

void FUN_1421e9890(void*);

void FUN_14226da50(Object* apArg1)
{
    FUN_1421e9890(apArg1);
    apArg1->mf8 = 0;
}
}   // namespace f4m_14226da50

// @f4 0x14226dab0
namespace f4m_14226dab0 {
namespace Scaleform { namespace GFx {

class Sprite
{
public:
    virtual void SetPause(bool pause);
};

// src: PC_PDB_2019 0x14226dab0
void Sprite::SetPause(bool pause)
{
}

}}
}   // namespace f4m_14226dab0

// @f4 0x14226dac0
namespace f4m_14226dac0 {
struct Object_14226dac0
{
    char pad00[0x2c];
    int32_t unk2c;
    char pad30[0x6a - 0x30];
    uint16_t flags6a;
    char pad6c[0x118 - 0x6c];
    uint32_t unk118;
};

void FUN_142053090(Object_14226dac0* object);

void FUN_14226dac0(Object_14226dac0* object, uint32_t value)
{
    uint16_t flags = object->flags6a;
    object->unk118 = value;

    if ((flags & 0x1000) != 0)
        return;
    if (object->unk2c < -1)
        return;
    if (((uint8_t)(flags >> 4) & 1) == 0)
        FUN_142053090(object);
}
}   // namespace f4m_14226dac0

// @f4 0x14226daf0
namespace f4m_14226daf0 {
void FUN_14226daf0(int64_t argument1,uint32_t argument2,uint32_t argument3)
{
  if (*(int64_t *)(argument1 + 0x108) != 0) {
    *(uint32_t *)(*(int64_t *)(argument1 + 0x108) + 0x2c) = argument2;
    if (*(char *)(*(int64_t *)(argument1 + 0x108) + 0x30) != '\0') {
      argument3 = 0;
    }
    *(uint32_t *)(*(int64_t *)(argument1 + 0x108) + 0x28) = argument3;
  }
  return;
}
}   // namespace f4m_14226daf0

// @f4 0x14226db20
namespace f4m_14226db20 {
struct FlagsObject_14226db20
{
    uint8_t unk00[0x6a];
    uint16_t flags;      
};

void FUN_14226db20(FlagsObject_14226db20* object)
{
    object->flags |= 0x400;
}
}   // namespace f4m_14226db20

// @f4 0x14226db30
namespace f4m_14226db30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

struct SpriteMember
{
    uint8_t unknown000[0x138];
    uint8_t Flags;
};

}

void FUN_14226db30(GFx::SpriteMember* object, bool update)
{
    if (update)
        object->Flags |= 1;
    else
        object->Flags &= 0xfe;
}

}
}   // namespace f4m_14226db30

// @f4 0x14226db50
namespace f4m_14226db50 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    char pad00[0x2f80];
    unsigned long Flags;        // 0x2f80
    bool IsAdvanceAllowedFlag() const { return (Flags >> 11) & 1; }
};

struct MovieRoot
{
    char pad00[0x10];
    MovieImpl* pMovie;          // 0x10
};

class DisplayObjectBase
{
public:
    virtual void v000();
protected:
    void SetVisibleFlag(bool visible);
};

class InteractiveObject : public DisplayObjectBase
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void ParentVisibilityChanged();   // 0x340
    void AddToOptimizedPlayList();

    bool IsNoAdvanceLocal() const { return (Flags >> 3) & 1; }
    void SetNoAdvanceLocal(bool b)
    {
        if (b)
            Flags |= 0x8;
        else
            Flags &= ~0x8u;
    }
    bool IsOptAdvanceListFlagSet() const { return (Flags >> 21) & 1; }
    bool IsAdvanceDisabled() const { return (Flags >> 22) & 1; }

    char pad08[0x20 - 0x08];
    MovieRoot* pRoot;           // 0x20
    char pad28[0xb8 - 0x28];
    unsigned long Flags;        // 0xb8
};

class Sprite : public InteractiveObject
{
public:
    virtual void SetVisible(bool visible);
    virtual int CheckAdvanceStatus(bool abPlaylistContainsMe);
};

// src: PC_PDB_2019 0x14226db50
void Sprite::SetVisible(bool visible)
{
    SetVisibleFlag(visible);
    MovieImpl* pMovie = pRoot->pMovie;
    bool noAdvance = !visible && pMovie->IsAdvanceAllowedFlag();
    if (noAdvance != IsNoAdvanceLocal())
    {
        SetNoAdvanceLocal(noAdvance);
        int status = Sprite::CheckAdvanceStatus(IsOptAdvanceListFlagSet() && !IsAdvanceDisabled());
        switch (status)
        {
        case -1:
            Flags |= 0x400000;
            break;
        case 1:
            AddToOptimizedPlayList();
            break;
        }
        ParentVisibilityChanged();
    }
}

}}
}   // namespace f4m_14226db50

// @f4 0x14226dc00
namespace f4m_14226dc00 {
struct Node
{
    uint8_t unknown000[0x15e0];
    Node* unknown15e0;
};

struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern Interface* DAT_146577eb0;

void FUN_14226dc00(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    for (;;)
    {
        Interface* iface = DAT_146577eb0;
        Node* next = current->unknown15e0;
        iface->unknown060(current);
        current = next;
        if (next == NULL)
            break;
    }
}
}   // namespace f4m_14226dc00

// @f4 0x14226dc40
namespace f4m_14226dc40 {
extern void FUN_14226e1c0(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_14226f100(uint64_t);

void FUN_14226dc40(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = FUN_14226f100((uint64_t)(*argument3));
  FUN_14226e1c0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_14226dc40

// @f4 0x14226dc80
namespace f4m_14226dc80 {
extern void FUN_14226e310(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_14226f220(uint64_t);

void FUN_14226dc80(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = FUN_14226f220((uint64_t)(*argument3));
  FUN_14226e310((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_14226dc80

// @f4 0x14226dcf0
namespace f4m_14226dcf0 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Data
{
    uint8_t unknown000[0x20];
    Element unknown020[1];
};

struct Object
{
    Data* unknown000;
};

int64_t FUN_14226e460();

void* FUN_14226dcf0(Object* object)
{
    int64_t index = FUN_14226e460();
    if (index >= 0)
        return &object->unknown000->unknown020[index];
    return nullptr;
}
}   // namespace f4m_14226dcf0

// @f4 0x14226dd20
namespace f4m_14226dd20 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Data
{
    uint8_t unknown000[0x20];
    Element unknown020[1];
};

struct Object
{
    Data* unknown000;
};

int64_t FUN_14226e4f0();

void* FUN_14226dd20(Object* object)
{
    int64_t index = FUN_14226e4f0();
    if (index >= 0)
        return &object->unknown000->unknown020[index];
    return nullptr;
}
}   // namespace f4m_14226dd20

// @f4 0x14226dd80
namespace f4m_14226dd80 {
// src: PC_PDB_2019 0x14226dd80
// Scaleform HashSetBase<Render::Text::ParagraphFormat*>::RemoveAlt: finds the paragraph format in its natural bucket chain
// (cached hashes) and unlinks it: a chain head is replaced by the next entry, a later entry is skipped over by its
// predecessor; the freed entry is marked empty and the entry count drops.


namespace Scaleform
{
namespace Render
{
namespace Text
{
class ParagraphFormat
{
public:
    struct HashFunctor
    {
        unsigned __int64 operator()(const ParagraphFormat* const& data) const { return CalcHash(*data); }
        __declspec(noalias) static unsigned __int64 CalcHash(const ParagraphFormat& data);
    };
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
    {
    }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    void RemoveAlt(const K& key);

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef Render::Text::ParagraphFormat* FormatPtr;
typedef Render::Text::ParagraphFormat::HashFunctor FormatHash;
typedef HashsetCachedEntry<FormatPtr, FormatHash> FormatEntry;

template <>
template <>
void HashSetBase<FormatPtr, FormatHash, FormatHash, AllocatorLH<FormatPtr, 74>, FormatEntry>::RemoveAlt<FormatPtr>(
    const FormatPtr& key)
{
    TableType* ptable = pTable;
    if (ptable == 0)
        return;
    const FormatPtr k = key;
    __int64 index = FormatHash()(k);
    index &= ptable->SizeMask;
    FormatEntry* e = &reinterpret_cast<FormatEntry*>(ptable + 1)[index];
    if (e->IsEmpty() || ((unsigned __int64)e->GetCachedHash(ptable->SizeMask) != (unsigned __int64)index))
        return;

    unsigned __int64 naturalIndex = index;
    __int64 prevIndex = -1;
    while ((e->GetCachedHash(ptable->SizeMask) != naturalIndex) || !(e->Value == k))
    {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &reinterpret_cast<FormatEntry*>(ptable + 1)[index];
    }

    if (naturalIndex == (unsigned __int64)index)
    {
        if (!e->IsEndOfChain())
        {
            FormatEntry* enext = &reinterpret_cast<FormatEntry*>(ptable + 1)[e->NextInChain];
            e->Clear();
            new (e) FormatEntry(*enext);
            e = enext;
        }
    }
    else
    {
        reinterpret_cast<FormatEntry*>(ptable + 1)[prevIndex].NextInChain = e->NextInChain;
    }
    e->Clear();
    pTable->EntryCount--;
}
}
}   // namespace f4m_14226dd80

// @f4 0x14226de60
namespace f4m_14226de60 {
// src: PC_PDB_2019 0x14226de60
// Scaleform HashSetBase<Render::Text::TextFormat*>::RemoveAlt: finds the text format in its natural bucket chain
// (cached hashes) and unlinks it: a chain head is replaced by the next entry, a later entry is skipped over by its
// predecessor; the freed entry is marked empty and the entry count drops.


namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat
{
public:
    struct HashFunctor
    {
        unsigned __int64 operator()(const TextFormat* const& data) const { return CalcHash(*data); }
        static unsigned __int64 CalcHash(const TextFormat& data);
    };
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
    {
    }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    void RemoveAlt(const K& key);

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef Render::Text::TextFormat* FormatPtr;
typedef Render::Text::TextFormat::HashFunctor FormatHash;
typedef HashsetCachedEntry<FormatPtr, FormatHash> FormatEntry;

template <>
template <>
void HashSetBase<FormatPtr, FormatHash, FormatHash, AllocatorLH<FormatPtr, 74>, FormatEntry>::RemoveAlt<FormatPtr>(
    const FormatPtr& key)
{
    if (pTable == 0)
        return;
    unsigned __int64 hashValue = FormatHash()(key);
    __int64 index = hashValue & pTable->SizeMask;
    FormatEntry* e = &E(index);
    if (e->IsEmpty() || ((unsigned __int64)e->GetCachedHash(pTable->SizeMask) != (unsigned __int64)index))
        return;

    unsigned __int64 naturalIndex = index;
    __int64 prevIndex = -1;
    while ((e->GetCachedHash(pTable->SizeMask) != naturalIndex) || !(e->Value == key))
    {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &E(index);
    }

    if (naturalIndex == (unsigned __int64)index)
    {
        if (!e->IsEndOfChain())
        {
            FormatEntry* enext = &E(e->NextInChain);
            e->Clear();
            new (e) FormatEntry(*enext);
            e = enext;
        }
    }
    else
    {
        E(prevIndex).NextInChain = e->NextInChain;
    }
    e->Clear();
    pTable->EntryCount--;
}
}
}   // namespace f4m_14226de60

// @f4 0x14226df40
namespace f4m_14226df40 {
namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

template <class T, int Stat> struct AllocatorLH {};

template <class C, class HashF> class HashsetCachedEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    UPInt GetCachedHash(UPInt) const { return HashValue; }
    void Clear() { NextInChain = -2; }
    void CopyFrom(const HashsetCachedEntry& other) {
        NextInChain = other.NextInChain;
        HashValue = other.HashValue;
        Value = other.Value;
    }

    SPInt NextInChain; // +0x00
    UPInt HashValue;   // +0x08
    C Value;           // +0x10
};

namespace Render {
namespace Text {

class TextFormat {
public:
    struct HashFunctor {
        UPInt operator()(const TextFormat* const& data) const { return CalcHash(*data); }
        static UPInt CalcHash(const TextFormat& data);
    };
};

} // namespace Text
} // namespace Render

template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount; // +0x00
        UPInt SizeMask;   // +0x08
    };

    Entry& E(UPInt index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    struct Iterator {
        // Removes the entry that matches key, but only when it is the entry this iterator points at.
        template <class K> void RemoveAlt(const K& key) {
            HashSetBase* phash = const_cast<HashSetBase*>(pHash);
            UPInt hashValue = AltHashF()(key);
            SPInt index = hashValue & phash->pTable->SizeMask;
            Entry* e = &phash->E(index);
            if (e->IsEmpty() || e->GetCachedHash(phash->pTable->SizeMask) != static_cast<UPInt>(index)) {
                return;
            }
            SPInt naturalIndex = index;
            SPInt prevIndex = -1;
            while (e->GetCachedHash(phash->pTable->SizeMask) != static_cast<UPInt>(naturalIndex) || !(e->Value == key)) {
                prevIndex = index;
                index = e->NextInChain;
                if (index == -1) {
                    return;
                }
                e = &phash->E(index);
            }
            if (index == Index) {
                if (naturalIndex == index) {
                    if (!e->IsEndOfChain()) {
                        Entry* enext = &phash->E(e->NextInChain);
                        e->Clear();
                        e->CopyFrom(*enext);
                        e = enext;
                        --Index;
                    }
                } else {
                    phash->E(prevIndex).NextInChain = e->NextInChain;
                }
                e->Clear();
                phash->pTable->EntryCount--;
            }
        }

        const HashSetBase* pHash; // +0x00
        SPInt Index;              // +0x08
    };

    TableType* pTable;
};

// src: PC_PDB_2019 0x14226df40
template void HashSetBase<Render::Text::TextFormat*, Render::Text::TextFormat::HashFunctor, Render::Text::TextFormat::HashFunctor,
                          AllocatorLH<Render::Text::TextFormat*, 74>,
                          HashsetCachedEntry<Render::Text::TextFormat*, Render::Text::TextFormat::HashFunctor> >::Iterator::
    RemoveAlt<Render::Text::TextFormat*>(Render::Text::TextFormat* const& key);

} // namespace Scaleform
}   // namespace f4m_14226df40
