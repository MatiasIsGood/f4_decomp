// src/f4staging/f4blk_140770000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140777940
namespace f4m_140777940 {
// src: PC_PDB_2019 0x140777940 (PathingDoor::PathingDoor, Shared/Pathfinding/Pathing/PathingDoor.cpp)

class BSPathingLocation
{
public:
    BSPathingLocation();

    void SetDoorLocation() { uFlags |= 2; }

    char data[0x2a];
    uint8_t uFlags;  // 2a
    char tail[0x5];
};

class __declspec(novtable) BSPathingDoor
{
public:
    BSPathingDoor() : uiRefCount(0) {}
    virtual ~BSPathingDoor();

    uint32_t uiRefCount;  // 08
};

struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

class PathingDoor : public BSPathingDoor
{
public:
    PathingDoor();
    virtual ~PathingDoor();

    uint32_t DoorID;                     // 10
    ObjectRefHandle hDoor;               // 14
    BSPathingLocation ThisSideDoorLoc;   // 18
    BSPathingLocation OtherSideDoorLoc;  // 48
};

PathingDoor::PathingDoor() : DoorID(0)
{
    ThisSideDoorLoc.SetDoorLocation();
    OtherSideDoorLoc.SetDoorLocation();
}
}   // namespace f4m_140777940

// @f4 0x1407779e0
namespace f4m_1407779e0 {
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

private:
    long refCount;
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};

class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
private:
    Handle handle;
};

class BSNavmeshInfo;
class BSPathingCell;

template <class T>
class BSTArray;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
private:
    T* pPtr;
};

class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    void SetDoorLocation() { flags |= 2; }

private:
    NiPoint3 location;
    const BSNavmeshInfo* navmeshInfo;
    const BSTArray<const BSNavmeshInfo*>* navmeshInfos;
    BSTSmartPointer<BSPathingCell> cell;
    uint16_t triangleIndex;
    uint8_t flags;
    uint8_t userData;
};

class PathingDoor : public BSPathingDoor {
public:
    PathingDoor(uint32_t doorID);
    virtual ~PathingDoor();

private:
    uint32_t DoorID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
    BSPathingLocation ThisSideDoorLoc;
    BSPathingLocation OtherSideDoorLoc;
};

// src: PC_PDB_2019 0x1407779e0
PathingDoor::PathingDoor(uint32_t doorID) : DoorID(doorID)
{
    ThisSideDoorLoc.SetDoorLocation();
    OtherSideDoorLoc.SetDoorLocation();
}
}   // namespace f4m_1407779e0

// @f4 0x140777b30
namespace f4m_140777b30 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04; // the null reference handle

inline TESObjectREFR* AsReference(TESForm* apForm)
{
    if (!apForm)
        return 0;
    return apForm->cFormType == 0x40 ? static_cast<TESObjectREFR*>(apForm) : 0;
}

// The handle of a reference: none for a reference nothing holds any more.
inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->m_uiRefCount & 0x3FF) == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class Pathing
{
public:
    TESForm* GetFormByNumericID(unsigned int auiID) const;
};

extern Pathing* DAT_1458cd038; // the pathing singleton

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        OPEN_STATE_NONE = 0,
        OPEN_STATE_OPEN = 1,
        OPEN_STATE_OPENING = 2,
        OPEN_STATE_CLOSED = 3,
        OPEN_STATE_CLOSING = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

class PathingDoor
{
public:
    virtual ~PathingDoor();
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;

    // The door's handle, made from its form id the first time it is needed.
    BSPointerHandle<TESObjectREFR> QDoorHandle() const
    {
        if (hDoor == DAT_1438cce04)
            hDoor = GetHandle(AsReference(DAT_1458cd038->GetFormByNumericID(uiFormID)));
        return hDoor;
    }

    void* unk08;
    unsigned int uiFormID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
};

// src: PC_PDB_2019 0x140777b30
bool PathingDoor::IsOpen() const
{
    bool bResult = true;
    NiPointer<TESObjectREFR> spDoor = GetReference(QDoorHandle());
    if (spDoor)
        bResult = BGSOpenCloseForm::GetOpenState(spDoor) == BGSOpenCloseForm::OPEN_STATE_OPEN;
    return bResult;
}
}   // namespace f4m_140777b30

// @f4 0x140777c10
namespace f4m_140777c10 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04; // the null reference handle

inline TESObjectREFR* AsReference(TESForm* apForm)
{
    if (!apForm)
        return 0;
    return apForm->cFormType == 0x40 ? static_cast<TESObjectREFR*>(apForm) : 0;
}

// The handle of a reference: none for a reference nothing holds any more.
inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->m_uiRefCount & 0x3FF) == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class Pathing
{
public:
    TESForm* GetFormByNumericID(unsigned int auiID) const;
};

