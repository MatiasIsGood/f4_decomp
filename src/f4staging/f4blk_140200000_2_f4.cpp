// src/f4staging/f4blk_140200000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"

// @f4 0x1402027b0
namespace f4m_1402027b0 {
extern uint32_t DAT_1438cce04;              // the null handle value

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle_1402027b0;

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

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

bool FUN_1403f4070(TESObjectREFR* reference);
int FUN_1401fc2e0(TESObjectREFR* reference);

// Captures of the visitor passed to FUN_140227a60.
struct Visitor_1402027b0
{
    Visitor_1402027b0(ObjectRefHandle_1402027b0& h1, uint32_t& l1, ObjectRefHandle_1402027b0& h2, uint32_t& l2) : hendpoint1(h1), linkType1(l1), hendpoint2(h2), linkType2(l2) {}
    ObjectRefHandle_1402027b0& hendpoint1;
    uint32_t& linkType1;
    ObjectRefHandle_1402027b0& hendpoint2;
    uint32_t& linkType2;
};
void FUN_140227a60(ExtraDataList* list, Visitor_1402027b0& visitor);

struct Owner_1402027b0
{
    ObjectRefHandle_1402027b0 FUN_140411410();
};

struct Target_1402027b0;
void FUN_14021ee80(Target_1402027b0& target, TESObjectREFR* const& reference);

// One node of the reference set (a free-list recycled scatter table).
struct SetNode_1402027b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    SetNode_1402027b0* pNodes[7];           // 0x30
    int32_t used;                           // 0x68
};

struct NoOp_1402027b0
{
};

struct RefSet_1402027b0
{
    uint64_t unk00;
    uint32_t count;                         // 0x08
    uint32_t unk0C;
    SetNode_1402027b0* root;                // 0x10
    SetNode_1402027b0* freeList;            // 0x18

    bool FUN_14022a640(SetNode_1402027b0* node, uint32_t& found, TESObjectREFR* const& key, NoOp_1402027b0& functor);

    void Free(SetNode_1402027b0* node)
    {
        node->pNodes[0] = freeList;
        node->used = 0;
        freeList = node;
    }

    void Remove(TESObjectREFR* const& key)
    {
        SetNode_1402027b0*& rootSlot = root;
        SetNode_1402027b0* node = rootSlot;
        if (node)
        {
            uint32_t found = 0;
            NoOp_1402027b0 functor;
            bool removed = FUN_14022a640(node, found, key, functor);
            if (found && node->used == 0 && node->pNodes[0])
            {
                rootSlot = node->pNodes[0];
                Free(node);
            }
            count -= removed;
        }
    }
};

struct Context_1402027b0
{
    Context_1402027b0(Owner_1402027b0*& o, int32_t& f, Target_1402027b0& t, RefSet_1402027b0& s) : owner(o), force(f), target(t), set(s) {}
    Owner_1402027b0*& owner;                // 0x00
    int32_t& force;                         // 0x08
    Target_1402027b0& target;               // 0x10
    RefSet_1402027b0& set;                  // 0x18

    uint32_t FUN_1402027b0(ObjectRefHandle_1402027b0 ahChild, int aLinkType);
};


// The PDB names this <lambda_37f697e82a4d7a17db64f1eab3aa5d4f>::operator() (Workshop.cpp); a lambda cannot be named here.
uint32_t Context_1402027b0::FUN_1402027b0(ObjectRefHandle_1402027b0 ahChild, int aLinkType)
{
    if (aLinkType == 2)
    {
        NiPointer<TESObjectREFR> spconnector;
        RefHandleManager::GetSmartPointer(ahChild, spconnector);
        TESObjectREFR* connector = spconnector.m_pObject;
        if (connector)
        {
            if (FUN_1403f4070(connector))
            {
                uint32_t linkType1 = 0;
                ObjectRefHandle_1402027b0 hendpoint2;
                uint32_t linkType2 = 0;
                ObjectRefHandle_1402027b0 hendpoint1;
                ExtraDataList* list = spconnector.m_pObject->spExtraList.pPtr;
                Visitor_1402027b0 visitor(hendpoint1, linkType1, hendpoint2, linkType2);
                FUN_140227a60(list, visitor);
                ObjectRefHandle_1402027b0& hendpoint = hendpoint1 == owner->FUN_140411410() ? hendpoint2 : hendpoint1;
                NiPointer<TESObjectREFR> spoutputItem;
                RefHandleManager::GetSmartPointer(hendpoint, spoutputItem);
                TESObjectREFR* outputItem = spoutputItem;
                if (outputItem)
                {
                    int value = FUN_1401fc2e0(outputItem);
                    if (force || value)
                    {
                        TESObjectREFR* item = outputItem;
                        FUN_14021ee80(target, item);
                        TESObjectREFR* key = outputItem;
                        RefSet_1402027b0& tree = set;
                        SetNode_1402027b0*& rootSlot = tree.root;
                        SetNode_1402027b0* node = rootSlot;
                        if (node)
                        {
                            uint32_t found = 0;
                            NoOp_1402027b0 functor;
                            bool removed = tree.FUN_14022a640(node, found, key, functor);
                            if (found && node->used == 0 && node->pNodes[0])
                            {
                                rootSlot = node->pNodes[0];
                                node->pNodes[0] = tree.freeList;
                                node->used = 0;
                                tree.freeList = node;
                            }
                            tree.count -= removed;
                        }
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_1402027b0
