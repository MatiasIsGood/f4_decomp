// src/f4staging/f4blk_141260000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "BaseFormComponent.h"
#include "NiRefObject.h"
#include "TESFileContainer.h"
#include "Setting.h"
#include <memory>

// @f4 0x141265010
namespace f4m_141265010 {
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
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    bool operator!=(const BSUntypedPointerHandle& other) const { return handle != other.handle; }
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESForm;
class TBO_InstanceData;

// A reference-counted object; the low 10 bits of the count are references from handles.  src: PC_PDB_2019 (class
// name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    uint8_t pad08[0x18];
    BSHandleRefObject handleRef;   // +20
};

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer()
    {
        if (ptr) {
            ptr->handleRef.DecRefCount();
        }
    }
    T* ptr;
};

class HandleManager;
// Finds objects by handle.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& object);
};
// A counted pointer found by handle.  src: PC_PDB_2019 (class name)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
};
// The player's handle.  src: reasoned
extern BSPointerHandle<TESObjectREFR> DAT_145aa4390;

// The weight of a form.  src: PC_PDB_2019 (class name)
class TESWeightForm {
public:
    // src: PC_PDB_2019 (bound name)
    static float GetFormWeight(const TESForm* form, const TBO_InstanceData* instance);
};

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 (bound names)
    TBO_InstanceData* GetInstanceData(unsigned int stack) const;
    int GetInventoryValue(unsigned int stack, bool scaled) const;

    TESForm* object;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // src: PC_PDB_2019 (bound name)
    bool GetIsStolen(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& owner,
        int value) const;
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    unsigned int hInvHandle;                 // +00  src: PC_PDB_2019 (field names)
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10  (usStackIndexA: a BSTSmallArray<unsigned short,4> at +08)
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* DAT_1458d4980;

// The menus' inventory helpers.  src: PC_PDB_2019 (namespace name)
namespace InventoryUserUIUtils {
    // src: PC_PDB_2019 (bound names)
    void PopulateMenuObj(BSPointerHandle<TESObjectREFR> owner, const InventoryUserUIInterfaceEntry& entry,
        Scaleform::GFx::Value& menuObject);
    void PopulateItemCardInfo(const InventoryUserUIInterfaceEntry& entry, Scaleform::GFx::Value& menuObject);
}

// Tells whether an item is too heavy for the side it would go to.  src: PC_PDB_2019 (class name); layout src:
// reasoned (the weights and capacities of the container and the player)
class DisableHeavyItemsFunc {
public:
    float containerWeight;                   // +00
    float containerCapacity;                 // +04
    float playerWeight;                      // +08
    float playerCapacity;                    // +0C
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();

    uint8_t pad08[0x408];
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and virtual order)
class ContainerMenuBase : public IMenu {
public:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
protected:
    // src: PC_PDB_2019 (vtable entry name)
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry,
        Scaleform::GFx::Value& arMenuObj);

public:

    int eMode;                               // +410  src: PC_PDB_2019 (field name; ContainerMenuMode)
    uint32_t pad414;
    DisableHeavyItemsFunc DisableHeavyFunc;  // +418  src: PC_PDB_2019 (field name)
};

// The menu that shows a container's or another actor's inventory.  src: PC_PDB_2019 (class name)
class ContainerMenu : public ContainerMenuBase {
protected:
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry,
        Scaleform::GFx::Value& arMenuObj);
    // src: PC_PDB_2019 (bound name)
    bool ShouldPlantExplosiveWeapon(const BGSInventoryItem& item) const;
};

// Fills the movie's object of one entry: the base menu's fields, then for the container's items whether taking them
// is stealing, that they are in the container, and no quantity box for weightless items; for the player's items, no
// quantity box in mode 4 or when the item is an explosive to plant.
// src: PC_PDB_2019 0x141265010
void ContainerMenu::PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef,
    const InventoryUserUIInterfaceEntry& arEntry, Scaleform::GFx::Value& arMenuObj)
{
    ContainerMenuBase::PopulateMenuObj(ahInventoryRef, arEntry, arMenuObj);
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(arEntry.hInvHandle);
    if (item) {
        if (ahInventoryRef != DAT_145aa4390) {
            if (eMode != 3) {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spRef;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahInventoryRef, spRef);
                arMenuObj.SetMember("isStealing",
                    Scaleform::GFx::Value(arEntry.GetIsStolen(spRef, item->GetInventoryValue(arEntry.GetFirstStack(), false))));
            }
            arMenuObj.SetMember("inContainer", Scaleform::GFx::Value(true));
            unsigned int stack = arEntry.GetFirstStack();
            TESForm* object = item->object;
            arMenuObj.SetMember("suppressQuantityMenu",
                Scaleform::GFx::Value(!(TESWeightForm::GetFormWeight(object, item->GetInstanceData(stack)) > 0.0f)));
        } else if (eMode == 4 || ShouldPlantExplosiveWeapon(*item)) {
            arMenuObj.SetMember("suppressQuantityMenu", Scaleform::GFx::Value(true));
        }
    }
}
}   // namespace f4m_141265010

