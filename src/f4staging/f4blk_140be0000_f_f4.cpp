// src/f4staging/f4blk_140be0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPointer.h"

// @f4 0x140bef5e0
namespace f4m_140bef5e0 {


namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    const char* QString() const;
    unsigned int QLength() const;
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Hide = 3,
    kMessage_ScaleformEvent = 5,
    kMessage_UserEvent = 6,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
    kMessageResult_PassOn = 2,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 UIMessage)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString menu;           // +08
    UI_MESSAGE_TYPE type;         // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BSString;

// A message that carries a string.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4
// BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* string;              // +18
    BSFixedString fixedString;     // +20
    union {
        unsigned int u;
        bool b;
        float f;
        void* p;
    } data;                        // +28
};

// A reference-counted object.  src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

// A reference-counted object that handles can point to; the low 10 bits of the count are references.
// src: PC_PDB_2019 (class name)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~TESForm();
    uint64_t unknown08;   // +08
    uint64_t unknown10;   // +10
    uint64_t unknown18;   // +18
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class BGSLocation;
class BGSKeyword;


// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int iHandle;
};

// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};

class HandleManager;

// The handle table.  src: PC_PDB_2019 (class name, Entry members)
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
public:
    class Entry {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into pointers.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PC_PDB_2019 0x14000ab60
    // Q14: the engine's own body, defined so the caller knows what the out-of-line call may write
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iHandle) {
            const unsigned int uiEntryIndex = aHandle.iHandle & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iHandle & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (static_cast<unsigned int>(spSmartPointerOut->refCount) >> 11) != uiEntryIndex) {
                aHandle.iHandle = 0;
                spSmartPointerOut = 0;
            }
        } else {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// A counted pointer got from a handle.  src: PC_PDB_2019 (class name)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name); virtual order src: PC_PDB_2019 (the vtable's names); layout src: modding
// community (CommonLibF4 IMenu: menuObj at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
    // src: PC_PDB_2019 (bound names)
    void SetMenuCanBeVisible(bool visible);
    bool IsMenuDisplayEnabled() const;

    uint64_t unknown08;   // +08
    uint64_t unknown10;   // +10
    uint64_t unknown18;   // +18
    Scaleform::GFx::Value menuObj;   // +20
};


// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    uint32_t size() const { return base.size; }
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }
    T* begin() { return base.size == 0 ? 0 : static_cast<T*>(allocator.data); }
    T* end() { return base.size == 0 ? 0 : static_cast<T*>(allocator.data) + base.size; }

    Allocator allocator;
    BSTArrayBase base;
};

namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QClosingAllMenus();
}

class Actor;
// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter;
// The player singleton.  src: reasoned
extern Actor* DAT_145aa4388;

// The conditions of a form.  src: PC_PDB_2019 (class name)
class TESCondition {
public:
    // src: PC_PDB_2019 (bound name)
    bool IsTrue(TESObjectREFR* subject, TESObjectREFR* target) const;
};

class TESObjectCELL;
class TESWorldSpace;

// A recipe of the workshop menu.  src: PC_PDB_2019 (class name); layout src: reasoned (the conditions at +58)
class BGSConstructibleObject : public TESForm {
public:
    uint64_t unknown20;        // +20
    uint64_t unknown28;        // +28
    uint64_t unknown30;        // +30
    uint64_t unknown38;        // +38
    uint64_t unknown40;        // +40
    uint64_t unknown48;        // +48
    uint64_t unknown50;        // +50
    TESCondition conditions;   // +58
};

// The workshop mode's functions.  src: PC_PDB_2019 (namespace name)
namespace Workshop {
    // One entry of the workshop's build menu.  src: PC_PDB_2019 (class name); layout src: reasoned
    class WorkshopMenuNode {
    public:
        BGSKeyword* pFilterKeyword;                      // +00
        WorkshopMenuNode* pParent;                       // +08
        WorkshopMenuNode** childData;                    // +10
        uint32_t childCapacity;                          // +18
        uint32_t unknown1c;                              // +1C
        uint32_t childSize;                              // +20
        uint32_t unknown24;                              // +24
        BGSConstructibleObject* pRecipe;                 // +28
        BGSConstructibleObject* pSourceFormListRecipe;   // +30
        TESForm* pForm;                                  // +38
        unsigned int uiUniqueID;                         // +40
        unsigned short uiRow;                            // +44
        unsigned short uiColumn;                         // +46
        bool bSelected;                                  // +48
    };

