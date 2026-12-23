// src/f4staging/f4blk_140af0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140afc450
namespace f4m_140afc450 {
// src: PC_PDB_2019 0x140afc450 (function name, the locals spvendorContainer, spvendorActor, vendorInstance and maxCaps)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method, typedef and template argument names and the layouts
// of the stand-in types; untouched ranges are gaps named by their offset)

class TBO_InstanceData;

// src: PDB 1.10.155 (class template, member, the constructor, the destructor, the conversion, the dereference, the assignment
// of a pointer and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer& operator=(T* apObject)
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

    T* getPtr() const { return m_pObject; }

protected:
    T* m_pObject;
};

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

// src: PDB 1.10.155 (class template, the constants, member, QAge, QIndex and IsBitwiseNull; the handle manager's interface reads
// the protected members, so the debug data's labels imply its friend line)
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

protected:
    template <class T, class Manager>
    friend class BSPointerHandleManagerInterface;

    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return !iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, base, the copy constructor and the converting constructor with their parameter ahThat)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    template <class Other>
    BSPointerHandle(const BSPointerHandle<Other, Handle>& ahThat) : Handle(ahThat) {}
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

// src: PC_PDB_2019 0x140023870, 0x14000ac90 (GetSmartPointer, the parameters aHandle and spSmartPointerOut); src: PDB 1.10.155
// (class template, the typedefs ObjectType, H and EntryType)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;
    typedef typename Manager::Entry EntryType;

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x140023870, 0x14000ac90 (the Actor and TESObjectREFR instances)
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (!aHandle.IsBitwiseNull())
    {
        const unsigned int uiIndex = aHandle.QIndex();
        const unsigned int uiAge = aHandle.QAge();

        EntryType& rEntry = DAT_1438cd030[uiIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());

        // the entry must still be in use, of the handle's age, and the object must still name this entry
        if (!rEntry.IsValid(uiAge) ||
            spSmartPointerOut->QHandleEntryIndex() != uiIndex)
        {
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

    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (struct, member, DecRef)
struct BSIntrusiveRefCounted
{
public:
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

private:
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template, Release with its parameter apPtr)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && !apPtr->DecRef()) delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the typedefs PolicyType and ObjectType, member, the destructor and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    typedef RefCountPolicy<T> PolicyType;
    typedef T ObjectType;

    ~BSTSmartPointer() { PolicyType::Release(pPtr); }

    T& operator*() const { return *pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (class, base, the destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 0x14009bae0; src: PDB 1.10.155 (class, base)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    unsigned int GetExtraInvestedGold() const;
};

// src: PC_PDB_2019 0x140411410, 0x1403fa8d0 (GetHandle, GetGoldAmount); src: PDB 1.10.155 (class, the first two bases, the
// destructor, QExtra, member)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    unsigned int GetGoldAmount() const;
    ExtraDataList& QExtra() { return *spExtraList; }

protected:
    virtual ~TESObjectREFR();

    unsigned char unknown030[0xd0];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // 100
    unsigned char unknown108[0x8];
};

// src: PDB 1.10.155 (class, the first base, the destructor)
class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();
};

// src: PDB 1.10.155 (class, the first base, the destructor)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
};

// src: PC_PDB_2019 0x1402f7b50 (the constructor); src: PDB 1.10.155 (class, members)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

protected:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PC_PDB_2019 0x140560d00 (HandleEntryPoint); src: PDB 1.10.155 (class, enumeration, the enumerator for investing in a vendor)
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        INVEST_IN_VENDOR = 0x81
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// src: PDB 1.10.155 (class, the destructor; its members up to the barter menu's are one gap)
class ContainerMenuBase
{
public:
    virtual ~ContainerMenuBase();

    unsigned char unknown008[0x428];
};

// src: PC_PDB_2019 0x140afc450, 0x140afc610 (GetInvestableCaps, GetVendorContainer); src: PDB 1.10.155 (class, base, members)
class BarterMenu : public ContainerMenuBase
{
private:
    unsigned int GetInvestableCaps() const;
    BSPointerHandle<TESObjectREFR> GetVendorContainer() const;