// @f4 0x1412655c0
namespace f4m_1412655c0 {
// src: PC_PDB_2019 0x1412655c0 (function name, the parameter abInContainer and the locals listArray, containerValidFunc,
// hplayerRef and playerValidFunc)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, enumerator, member, method, typedef and template argument names and
// the layouts of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class BGSInventoryItem;
class ButtonEvent;
class InventoryUserUIInterfaceEntry;
class MenuOpenCloseEvent;
class TESBoundObject;
class UIMessage;
struct InvInterfaceStateChangeEvent;
struct UIShaderFXInfo;

template <class T>
class NiRect;

// src: PDB 1.10.155 (class template, member, the constructor; the destructor, the conversion, the dereference, the
// assignment of a pointer and getPtr are header definitions after the class, where the debug data places them)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();

    operator T*() const;
    T* operator->() const;

    NiPointer& operator=(T* apObject);

    T* getPtr() const;

protected:
    T* m_pObject;
};

// src: PC_PDB_2019 0x14000a2c0 (the TESObjectREFR instance)
template <class T>
inline NiPointer<T>::~NiPointer()
{
    if (m_pObject) m_pObject->DecRefCount();
}

// src: PDB 1.10.155 (the conversion to the pointer)
template <class T>
inline NiPointer<T>::operator T*() const
{
    return m_pObject;
}

// src: PDB 1.10.155 (the dereference)
template <class T>
inline T* NiPointer<T>::operator->() const
{
    return m_pObject;
}

// src: PC_PDB_2019 0x14000a3b0 (the TESObjectREFR instance)
template <class T>
inline NiPointer<T>& NiPointer<T>::operator=(T* apObject)
{
    if (m_pObject != apObject)
    {
        T* pReleased = m_pObject;
        if (apObject) apObject->IncRefCount();
        m_pObject = apObject;
        if (pReleased) pReleased->DecRefCount();
    }
    return *this;
}

// src: PDB 1.10.155 (getPtr)
template <class T>
inline T* NiPointer<T>::getPtr() const
{
    return m_pObject;
}

// src: PDB 1.10.155 (class, base, the constants, the destructor, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    enum Constants
    {
        REFCOUNT_BITS = 10,
        REFCOUNT_MASK = 0x3ff,
        VALIDITY_BIT = 1,
        HANDLE_INDEX_MASK = 0x1fffff
    };

    virtual ~BSHandleRefObject();

    void IncRefCount();
    void DecRefCount();
    unsigned int QHandleEntryIndex() const;
};

// src: PDB 1.10.155 (the handle reference count's increment; no shared-map copy)
inline void BSHandleRefObject::IncRefCount()
{
    _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
}

// src: PDB 1.10.155 (the decrement, which deletes the object when no reference is left; no shared-map copy)
inline void BSHandleRefObject::DecRefCount()
{
    if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & REFCOUNT_MASK) == 0) DeleteThis();
}

// src: PDB 1.10.155 (the handle entry index kept above the count and the validity bit; no shared-map copy)
inline unsigned int BSHandleRefObject::QHandleEntryIndex() const
{
    return m_uiRefCount >> (REFCOUNT_BITS + VALIDITY_BIT);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the constants, member, the two constructors, QAge, QIndex, IsBitwiseNull and
// SetBitwiseNull; the handle manager's interface reads the protected members, so the debug data's labels imply its friend line)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum HandleBitfieldConstants
    {
        H_ARRAY_BITS = IndexBits,
        H_AGE_BITS = AgeBits,
        H_AGE_OFFSET = IndexBits,
        H_ARRAY_MASK = (1 << IndexBits) - 1,
        H_AGE_MASK = ((1 << AgeBits) - 1) << IndexBits
    };

    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(unsigned int auiBits) : iBits(auiBits) {}

protected:
    template <class T, class Manager>
    friend class BSPointerHandleManagerInterface;

    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return !iBits; }
    void SetBitwiseNull() { iBits = 0; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, base, the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahHandle) : Handle(ahHandle) {}
};

