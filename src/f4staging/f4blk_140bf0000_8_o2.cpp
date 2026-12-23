// src/f4staging/f4blk_140bf0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x140bf82f0
namespace f4m_140bf82f0 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" bool FUN_14021af60();
extern "C" char DAT_1458df96c;

struct RefCounted_140bf82f0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_140bf82f0()
{
    void* result = nullptr;
    FUN_14000ab60(&DAT_1458df96c, &result);
    bool flag = FUN_14021af60();
    void* ptr = result;
    bool bl;
    if (flag && ptr != nullptr) {
        bl = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x10a) == 1;
    } else {
        bl = false;
    }
    if (ptr != nullptr) {
        RefCounted_140bf82f0* rc = reinterpret_cast<RefCounted_140bf82f0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return bl;
}
}   // namespace f4m_140bf82f0

// @f4 0x140bf8390
namespace f4m_140bf8390 {
typedef unsigned char (*Callback)(__int64);
typedef unsigned char (*Callback2)(__int64, __int64);

extern volatile __int64 DAT_145a5fc90;
__int64 FUN_1401599b0(__int64);
int FUN_1403fb480(__int64, __int64);
int FUN_140400370(__int64, __int64, unsigned char);
void* FUN_1412704b0(__int64, __int64);
unsigned char FUN_141270710(__int64, __int64);

static inline void Help_1(__int64& index, __int64 ptr)
{
    do {
        ++index;
    } while (*(unsigned char*)((char*)ptr + index) != 0);
}

static __forceinline void Help_2(__int64& ptr, __int64 obj2, __int64& index)
{
    ptr = FUN_1401599b0(obj2);
    index = -1;
    Help_1(index, ptr);
}

int FUN_140bf8390(__int64 obj, __int64 obj2, int value)
{
    __int64 index;
    __int64 ptr;
    __int64 ptr2;
    __int64 value2;
    unsigned int value3;

    if (((Callback)*(__int64*)((char*)*(__int64*)obj2 + 0x170))(obj2) != 0) {
        Help_2(ptr, obj2, index);
        if (index != 0) {
            ptr2 = *(__int64*)obj;
            value2 = 0;
            if (*(__int64*)ptr2 != value2) {
                if (((Callback2)*(__int64*)((char*)*(__int64*)obj2 + 0x170))(obj2, index) != 0) {
                    auto t2 = *(__int64*)obj;
                    auto t1 = *(__int64*)(t2);
                    value2 = (unsigned int)FUN_1403fb480(t1, obj2);
                }
                if (*(unsigned char*)((char*)obj2 + 0x1a) == 8) {
                    value2 = (unsigned int)value2 + FUN_140400370(*(__int64*)*(__int64*)obj, obj2, 1);
                }
            }
            value3 = *(unsigned int*)*(__int64*)((char*)obj + 8);
            if (((unsigned char)value3 & 2) != 0) {
                if (FUN_141270710(DAT_145a5fc90, obj2) != 0) goto done;
                if ((unsigned int)value2 < (unsigned int)value) {
                    FUN_1412704b0(DAT_145a5fc90, obj2);
                }
            } else {
                if (((unsigned char)value3 & 1) == 0) goto done;
                if (FUN_141270710(DAT_145a5fc90, obj2) == 0) goto done;
                FUN_1412704b0(DAT_145a5fc90, obj2);
            }
        }
    }
done:
    return 1;
}
}   // namespace f4m_140bf8390