extern Pathing* DAT_1458cd038; // the pathing singleton

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        OPEN_STATE_NONE = 0,
        OPEN_STATE_OPEN = 1,
        OPEN_STATE_OPENING = 2,
        OPEN_STATE_CLOSED = 3,
        OPEN_STATE_CLOSING = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

class PathingDoor
{
public:
    virtual ~PathingDoor();
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;

    // The door's handle, made from its form id the first time it is needed.
    BSPointerHandle<TESObjectREFR> QDoorHandle() const
    {
        if (hDoor == DAT_1438cce04)
            hDoor = GetHandle(AsReference(DAT_1458cd038->GetFormByNumericID(uiFormID)));
        return hDoor;
    }

    void* unk08;
    unsigned int uiFormID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
};

// src: PC_PDB_2019 0x140777c10
bool PathingDoor::IsClosed() const
{
    bool bResult = true;
    NiPointer<TESObjectREFR> spDoor = GetReference(QDoorHandle());
    if (spDoor)
        bResult = BGSOpenCloseForm::GetOpenState(spDoor) == BGSOpenCloseForm::OPEN_STATE_CLOSED;
    return bResult;
}
}   // namespace f4m_140777c10

// @f4 0x140777cf0
namespace f4m_140777cf0 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04; // the null reference handle

inline TESObjectREFR* AsReference(TESForm* apForm)
{
    if (!apForm)
        return 0;
    return apForm->cFormType == 0x40 ? static_cast<TESObjectREFR*>(apForm) : 0;
}

// The handle of a reference: none for a reference nothing holds any more.
inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->m_uiRefCount & 0x3FF) == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class Pathing
{
public:
    TESForm* GetFormByNumericID(unsigned int auiID) const;
};

extern Pathing* DAT_1458cd038; // the pathing singleton

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        OPEN_STATE_NONE = 0,
        OPEN_STATE_OPEN = 1,
        OPEN_STATE_OPENING = 2,
        OPEN_STATE_CLOSED = 3,
        OPEN_STATE_CLOSING = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

class PathingDoor
{
public:
    virtual ~PathingDoor();
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;

    // The door's handle, made from its form id the first time it is needed.
    BSPointerHandle<TESObjectREFR> QDoorHandle() const
    {
        if (hDoor == DAT_1438cce04)
            hDoor = GetHandle(AsReference(DAT_1458cd038->GetFormByNumericID(uiFormID)));
        return hDoor;
    }

    void* unk08;
    unsigned int uiFormID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
};

// src: PC_PDB_2019 0x140777cf0
bool PathingDoor::IsOpening() const
{
    bool bResult = true;
    NiPointer<TESObjectREFR> spDoor = GetReference(QDoorHandle());
    if (spDoor)
        bResult = BGSOpenCloseForm::GetOpenState(spDoor) == BGSOpenCloseForm::OPEN_STATE_OPENING;
    return bResult;
}
}   // namespace f4m_140777cf0

// @f4 0x140777dd0
namespace f4m_140777dd0 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04; // the null reference handle

inline TESObjectREFR* AsReference(TESForm* apForm)
{
    if (!apForm)
        return 0;
    return apForm->cFormType == 0x40 ? static_cast<TESObjectREFR*>(apForm) : 0;
}

// The handle of a reference: none for a reference nothing holds any more.
inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->m_uiRefCount & 0x3FF) == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class Pathing
{
public:
    TESForm* GetFormByNumericID(unsigned int auiID) const;
};

extern Pathing* DAT_1458cd038; // the pathing singleton

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        OPEN_STATE_NONE = 0,
        OPEN_STATE_OPEN = 1,
        OPEN_STATE_OPENING = 2,
        OPEN_STATE_CLOSED = 3,
        OPEN_STATE_CLOSING = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

class PathingDoor
{
public:
    virtual ~PathingDoor();
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;

    // The door's handle, made from its form id the first time it is needed.
    BSPointerHandle<TESObjectREFR> QDoorHandle() const
    {
        if (hDoor == DAT_1438cce04)
            hDoor = GetHandle(AsReference(DAT_1458cd038->GetFormByNumericID(uiFormID)));
        return hDoor;
    }

    void* unk08;
    unsigned int uiFormID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
};

// src: PC_PDB_2019 0x140777dd0
bool PathingDoor::IsClosing() const
{
    bool bResult = true;
    NiPointer<TESObjectREFR> spDoor = GetReference(QDoorHandle());
    if (spDoor)
        bResult = BGSOpenCloseForm::GetOpenState(spDoor) == BGSOpenCloseForm::OPEN_STATE_CLOSING;
    return bResult;
}
}   // namespace f4m_140777dd0

// @f4 0x140777eb0
namespace f4m_140777eb0 {
class HandleManager;
class TESObjectCELL;
class TESWorldSpace;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: a written-out copy constructor; with the implicit one the made handle is not passed through a stack
    // temporary and the null-handle path is laid out differently.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (the number of references, held in the low 10 bits of the count)
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESObjectREFR;

// src: PC_PDB_2019 0x14047fc40 (TESObjectREFR::GetLinkedDoorTeleportRotation)
const NiPoint3& FUN_14047fc40(TESObjectREFR* apRef);

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldSpace() const;                       // src: PC_PDB_2019 0x14040f290

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell)
    TESObjectCELL* parentCell;              // b8
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000a8a0
    static BSPointerHandle<T> CreateHandle(T* apObject);
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null handle)
extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