// src: PDB 1.10.155 (class template, the nested class Entry with its constants, members, IsValid with its parameter aiAge, QAge
// and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        enum EntryBitfieldConstants
        {
            FREE_LIST_MASK = 0x1fffff,
            AGE_INC = 0x200000,
            IN_USE_BIT = 0x4000000
        };

        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & Handle::H_AGE_MASK; }
        unsigned int IsInUse() const { return iHandleEntryBits & IN_USE_BIT; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PDB 1.10.155 (class, base)
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle manager's table of
// entries: a class template's static the shared map does not name, so it is read through its address.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PC_PDB_2019 0x14000ab60 (GetSmartPointer, the parameters aHandle and spSmartPointerOut); src: PDB 1.10.155 (class
// template, the typedefs ObjectType, H and EntryType)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;
    typedef typename Manager::Entry EntryType;

    static bool GetSmartPointer(H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ab60 (the TESObjectREFR instance)
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(H& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (!aHandle.IsBitwiseNull())
    {
        const unsigned int uiIndex = aHandle.QIndex();
        const unsigned int uiAge = aHandle.QAge();

        EntryType& rEntry = DAT_1438cd030[uiIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());

        // a stale handle (the entry no longer in use, of another age, or naming another object) is cleared as well
        if (!rEntry.IsValid(uiAge) ||
            spSmartPointerOut->QHandleEntryIndex() != uiIndex)
        {
            aHandle.SetBitwiseNull();
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }

    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (class template, base, the typedefs ObjectType and H, the constructor from a handle)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (class, base, the destructor, IsActor, the members): a private stand-in, because the shared header's
// TESForm declares no IsActor; the form type 0x41 is the PDB's ACHR_ID. Actor is only declared here, so the pointer is
// converted as it is.
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    Actor* IsActor() { return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0; }

private:
    TESFileContainer SourceFiles;      // 08
    unsigned int iFormFlags;           // 10
    unsigned int iFormID;              // 14
    unsigned short sInGameFormFlags;   // 18
    unsigned char cFormType;           // 1a
};

// src: PC_PDB_2019 0x140411410 (GetHandle); src: PDB 1.10.155 (class, the first two bases, the destructor)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

protected:
    virtual ~TESObjectREFR();

    unsigned char unknown030[0xe0];
};

// src: PDB 1.10.155 (enumeration, enumerators)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0,
    DETECTION_PRIORITY_VERY_LOW = 1,
    DETECTION_PRIORITY_LOW = 2,
    DETECTION_PRIORITY_NORMAL = 3,
    DETECTION_PRIORITY_HIGH = 4,
    DETECTION_PRIORITY_CRITICAL = 5,
    DETECTION_PRIORITY_COUNT = 6
};

// src: PC_PDB_2019 0x140daa580 (RequestDetectionLevel); src: PDB 1.10.155 (class, the first base, the destructor)
class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();

    int RequestDetectionLevel(Actor*, DETECTION_PRIORITY);
};

// src: PDB 1.10.155 (class, the first base, the destructor)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// src: PDB 1.10.155 (class template over the shared allocator and base)
template <class Elem, class Store>
class BSTArray : protected Store, public BSTArrayBase
{
};

// src: PDB 1.10.155 (class, members; the base is one gap)
class InventoryUserUIInterface
{
protected:
    unsigned char unknown000[0x60];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;   // 60
    bool bEntriesInvalid;                                                             // 78
    unsigned char unknown079[0x7];
};

// src: PDB 1.10.155 (struct template, the nested class Allocator): a private declaration, because the shared header
// BSTAlignedHeapArrayAllocator_16.h names the nested class differently
template <int AlignBytes>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

namespace Scaleform
{
// src: PDB 1.10.155 (class, the destructor, member)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;   // 08
};

// src: PDB 1.10.155 (class, base)
class RefCountImpl : public RefCountImplCore
{
};

// src: PDB 1.10.155 (class template, base)
template <class CountImpl, int StatId>
class RefCountBaseStatImpl : public CountImpl
{
};

// src: PDB 1.10.155 (class template, base)
template <class Owner, int StatId>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatId>
{
};

// src: PDB 1.10.155 (class template; its new and delete operators are left out)
template <int Tag>
class NewOverrideBase
{
};

namespace GFx
{
// src: PDB 1.10.155 (class, base, the nested struct Params, the destructor, Call)
class FunctionHandler : public RefCountBase<FunctionHandler, 2>
{
public:
    struct Params;

    virtual ~FunctionHandler();
    virtual void Call(const Params&) = 0;
};

// src: PDB 1.10.155 (class Value: the enumerations ValueTypeControl and ValueType with the enumerators used, the nested class
// ObjectInterface with GetMember and ObjectRelease, the union ValueUnion, the members, the constructor, the destructor,
// GetType, IsDisplayObject, GetMember, IsManagedValue and ReleaseManagedValue); the library forces GetType, IsDisplayObject,
// GetMember and IsManagedValue inline
class Value
{
protected:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_OrphanedBit = 0x20,
        VTC_TypeMask = 0x8f
    };

    // src: PDB 1.10.155 (class, base, the virtual destructor, ObjectRelease and GetMember; its other members are left out)
    class ObjectInterface : public NewOverrideBase<327>
    {
    public:
        virtual ~ObjectInterface() {}