    // What the player works on.  src: PC_PDB_2019 (struct name and layout)
    struct ContextData {
        // src: PC_PDB_2019 (bound name)
        ContextData(const Actor& arActor);
        float LookPos[3];               // +00
        float LookDir[3];               // +0C
        float fZAngle;                  // +18
        TESObjectCELL* pParentCell;     // +20
        TESWorldSpace* pWorldSpace;     // +28
    };

    // src: PC_PDB_2019 (bound names)
    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int depth, unsigned int& index);
    bool GetAvailableCount(unsigned int& count, unsigned int depth, unsigned int index);
    unsigned int GetStoredItemCount(const TESForm& form);
    unsigned int GetWorkshopMenuNodeOriginFileIndex(const WorkshopMenuNode& node);
    bool QNewItemMode();
    bool IsPlacementItemWire();
    void ToggleEditMode(const ContextData& context);
    bool QEnabled();
    void RequestExitWorkshop(bool playSound);
}

// The depth of the open workshop menu.  src: reasoned
extern uint16_t DAT_1458df5dc;
// The workshop's references.  src: reasoned
extern BSPointerHandle<TESObjectREFR> DAT_1458dfdbc;
extern BSPointerHandle<TESObjectREFR> DAT_1458dfdc0;
// The user events the workshop menu reacts to.  src: reasoned
extern BSFixedString DAT_145a69158;
extern BSFixedString DAT_145a69160;
extern BSFixedString DAT_145a69170;
// The name of the workshop's 3D renderer.  src: reasoned
extern BSFixedString DAT_145a69168;
// The frame's time and its length.  src: reasoned
extern unsigned __int64 DAT_145b5b6d8;
extern float DAT_145b5b6d0;

// The 3D view of a menu.  src: PC_PDB_2019 (namespace name)
namespace Interface3D {
    // src: PC_PDB_2019 (class name)
    class Renderer {
    public:
        // src: PC_PDB_2019 (bound names)
        static Renderer* GetByName(const BSFixedString& name);
        void Enable(bool fadeIn);
    };
}

class NiAVObject;

// Owns an animation graph.  src: PC_PDB_2019 (class name)
class IAnimationGraphManagerHolder {
public:
    // src: PC_PDB_2019 (bound name)
    bool UpdateAnimationGraphManager(float timeDelta);
    virtual ~IAnimationGraphManagerHolder();
    uint64_t unknown08;   // +08
    uint64_t unknown10;   // +10
    uint64_t unknown18;   // +18
    NiAVObject* root;     // +20  src: reasoned
};

// A simple animation graph holder.  src: PC_PDB_2019 (class name)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
    friend class WorkshopMenu;
protected:
    // src: PC_PDB_2019 (bound name)
    bool IsAnimationLoadingComplete() const;
};

// The workshop menu's 3D display.  src: PC_PDB_2019 (class name)
class WorkshopMenuGeometry : public SimpleAnimationGraphManagerHolder {
public:
    void UpdateRoot(float afTime);
};


class EaseOutInterpolator;
class GetCurrentPositionFunctor;

// Moves a value over time.  src: PC_PDB_2019 (class name); layout src: reasoned (the menu sets it up)
template <class T, class Interpolator, class Functor>
class BSTInterpolator {
    friend class WorkshopMenu;
protected:
    // src: PC_PDB_2019 (bound name)
    T GetInterpolationValue();
public:

    uint32_t unknown00;
    T startValue;       // +04
    T endValue;         // +08
    T currentValue;     // +0C
    float startTime;    // +10
    bool finished;      // +14
};
typedef BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> FloatInterpolator;

class TESBoundObject;
class NiAVObject;

// The inventory data of a menu item (16-byte aligned: the display tuple's stride is 0x60).  src: PC_PDB_2019
struct __declspec(align(16)) BaseLoadedInventoryModel {
    // src: PC_PDB_2019 (bound name)
    BaseLoadedInventoryModel(const BaseLoadedInventoryModel& other);
    // src: PC_PDB_2019 (bound name)
    ~BaseLoadedInventoryModel();
    TESForm* spForm;              // +00
    TESBoundObject* pBoundObject; // +08
    NiAVObject* spModel;          // +10
    uint64_t unknown018;          // +18
    uint64_t unknown020;          // +20
    float unknown028;             // +28
    float unknown02c;             // +2C
    float unknown030;             // +30
    float unknown034;             // +34
    float unknown038;             // +38
};