// @f4 0x140bf84d0
namespace f4m_140bf84d0 {
extern void* DAT_142c496c8;
extern void* DAT_142c49db8;
extern uint32_t FUN_141b10d80(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElementSize);

struct Functor_140bf84d0 {
    void* vftable;
    void* allocator;
};

struct Node_140bf84d0 {
    Node_140bf84d0* m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint16_t m_o18;
    uint16_t m_o1a;
    uint32_t m_o1c;
    void* m_o20;
};

struct Obj_140bf84d0 {
    uint8_t m_o0[0x58];
    Node_140bf84d0* m_o58;
};

struct Array_140bf84d0 {
    uint64_t m_o0;
    void** m_o8;
    uint32_t m_o10;
    uint32_t m_o14;
    uint32_t m_o18;
};

void FUN_140bf84d0(Obj_140bf84d0* pThis, Array_140bf84d0* pArray) {
    Node_140bf84d0* node = pThis->m_o58;
    while (node) {
        if (static_cast<uint32_t>(node->m_o18) + 0x1000u == 0x11C0u) {
            void* val = node->m_o20;
            if (val) {
                Functor_140bf84d0 functor;
                functor.vftable = &DAT_142c49db8;
                functor.allocator = pArray;
                uint32_t idx = FUN_141b10d80(&pArray->m_o18, &functor, pArray->m_o10, 8);
                functor.vftable = &DAT_142c496c8;
                if (idx != 0xFFFFFFFFu) {
                    void** slot = pArray->m_o8 + idx;
                    if (slot) {
                        *slot = val;
                    }
                }
            }
        }
        node = node->m_o0;
    }
}
}   // namespace f4m_140bf84d0

// @f4 0x140bf85b0
namespace f4m_140bf85b0 {
// Gamebryo reference counted object: vtable, then the count.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    uint32_t m_uiRefCount;
};

// Reference counted object whose upper count bits hold the handle data.
class BSHandleRefObject : public NiRefObject {
public:
    uint32_t GetHandleEntryIndex() const throw() { return m_uiRefCount >> 11; }
    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() throw() : m_handle(0) {}
    bool operator==(const BSUntypedPointerHandle& other) const throw() { return m_handle == other.m_handle; }

    uint32_t m_handle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HANDLE {
public:
    BSPointerHandle() throw() {}
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsSpline() const throw();
    const char* GetDisplayFullName() throw();
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = nullptr) throw() : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* object) throw()
    {
        if (m_pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            T* old = m_pObject;
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }
    T& operator*() const throw() { return *m_pObject; }

    T* m_pObject;
};

// One slot of the handle table: the handle bits (index, age, in use) and the object.
struct BSHandleEntry {
    uint32_t m_uiHandle;
    BSHandleRefObject* m_pPointer;
};

extern BSHandleEntry DAT_1438cd030[];

class HandleManager {
public:
    static BSHandleEntry* GetEntries() throw() { return DAT_1438cd030; }
};

template <class T, class MANAGER>
class BSPointerHandleManagerInterface {
public:
    enum {
        INDEX_MASK = 0x1FFFFF,
        AGE_MASK = 0x3E00000,
        IN_USE_BIT = 0x4000000
    };

    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject) throw()
    {
        const uint32_t handle = ahHandle.m_handle;
        if (handle) {
            const uint32_t index = handle & INDEX_MASK;
            const uint32_t age = handle & AGE_MASK;
            BSHandleEntry& entry = MANAGER::GetEntries()[index];
            aspObject = static_cast<T*>(entry.m_pPointer);
            const uint32_t bits = entry.m_uiHandle;
            if (!(bits & IN_USE_BIT) || (bits & AGE_MASK) != age || aspObject->GetHandleEntryIndex() != index) {
                ahHandle.m_handle = 0;
                aspObject = nullptr;
            }
        } else {
            aspObject = nullptr;
        }
        return aspObject != nullptr;
    }
};

namespace SplineUtils {
void GetEndPointsForSpline(const TESObjectREFR& arSpline, BSPointerHandle<TESObjectREFR>& ahEndPoint1,
                           uint32_t& auiLinkType1, BSPointerHandle<TESObjectREFR>& ahEndPoint2,
                           uint32_t& auiLinkType2) throw();
}

