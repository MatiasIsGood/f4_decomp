// src/f4staging/f4blk_1400e0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x1400e0020
namespace f4m_1400e0020 {
class HandleManager;
class TESObjectCELL;

// src: PC_PDB_2019 (BSFixedStringCS)
class BSFixedStringCS
{
public:
    const char* pString;
};

// src: PC_PDB_2019 (BGSLocalizedString; 8 bytes)
class BGSLocalizedString
{
public:
    BGSLocalizedString(const char* apString);   // src: PC_PDB_2019 0x1401b2d50
    ~BGSLocalizedString();

    BSFixedStringCS StringData;     // 00
};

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
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its further bases and members are not needed here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const BGSLocalizedString& GetMapNameForLocation() const;   // src: PC_PDB_2019 0x1403f6b80
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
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

// src: PC_PDB_2019 (DoorTeleportData; 0x28 bytes)
class DoorTeleportData
{
public:
    const BGSLocalizedString& GetTeleportCellMapName() const;

    // src: reasoned name (the handle of the door on the other side, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetLinkedDoorHandle() const { return hLinkedDoor; }

    TESObjectCELL* pTransitionCell;                 // 00
    BSPointerHandle<TESObjectREFR> hLinkedDoor;     // 08
    NiPoint3 position;                              // 0c
    NiPoint3 rotation;                              // 18
    unsigned char cFlags;                           // 24
};

// The empty name handed out when the door cannot be found, the guard of its one-time construction and the
// function that destroys it at exit.
extern BGSLocalizedString DAT_1458d0690;
extern unsigned int DAT_1458d0698;
void __cdecl DAT_142b543e0();

// src: PC_PDB_2019 0x1400e0020
const BGSLocalizedString& DoorTeleportData::GetTeleportCellMapName() const
{
    // Q14: the looked-up pointer is copied into a second holder that owns the release, and the handle is copied
    // first by the by-value getter; a holder that looks the handle up itself, or the member handed straight in,
    // compiles to different code (the pointer goes through another register, or the handle is not copied).
    BSScopedHandleRef<TESObjectREFR> spdoor(LookupRefByHandle(GetLinkedDoorHandle()));
    // The name of the location the linked door stands in.
    if (spdoor)
        return spdoor->GetMapNameForLocation();
    // Q14: the function-local static is written out as its guard bit, construction and exit registration; a plain
    // 'static BGSLocalizedString empty("");' compiles to the same code, but its guard and exit function get names
    // of their own instead of the game's.
    if (!(DAT_1458d0698 & 1)) {
        DAT_1458d0698 |= 1;
        ::new (&DAT_1458d0690) BGSLocalizedString("");
        atexit(DAT_142b543e0);
    }
    return DAT_1458d0690;
}
}   // namespace f4m_1400e0020