// One item of the workshop menu.  src: PC_PDB_2019 (struct name and layout)
struct DisplayItemModel : BaseLoadedInventoryModel {
    float fItemRotation;          // +40
    unsigned int uiUniqueIndex;   // +44
    unsigned short uiColumn;      // +48
    unsigned short uiIndex;       // +4A
    unsigned short uiRow;         // +4C
};

// A pair.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// What an update of a scene graph needs.  src: PC_PDB_2019 (class name and layout)
class NiUpdateData {
public:
    NiUpdateData(float afTime, unsigned int auiFlags)
        : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;                  // +00
    void* pCamera;                // +08
    unsigned int uiFlags;         // +10
    unsigned int uiRenderObjects; // +14
    unsigned int uiFadeNodeDepth; // +18
};

// A node of a scene graph.  src: PC_PDB_2019 (class name)
class NiAVObject {
public:
    // src: PC_PDB_2019 (bound name)
    void Update(NiUpdateData& updateData);
};
typedef BSTTuple<DisplayItemModel, TESObjectREFR*> DisplayItem;

// A counted pointer to an object that counts its own references.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

// A model loading for the menu.  src: reasoned
struct ItemLoadTask {
    struct Task {
        uint64_t unknown00;   // +00
        uint64_t unknown08;   // +08
        uint64_t unknown10;   // +10
        uint64_t unknown18;   // +18
        uint64_t unknown20;   // +20
        uint64_t unknown28;   // +28
        uint32_t unknown30;   // +30
        int state;   // +34
    };
    Task* task;
    uint64_t unknown08[2];
};

class WorkshopMenu;

// The lambdas of WorkshopMenu::ProcessMessage.  src: PC_PDB_2019 (lambda names); captures src: reasoned
struct lambda_09f6a210ec1ef9c343be8cd7f7cee69a {
    WorkshopMenu* menu;
    unsigned int* index;
    Workshop::WorkshopMenuNode** node;
    // src: PC_PDB_2019 (bound name)
    bool FUN_140bf7e60(DisplayItem item, unsigned short depth) const;
};
struct lambda_1292e8dece64b31a4fd9c75fac82193e {
    WorkshopMenu* menu;
    int* selected;
    // src: PC_PDB_2019 (bound name)
    int FUN_140bf7f90(DisplayItem& item) const;
};

// The workshop's build menu.  src: PC_PDB_2019 (class name and layout)
class WorkshopMenu : public IMenu {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
    // src: PC_PDB_2019 (bound names)
    void UpdateButtonText();
protected:
    void LoadDisplay3D(bool animate, bool force);
    void UpdateRequirements(bool force);
    void FinishItemLoadTask(unsigned int index);
    void UpdateHappinessBar();

