// src/f4staging/f4blk_140770000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140778630
namespace f4m_140778630 {
class HandleManager;
template<class Interface> class BSPointerHandleSmartPointer;
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    enum {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : m_uiHandle(0) {}

    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : m_uiHandle(rhs.m_uiHandle) {}
    unsigned int m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;     // 0x08
};

// The low 10 bits of the count are the references; the rest belong to the handle.
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESObjectREFR;

class DoorTeleportData {
public:
    unsigned long long uiUnknown00;         // meaning unknown
    BSPointerHandle<TESObjectREFR> linkedDoor;  // 0x08 (name is a guess)
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };
class TESForm {
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    DoorTeleportData* GetTeleport() const;
};
extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;


// One slot of the global reference handle table (names are guesses).
struct HandleEntry {
    unsigned int iBits;             // 0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;     // 0x08
};

extern HandleEntry DAT_1438cd030[];   // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.m_uiHandle;
        if (iHandle) {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || ((unsigned int)aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        } else {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

inline BSPointerHandle<TESObjectREFR> TESObjectREFR::GetHandle()
{
    if (this && !(m_uiRefCount & 0x3ff))
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
}

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRSmartPointer;

extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};
class Pathing {
public:
    TESForm* GetFormByNumericID(unsigned int id) const;
};
extern Pathing* DAT_1458cd038; // pinstanceS

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) pPtr->IncRefCount(); }
    ~BSTSmartPointer() { if (pPtr) pPtr->DecRefCount(); }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        T* old = pPtr;
        if (rhs.pPtr) rhs.pPtr->IncRefCount();
        pPtr = rhs.pPtr;
        if (old) old->DecRefCount();
        return *this;
    }
    T* pPtr;
};

class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    void IncRefCount() { _InterlockedIncrement(&m_refCount); }
    void DecRefCount() { if (!_InterlockedDecrement(&m_refCount)) delete this; }
    long m_refCount; // name inferred
};
class BSNavmeshInfo;
class BSPathingCell;
class BSTArrayHeapAllocator;
template<class T, class Allocator> class BSTArray;
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};

class PathingDoor : public BSPathingDoor {
public:
    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    PathingDoor(unsigned int id);
    virtual bool GetOtherSideDoor(BSTSmartPointer<BSPathingDoor>& aspOutMatchingDoor) const;
    unsigned int DoorID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
    BSPathingLocation ThisSideDoorLoc, OtherSideDoorLoc;
};

// src: PC_PDB_2019 0x140778630
bool PathingDoor::GetOtherSideDoor(BSTSmartPointer<BSPathingDoor>& aspOutMatchingDoor) const
{
    bool found = false;
    if (hDoor.m_uiHandle == DAT_1438cce04.m_uiHandle) {
        TESForm* form = DAT_1458cd038->GetFormByNumericID(DoorID);
        TESObjectREFR* ref = 0;
        if (form)
            ref = form->cFormType == 0x40 ? static_cast<TESObjectREFR*>(form) : 0;
        hDoor = ref->GetHandle();
    }
    TESObjectREFRSmartPointer spdoor(hDoor);
    if (spdoor) {
        DoorTeleportData* teleport = spdoor->GetTeleport();
        TESObjectREFRSmartPointer spotherDoor(teleport ? BSPointerHandle<TESObjectREFR>(teleport->linkedDoor)
                                                      : BSPointerHandle<TESObjectREFR>(DAT_1438cce04));
        if (spotherDoor) {
            BSTSmartPointer<BSPathingDoor> matchingDoor(new PathingDoor(spotherDoor->iFormID));
            aspOutMatchingDoor = matchingDoor;
            found = true;
        }
    }
    return found;
}
}   // namespace f4m_140778630

// @f4 0x1407788a0
namespace f4m_1407788a0 {
// src: PC_PDB_2019 0x1407788a0

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle == arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// The null handle (runtime-initialized).
extern ObjectRefHandle DAT_1438cce04;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t QRefCount() const { return m_uiRefCount & 0x3FF; }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apPtr);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetDisplayFullName() const; // slot 0x3a

    void* pUnknown08;
    uint32_t iFormFlags;                  // +0x10
    uint32_t iFormID;                     // +0x14
    uint16_t sInGameFormFlags;            // +0x18
    uint8_t cFormType;                    // +0x1a
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Pathing {
public:
    TESForm* GetFormByNumericID(unsigned int auiFormID) const;

};

// Pathing singleton instance (runtime-initialized).
extern Pathing* DAT_1458cd038;

int FormatTextBuffer(char* apBuffer, size_t aBufferSize, const char* apFormat, ...);

class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    uint32_t uiRefCount;
};

struct BSPathingLocation {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
};

class PathingDoor : public BSPathingDoor {
public:
    virtual void PrintDebugText(char* apDebugText, int aiMaxSize) const;

    __forceinline const ObjectRefHandle& GetDoorHandle() const; // inlined in the game

    unsigned int DoorID;                              // +0x10
    mutable ObjectRefHandle hDoor;                    // +0x14
    BSPathingLocation ThisSideDoorLoc;                // +0x18
    BSPathingLocation OtherSideDoorLoc;               // +0x48
};

template <class T>
__forceinline BSPointerHandle<T> MakeHandle(T* apPtr) {
    if (apPtr && apPtr->QRefCount() == 0) {
        return DAT_1438cce04;
    }
    return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPtr);
}

const ObjectRefHandle& PathingDoor::GetDoorHandle() const {
    if (hDoor == DAT_1438cce04) {
        TESForm* pForm = DAT_1458cd038->GetFormByNumericID(DoorID);
        TESObjectREFR* pRef = nullptr;
        if (pForm) {
            pRef = (pForm->cFormType == 0x40) ? static_cast<TESObjectREFR*>(pForm) : nullptr;
        }
        hDoor = MakeHandle(pRef);
    }
    return hDoor;
}

void PathingDoor::PrintDebugText(char* apDebugText, int aiMaxSize) const {
    ObjectRefHandle hHandle = GetDoorHandle();
    NiPointer<TESObjectREFR> spdoor;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hHandle, spdoor);
    if (spdoor) {
        unsigned int uiFormID = spdoor->iFormID;
        FormatTextBuffer(apDebugText, aiMaxSize, "%s(%08x)", spdoor->GetDisplayFullName(), uiFormID);
    } else {
        FormatTextBuffer(apDebugText, aiMaxSize, "<Unknown Door>");
    }
}
}   // namespace f4m_1407788a0