        void ObjectRelease(Value*, void*);
        bool GetMember(void*, const char*, Value*, bool) const;
    };

public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_DisplayObject = 0x0a
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue()) ReleaseManagedValue();
        Type = VT_Undefined;
    }

    __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    __forceinline bool GetMember(const char* apMemberName, Value* apMemberOut) const
    {
        return pObjectInterface->GetMember(mValue.pData, apMemberName, apMemberOut, IsDisplayObject());
    }

protected:
    union ValueUnion
    {
        double NValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;   // 00
    ValueType Type;                      // 08
    ValueUnion mValue;                   // 10
    unsigned __int64 DataAux;            // 18

    __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
};
}
}

// src: PDB 1.10.155 (class, base, the destructor, MapCodeObjectFunctions, Call)
class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    virtual void MapCodeObjectFunctions();
    virtual void Call(const Params&);
};

// src: PDB 1.10.155 (class, the destructor, member)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

protected:
    bool InputEventHandlingEnabled;   // 08
};

// src: PDB 1.10.155 (enumeration, enumerators)
enum UI_MESSAGE_RESULTS
{
    UIMR_HANDLED = 0,
    UIMR_IGNORE = 1,
    UIMR_PASS_ON = 2
};

// src: PDB 1.10.155 (enumeration, enumerators)
enum MENU_RENDER_CONTEXT
{
    MRC_MENU_DELETE = 0,
    MRC_PRE_DISPLAY = 1,
    MRC_RENDER_SCREENSPACE = 2,
    MRC_RENDER_COPYQUADS = 3,
    MRC_RENDER_IMAGESPACE = 4,
    MRC_ENSURE_DISPLAY_MENU_CALLED = 5,
    MRC_POST_DISPLAY = 6
};

// src: PDB 1.10.155 (class, bases, the destructor, the virtual functions of the primary table in order, member MenuObj; the
// members after it are one gap)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual ~IMenu();

    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage&);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString&) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString&, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent*);
    virtual bool OnButtonEventRelease(const BSFixedString&);

private:
    virtual bool CacheShaderFXQuadsForRenderer_Impl();

public:
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString&);
    virtual void SetViewportRect(const NiRect<float>&);

protected:
    Scaleform::GFx::Value MenuObj;   // 20
    unsigned char unknown040[0x30];
};

// src: PDB 1.10.155 (class, base, the destructor, AppendShaderFXInfos; its members are one gap)
class GameMenuBase : public IMenu
{
protected:
    virtual ~GameMenuBase();

private:
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>&,
                                     BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>&) const;

protected:
    unsigned char unknown070[0x70];
};

// src: PDB 1.10.155 (enumeration, enumerators)
enum ContainerMenuMode
{
    LOOT = 0,
    STEALING_FROM_CONTAINER = 1,
    PICKPOCKET = 2,
    TEAMMATE = 3,
    POWER_ARMOR = 4,
    JUNK_JET_RELOAD = 5,
    WORKBENCH = 6,
    SYRINGER_RELOAD = 7,
    STEALING_FROM_POWER_ARMOR = 8
};

// src: PC_PDB_2019 0x140b0c2f0 (UpdateList_Helper); src: PDB 1.10.155 (class, bases, the nested class IValidFunc, the
// destructor, QContainerRef, the virtual functions of the primary table in order, members; untouched ranges are gaps named by
// their offset)
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    // src: PDB 1.10.155 (class, members, the constructor with its parameters ahInventoryRef and arMenu, the copy constructor,
    // operator() and the assignment)
    class IValidFunc
    {
    public:
        IValidFunc(BSPointerHandle<TESObjectREFR> ahInventoryRef, ContainerMenuBase& arMenu) : hInventoryRef(ahInventoryRef), rMenu(arMenu) {}

        virtual bool operator()(const BGSInventoryItem&, unsigned int) const = 0;

    protected:
        IValidFunc(const IValidFunc&);
        IValidFunc& operator=(const IValidFunc&);

        BSPointerHandle<TESObjectREFR> hInventoryRef;   // 08
        ContainerMenuBase& rMenu;                       // 10
    };

    virtual ~ContainerMenuBase();

