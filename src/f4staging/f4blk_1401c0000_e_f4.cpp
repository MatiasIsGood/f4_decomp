// src/f4staging/f4blk_1401c0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401cec80
namespace f4m_1401cec80 {
class NiRTTI;
class NiTimeController;
class NiAVObject;
class NiNode;
class NiObjectNET;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    volatile long m_uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long l = _InterlockedDecrement(&m_uiRefCount);
        if (l == 0)
            DeleteThis();
        return l;
    }
    virtual void DeleteThis();
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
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
};

class NiObject : public NiRefObject {};

class NiExtraData : public NiObject
{
public:
    const char* m_kName;
};

class NiIntegerExtraData : public NiExtraData
{
public:
    unsigned int m_iValue;
};

class BSXFlags : public NiIntegerExtraData
{
public:
    // Name of this inline accessor is a guess.
    bool IsFlagSet(unsigned int auiBit) const { return ((m_iValue >> auiBit) & 1) != 0; }
    static BSXFlags* Find(NiObjectNET* apObject);
};

class NiObjectNET : public NiObject
{
public:
    NiTimeController* GetController(const NiRTTI* apType) const;
};

class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {};


class NiTimeController : public NiObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
};

// The controller found by its RTTI below (the RTTI object is the one NiControllerManager::GetRTTI returns).
class NiControllerManager : public NiTimeController
{
public:
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    NiPointer<NiObject> spUnknownC0;   // meaning unknown; handed to the visitor
};

namespace
{
struct EditorMarkerRemover
{
    NiPointer<NiObject> spUnknown;   // meaning unknown; taken from the controller manager
    NiPointer<NiNode> spRoot;

    EditorMarkerRemover(NiNode* apRoot) : spRoot(apRoot) {}
};
}

extern const NiRTTI DAT_145c0a7c8;
extern bool DAT_14378f110;

int FUN_1401d0b20(NiNode* apRoot, EditorMarkerRemover& arVisitor);

// src: PC_PDB_2019 0x1401cec80
bool RemoveEditorMarkers(NiNode* apNode)
{
    bool bRemoved = false;
    BSXFlags* pFlags = BSXFlags::Find(apNode);
    if (pFlags && pFlags->IsFlagSet(5))   // bit 5 (0x20): editor marker
    {
        EditorMarkerRemover removeVisitor(apNode);
        NiControllerManager* pManager =
            static_cast<NiControllerManager*>(apNode->GetController(&DAT_145c0a7c8));
        if (pManager)
            removeVisitor.spUnknown = pManager->spUnknownC0.m_pObject;
        FUN_1401d0b20(removeVisitor.spRoot, removeVisitor);
        if (!DAT_14378f110)
            pFlags->m_iValue &= ~0x20u;
        bRemoved = true;
    }
    return bRemoved;
}
}   // namespace f4m_1401cec80