namespace Scaleform {
namespace GFx {
class Movie;

class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pdata) throw();
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
        bool PushBack(void* pdata, const Value& value) throw();
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_DisplayObject = 0x0A,
        VTC_TypeMask = 0x8F,
        VTC_ManagedBit = 0x40
    };

    Value() throw() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const throw() { return ((Type >> 6) & 1) != 0; }
    bool IsDisplayObject() const throw() { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() throw()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }
    bool SetMember(const char* name, const Value& value) throw()
    {
        return pObjectInterface->SetMember(pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) throw() { return pObjectInterface->PushBack(pData, value); }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* pData;
    void* DataAux;
};
} // namespace GFx
} // namespace Scaleform

extern "C" void FUN_1420ff480(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value, const char* className,
                              const Scaleform::GFx::Value* args, uint32_t argCount) throw();

namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apValue, const char* apString) throw();
}

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...) throw();

extern const char* DAT_1436dbb70;

namespace Workshop {
bool IsPowered(TESObjectREFR& arRef) throw();
}
namespace PowerUtils {
bool ItemInterruptsPower(TESObjectREFR& arRef) throw();
}

// The workshop menu, as far as the lambda reads it.
class WorkshopMenu {
public:
    virtual ~WorkshopMenu();

    uint64_t refCount;
    void* inputEventUser;
    bool inputEventHandlingEnabled;
    Scaleform::GFx::Value menuObj;
    Scaleform::GFx::Movie* uiMovie;
};

// Lambda that adds the item at the other end of each connector spline linked to the reference.
struct WorkshopMenuConnectedPowerVisitor {
    NiPointer<TESObjectREFR>& rpReference;
    WorkshopMenu* pMenu;
    Scaleform::GFx::Value& rList;

    int operator()(BSPointerHandle<TESObjectREFR>& ahChild, uint32_t aLinkType) const;
};

