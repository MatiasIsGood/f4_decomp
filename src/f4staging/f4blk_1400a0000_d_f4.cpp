// src/f4staging/f4blk_1400a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1400ad7a0
namespace f4m_1400ad7a0 {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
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
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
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

class BGSKeyword;

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// Visits the references linked to a reference.  src: PC_PDB_2019 TESObjectREFRDef::ILinkedReferenceFunctor
namespace TESObjectREFRDef {
class ILinkedReferenceFunctor {
public:
    virtual ~ILinkedReferenceFunctor();
    virtual void operator()(BGSKeyword* apKeyword, TESObjectREFR* apRef) = 0;
};
}

// The linked children of a reference.  src: PC_PDB_2019 ExtraLinkedRefChildren
class ExtraLinkedRefChildren {
public:
    // src: PC_PDB_2019 ExtraLinkedRefChildren::LinkedRefChild
    struct LinkedRefChild {
        BGSKeyword* pKeyword;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hREFR;
    };
};

namespace {

// Hands each linked child to a linked-reference functor.  src: PC_PDB_2019 (ForEachLinkedRefChildFunctor)
class ForEachLinkedRefChildFunctor {
public:
    BSContainer::ForEachResult operator()(const ExtraLinkedRefChildren::LinkedRefChild& arLink);

    TESObjectREFRDef::ILinkedReferenceFunctor& rFunctor;
};

// src: PC_PDB_2019 0x1400ad7a0
BSContainer::ForEachResult ForEachLinkedRefChildFunctor::operator()(const ExtraLinkedRefChildren::LinkedRefChild& arLink)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arLink.hREFR, spref);
    rFunctor(arLink.pKeyword, spref);
    return BSContainer::FOR_EACH_CONTINUE;
}

}
}   // namespace f4m_1400ad7a0