protected:
    const BSPointerHandle<TESObjectREFR>& QContainerRef() const { return hContainerRef; }

    virtual void ConfirmInvestment();
    virtual void DoItemTransfer(unsigned int, unsigned int, bool) = 0;
    virtual bool GetDisplayBarterValues() const;
    virtual bool GetCanEquipItem(int, bool);
    virtual bool GetIsItemEquipped(int, bool);
    virtual void ToggleItemEquipped(int, bool);
    virtual unsigned int GetItemValue(int, bool);
    virtual const InventoryUserUIInterfaceEntry* GetInventoryItemByListIndex(bool, unsigned int);
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR>, const InventoryUserUIInterfaceEntry&, Scaleform::GFx::Value&) = 0;
    virtual void SetMenuSuppressed(bool);
    virtual void UpdateEncumbranceAndCaps(bool, int);
    virtual void UpdateItemPickpocketInfo(int, bool, int);
    virtual void UpdateList(bool) = 0;

    void UpdateList_Helper(InventoryUserUIInterface&, BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>&, Scaleform::GFx::Value&,
                           IValidFunc&, bool);

    unsigned char unknown0f0[0xb0];
    InventoryUserUIInterface PlayerInv;                                                  // 1a0
    InventoryUserUIInterface ContainerInv;                                               // 220
    unsigned char unknown2a0[0x140];
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PartialPlayerUpdateList;      // 3e0
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PartialContainerUpdateList;   // 3f8
    ContainerMenuMode eMode;                                                             // 410
    unsigned char unknown414[0x14];

private:
    BSPointerHandle<TESObjectREFR> hContainerRef;   // 428
    unsigned char unknown42c[0x4];
};

namespace nsContainerMenu
{
    // src: PC_PDB_2019 0x141268f20 (the constructor, its parameters ahInventoryRef, arMenu and aeMode); src: PDB 1.10.155
    // (namespace, class, base, members, operator(), the copy constructor and the assignment)
    class ValidFunc : public ContainerMenuBase::IValidFunc
    {
    public:
        ValidFunc(BSPointerHandle<TESObjectREFR> ahInventoryRef, ContainerMenuBase& arMenu, ContainerMenuMode aeMode) :
            IValidFunc(ahInventoryRef, arMenu),
            eMode(aeMode)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spInventoryRef(ahInventoryRef);
            Actor* pInventoryActor = spInventoryRef ? spInventoryRef->IsActor() : 0;
            iDetectionLevel = pInventoryActor ? pInventoryActor->RequestDetectionLevel(DAT_145aa4388, DETECTION_PRIORITY_NORMAL) : 0;
        }

        virtual bool operator()(const BGSInventoryItem&, unsigned int) const;

    private:
        ValidFunc(const ValidFunc&);
        ValidFunc& operator=(const ValidFunc&);

        ContainerMenuMode eMode;   // 18
        int iDetectionLevel;       // 1c
    };
}

// src: PC_PDB_2019 0x1412655c0 (UpdateList); src: PDB 1.10.155 (class, base, the destructor)
class ContainerMenu : public ContainerMenuBase
{
public:
    virtual ~ContainerMenu();

protected:
    virtual void UpdateList(bool abInContainer);
};

// src: PC_PDB_2019 0x1412655c0
void ContainerMenu::UpdateList(bool abInContainer)
{
    Scaleform::GFx::Value listArray;

    if (abInContainer)
    {
        nsContainerMenu::ValidFunc containerValidFunc(QContainerRef(), *this, eMode);
        MenuObj.GetMember("containerListArray", &listArray);
        UpdateList_Helper(ContainerInv, PartialContainerUpdateList, listArray, containerValidFunc, true);
    }
    else
    {
        BSPointerHandle<TESObjectREFR> hplayerRef = DAT_145aa4388->GetHandle();
        nsContainerMenu::ValidFunc playerValidFunc(hplayerRef, *this, eMode);
        MenuObj.GetMember("playerListArray", &listArray);
        UpdateList_Helper(PlayerInv, PartialPlayerUpdateList, listArray, playerValidFunc, false);
    }

    UpdateEncumbranceAndCaps(abInContainer, 0);
}
}   // namespace f4m_1412655c0

// @f4 0x141265810
namespace f4m_141265810 {
// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// A reference-counted object; the low 10 bits of the count are references from handles.  src: PC_PDB_2019 (class
// name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// A record of the game's data.  src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x18];
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    const char* GetDisplayFullName();

    BSHandleRefObject handleRef;   // +20
};

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer()
    {
        if (ptr) {
            ptr->handleRef.DecRefCount();
        }
    }
    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (ptr) {
                ptr->handleRef.DecRefCount();
            }
            ptr = other.ptr;
            other.ptr = 0;
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
    T* ptr;
};

class HandleManager;
// Finds objects by handle.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& object);
};

// The game's inventory lists.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    // An item in the inventory lists.  src: PC_PDB_2019 (class name); layout src: reasoned (4 bytes)
    class Handle {
    public:
        unsigned int id;
    };
}

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem;

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    InventoryInterface::Handle hInvHandle;   // +00  src: PC_PDB_2019 (field names)
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10  (usStackIndexA: a BSTSmallArray<unsigned short,4> at +08)
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry DAT_145a66bb0;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // src: PC_PDB_2019 (bound name)
    void QueueListUpdate();
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return !listChanged && index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)]
                                                                               : DAT_145a66bb0;
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool listChanged;                         // +78
    uint8_t pad79[7];
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* DAT_1458d4980;