    // GameMenuBase's fields, the event sinks and Item3DPositions (src: PC_PDB_2019 layout; not used here)
    uint64_t unknown0x40;   // +0x40
    uint64_t unknown048;   // +48
    uint64_t unknown050;   // +50
    uint64_t unknown058;   // +58
    uint64_t unknown060;   // +60
    uint64_t unknown068;   // +68
    uint64_t unknown070;   // +70
    uint64_t unknown078;   // +78
    uint64_t unknown080;   // +80
    uint64_t unknown088;   // +88
    uint64_t unknown090;   // +90
    uint64_t unknown098;   // +98
    uint64_t unknown0a0;   // +A0
    uint64_t unknown0a8;   // +A8
    uint64_t unknown0b0;   // +B0
    uint64_t unknown0b8;   // +B8
    uint64_t unknown0c0;   // +C0
    uint64_t unknown0c8;   // +C8
    uint64_t unknown0d0;   // +D0
    uint64_t unknown0d8;   // +D8
    uint64_t unknown0e0;   // +E0
    uint64_t unknown0e8;   // +E8
    uint64_t unknown0f0;   // +F0
    uint64_t unknown0f8;   // +F8
    uint64_t unknown100;   // +100
    uint64_t unknown108;   // +108
    uint64_t unknown110;   // +110
    uint64_t unknown118;   // +118
    uint64_t unknown120;   // +120
    uint64_t unknown128;   // +128
    uint64_t unknown130;   // +130
    uint64_t unknown138;   // +138
    uint64_t unknown140;   // +140
    uint64_t unknown148;   // +148
    uint64_t unknown150;   // +150
    uint64_t unknown158;   // +158
    BSTArray<DisplayItem, BSTArrayHeapAllocator> DisplayItemModelsA;                 // +160
    // the icon caches, their lock and the 3D model manager (src: PC_PDB_2019 layout; not used here)
    uint64_t unknown0x178;   // +0x178
    uint64_t unknown180;   // +180
    uint64_t unknown188;   // +188
    uint64_t unknown190;   // +190
    uint64_t unknown198;   // +198
    uint64_t unknown1a0;   // +1A0
    uint64_t unknown1a8;   // +1A8
    uint64_t unknown1b0;   // +1B0
    uint64_t unknown1b8;   // +1B8
    uint64_t unknown1c0;   // +1C0
    uint64_t unknown1c8;   // +1C8
    uint64_t unknown1d0;   // +1D0
    uint64_t unknown1d8;   // +1D8
    uint64_t unknown1e0;   // +1E0
    uint64_t unknown1e8;   // +1E8
    uint64_t unknown1f0;   // +1F0
    uint64_t unknown1f8;   // +1F8
    uint64_t unknown200;   // +200
    uint64_t unknown208;   // +208
    uint64_t unknown210;   // +210
    uint64_t unknown218;   // +218
    uint64_t unknown220;   // +220
    uint64_t unknown228;   // +228
    uint64_t unknown230;   // +230
    uint64_t unknown238;   // +238
    uint64_t unknown240;   // +240
    uint64_t unknown248;   // +248
    uint64_t unknown250;   // +250
    uint64_t unknown258;   // +258
    uint64_t unknown260;   // +260
    uint64_t unknown268;   // +268
    uint64_t unknown270;   // +270
    uint64_t unknown278;   // +278
    uint64_t unknown280;   // +280
    uint64_t unknown288;   // +288
    uint64_t unknown290;   // +290
    uint64_t unknown298;   // +298
    uint64_t unknown2a0;   // +2A0
    uint64_t unknown2a8;   // +2A8
    uint64_t unknown2b0;   // +2B0
    uint64_t unknown2b8;   // +2B8
    uint64_t unknown2c0;   // +2C0
    uint64_t unknown2c8;   // +2C8
    uint64_t unknown2d0;   // +2D0
    uint64_t unknown2d8;   // +2D8
    uint64_t unknown2e0;   // +2E0
    uint64_t unknown2e8;   // +2E8
    BSTArray<ItemLoadTask, BSTArrayHeapAllocator> spLoadTaskA;                       // +2F0
    FloatInterpolator UpDownGlassAnimationInterpolator;                              // +308
    FloatInterpolator LeftRightGlassAnimationInterpolator[4];                        // +320
    BSTSmartPointer<WorkshopMenuGeometry> spDisplayGeometry;                         // +380
    BSFixedString DPadInput;                                                         // +388
    // IncludeList, ExcludeList and LastBudget (src: PC_PDB_2019 layout; not used here)
    uint64_t unknown0x390;   // +0x390
    uint64_t unknown398;   // +398
    uint64_t unknown3a0;   // +3A0
    uint64_t unknown3a8;   // +3A8
    uint64_t unknown3b0;   // +3B0
    uint64_t unknown3b8;   // +3B8
    uint64_t unknown3c0;   // +3C0
    uint64_t unknown3c8;   // +3C8
    uint64_t unknown3d0;   // +3D0
    uint64_t unknown3d8;   // +3D8
    uint64_t unknown3e0;   // +3E0
    uint64_t unknown3e8;   // +3E8
    uint64_t unknown3f0;   // +3F0
    uint64_t unknown3f8;   // +3F8
    uint64_t unknown400;   // +400
    uint64_t unknown408;   // +408
    uint64_t unknown410;   // +410
    uint64_t unknown418;   // +418
    uint64_t unknown420;   // +420
    unsigned short uiTopMenuCount;                                                   // +428
    bool bInputAdjustMode;                                                           // +42A
    bool bVerticalAdjustment;                                                        // +42B
    bool bDisableAdjustOnThumbEvent;                                                 // +42C
    bool bInitialized;                                                               // +42D
};

// Q14: the scene-graph update of the display as an inline member of the geometry (the root is read through its own this)
inline void WorkshopMenuGeometry::UpdateRoot(float afTime)
{
    NiUpdateData updateData(afTime, 1);
    root->Update(updateData);
}

// The two unsigned tick conversions share the same 2^64 correction (L0462).
extern const float DAT_142c4b1ec;
static __forceinline float TickFloat(uint64_t ticks, float wrap)
{
    const __int64 n = static_cast<__int64>(ticks);
    float result = static_cast<float>(n);
    if (n < 0)
        result += wrap;
    return result;
}