    unsigned char unknown430[0x40];
    BSPointerHandle<TESObjectREFR> hVendorChestRef;  // 470
    BSPointerHandle<Actor> hVendorActor;             // 474
    unsigned char unknown478[0x108];
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// src: PC_PDB_2019 0x140afc450
unsigned int BarterMenu::GetInvestableCaps() const
{
    unsigned int uiInvestable = 0;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spvendorActor(hVendorActor);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spvendorContainer(GetVendorContainer());
    if (spvendorActor && spvendorContainer)
    {
        float maxCaps = 0.0f;
        BGSObjectInstance vendorInstance(spvendorActor, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::INVEST_IN_VENDOR, DAT_145aa4388, &vendorInstance, &maxCaps);

        // what the vendor already holds from the player's investments comes off the perk's total
        const float fRemaining = maxCaps - spvendorContainer->QExtra().GetExtraInvestedGold();

        // the player can invest it only with that many caps at hand
        if (fRemaining > 0.0f && DAT_145aa4388->GetGoldAmount() >= fRemaining)
            uiInvestable = static_cast<unsigned int>(fRemaining);
    }
    return uiInvestable;
}

// src: PC_PDB_2019 0x140afc610 (the local spchest)
// @f4-second-body 0x140afc610
BSPointerHandle<TESObjectREFR> BarterMenu::GetVendorContainer() const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spchest(hVendorChestRef);
    return spchest ? spchest->GetHandle() : BSPointerHandle<TESObjectREFR>(hVendorActor);
}
}   // namespace f4m_140afc450

// @f4 0x140afc610
namespace f4m_140afc610 {
// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { Handle::handle = 0; }
    // A handle to a derived type.  src: PC_PDB_2019 (class template)
    template <class Y>
    BSPointerHandle(const BSPointerHandle<Y, Handle>& other) { Handle::handle = other.handle; }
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

// The kinds of forms.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kWEAP = 0x2b,
    kACHR = 0x41,
};

// Data that an instance of an object adds (the mods on a weapon).  src: PC_PDB_2019 (class name); layout src:
// modding community (CommonLibF4: a counted object)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long refCount;   // +08
};
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedExchangeAdd(&ptr->refCount, -1) - 1 == 0) {
            delete ptr;
        }
    }
    T* ptr;
};

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x12];
    uint8_t formType;         // +1A
};

// An object with its instance data.  src: PC_PDB_2019 (class name)
class BGSObjectInstance {
public:
    // src: PC_PDB_2019 (bound name)
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);

    TESForm* object;
    BSTSmartPointer<TBO_InstanceData> instanceData;
};

// The extra data of a reference.  src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound name)
    TBO_InstanceData* GetInstanceData() const;
    unsigned int GetExtraInvestedGold() const;
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESObjectREFR : public TESForm {
public:
    BSHandleRefObject handleRef;   // +20
    uint8_t pad30[0xd0];
    ExtraDataList* extraList;      // +100
    uint8_t pad108[8];

    // src: PC_PDB_2019 (bound names)
    BSPointerHandle<TESObjectREFR> GetHandle();
    unsigned int GetGoldAmount() const;
};

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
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
    ~NiPointer()
    {
        if (ptr) {
            ptr->handleRef.DecRefCount();
        }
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

// A character.  src: PC_PDB_2019 (class name)
class Actor : public TESObjectREFR {
};
class PlayerCharacter : public Actor {
};
// The player.  src: reasoned
extern PlayerCharacter* DAT_145aa4388;

// The perk entry points.  src: PC_PDB_2019 (class name)
class BGSEntryPoint {
public:
    // The entry points.  src: PC_PDB_2019 (enum name); value src: reasoned (the Creation Kit's "Set Max Invest" style
    // entry that gives the caps a merchant takes)
    enum ENTRY_POINT {
        kModInvestment = 0x81,
    };
    // src: PC_PDB_2019 (bound name)
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* perkOwner, ...);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};
// The base of the container and barter menus.  src: PC_PDB_2019 (class name)
class ContainerMenuBase : public IMenu {
public:
    uint8_t pad08[0x428];
};
// The barter menu.  src: PC_PDB_2019 (class name and layout)
class BarterMenu : public ContainerMenuBase {
private:
    // src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> GetVendorContainer() const;