// A string the engine shares by pointer.  src: PC_PDB_2019 (class name)
class BSFixedString;
// The interface's menu names.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QContainerMenu();
}
// The kinds of menu messages.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kHide = 3,
};
// The queue of menu messages.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
    // The queue.  src: modding community (CommonLibF4 UIMessageQueue::GetSingleton)
    static UIMessageQueue* GetSingleton();
};
// The menu message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;
inline UIMessageQueue* UIMessageQueue::GetSingleton() { return DAT_1458d0ac8; }

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter {
public:
    // Groups the inventory-change messages sent while it lives.  src: PC_PDB_2019 (class name)
    class ScopedInventoryChangeMessageContext {
    public:
        // src: PC_PDB_2019 (bound names)
        ScopedInventoryChangeMessageContext(bool groupMessages, bool silent);
        ~ScopedInventoryChangeMessageContext();
        uint8_t pad00[1];
    };
};

// The messages of the HUD.  src: PC_PDB_2019 (namespace name)
namespace SendHUDMessage {
    // src: PC_PDB_2019 (bound name)
    void ShowHUDMessage(const char* message, const char* sound, bool throttle, bool warning);
}
// The crimes of taking items.  src: PC_PDB_2019 (namespace name)
namespace ItemSteal {
    // src: PC_PDB_2019 (bound name)
    void NotifyOfItemSteal(unsigned int count);
}

// src: PC_PDB_2019 (bound name)
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
// The message shown when a teammate cannot carry more.  src: PC_PDB_2019 (symbol name)
extern SettingT<GameSettingCollection> sTeammateOverencumbered;
// The format "%s %s".  src: reasoned
extern const char DAT_142c7cb48[];

// The modes of the container menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum ContainerMenuMode {
    kLoot = 0,
    kSteal = 1,
    kPickpocket = 2,
    kTeammate = 3,
    kPowerArmor = 4,
    kStealingPowerArmor = 8,
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and layout)
class ContainerMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    bool ClampItemAmountByWeight(const BGSInventoryItem& item, unsigned int stack, unsigned int count,
        unsigned int& clampedCount, bool fromContainer) const;

public:
    uint8_t pad08[0x198];
    InventoryUserUIInterface PlayerInv;              // +1A0
    InventoryUserUIInterface ContainerInv;           // +220
    uint8_t pad2A0[0x170];
    ContainerMenuMode eMode;                         // +410
    uint8_t pad414[0x14];
    BSPointerHandle<TESObjectREFR> hContainerRef;    // +428
    uint8_t pad42C[4];
};

// The menu that shows a container's items next to the player's.  src: PC_PDB_2019 (class name)
class ContainerMenu : public ContainerMenuBase {
public:
    // The results of moving an item.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum TRANSFER_RESULT {
        kTransferFailed = 0,
        kTransferDone = 1,
        kTransferTooHeavy = 2,
        kTransferStolen = 4,
    };
    // src: PC_PDB_2019 (bound name)
    TRANSFER_RESULT TransferItem(const InventoryUserUIInterfaceEntry& entry, unsigned int count, bool fromContainer);

protected:
    // src: PC_PDB_2019 (bound names)
    virtual void DoItemTransfer(unsigned int auiItemIndex, unsigned int auiAmount, bool abFromContainer);
    bool IsPlantedExplosiveWeapon(const BGSInventoryItem& item, unsigned int stack) const;
};

// Moves the chosen amount of one entry between the lists: clamps the amount by what the receiver can carry (one at a
// time for power armor), tells the player when a teammate can carry nothing more, and after the move closes the menu
// or refreshes both lists and reports a theft.
// src: PC_PDB_2019 0x141265810
void ContainerMenu::DoItemTransfer(unsigned int auiItemIndex, unsigned int auiAmount, bool abFromContainer)
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    const InventoryUserUIInterfaceEntry& entry =
        abFromContainer ? ContainerInv.GetEntry(auiItemIndex) : PlayerInv.GetEntry(auiItemIndex);
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(entry.hInvHandle.id);
    if (item && !IsPlantedExplosiveWeapon(*item, entry.GetFirstStack())) {
        unsigned int uiamount = auiAmount;
        ClampItemAmountByWeight(*item, entry.GetFirstStack(), auiAmount, uiamount, abFromContainer);
        if (eMode == kPowerArmor) {
            if (uiamount) {
                uiamount = 1;
            }
        }
        if (eMode == kTeammate && uiamount == 0 && auiAmount != 0) {
            NiPointer<TESObjectREFR> spcontainer;
            {
                NiPointer<TESObjectREFR> found;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hContainerRef, found);
                spcontainer = static_cast<NiPointer<TESObjectREFR>&&>(found);
            }
            char message[0x104];
            FormatTextBuffer(message, 0x104, DAT_142c7cb48, spcontainer->GetDisplayFullName(),
                sTeammateOverencumbered.uValue.str);
            SendHUDMessage::ShowHUDMessage(message, 0, true, true);
        } else {
            TRANSFER_RESULT result = TransferItem(entry, uiamount, abFromContainer);
            if (result == kTransferTooHeavy) {
                UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QContainerMenu(), kHide);
            } else if (result == kTransferStolen) {
                PlayerInv.QueueListUpdate();
                ContainerInv.QueueListUpdate();
                if (eMode == kSteal || eMode == kPickpocket || eMode == kStealingPowerArmor) {
                    ItemSteal::NotifyOfItemSteal(uiamount);
                }
            }
        }
    }
}
}   // namespace f4m_141265810