// src: reasoned name; 0x140bf85b0, the powered-state sibling of the PC_PDB_2019 0x140bf88f0 lambda in WorkshopMenu.cpp
int WorkshopMenuConnectedPowerVisitor::operator()(BSPointerHandle<TESObjectREFR>& ahChild, uint32_t aLinkType) const
{
    if (aLinkType == 1) {
        NiPointer<TESObjectREFR> spconnector;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahChild, spconnector);
        if (spconnector && spconnector->IsSpline()) {
            BSPointerHandle<TESObjectREFR> hendpoint1;
            uint32_t linkType1 = 0;
            BSPointerHandle<TESObjectREFR> hendpoint2;
            uint32_t linkType2 = 0;
            SplineUtils::GetEndPointsForSpline(*spconnector, hendpoint1, linkType1, hendpoint2, linkType2);
            BSPointerHandle<TESObjectREFR>& houtput = hendpoint1 == rpReference->GetHandle() ? hendpoint2 : hendpoint1;
            NiPointer<TESObjectREFR> spoutputItem;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(houtput, spoutputItem);
            if (spoutputItem) {
                Scaleform::GFx::Value tmp;
                char str[260] = "/0";
                Scaleform::GFx::Value obj;
                FUN_1420ff480(pMenu->uiMovie, &obj, nullptr, nullptr, 0);
                strcpy_s(str, spoutputItem->GetDisplayFullName());
                UIUtils::CreateManagedString(*pMenu->uiMovie, &tmp, str);
                obj.SetMember("text", tmp);
                BSsprintf(str, 260, "%s: %s", DAT_1436dbb70,
                          Workshop::IsPowered(*spoutputItem) && !PowerUtils::ItemInterruptsPower(*spoutputItem) ? "1" : "0");
                UIUtils::CreateManagedString(*pMenu->uiMovie, &tmp, str);
                obj.SetMember("counts", tmp);
                rList.PushBack(obj);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140bf85b0

// @f4 0x140bf88f0
namespace f4m_140bf88f0 {
// Reference counted object whose upper count bits hold the handle data.
class BSHandleRefObject : public NiRefObject {
public:
    uint32_t GetHandleEntryIndex() const throw() { return m_uiRefCount >> 11; }
    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() throw() : m_handle(0) {}
    bool operator==(const BSUntypedPointerHandle& other) const throw() { return m_handle == other.m_handle; }

    uint32_t m_handle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HANDLE {
public:
    BSPointerHandle() throw() {}
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsSpline() const throw();
    const char* GetDisplayFullName() throw();
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = nullptr) throw() : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* object) throw()
    {
        if (m_pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            T* old = m_pObject;
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }
    T& operator*() const throw() { return *m_pObject; }

    T* m_pObject;
};

// One slot of the handle table: the handle bits (index, age, in use) and the object.
struct BSHandleEntry {
    uint32_t m_uiHandle;
    BSHandleRefObject* m_pPointer;
};

extern BSHandleEntry DAT_1438cd030[];

class HandleManager {
public:
    static BSHandleEntry* GetEntries() throw() { return DAT_1438cd030; }
};

template <class T, class MANAGER>
class BSPointerHandleManagerInterface {
public:
    enum {
        INDEX_MASK = 0x1FFFFF,
        AGE_MASK = 0x3E00000,
        IN_USE_BIT = 0x4000000
    };

    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject) throw()
    {
        const uint32_t handle = ahHandle.m_handle;
        if (handle) {
            const uint32_t index = handle & INDEX_MASK;
            const uint32_t age = handle & AGE_MASK;
            BSHandleEntry& entry = MANAGER::GetEntries()[index];
            aspObject = static_cast<T*>(entry.m_pPointer);
            const uint32_t bits = entry.m_uiHandle;
            if (!(bits & IN_USE_BIT) || (bits & AGE_MASK) != age || aspObject->GetHandleEntryIndex() != index) {
                ahHandle.m_handle = 0;
                aspObject = nullptr;
            }
        } else {
            aspObject = nullptr;
        }
        return aspObject != nullptr;
    }
};

namespace SplineUtils {
void GetEndPointsForSpline(const TESObjectREFR& arSpline, BSPointerHandle<TESObjectREFR>& ahEndPoint1,
                           uint32_t& auiLinkType1, BSPointerHandle<TESObjectREFR>& ahEndPoint2,
                           uint32_t& auiLinkType2) throw();
}

namespace Scaleform {
namespace GFx {
class Movie;

class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pdata) throw();
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
        bool PushBack(void* pdata, const Value& value) throw();
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_DisplayObject = 0x0A,
        VTC_TypeMask = 0x8F,
        VTC_ManagedBit = 0x40
    };

    Value() throw() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const throw() { return ((Type >> 6) & 1) != 0; }
    bool IsDisplayObject() const throw() { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() throw()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }
    bool SetMember(const char* name, const Value& value) throw()
    {
        return pObjectInterface->SetMember(pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) throw() { return pObjectInterface->PushBack(pData, value); }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* pData;
    void* DataAux;
};
} // namespace GFx
} // namespace Scaleform

extern "C" void FUN_1420ff480(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value, const char* className,
                              const Scaleform::GFx::Value* args, uint32_t argCount) throw();

namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apValue, const char* apString) throw();
}

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...) throw();

extern const char* DAT_1436dbb88;

// The workshop menu, as far as the lambda reads it.
class WorkshopMenu {
public:
    virtual ~WorkshopMenu();

    uint64_t refCount;
    void* inputEventUser;
    bool inputEventHandlingEnabled;
    Scaleform::GFx::Value menuObj;
    Scaleform::GFx::Movie* uiMovie;
};

// Lambda that adds the item at the other end of each connector spline linked to the reference.
struct WorkshopMenuConnectedItemVisitor {
    NiPointer<TESObjectREFR>& rpReference;
    WorkshopMenu* pMenu;
    bool& rbFirst;
    float& rfCount;
    Scaleform::GFx::Value& rList;

    int operator()(BSPointerHandle<TESObjectREFR>& ahChild, uint32_t aLinkType) const;
};