    uint8_t pad430[0x40];
    BSPointerHandle<TESObjectREFR> hVendorChestRef;   // +470
    BSPointerHandle<Actor> hVendorActor;              // +474
};

// The reference whose gold the vendor trades with: the vendor's chest, or the vendor without one.
// src: PC_PDB_2019 0x140afc610
BSPointerHandle<TESObjectREFR> BarterMenu::GetVendorContainer() const
{
    NiPointer<TESObjectREFR> spchest;
    {
        NiPointer<TESObjectREFR> found;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hVendorChestRef, found);
        spchest = static_cast<NiPointer<TESObjectREFR>&&>(found);
    }
    return spchest ? spchest->GetHandle() : BSPointerHandle<TESObjectREFR>(hVendorActor);
}
}   // namespace f4m_140afc610

// @f4 0x140afc6a0
namespace f4m_140afc6a0 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(bool value) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.boolean = value; }
    Value(int value) : pObjectInterface(nullptr), Type(VT_Int) { mValue.sint = value; }
    Value(unsigned int value) : pObjectInterface(nullptr), Type(VT_UInt) { mValue.uint = value; }

    ~Value()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.object);
            pObjectInterface = nullptr;
        }
        Type = VT_Undefined;
    }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.object, name, value, IsDisplayObject());
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.object, name, value, IsDisplayObject());
    }

    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.object, result, name, args, count, IsDisplayObject());
    }

    bool IsUndefinedOrNull() const { return (Type & VTC_TypeMask) <= VT_Null; }

private:
    enum ValueType : unsigned int {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    class ObjectInterface {
    public:
        bool GetMember(void* object, const char* name, Value* value, bool displayObject) const;
        bool SetMember(void* object, const char* name, const Value& value, bool displayObject);
        bool Invoke(void* object, Value* result, const char* name, const Value* args, uint64_t count,
                    bool displayObject);
        void ObjectRelease(Value* value, void* object);
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        bool boolean;
        int sint;
        unsigned int uint;
        void* object;
    } mValue;
    uint64_t DataAux;
};
}
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace InventoryInterface {
class Handle {
public:
    bool operator==(const Handle& other) const { return id == other.id; }
    operator unsigned int() const { return id; }

private:
    unsigned int id;
};
}

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* entry = nullptr) : entry(entry) {}
    bool operator==(const BSTArrayConstIterator& other) const { return entry == other.entry; }
    bool operator!=(const BSTArrayConstIterator& other) const { return !(*this == other); }
    const T& operator*() const { return *entry; }

    BSTArrayConstIterator& operator++()
    {
        ++entry;
        return *this;
    }

private:
    const T* entry;
};

class InventoryUserUIInterfaceEntry {
    class StackIndexArray {
    public:
        BSTArrayConstIterator<uint16_t> begin() const
        {
            const uint16_t* first;
            if (items.size == 0)
                first = nullptr;
            else
                first = GetData();
            return BSTArrayConstIterator<uint16_t>(first);
        }

        BSTArrayConstIterator<uint16_t> end() const
        {
            const uint16_t* last;
            if (items.size == 0)
                last = nullptr;
            else
                last = GetData() + items.size;
            return BSTArrayConstIterator<uint16_t>(last);
        }

    private:
        const uint16_t* GetData() const
        {
            return (capacity & 0x80000000u) != 0 ? inlineData : heapData;
        }

        unsigned int capacity;
        union {
            uint16_t inlineData[4];
            const uint16_t* heapData;
        };
        BSTArrayBase items;
    };

public:
    InventoryInterface::Handle hInvHandle;
    StackIndexArray usStackIndexA;
};

extern "C" const InventoryUserUIInterfaceEntry DAT_145a66bb0;

