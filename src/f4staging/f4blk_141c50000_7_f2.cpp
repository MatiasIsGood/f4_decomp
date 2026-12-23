// src/f4staging/f4blk_141c50000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141c57850
#pragma push_macro("NI_INFINITY")
namespace f4m_141c57850 {
#define NI_INFINITY 3.402823466e+38F

// src: modding community (member-wise copy, as Gamebryo's NiPoint3)
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

extern NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO

// src: modding community
struct NiBound {
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual NiAVObject* IsNode();  // slot 6

    char pad08[0x28 - 0x08];
    NiAVObject* m_pkParent;      // 0x28
    char pad30[0x108 - 0x30];
    unsigned __int64 m_uFlags;   // 0x108
    char pad110[0x120 - 0x110];
    NiBound m_kWorldBound;       // 0x120
};

class NiPSysData {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void ResolveAddedParticles();  // slot 45

    char pad08[0x14 - 0x08];
    unsigned short m_usActiveVertices;  // 0x14
    char pad16[0x38 - 0x16];
    void* m_pkVertex;   // 0x38
    void* m_pkColor;    // 0x40
};

class NiPSysModifier {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual bool Update(float fTime, NiPSysData* pkData, void* pkVertex, void* pkUnused, void* pkColor);  // slot 40

    char pad08[0x28 - 0x08];
    bool m_bActive;  // 0x28
};

template <class T>
struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
struct NiTPointerList {
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    char m_kAllocator;  // empty allocator
    unsigned int m_uiCount;
};

class NiParticles : public NiAVObject {
public:
    static void RecordParticleUpdate(unsigned int uiNumParticles);
};

// src: PC_PDB_2019 0x141c57850
class NiParticleSystem : public NiParticles {
public:
    virtual void Do_UpdateSystem(float fTime);

    char pad130[0x160 - 0x130];
    NiPSysData* m_spModelData;                       // 0x160
    char pad168[0x170 - 0x168];
    NiTPointerList<NiPSysModifier*> m_kModifierList;  // 0x170
    float fLODEmitScale;                              // 0x188
    float fLODLastEmitScale;
    float fLODSizeScale;
    float fEmitScale;
    float m_fLastTime;                                // 0x198
    bool m_bResetSystem;                              // 0x19c
    bool m_bDynamicBounds;
    bool m_bWorldSpace;

protected:
    void PerformSystemReset();
};

// src: PC_PDB_2019 0x141c57850
void NiParticleSystem::Do_UpdateSystem(float fTime)
{
    NiPSysData* pkData = m_spModelData;
    bool bWasEmpty = false;
    if (m_kWorldBound.m_iRadiusAsInt == 0) {
        bWasEmpty = true;
    }
    pkData->ResolveAddedParticles();

    if (m_bResetSystem || fTime < m_fLastTime) {
        PerformSystemReset();
        m_bResetSystem = false;
    }

    if (m_fLastTime == -NI_INFINITY) {
        m_fLastTime = fTime;
    }

    NiTListItem<NiPSysModifier*>* pkPos = m_kModifierList.m_pkHead;
    bool bContinue = true;
    m_kWorldBound.m_kCenter = DAT_145c08da0;
    m_kWorldBound.m_iRadiusAsInt = 0;

    void* pkVertex = pkData->m_pkVertex;
    void* pkColor = pkData->m_pkColor;
    while (pkPos && bContinue) {
        NiPSysModifier* const& pkModifier = pkPos->m_element;
        pkPos = pkPos->m_pkNext;
        bContinue = pkModifier->m_bActive ? pkModifier->Update(fTime, pkData, pkVertex, 0, pkColor) : true;
    }

    int iRadius = m_kWorldBound.m_iRadiusAsInt;
    m_fLastTime = fTime;

    if ((bWasEmpty && iRadius != 0) || (!bWasEmpty && iRadius == 0)) {
        for (NiAVObject* pkParent = m_pkParent; pkParent; pkParent = pkParent->m_pkParent) {
            if (pkParent->IsNode()) {
                pkParent->m_uFlags |= 0x42000000;
                break;
            }
        }
    }

    NiParticles::RecordParticleUpdate(pkData->m_usActiveVertices);
}
}   // namespace f4m_141c57850
#pragma pop_macro("NI_INFINITY")

// @f4 0x141c57fa0
namespace f4m_141c57fa0 {
class NiNode;
struct NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};
extern const NiRTTI DAT_145c0bd50; // NiParticleSystem
extern const NiRTTI DAT_145c0bef8; // NiPSysModifierCtlr
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;


template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    bool IsKindOf(const NiRTTI* pkType) const
    {
        for (const NiRTTI* pkRTTI = GetRTTI(); pkRTTI; pkRTTI = pkRTTI->m_pkBaseRTTI)
            if (pkRTTI == pkType)
                return true;
        return false;
    }
};

class NiObjectNET;

class NiTimeController : public NiObject
{
public:
    uint16_t m_usFlags;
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

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};

struct NiMatrix3 { float m_pEntry[3][4]; };  // three four-float rows
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};


class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};


class NiParticleSystem
{
protected:
    static void FindMinBeginKeyTimeRecursive(NiAVObject* pkObject, float& fMinTime);
};

// src: PC_PDB_2019 0x141c57fa0
void NiParticleSystem::FindMinBeginKeyTimeRecursive(NiAVObject* pkObject, float& fMinTime)
{
    if (!pkObject)
        return;

    if (pkObject->IsKindOf(&DAT_145c0bd50))
    {
        for (NiTimeController* pkCtlr = pkObject->m_spControllers.m_pObject; pkCtlr;
             pkCtlr = pkCtlr->m_spNext.m_pObject)
        {
            if (pkCtlr->IsKindOf(&DAT_145c0bef8) && pkCtlr->m_fLoKeyTime < fMinTime)
                fMinTime = pkCtlr->m_fLoKeyTime;
        }
    }
    else if (pkObject->IsNode())
    {
        NiNode* pkNode = static_cast<NiNode*>(pkObject);
        for (unsigned int i = 0; i < pkNode->m_kChildren.m_usSize; ++i)
        {
            NiAVObject* pkChild = pkNode->m_kChildren.m_pBase[i].m_pObject;
            if (pkChild)
                FindMinBeginKeyTimeRecursive(pkChild, fMinTime);
        }
    }
}
}   // namespace f4m_141c57fa0