// Handles a message to the workshop menu: user events that move through the menu (and may leave the item placing),
// closing (which leaves the workshop), and the frame update (the menu's animations, finished item loads, the
// selected item's state and the happiness bar). The message is always passed on.
// src: PC_PDB_2019 0x140bef5e0
UI_MESSAGE_RESULTS WorkshopMenu::ProcessMessage(UIMessage& message)
{
    MemoryContextScope context(0x42);
    switch (message.type) {
    case kMessage_UserEvent:
        if (message.QData()) {
            const BSFixedString& event = static_cast<BSUIMessageData*>(message.QData())->fixedString;
            bool placementStatusChanged = event == DAT_145a69170;
            if (event == DAT_145a69158 || event == DAT_145a69160 || placementStatusChanged) {
                if (!placementStatusChanged) {
                    unsigned int index = 0;
                    unsigned int childIndex = 0;
                    Workshop::WorkshopMenuNode* node = Workshop::GetSelectedWorkshopMenuNode(DAT_1458df5dc, index);
                    if (!Workshop::GetSelectedWorkshopMenuNode(DAT_1458df5dc + 1, childIndex)) {
                        unsigned int available;
                        if ((!Workshop::GetAvailableCount(available, DAT_1458df5dc, index) ? 0 : available) == 0 || (node && node->pRecipe && Workshop::GetStoredItemCount(*node->pForm) == 0
                            && !node->pRecipe->conditions.IsTrue(reinterpret_cast<TESObjectREFR*>(DAT_145aa4388),
                                reinterpret_cast<TESObjectREFR*>(DAT_145aa4388)))) {
                            Workshop::ContextData data(*DAT_145aa4388);
                            if (Workshop::QNewItemMode() && !Workshop::IsPlacementItemWire()) {
                                Workshop::ToggleEditMode(data);
                            }
                        }
                    }
                    float menuOffset = UpDownGlassAnimationInterpolator.endValue - 1.0f;
                    uint64_t item = (menuOffset < 0.0f ? -menuOffset : menuOffset) > 0.01f ? 1 : 2;
                    float itemOffset = LeftRightGlassAnimationInterpolator[item].endValue - 1.0f;
                    LoadDisplay3D((itemOffset < 0.0f ? -itemOffset : itemOffset) > 0.01f, true);
                    UpdateRequirements(false);
                }
                UpdateButtonText();
            }
        }
        break;
    case kMessage_Hide: {
        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdbc, spworkshop);
        if (!spworkshop) {
            NiPointer<TESObjectREFR> other;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdc0, other);
            spworkshop = other;
        }
        bool closingAll = false;
        if (message.QData()) {
            const BSFixedString& name = static_cast<BSUIMessageData*>(message.QData())->fixedString;
            closingAll = name == InterfaceStrings::QClosingAllMenus();
        }
        if (Workshop::QEnabled()) {
            Workshop::RequestExitWorkshop(!closingAll);
        }
        break;
    }
    case kMessage_Update: {
        bool animating = false;
        bool loadingComplete = spDisplayGeometry->IsAnimationLoadingComplete();
        const float wrap = DAT_142c4b1ec;
        if (loadingComplete && !bInitialized) {
            bInitialized = true;
            SetMenuCanBeVisible(true);
            UpDownGlassAnimationInterpolator.startValue = 0.0f;
            UpDownGlassAnimationInterpolator.endValue = 1.0f;
            UpDownGlassAnimationInterpolator.startTime = TickFloat(DAT_145b5b6d8, wrap);
            UpDownGlassAnimationInterpolator.currentValue = 0.0f;
            UpDownGlassAnimationInterpolator.finished = false;
            if (IsMenuDisplayEnabled()) {
                if (Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(DAT_145a69168)) {
                    renderer->Enable(false);
                }
            }
        }
        if (!UpDownGlassAnimationInterpolator.finished) {
            UpDownGlassAnimationInterpolator.GetInterpolationValue();
            animating = true;
        }
        for (unsigned int i = 0; i < 4; ++i) {
            if (!LeftRightGlassAnimationInterpolator[i].finished) {
                LeftRightGlassAnimationInterpolator[i].GetInterpolationValue();
                animating = true;
            }
        }
        bool loaded = false;
        if (!animating) {
            for (unsigned int i = 0; i < spLoadTaskA.size(); ++i) {
                ItemLoadTask::Task* task = spLoadTaskA[i].task;
                if (task && task->state == 5) {
                    loaded = true;
                    FinishItemLoadTask(i);
                }
            }
        }
        unsigned int index = 0;
        Workshop::WorkshopMenuNode* node = Workshop::GetSelectedWorkshopMenuNode(DAT_1458df5dc, index);
        if (loaded && node) {
            {
                unsigned int uiCount = node->pForm ? Workshop::GetStoredItemCount(*node->pForm) : 0u;
                Scaleform::GFx::Value aArgs[1];
                aArgs[0].SetUInt(uiCount);
                menuObj.Invoke("SetItemCount", 0, aArgs, 1);
            }
            {
                unsigned int uiOriginFile = Workshop::GetWorkshopMenuNodeOriginFileIndex(*node);
                Scaleform::GFx::Value aArgs[1];
                aArgs[0].SetUInt(uiOriginFile);
                menuObj.Invoke("SetItemIsNew", 0, aArgs, 1);
            }
        }
        lambda_09f6a210ec1ef9c343be8cd7f7cee69a isSelected = { this, &index, &node };
        unsigned int found = 0xFFFFFFFF; // Q14: an unsigned index (an int -1 shares one register with the reference-count decrement)
        unsigned int count = DisplayItemModelsA.size();
        for (unsigned int i = 0; i < count; ++i) {
            if (found != -1) {
                break;
            }
            if (isSelected.FUN_140bf7e60(DisplayItemModelsA[i], DAT_1458df5dc)) {
                found = i;
            }
        }
        int selected = found;
        lambda_1292e8dece64b31a4fd9c75fac82193e update = { this, &selected };
        for (DisplayItem* it = DisplayItemModelsA.begin(), * last = DisplayItemModelsA.end(); it != last; ++it) {
            int result = update.FUN_140bf7f90(*it);
            if (result != 1) {
                break;
            }
        }
        WorkshopMenuGeometry* holder = spDisplayGeometry.pObject;
        holder->UpdateAnimationGraphManager(DAT_145b5b6d0);
        holder->UpdateRoot(TickFloat(DAT_145b5b6d8, wrap) * 0.001f);
        UpdateHappinessBar();
        break;
    }
    }
    return kMessageResult_PassOn;
}
}   // namespace f4m_140bef5e0

