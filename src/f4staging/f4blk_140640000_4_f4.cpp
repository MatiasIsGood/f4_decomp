// src/f4staging/f4blk_140640000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x140644a50
namespace f4m_140644a50 {
// src: PC_PDB_2019 0x140644a50
// Atmosphere::Init (Shared/Sky/Atmosphere.cpp)
//
// Sets up the sky object, loads the atmosphere model and attaches its first
// geometry under the sky root, then takes the fog property and hands it to the
// shader manager.

class NiNode;
class NiAVObject;

struct NiRTTI
{
    const char*  pName;       // 0x00
    const NiRTTI* pBaseRTTI;  // 0x08
};

extern const NiRTTI DAT_145c0a160;   // run-time type the model itself must have when it is not a node

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2
    virtual void Unk03();
    virtual NiNode* IsNode();                // slot 4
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
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58

    // The object itself when it is of, or derives from, the given type; else null.
    static NiObject* DynamicCast(const NiRTTI* apRTTI, NiObject* apObject)
    {
        for (const NiRTTI* pRTTI = apObject->GetRTTI(); pRTTI; pRTTI = pRTTI->pBaseRTTI)
        {
            if (pRTTI == apRTTI)
                return apObject;
        }
        return 0;
    }
};

class NiAVObject : public NiObject
{
public:
    unsigned char    pad_010[0xf8];
    unsigned __int64 uiFlags;       // 0x108
    unsigned char    pad_110[0x10];
};

class NiNode : public NiAVObject
{
public:
    unsigned int GetChildCount() const { return usChildCount; }
    NiAVObject* GetAt(unsigned int auiIndex) const { return ppChildren[auiIndex]; }

    // m_kChildren (NiTObjectArray<NiPointer<NiAVObject>>), 0x120
    void*          pChildrenVtbl;   // 0x120
    NiAVObject**   ppChildren;      // 0x128
    unsigned short usChildMax;      // 0x130
    unsigned short usChildCount;    // 0x132
};

class BSFogProperty : public NiObject
{
};

template <class T>
class NiPointer
{
public:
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;   // 0x0
};

namespace BSResource
{
    struct EntryBase
    {
        unsigned char pad_00[0x20];
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// One of the queues the model database parks released entries in.
struct ModelEntryQueue
{
    void* pHead;   // 0x00
    void* pTail;   // 0x08
    void* pLock;   // 0x10
};

void FUN_14000e6f0(ModelEntryQueue* apQueue, BSResource::EntryBase* apEntry);   // BSResource::EntryQueue<...>::Push

// The database's ring of release queues and the index of the one in use.
struct ModelEntryQueueRing
{
    enum { QUEUE_COUNT = 512 };

    // A released entry goes on the queue before the current one.
    void PushReleased(BSResource::EntryBase* apEntry)
    {
        // Q14: the un-wrapped index is given a second use (the range hint), which
        // keeps the add and the wrap as two separate steps.
        unsigned __int64 uiIndex = uiCurrentQueue + (QUEUE_COUNT - 1);   // a 64-bit index
        __assume(uiIndex < 2 * QUEUE_COUNT);
        FUN_14000e6f0(&aQueues[uiIndex % QUEUE_COUNT], apEntry);
    }

    ModelEntryQueue aQueues[QUEUE_COUNT];   // 0x0000
    unsigned int    uiCurrentQueue;         // 0x3000
};

// BSResource::EntryDB<BSModelDB::DBTraits>, as far as this function uses it.
struct ModelEntryDB
{
    unsigned char       pad_00000[0x88700];
    ModelEntryQueueRing kReleaseQueues;     // 0x88700
};

extern ModelEntryDB* DAT_1458cd0a0;   // BSResource::EntryDB<BSModelDB::DBTraits> instance pointer

// BSResource::RHandleType<Entry<NiPointer<NiNode>>, EntryDB<BSModelDB::DBTraits>>:
// a counted reference to a model database entry.
class ModelHandle
{
public:
    ModelHandle() : pEntry(0) {}

    ~ModelHandle()
    {
        BSResource::EntryBase* pOld = pEntry;
        if (pOld)
            Release(pOld);
    }

    static void Release(BSResource::EntryBase* apEntry)
    {
        ModelEntryDB* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            pDB->kReleaseQueues.PushReleased(apEntry);
    }

    BSResource::EntryBase* pEntry;   // 0x0
};

struct ModelEntry : BSResource::EntryBase
{
    NiNode* pData;   // 0x20
};

namespace BSModelDB
{
    struct ArgsType
    {
        ArgsType() : pUnknown00(0), b0(true), b1(false), b2(true), b3(true), b4(false), b5(true) {}

        void*         pUnknown00;   // 0x00
        unsigned char b0 : 1;       // 0x08
        unsigned char b1 : 1;
        unsigned char b2 : 1;
        unsigned char b3 : 1;
        unsigned char b4 : 1;
        unsigned char b5 : 1;
    };
}

int FUN_141c8df60(const char* apPath, ModelHandle& arHandle, const BSModelDB::ArgsType& arArgs);   // BSModelDB::Demand

class BSShaderManager
{
public:
    static void SetFogProperty(int aiIndex, BSFogProperty* apFogProperty);
};

class SkyObject
{
public:
    virtual ~SkyObject();
    void InitSkyObj(NiNode* apRoot);

    NiPointer<NiNode> spRoot;   // 0x08
};

class Atmosphere : public SkyObject
{
public:
    void Init(NiNode* apSkyRoot, BSFogProperty* apFog);

    NiPointer<NiAVObject>    spAtmosphere;         // 0x10 NiPointer<BSTriShape>
    NiPointer<BSFogProperty> spFog;                // 0x18
    NiPointer<NiNode>        spSkyQuadNode;        // 0x20
    NiPointer<NiAVObject>    spSkyQuad;            // 0x28 NiPointer<BSTriShape>
    bool                     bUpdateFogDistance;   // 0x30
};

void Atmosphere::Init(NiNode* apSkyRoot, BSFogProperty* apFog)
{
    InitSkyObj(apSkyRoot);

    ModelHandle handle;
    BSModelDB::ArgsType kArgs;
    if (FUN_141c8df60("Meshes\\Sky\\Atmosphere.nif", handle, kArgs) == 0)
    {
        NiAVObject* pObject = static_cast<ModelEntry*>(handle.pEntry)->pData;
        if (pObject)
        {
            // A node stands for its first child; anything else must be the geometry itself.
            if (pObject->IsNode())
            {
                NiNode* pNode = static_cast<NiNode*>(pObject);
                if (pNode->GetChildCount() > 0)
                    pObject = pNode->GetAt(0);
                else
                    pObject = 0;
            }
            else
            {
                pObject = static_cast<NiAVObject*>(NiObject::DynamicCast(&DAT_145c0a160, pObject));
            }
            if (pObject)
            {
                spAtmosphere = pObject;
                spAtmosphere.m_pObject->uiFlags |= 2;
                spRoot.m_pObject->AttachChild(spAtmosphere.m_pObject, true);
            }
        }
    }

    spFog = apFog;
    BSShaderManager::SetFogProperty(0, apFog);
}
}   // namespace f4m_140644a50