// src: reasoned name; PC_PDB_2019 0x140bf88f0 names this the operator() of a lambda in WorkshopMenu.cpp
int WorkshopMenuConnectedItemVisitor::operator()(BSPointerHandle<TESObjectREFR>& ahChild, uint32_t aLinkType) const
{
    if (aLinkType == 2) {
        NiPointer<TESObjectREFR> spconnector;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahChild, spconnector);
        if (spconnector && spconnector->IsSpline()) {
            BSPointerHandle<TESObjectREFR> hendpoint1;
            uint32_t linkType1 = 0;
            BSPointerHandle<TESObjectREFR> hendpoint2;
            uint32_t linkType2 = 0;
            SplineUtils::GetEndPointsForSpline(*spconnector, hendpoint1, linkType1, hendpoint2, linkType2);
            BSPointerHandle<TESObjectREFR>& houtput = hendpoint1 == rpReference->GetHandle() ? hendpoint2 : hendpoint1;
            NiPointer<TESObjectREFR> spoutputItem;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(houtput, spoutputItem);
            if (spoutputItem) {
                Scaleform::GFx::Value tmp;
                char str[260] = "/0";
                Scaleform::GFx::Value obj;
                FUN_1420ff480(pMenu->uiMovie, &obj, nullptr, nullptr, 0);
                strcpy_s(str, spoutputItem->GetDisplayFullName());
                UIUtils::CreateManagedString(*pMenu->uiMovie, &tmp, str);
                obj.SetMember("text", tmp);
                if (rbFirst) {
                    rbFirst = false;
                    BSsprintf(str, 260, "%s: %s", DAT_1436dbb88, !(rfCount > 0.0f) ? "0" : "1");
                    UIUtils::CreateManagedString(*pMenu->uiMovie, &tmp, str);
                    obj.SetMember("counts", tmp);
                }
                rList.PushBack(obj);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140bf88f0

// @f4 0x140bf8c50
namespace f4m_140bf8c50 {
// src: PDB 1.10.155 (Scaleform::GFx::Value)
enum GFxValueType : unsigned int
{
    kUndefined = 0,
    kBoolean = 2,
    kUInt = 4,
    kDisplayObject = 10,
    kManagedBit = 0x40,
    kTypeMask = 0x8F,
};

union GFxValueData
{
    bool BValue;
    unsigned int UIValue;
    const char* pString;
    void* pData;
};

// src: PDB 1.10.155 (Scaleform::GFx::Value)
struct GFxValue
{
    void* pObjectInterface;    // 0x00
    unsigned int Type;         // 0x08
    unsigned int pad0C;        // 0x0C
    GFxValueData mValue;       // 0x10
    unsigned __int64 DataAux;  // 0x18
};

extern "C"
{
    extern const char* DAT_143732398;       // sWorkshopThousandsAbbreviation.uValue.str
    extern unsigned __int64 DAT_145a5fc90;  // FavoritesManager singleton instance
    extern const char DAT_142d1a378[];      // "text"
    extern const char DAT_142d1a3f0[];      // "taggedForSearch"
    extern const char DAT_142d29abc[];      // "/0"
    extern const char DAT_142d29ac4[];      // "counts"
    extern const char DAT_142d29ad0[];      // "<font color='#%.6X'>%s</font>"
    extern const char DAT_142d29af0[];      // "<font color='#%.6X'>%u</font>"
    extern const char DAT_142d29b10[];      // "<font color='#%.6X'>%u/%u</font>"
    extern const char DAT_142d29b38[];      // "<font color='#%.6X'>%u%s/%u</font>"

    int FUN_1400431d0(char* apBuffer, unsigned int auiSize, const char* apFormat, ...);   // BSsprintf
    const char* FUN_1401599b0(void* apForm);                                             // TESFullName::GetFullName
    bool FUN_1401f3c00();                                                                // Workshop::FreeBuild
    unsigned int FUN_1401f54f0(void* pWorkshop, void* apForm, unsigned int auiCount);     // Workshop::AdjustScrapComponentCount
    unsigned int FUN_1401fb000(bool abFree, unsigned int auiCount);                       // Workshop::AdjustComponentCount
    unsigned int FUN_1403fb480(void* pRef, void* apForm);                                 // TESObjectREFR::GetInventoryObjectCount
    unsigned int FUN_140400370(void* pRef, void* apForm, bool abIncludeScrap);            // TESObjectREFR::GetComponentItemCount
    bool FUN_140ea3ba0();                                                                // PlayerCharacter::IsGodMode
    bool FUN_141270710(void* pFavoritesManager, void* apForm);                            // FavoritesManager::IsComponentFavorite
    void FUN_1412c1230(void* pMovie, GFxValue* pValue, const char* apText);               // UIUtils::CreateManagedString
    void FUN_1420b9c80(void* pObjectInterface, void* pValue, void* pData);                // GFx::Value::ObjectInterface::ObjectRelease
    void FUN_1420c2970(void* pObjectInterface, void* pData, const GFxValue* pValue);      // GFx::Value::ObjectInterface::PushBack
    void FUN_1420d05e0(void* pObjectInterface, void* pData, const char* apName, const GFxValue* pValue, bool abIsDisplayObject);  // SetMember
    void FUN_1420ff480(void* pMovie, GFxValue* pValue, const char* apClassName, const void* apArgs, int aiArgCount);  // Movie::CreateObject
    void FUN_142936d38(void* apDest, int aiValue, unsigned int auiCount);                 // memset
}

// src: CommonLibF4 (TESForm vtable slot 0x2E)
struct TESFormVTable
{
    unsigned char reserved[0x170];
    bool (*IsBoundObject)(void* apForm);
};

// src: CommonLibF4 (ENUM_FORM_ID)
enum FormType : unsigned char
{
    kCMPO = 8,
};

struct TESObjectMISC;

// src: PDB 1.10.155
struct BGSComponent
{
    TESFormVTable* vtable;      // 0x00
    char pad08[0x12];           // 0x08
    FormType formType;          // 0x1A
    char pad1B[0x7D];           // 0x1B
    TESObjectMISC* scrapItem;   // 0x98
};

// src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned int GetInventoryObjectCount(void* apForm)
    {
        return FUN_1403fb480(this, apForm);
    }
};

// src: PDB 1.10.155
struct Workshop
{
    unsigned int AdjustScrapComponentCount(void* apForm, unsigned int auiCount)
    {
        return FUN_1401f54f0(this, apForm, auiCount);
    }
};

// src: CommonLibF4 (IMenu::uiMovie at 0x40)
struct IMenu
{
    char pad00[0x40];   // 0x00
    void* pMovie;       // 0x40
};

// One row of the workshop requirements list: the lambda holds the menu state and the row list it fills.
// src: PC_PDB_2019 0x140bf8c50
struct lambda_5eb2d4b77f96aff595f427b1c2191fe2
{
    const bool& rbScrapping;               // 0x00
    IMenu& rMenu;                          // 0x08
    TESObjectREFR*& rpInventoryRef;        // 0x10
    const bool& rbShowComponentCounts;     // 0x18
    Workshop*& rpWorkshop;                 // 0x20
    const int& riMode;                     // 0x28
    GFxValue& rArray;                      // 0x30

    // src: PC_PDB_2019 0x140bf8c50
    unsigned int operator()(BGSComponent* apComponent, unsigned int auiCount) const;
};

// src: PC_PDB_2019 0x140bf8c50
unsigned int lambda_5eb2d4b77f96aff595f427b1c2191fe2::operator()(BGSComponent* apComponent,
                                                                 unsigned int auiCount) const
{
    if (apComponent == nullptr || auiCount == 0 ||
        (rbScrapping && apComponent->formType == kCMPO && apComponent->scrapItem == nullptr))
        return 1;

    GFxValue obj;
    obj.pObjectInterface = nullptr;
    obj.Type = kUndefined;
    FUN_1420ff480(rMenu.pMovie, &obj, nullptr, nullptr, 0);

    unsigned int uiInventoryCount;
    if (FUN_140ea3ba0() || FUN_1401f3c00())
    {
        uiInventoryCount = 999;
    }
    else
    {
        uiInventoryCount = 0;
        if (rpInventoryRef)
        {
            if (apComponent->vtable->IsBoundObject(apComponent))
                uiInventoryCount = rpInventoryRef->GetInventoryObjectCount(apComponent);
            if (apComponent->formType == kCMPO)
                uiInventoryCount += FUN_140400370(rpInventoryRef, apComponent, true);
        }
    }

    if (rbShowComponentCounts)
        auiCount = FUN_1401fb000(true, auiCount);
    else if (rbScrapping)
        auiCount = rpWorkshop->AdjustScrapComponentCount(apComponent, auiCount);

    if (riMode != 3)
    {
        GFxValue str;
        GFxValue value;
        char tmp[260];

        strcpy(tmp, "/0");
        str.pObjectInterface = nullptr;
        str.Type = kUndefined;
        FUN_142936d38(&tmp[3], 0, sizeof(tmp) - 3);

        unsigned int uiNameColor;
        if (rbScrapping || uiInventoryCount >= auiCount)
            uiNameColor = 0xFFFFFF;
        else
            uiNameColor = 0x888888;
        unsigned int uiCountColor = 0xFFFFFF;

        FUN_1400431d0(tmp, sizeof(tmp), DAT_142d29ad0, uiNameColor, FUN_1401599b0(apComponent));

        FUN_1412c1230(rMenu.pMovie, &str, tmp);
        FUN_1420d05e0(obj.pObjectInterface, obj.mValue.pData, DAT_142d1a378, &str,
                      (obj.Type & kTypeMask) == kDisplayObject);

        value.mValue.BValue = FUN_141270710((void*)DAT_145a5fc90, apComponent);
        value.pObjectInterface = nullptr;
        value.Type = kBoolean;
        FUN_1420d05e0(obj.pObjectInterface, obj.mValue.pData, DAT_142d1a3f0, &value,
                      (obj.Type & kTypeMask) == kDisplayObject);
        if ((unsigned char)(value.Type >> 6) & 1)
            FUN_1420b9c80(value.pObjectInterface, &value, value.mValue.pData);

        unsigned int uiNeeded = 99999;
        if (auiCount < uiNeeded)
            uiNeeded = auiCount;
        if (uiInventoryCount > 999999)
            uiInventoryCount = 999999;

        if (rbScrapping)
        {
            FUN_1400431d0(tmp, sizeof(tmp), DAT_142d29af0, 0xFFFFFF, uiNeeded);
        }
        else if (uiInventoryCount < 10000)
        {
            if (uiInventoryCount < uiNeeded)
                uiCountColor = 0x888888;
            FUN_1400431d0(tmp, sizeof(tmp), DAT_142d29b10, uiCountColor, uiInventoryCount, uiNeeded);
        }
        else
        {
            unsigned int uiThousands = uiInventoryCount / 1000;
            if (uiInventoryCount < uiNeeded)
                uiCountColor = 0x888888;
            FUN_1400431d0(tmp, sizeof(tmp), DAT_142d29b38, uiCountColor, uiThousands,
                          DAT_143732398, uiNeeded);
        }

        FUN_1412c1230(rMenu.pMovie, &str, tmp);
        FUN_1420d05e0(obj.pObjectInterface, obj.mValue.pData, DAT_142d29ac4, &str,
                      (obj.Type & kTypeMask) == kDisplayObject);
        FUN_1420c2970(rArray.pObjectInterface, rArray.mValue.pData, &obj);

        if ((unsigned char)(str.Type >> 6) & 1)
            FUN_1420b9c80(str.pObjectInterface, &str, str.mValue.pData);
    }

    if ((unsigned char)(obj.Type >> 6) & 1)
        FUN_1420b9c80(obj.pObjectInterface, &obj, obj.mValue.pData);

    return 1;
}
}   // namespace f4m_140bf8c50