class InventoryUIEntryStorage {
public:
    unsigned int size() const { return items.size; }

protected:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

class InventoryUserUIInterfaceEntryArray : public InventoryUIEntryStorage {
public:
    const InventoryUserUIInterfaceEntry& operator[](int index) const
    {
        if (updating || index < 0 || static_cast<unsigned int>(index) >= size())
            return DAT_145a66bb0;
        return static_cast<const InventoryUserUIInterfaceEntry*>(allocator.data)[static_cast<unsigned int>(index)];
    }

private:
    bool updating;
};

class InventoryUserUIInterface {
public:
    unsigned char interfaceState[0x60];
    InventoryUserUIInterfaceEntryArray entries;
};

class BarterMenu {
    struct ItemBarterData {
        struct StackQuantityEntry {
            unsigned int stackID;
            int quantity;
            const StackQuantityEntry* next;
        };

        bool GetAt(const unsigned int& stackID, int& quantity) const
        {
            unsigned int hash;
            BSCRC32::GenerateCRC(hash, stackID, 0);
            const StackQuantityEntry* entry = FindEntry(hash, stackID);
            if (entry)
                quantity = entry->quantity;
            return entry != nullptr;
        }

        const StackQuantityEntry* FindEntry(unsigned int hash, const unsigned int& stackID) const
        {
            const StackQuantityEntry* result = nullptr;
            if (table) {
                const StackQuantityEntry* entry = table + (hash & (capacity - 1));
                if (entry && entry->next) {
                    do {
                        if (entry->stackID == stackID) {
                            result = entry;
                            break;
                        }
                        entry = entry->next;
                    } while (entry && entry != terminator);
                }
            }
            return result;
        }

        unsigned char barterState[0xC];
        unsigned int capacity;
        unsigned int freeEntries;
        unsigned int lastFreeEntry;
        const StackQuantityEntry* terminator;
        unsigned char allocatorState[8];
        const StackQuantityEntry* table;
    };

    void UpdateBarterPropertiesOnList(const InventoryInterface::Handle& handle, const ItemBarterData* barterData);

    unsigned char menuState[0x20];
    Scaleform::GFx::Value menuObj;
    unsigned char containerMenuState[0x160];
    InventoryUserUIInterface playerInventory;
    InventoryUserUIInterface containerInventory;
};

// src: PC_PDB_2019 0x140afc6a0
void BarterMenu::UpdateBarterPropertiesOnList(const InventoryInterface::Handle& handle,
                                            const ItemBarterData* barterData)
{
    using Scaleform::GFx::Value;
    Value containerListArray;
    Value playerListArray;
    menuObj.GetMember("containerListArray", &containerListArray);
    menuObj.GetMember("playerListArray", &playerListArray);

    const unsigned int containerSize = containerInventory.entries.size();
    for (unsigned int i = 0; i < containerSize; ++i) {
        const InventoryUserUIInterfaceEntry& entry = containerInventory.entries[i];
        if (entry.hInvHandle == handle) {
            int barterCount = 0;
            Value itemObj;
            for (unsigned int stackID : entry.usStackIndexA) {
                int quantity = 0;
                barterData->GetAt(stackID, quantity);
                if (itemObj.IsUndefinedOrNull()) {
                    Value args[] = {false, static_cast<unsigned int>(entry.hInvHandle), stackID};
                    menuObj.Invoke("GetItemObject", &itemObj, args, 3);
                }
                barterCount += quantity;
            }
            if (!itemObj.IsUndefinedOrNull())
                itemObj.SetMember("barterCount", barterCount);
        }
    }

    const unsigned int playerSize = playerInventory.entries.size();
    for (unsigned int i = 0; i < playerSize; ++i) {
        const InventoryUserUIInterfaceEntry& entry = playerInventory.entries[i];
        if (entry.hInvHandle == handle) {
            int barterCount = 0;
            Value itemObj;
            for (unsigned int stackID : entry.usStackIndexA) {
                int quantity = 0;
                barterData->GetAt(stackID, quantity);
                if (itemObj.IsUndefinedOrNull()) {
                    Value args[] = {true, static_cast<unsigned int>(entry.hInvHandle), stackID};
                    menuObj.Invoke("GetItemObject", &itemObj, args, 3);
                }
                barterCount -= quantity;
            }
            if (!itemObj.IsUndefinedOrNull())
                itemObj.SetMember("barterCount", barterCount);
        }
    }
}
}   // namespace f4m_140afc6a0

