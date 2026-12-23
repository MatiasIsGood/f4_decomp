// src/f4staging/f4blk_141dc0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dcebb0
namespace f4m_141dcebb0 {
class NiNode;
struct NiRTTI;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    void* m_spControllers;
    void* pExtra;
};

struct NiMatrix3 { float m_pEntry[3][4]; }; // Three rows of four floats.
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    bool operator!=(const NiPointer& aPointer) const { return m_pObject != aPointer.m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTNewInterface
{
};

template <class T, class TAlloc>
class NiTArray
{
public:
    virtual ~NiTArray();

    void Compact();
    // Drops trailing empty slots (name is a guess).
    void UpdateSize()
    {
        while (m_usSize > 0)
        {
            if (m_pBase[m_usSize - 1] != T(0))
                break;
            m_usSize--;
        }
    }

    T* m_pBase;                 // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // 0x120
};

namespace BSConnectPoint
{
    class Parent
    {
    public:
        NiNode* FindParent(NiNode* apRoot, const char* apSuffix, NiNode* apDefault) const;  // parameter names are guesses
    };

    struct ConnectData
    {
        NiNode* pParent;             // 0x00
        NiNode* pChild;              // 0x08
        const char* pSuffix;         // 0x10
        unsigned int uiSourceFormID; // 0x18
        bool bRec;                   // 0x1c
    };
}

class NiCollisionObject : public NiObject
{
public:
    uint64_t uiUnknown10; // meaning unknown
};

class BSPistonController : public NiCollisionObject
{
public:
    BSPistonController(NiAVObject* apUpperMountTarget, NiAVObject* apParent, const BSConnectPoint::Parent& arTargetCP);

    static bool AttachPiston(const BSConnectPoint::Parent& arTargetCP, const BSConnectPoint::ConnectData& arData);

    NiAVObject* pUpperMountTarget;                   // 0x18
    const BSConnectPoint::Parent* pUpperMountPoint;  // 0x20
    float fShaftLength;                              // 0x28
    float fPistonLength;                             // 0x2c
    bool bEnabled;                                   // 0x30
};

// src: PC_PDB_2019 0x141dcebb0
bool BSPistonController::AttachPiston(const BSConnectPoint::Parent& arTargetCP, const BSConnectPoint::ConnectData& arData)
{
    NiNode* pParent = arTargetCP.FindParent(arData.pParent, arData.pSuffix, 0);
    if (pParent)
    {
        NiNode* pChild = arData.pChild->IsNode();
        if (pChild)
        {
            pChild->m_kChildren.Compact();
            pChild->m_kChildren.UpdateSize();
            if (pChild->m_kChildren.m_usESize)
            {
                NiAVObject* pTarget = pChild->m_kChildren.m_pBase[0].m_pObject;
                if (pTarget)
                {
                    new BSPistonController(pTarget, pParent, arTargetCP);
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_141dcebb0

// @f4 0x141dced70
namespace f4m_141dced70 {
class hkCriticalSection {
public:
    hkCriticalSection(int spinCount);
    char m_data[0x28];
};

class hkArrayT {
public:
    void* m_data;
    unsigned int m_size;
    unsigned int m_capacityAndFlags;

    hkArrayT()
    {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkReferencedBase {
public:
    hkReferencedBase() { m_memSizeAndRefCount = 0xffff0001; }
    virtual ~hkReferencedBase();

    int m_memSizeAndRefCount;
    int m_pad;
};

class hclWorld : public hkReferencedBase {
public:
    struct Options {
        char m_onTheFlyNotifications;
    };

    hclWorld(Options const& options);
    virtual ~hclWorld();

    hkArrayT m_clothInstances;
    hkArrayT m_worldCollidables;
    hkArrayT m_actions;
    hkArrayT m_worldListeners;
    hkArrayT m_buffers;
    hkArrayT m_bufferInUse;
    hkCriticalSection m_buffersCriticalSection;
    char m_useLockedCache;
    char m_onTheFlyNotifications;
};

// src: PC_PDB_2019 0x141dced70
hclWorld::hclWorld(hclWorld::Options const& options)
    : m_buffersCriticalSection(1)
    , m_useLockedCache(0)
    , m_onTheFlyNotifications(options.m_onTheFlyNotifications)
{
}
}   // namespace f4m_141dced70

// @f4 0x141dcee20
namespace f4m_141dcee20 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION *);
class hkCriticalSection {
    __int64 m_section[5];
public:
    ~hkCriticalSection() { DeleteCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section)); }
};
class hclClothInstance : public hkReferencedObject {};
class hclCollidable : public hkReferencedObject {};
class hclAction : public hkReferencedObject {};
class hclWorldListener;
class hclWorld : public hkReferencedObject {
    hkArray<hclClothInstance *> m_clothInstances;
    hkArray<const hclCollidable *> m_worldCollidables;
    hkArray<const hclAction *> m_actions;
    hkArray<hclWorldListener *> m_worldListeners;
    hkArray<void *> m_buffers;
    hkArray<bool> m_bufferInUse;
    hkCriticalSection m_buffersCriticalSection;
    hkBool m_useLockedCache, m_onTheFlyNotifications;
public:
    virtual ~hclWorld();
};
// src: PC_PDB_2019 0x141dcee20
hclWorld::~hclWorld() {
    for (int i = 0; i < m_clothInstances.getSize(); ++i)
        m_clothInstances[i]->removeReference();
    for (int i = 0; i < m_worldCollidables.getSize(); ++i)
        m_worldCollidables[i]->removeReference();
    for (int i = 0; i < m_actions.getSize(); ++i)
        m_actions[i]->removeReference();
}
}   // namespace f4m_141dcee20