// @f4 0x141265f40
namespace f4m_141265f40 {
struct BSFixedString;
struct TESBoundObject;
struct PlayerCharacter;
struct AIProcess;
struct UIMessageQueue;
class BGSInventoryInterface;

// A packed handle into the game's pointer handle manager.  src: CommonLibF4
struct BSPointerHandle
{
    unsigned int iBits; // 0x00
};

// The reference count a handle-referenced form carries, and the call that frees it.  src: PDB 1.10.155
struct NiRefObject
{
    virtual ~NiRefObject();    // 0x00 the vtable
    virtual void DeleteThis(); // 0x08 the second virtual, called once the count reaches zero
    long uiRefCount;           // 0x08

    void DecRef()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct BSHandleRefObject : NiRefObject // src: PDB 1.10.155
{
};

// Holds one reference count of a form; the count is dropped when the pointer dies.  src: CommonLibF4
template <class T>
struct NiPointer
{
    T* m_pObject; // 0x00

    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer()
    {
        if (m_pObject != nullptr)
            m_pObject->handleRefObject.DecRef();
    }
};

struct TESForm // src: PDB 1.10.155
{
    char pad_0000[0x1a];
    unsigned char cFormType; // 0x1a
};

struct TESBoundObject : TESForm // src: PDB 1.10.155
{
};

struct TESObjectREFR : TESForm // src: PDB 1.10.155
{
    char pad_001b[5];
    BSHandleRefObject handleRefObject; // 0x20
};

struct PlayerCharacter : TESObjectREFR // src: PDB 1.10.155
{
    char pad_0030[0x2d0];
    AIProcess* pCurrentProcess; // 0x300
    char pad_0308[0x138];
    unsigned int uiMoreFlags;   // 0x440
};

struct BGSInventoryItem // src: PDB 1.10.155
{
    TESBoundObject* pObject; // 0x00
};

// The id an inventory item is looked up by.  src: PDB 1.10.155
struct InventoryInterfaceHandle
{
    unsigned int uiID; // 0x00
};

// The stack indices of one entry: four inline shorts, a heap block past that.  src: CommonLibF4
struct StackIndexAllocator
{
    uint32_t capacity : 31;          // 0x00
    uint32_t usesInternalBuffer : 1; // 0x00:31
    union
    {
        void* pExternal;             // 0x08
        unsigned short usInline[4];  // 0x08
    } Buffer;
};

struct StackIndexArray : StackIndexAllocator, BSTArrayBase // src: PDB 1.10.155
{
};

// One row of an inventory list.  src: PDB 1.10.155
struct InventoryUserUIInterfaceEntry
{
    InventoryInterfaceHandle hInvHandle; // 0x00
    StackIndexArray usStackIndexA;       // 0x08
};

// One side of the container menu: the listed entries and whether they are stale.  src: PDB 1.10.155
struct InventoryUserUIInterface
{
    struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase // the heap block, its capacity and the count
    {
    };