// @f4 0x140afccf0
namespace f4m_140afccf0 {
namespace Scaleform
{
namespace GFx
{
    // src: PC_PDB_2019 (class name from callee symbols; layout and inline members as in the Scaleform SDK)
    class Value
    {
    public:
        enum ValueType
        {
            VT_Undefined = 0x00,
            VT_Null = 0x01,
            VT_Boolean = 0x02,
            VT_Int = 0x03,
            VT_UInt = 0x04,
            VT_Number = 0x05,
            VT_String = 0x06,
            VT_StringW = 0x07,
            VT_Object = 0x08,
            VT_Array = 0x09,
            VT_DisplayObject = 0x0A,
            VT_Closure = 0x0B,
            VT_ConvertBoolean = 0x82,
            VTC_ManagedBit = 0x40,
            VTC_TypeMask = VT_ConvertBoolean | 0x0F
        };

        union ValueUnion
        {
            int IValue;
            unsigned int UIValue;
            double NValue;
            bool BValue;
            const char* pString;
            void* pData;
        };

        // src: PC_PDB_2019 (class name from callee symbols)
        class ObjectInterface
        {
        public:
            bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
            void ObjectRelease(Value* val, void* pobj);
        };

        Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
        Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
        ~Value()
        {
            if (IsManagedValue())
            {
                ReleaseManagedValue();
            }
        }

        ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
        bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
        bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

        bool SetMember(const char* name, const Value& val)
        {
            return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
        }

    private:
        void ReleaseManagedValue()
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }

        ObjectInterface* pObjectInterface; // 00
        ValueType Type;                    // 08
        ValueUnion mValue;                 // 10
        size_t DataAux;                    // 18
    };
}
}

// src: PC_PDB_2019 (class name from symbols)
class BarterMenu
{
    void PopulateMenuObjBarterProperties(Scaleform::GFx::Value& menuObj, bool resetCount, int barterCount);
};

// src: PC_PDB_2019 0x140afccf0
void BarterMenu::PopulateMenuObjBarterProperties(Scaleform::GFx::Value& menuObj, bool resetCount, int barterCount)
{
    if (resetCount)
    {
        menuObj.SetMember("count", Scaleform::GFx::Value(0u));
    }
    menuObj.SetMember("barterCount", Scaleform::GFx::Value(barterCount));
}
}   // namespace f4m_140afccf0

// @f4 0x140afcfd0
namespace f4m_140afcfd0 {
// Lambda in Game/Interface/Menus/BarterMenu.cpp (no PDB name): appends `value` as an unsigned Scaleform value to the
// captured array at the captured running index, then continues the visit.

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::Value, reduced)
class Value
{
public:
    enum ValueType
    {
        VT_UInt = 4,
        VTC_ManagedBit = 0x40
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
    class ObjectInterface
    {
    public:
        bool SetElement(void* pdata, unsigned idx, const Value& value);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value(unsigned v) : pObjectInterface(0), Type(VT_UInt) { mValue.UInt = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }
    bool SetElement(unsigned idx, const Value& value) { return pObjectInterface->SetElement(mValue.pData, idx, value); }

    ObjectInterface* pObjectInterface;   // 00
    unsigned Type;                       // 08
    union
    {
        unsigned UInt;
        void* pData;
    } mValue;                            // 10
};

}   // namespace GFx
}   // namespace Scaleform

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The lambda's captures: the array (by reference) and the running index.
struct AppendLambda140afcfd0
{
    BSContainer::ForEachResult FUN_140afcfd0(void* item, unsigned value) const;

    Scaleform::GFx::Value* array;   // 00
    unsigned* index;                // 08
};

BSContainer::ForEachResult AppendLambda140afcfd0::FUN_140afcfd0(void* item, unsigned value) const
{
    Scaleform::GFx::Value element(value);
    array->SetElement((*index)++, element);
    return BSContainer::kContinue;
}
}   // namespace f4m_140afcfd0