// @f4 0x140befd00
namespace f4m_140befd00 {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void FUN_14204cb90(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* DAT_1458d0ac8;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QWorkshopMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_14204ca50();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class WorkshopMenu {
public:
    static void ShowWorkshopMenu();
};

// Asks the Workshop Menu to open.  src: modding community (Buffout 4 PDB)
void WorkshopMenu::ShowWorkshopMenu()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->FUN_14204cb90(InterfaceStrings::FUN_14204ca50(), kShow);
}
}   // namespace f4m_140befd00

// @f4 0x140befd70
namespace f4m_140befd70 {
class BSFixedString;
class IPromptMenuRequest;
class MemoryManager;
class UIMessageQueue;
enum UI_MESSAGE_TYPE {};
class WorkshopMenu;
namespace nsPromptMenu { void ShowMenu(IPromptMenuRequest *); }
namespace InterfaceStrings { BSFixedString const & QWorkshopMenu(); }
class MemoryManager {
    friend class WorkshopMenu;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class UIMessageQueue {
public:
    void AddMessage(BSFixedString const &, UI_MESSAGE_TYPE);
};
class WorkshopMenu {
public:
    static void HideWorkshopMenu(bool aAllowReentry);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_1458d0ac8;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint64_t FUN_140bfe960(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140befd70
void WorkshopMenu::HideWorkshopMenu(bool aAllowReentry)
{
    uint8_t *self;
    uint8_t *this_00;
    uint8_t *v2;
    uint8_t *v3;

    MemoryContextScope ctx0(0x42);
    if (aAllowReentry) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x28, 0, false)));
        v2 = (uint8_t *)0x0;
        nsPromptMenu::ShowMenu((IPromptMenuRequest *)((this_00 != (uint8_t *)0x0 ? (uint8_t *)FUN_140bfe960(this_00) : v2)));
    }
    self = DAT_1458d0ac8;
    v3 = ((uint8_t *)&(InterfaceStrings::QWorkshopMenu()));
    ((UIMessageQueue *)(self))->AddMessage(*(BSFixedString const *)(v3), (UI_MESSAGE_TYPE)(3));
    return;
}
}   // namespace f4m_140befd70
