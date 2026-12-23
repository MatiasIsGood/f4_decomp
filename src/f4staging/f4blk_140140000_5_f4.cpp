// src/f4staging/f4blk_140140000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140145990
namespace f4m_140145990 {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class NiObjectNET;
class NiUpdateData;

// The base of every Gamebryo object.  src: PC_PDB_2019 NiObject (via NiRefObject)
class NiObject {
public:
    virtual ~NiObject();

    uint32_t m_uiRefCount;
};

// An object that animates its target over time.  src: PC_PDB_2019 NiTimeController
class NiTimeController : public NiObject {
public:
    virtual ~NiTimeController();
    virtual void Update(NiUpdateData& arData);

    uint16_t m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

// Forms that open and close.  src: PC_PDB_2019 BGSOpenCloseForm
class BGSOpenCloseForm {
public:
    // src: PC_PDB_2019 0x140143720
    static bool SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abSnap);
};

// Seconds since the last frame.
extern float DAT_145aa4260;

namespace {

// Closes a reference once its timer runs out.  src: RTTI (BSAutoCloseController, in an anonymous namespace)
class BSAutoCloseController : public NiTimeController {
public:
    virtual ~BSAutoCloseController();
    virtual void Update(NiUpdateData& arData);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    float fTimeLeft;
};

}

// Counts the timer down and closes the reference when it runs out.
// src: PC_PDB_2019 0x140145990
void BSAutoCloseController::Update(NiUpdateData&)
{
    if (fTimeLeft > 0.0f) {
        fTimeLeft -= DAT_145aa4260;
        if (!(fTimeLeft >= 0.0f)) {
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
            if (spref) {
                BGSOpenCloseForm::SetOpenState(spref, false, false);
            }
        }
    }
}
}   // namespace f4m_140145990

// @f4 0x140145b20
namespace f4m_140145b20 {
// src: PC_PDB_2019 0x140145b20
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class TESFile {};

class BGSOverridePackCollection {
public:
    void LoadOverridePack(TESFile* apFile);
    unsigned __int64 base;
    unsigned __int64 f08;
    unsigned __int64 f10;
    unsigned __int64 f18;
    unsigned __int64 f20;
    unsigned __int64 f28;
    unsigned __int64 f30;
};

int FUN_1401316e0(TESFile* apFile);
bool FUN_1401317f0(TESFile* apFile, void* apOut, unsigned int aSize);

// src: PC_PDB_2019 0x140145b20
struct ScopedTag {
    ScopedTag() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x62; }
    ~ScopedTag() { DAT_146a8c9c0 = saved; }
    unsigned int saved;
};

void BGSOverridePackCollection::LoadOverridePack(TESFile* apFile)
{
    ScopedTag scope;
    if (!apFile)
        return;
    unsigned int uitempint;
    switch (FUN_1401316e0(apFile)) {
    case 0x524f434f: uitempint = 0; FUN_1401317f0(apFile, &uitempint, 4); f10 = uitempint; break;
    case 0x524f4345: uitempint = 0; FUN_1401317f0(apFile, &uitempint, 4); f20 = uitempint; break;
    case 0x4c504346: uitempint = 0; FUN_1401317f0(apFile, &uitempint, 4); f28 = uitempint; break;
    case 0x524c4352: uitempint = 0; FUN_1401317f0(apFile, &uitempint, 4); f30 = uitempint; break;
    case 0x524f5053: uitempint = 0; FUN_1401317f0(apFile, &uitempint, 4); f08 = uitempint; break;
    case 0x524f5747: uitempint = 0; FUN_1401317f0(apFile, &uitempint, 4); f18 = uitempint; break;
    }
}
}   // namespace f4m_140145b20
