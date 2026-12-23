// src/f4staging/f4blk_140410000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140410740
namespace f4m_140410740 {
// Walks a 3D tree and attaches (or detaches) the sound handle extra data of every addon node in it.

class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiNode;
class NiExtraData;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNodeConst_() const;
    virtual NiNode* IsNode();

    volatile long m_uiRefCount;
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
    bool RemoveExtraData(const BSFixedString& arKey);
    bool AddExtraData(NiExtraData* apExtra);

    BSFixedString m_kName;
    void* m_spControllers;
    void* m_ppkExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    char pad028[0xe0];
    uint64_t m_uFlags;        // 0x108
    uint64_t uiUserData;      // 0x110
    float fFadeAmount;        // 0x118
    char pad11c[0x4];
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;
    unsigned short m_usSize;   // 0x12
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiAVObject*> m_kChildren;   // 0x120
    float m_fMaxWeight_;                       // 0x138
    char pad13c[0x4];
};

class BSValueNode : public NiNode
{
public:
    char pad140[0x4];
    int iValue;   // 0x144
};

extern const NiRTTI DAT_145fff100;   // BSValueNode's RTTI

inline bool IsBSValueNode_(const NiAVObject* apObject)
{
    for (const NiRTTI* pRTTI = apObject->GetRTTI(); pRTTI; pRTTI = pRTTI->m_pkBaseRTTI)
    {
        if (pRTTI == &DAT_145fff100)
            return true;
    }
    return false;
}

class BGSSoundDescriptorForm;

class BGSAddonNode
{
public:
    char pad00[0xb0];
    BGSSoundDescriptorForm* pSoundDescriptor;   // 0xb0

    BGSSoundDescriptorForm* GetSound_() const { return pSoundDescriptor; }
};

class TESDataHandler
{
public:
    BGSAddonNode* GetAddonNode(unsigned int auiIndex);
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler's instance
extern BSFixedString* DAT_1458e2e88;    // the extra data's name

class NiExtraData
{
public:
    virtual ~NiExtraData();
};

class BGSAddonNodeSoundHandleExtra : public NiExtraData
{
public:
    BGSAddonNodeSoundHandleExtra(NiAVObject& arObject, const BGSSoundDescriptorForm& arSound);

    char pad08[0x18];
};

class TESObjectREFR
{
public:
    void UpdateAddonNodeSoundsRecursive(NiAVObject* apRoot, bool abDetachAll);
};

// src: PC_PDB_2019 0x140410740
void TESObjectREFR::UpdateAddonNodeSoundsRecursive(NiAVObject* apRoot, bool abDetachAll)
{
    if (!apRoot)
        return;

    bool bDetach = (apRoot->m_uFlags & 1) ? true : abDetachAll;
    if (IsBSValueNode_(apRoot))
    {
        BGSAddonNode* pAddonNode = DAT_1458cf080->GetAddonNode(static_cast<BSValueNode*>(apRoot)->iValue);
        BGSSoundDescriptorForm* pSound = pAddonNode ? pAddonNode->GetSound_() : nullptr;
        if (pSound)
        {
            NiExtraData* pExtra = apRoot->GetExtraData(*DAT_1458e2e88);
            if (bDetach)
            {
                if (pExtra)
                    apRoot->RemoveExtraData(*DAT_1458e2e88);
            }
            else if (!pExtra)
            {
                apRoot->AddExtraData(new BGSAddonNodeSoundHandleExtra(*apRoot, *pSound));
            }
        }
    }

    NiNode* pNode = apRoot->IsNode();
    if (pNode)
    {
        for (unsigned int i = 0; i < pNode->m_kChildren.m_usSize; ++i)
        {
            NiAVObject* pChild = pNode->m_kChildren.m_pBase[i];
            if (pChild)
                UpdateAddonNodeSoundsRecursive(pChild, bDetach);
        }
    }
}
}   // namespace f4m_140410740