// src: reasoned name (the handle of a reference; a reference nobody holds yet gets the null handle)
inline BSPointerHandle<TESObjectREFR> GetRefHandle(TESObjectREFR* apRef)
{
    if (apRef && apRef->QRefCount() == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSPathingLocation, 0x30 bytes)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019 0x1424891c0
    ~BSPathingLocation();
    // src: PC_PDB_2019 0x1424891f0
    BSPathingLocation& operator=(const BSPathingLocation& akOther);

    NiPoint3 Location;              // 00
    const void* pNavMesh;           // 10
    const void* pNavMeshes;         // 18
    void* spCell;                   // 20
    unsigned short usTriangle;      // 28
    unsigned char uiFlags;          // 2a
    unsigned char uiClientData;     // 2b
};

// src: PC_PDB_2019 (Pathing)
class Pathing
{
public:
    // src: PC_PDB_2019 0x14076c940
    TESForm* GetFormByNumericID(unsigned int auiID) const;
    // src: PC_PDB_2019 0x140768860
    BSPathingLocation MakePathingLocation(const NiPoint3& akPoint, TESObjectCELL* apCell, TESWorldSpace* apWorld);
};

// src: PC_PDB_2019 (Pathing::pinstanceS)
extern Pathing* DAT_1458cd038;

// src: PC_PDB_2019 (BSPathingDoor; 0x10 bytes)
// src: reasoned layout (a virtual table, then a reference count)
class BSPathingDoor
{
public:
    virtual ~BSPathingDoor();

    uint32_t uiRefCount;            // 08
};

// src: PC_PDB_2019 (PathingDoor, 0x78 bytes; GetThisSideDoorLoc is virtual function slot 10)
class PathingDoor : public BSPathingDoor
{
public:
    virtual bool GetThisSideDoorLoc(BSPathingLocation& arRetLocation) const;

    unsigned int DoorID;                                    // 10
    // The handle and the location are filled in on first use, also from const callers.
    mutable BSPointerHandle<TESObjectREFR> hDoor;           // 14
    mutable BSPathingLocation ThisSideDoorLoc;              // 18
    BSPathingLocation OtherSideDoorLoc;                     // 48
};

// src: PC_PDB_2019 0x140777eb0
bool PathingDoor::GetThisSideDoorLoc(BSPathingLocation& arRetLocation) const
{
    // Flag 2 marks a location that still has to be worked out from the door reference.
    // Q14: written as a '<= 0' comparison; '!(uiFlags & 2)' or '== 0' compiles to a shift, not and mask instead of
    // the test and setbe.
    bool bResult = (ThisSideDoorLoc.uiFlags & 2) <= 0;
    if (!bResult)
    {
        // No handle yet: find the door reference by its pathing form id and make one.
        if (hDoor.m_handle.m_handle == DAT_1438cce04.m_handle.m_handle)
        {
            TESForm* pForm = DAT_1458cd038->GetFormByNumericID(DoorID);
            TESObjectREFR* pDoor = 0;
            // Q14: the reference type test is a conditional inside the null test; one combined 'if' merges the two
            // tests and drops the second null test before the handle is made.
            if (pForm)
                pDoor = pForm->cFormType == 0x40 ? static_cast<TESObjectREFR*>(pForm) : 0;
            hDoor = GetRefHandle(pDoor);
        }
        // Look the door up by a copy of its handle.
        // Q14: the handle is copied into a local first; looked up through the member directly, the copy is made
        // in another place and the stack slots differ.
        BSPointerHandle<TESObjectREFR> hCopy = hDoor;
        // Q14: the lookup goes through LookupRefByHandle and a second holder that owns the reference; one owning
        // holder handed straight to GetSmartPointer keeps the pointer in other registers and stack slots.
        BSScopedHandleRef<TESObjectREFR> spdoor(LookupRefByHandle(hCopy));
        if (spdoor)
        {
            // Build the pathing location of the door's teleport point in its cell and worldspace.
            // Q14: the pathing instance and the cell are read into locals before the worldspace call; passed
            // inline they are read after the calls and fewer registers are saved.
            Pathing* pPathing = DAT_1458cd038;
            TESObjectCELL* pCell = spdoor->parentCell;
            TESWorldSpace* pWorld = spdoor->GetWorldSpace();
            ThisSideDoorLoc = pPathing->MakePathingLocation(FUN_14047fc40(spdoor), pCell, pWorld);
            bResult = true;
        }
    }
    arRetLocation = ThisSideDoorLoc;
    return bResult;
}
}   // namespace f4m_140777eb0