    EntryArray StackedEntriesA; // 0x00
    bool bEntriesInvalid;       // 0x18
    char pad_0019[0x67];
};

// What an inventory update message carries back to the interface.  src: PDB 1.10.155
struct IUIMessageData
{
    virtual ~IUIMessageData(); // 0x00
    char pad_0008[0x10];
};

struct InventoryUpdateData : IUIMessageData // src: PDB 1.10.155
{
    InventoryUpdateData();
    BSPointerHandle hInventoryRef;      // 0x18
    const TESBoundObject* pUpdateObj;   // 0x20
};

class ContainerMenu // src: PC_PDB_2019 0x141265f40
{
protected:
    virtual void ToggleItemEquipped(int aItemIndex, bool aInContainer); // vtable slot 25

public:
    char pad_0008[0x1f8];
    InventoryUserUIInterface PlayerInv;    // 0x200
    InventoryUserUIInterface ContainerInv; // 0x280
    char pad_0300[0x110];
    int eMode;                             // 0x410
    char pad_0414[0x14];
    BSPointerHandle hContainerRef;         // 0x428
};

extern PlayerCharacter* DAT_145aa4388;
extern BGSInventoryInterface* DAT_1458d4980;
extern TESObjectREFR* DAT_1459d6fd0;
extern void* DAT_1459d75c8;
extern UIMessageQueue* DAT_1458d0ac8;
extern InventoryUserUIInterfaceEntry DAT_145a66bb0;
extern unsigned int DAT_145aa4390;

bool FUN_14000ac90(const BSPointerHandle& arHandle, NiPointer<TESObjectREFR>& arOut);
const BGSInventoryItem* FUN_1401a3650(const BGSInventoryInterface* apInterface, const unsigned int& aruiHandleID);
bool FUN_140e1c750(void* apManager,
                   PlayerCharacter* apActor,
                   const InventoryInterfaceHandle& arHandle,
                   unsigned int auiStackIndex,
                   const TESBoundObject* apEquipSlot,
                   bool abPlaySound,
                   bool abIsPlayer);
void FUN_140e12c50(PlayerCharacter* apActor, bool abFirst, bool abSecond, bool abThird, bool abFourth, bool abFifth);
void FUN_140e3c9c0(AIProcess* apProcess, PlayerCharacter* apActor, bool abUpdate);
const BSFixedString& FUN_14204ab90();
void FUN_140aff8e0(UIMessageQueue* apQueue,
                   const BSFixedString& arMenuName,
                   int aeMessageType,
                   std::unique_ptr<InventoryUpdateData>& arData);

void ContainerMenu::ToggleItemEquipped(int aItemIndex, bool aInContainer)
{
    if (aItemIndex > -1)
    {
        PlayerCharacter* pPlayer = DAT_145aa4388;
        if (aInContainer)
        {
            NiPointer<TESObjectREFR> spref;
            FUN_14000ac90(this->hContainerRef, spref);
            if (spref.m_pObject == nullptr)
                return;
            pPlayer = nullptr;
            if (spref.m_pObject->cFormType == 65)
                pPlayer = (PlayerCharacter*)spref.m_pObject;
        }
        if (pPlayer != nullptr)
        {
            InventoryUserUIInterfaceEntry* pEntry;
            if (aInContainer)
            {
                if (!this->ContainerInv.bEntriesInvalid
                    && aItemIndex >= 0
                    && (unsigned int)aItemIndex < this->ContainerInv.StackedEntriesA.size)
                    pEntry = &((InventoryUserUIInterfaceEntry*)this->ContainerInv.StackedEntriesA.data)[(unsigned int)aItemIndex];
                else
                    pEntry = &DAT_145a66bb0;
            }
            else
            {
                if (!this->PlayerInv.bEntriesInvalid
                    && aItemIndex >= 0
                    && (unsigned int)aItemIndex < this->PlayerInv.StackedEntriesA.size)
                    pEntry = &((InventoryUserUIInterfaceEntry*)this->PlayerInv.StackedEntriesA.data)[(unsigned int)aItemIndex];
                else
                    pEntry = &DAT_145a66bb0;
            }

            const BGSInventoryItem* pItem = FUN_1401a3650(DAT_1458d4980, pEntry->hInvHandle.uiID);
            if (pItem != nullptr)
            {
                TESBoundObject* pObject = pItem->pObject;
                if (pObject != nullptr && pObject->cFormType != 44)
                {
                    if (this->eMode == 3)
                        pPlayer->uiMoreFlags |= 0x1000;

                    unsigned char* pBuffer;
                    if (pEntry->usStackIndexA.usesInternalBuffer)
                        pBuffer = (unsigned char*)&pEntry->usStackIndexA.Buffer;
                    else
                        pBuffer = (unsigned char*)pEntry->usStackIndexA.Buffer.pExternal;

                    FUN_140e1c750(DAT_1459d75c8,
                                  pPlayer,
                                  pEntry->hInvHandle,
                                  *(unsigned short*)pBuffer,
                                  nullptr,
                                  true,
                                  pPlayer != DAT_1459d6fd0);
                    FUN_140e12c50(pPlayer, false, false, false, true, false);
                    FUN_140e3c9c0(pPlayer->pCurrentProcess, pPlayer, true);

                    std::unique_ptr<InventoryUpdateData> pinvData(new InventoryUpdateData);
                    if (aInContainer)
                        pinvData->hInventoryRef.iBits = this->hContainerRef.iBits;
                    else
                        pinvData->hInventoryRef.iBits = DAT_145aa4390;

                    UIMessageQueue* pQueue = DAT_1458d0ac8;
                    FUN_140aff8e0(pQueue, FUN_14204ab90(), 7, pinvData);
                }
            }
        }
    }
}
}   // namespace f4m_141265f40
