// src/f4staging/f4blk_140820000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x14082e300
namespace f4m_14082e300 {
// BSFixedString.h declares no members yet; this copy adds the constructor and destructor the function calls.
class BSFixedString
{
public:
    BSFixedString(const char* pString);   // src: PC_PDB_2019 0x141b41d40
    ~BSFixedString();                     // src: PC_PDB_2019 0x141b41e60

    void* pData;   // 0x0
};

int BSsprintf(char* pBuffer, size_t uiSize, const char* pFormat, ...);   // src: PC_PDB_2019 0x1400431d0

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
public:
    void FUN_141b97820(const BSFixedString& kName);   // NiObjectNET::SetName (PC_PDB_2019); not bound in the shared map yet
};

class NiAVObject : public NiObjectNET
{
};

class NiNode : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject) {}

    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& ptr) { return *this = ptr.m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType() : uiLODFadeMult(0), uiTexLoadLevel(0), bSpecialSubIndex(1), bLoadTextures(0), bPostProcess(1), bCreateFadeNode(1), bBuildCollision(0), bFaceGenModel(1) {}

            unsigned int uiLODFadeMult;    // 0x0
            unsigned int uiTexLoadLevel;   // 0x4
            unsigned char bSpecialSubIndex : 1;   // 0x8
            unsigned char bLoadTextures : 1;
            unsigned char bPostProcess : 1;
            unsigned char bCreateFadeNode : 1;
            unsigned char bBuildCollision : 1;
            unsigned char bFaceGenModel : 1;
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        RC_OK = 0
    };

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T_Data, class T_CArgs>
    class Entry
    {
    public:
        char pad00[0x20];
        T_Data data;   // 0x20
    };

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        T_Entry* operator->() const { return pEntry; }

        T_Entry* pEntry;   // 0x0
    };
}

namespace BSModelDB
{
    typedef BSResource::EntryDB<DBTraits> DB;
    typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<DBTraits, DB>::CArgs>, DB> HandleType;

    BSResource::ErrorCode Demand(const char* pFilename, HandleType& rHandle, const DBTraits::ArgsType& rArgs);   // src: PC_PDB_2019 0x141c8df60
}

extern const char* DAT_14374c5e0;
extern void* DAT_145a589e0;

namespace
{
    // Q14: a base at +0x0 that publishes the instance, so the store to DAT_145a589e0 precedes the member
    // initialisers as in the game; the original is likely a BSTSingleton base (pinstance), not yet in the headers.
    struct ShakeDataSingleton
    {
        ShakeDataSingleton() { DAT_145a589e0 = this; }
        char pad00[8];   // 0x0
    };

    class ShakeData : public ShakeDataSingleton
    {
    public:
        ShakeData();

        BSModelDB::HandleType hShake;     // 0x8
        NiPointer<NiNode> spShakeNode;    // 0x10
    };

    // src: PC_PDB_2019 0x14082e300
    ShakeData::ShakeData()
    {
        char filename[260];
        BSsprintf(filename, 260, DAT_14374c5e0, "Meshes");
        BSModelDB::DBTraits::ArgsType args;
        if (BSModelDB::Demand(filename, hShake, args) == BSResource::RC_OK)
        {
            spShakeNode = hShake->data;
            NiNode* pNode = spShakeNode;
            if (pNode)
                pNode->FUN_141b97820(BSFixedString(filename));
        }
    }
}
}   // namespace f4m_14082e300

// @f4 0x14082e420
namespace f4m_14082e420 {
class NiNode : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

namespace BSModelDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase;

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T>
    class EntryDB;

    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs
        {
            unsigned int uiFlags;
        };
    };

    template <class T, class Args>
    class Entry
    {
    public:
        unsigned char pad00[0x18];
        T Result;
    };

    template <class EntryT>
    class EntryQueue
    {
    public:
        unsigned char pad00[24];
        void Push(EntryT* apEntry);
    };

    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        EntryT* pEntry;

        RHandleType& operator=(EntryT* apEntry);
        ~RHandleType();
    };

    template <>
    class EntryDB<BSModelDB::DBTraits>
    {
    public:
        typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

        unsigned char pad00[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        unsigned int uiQueueIndex;

        void QueueRelease(ModelEntry* apEntry)
        {
            const unsigned long long& uiPrev = uiQueueIndex + 511; // Q14: match MSVC ring-index add 0x1ff codegen
            aQueues[uiPrev & 511].Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
typedef ModelEntryDB::ModelEntry ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelEntryDB> ModelHandle;

extern ModelEntryDB* DAT_1458cd0a0;

template <>
inline BSResource::RHandleType<ModelEntry, ModelEntryDB>::~RHandleType()
{
    ModelEntry* p = pEntry;
    if (p)
    {
        ModelEntryDB* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(p)))
            pDB->QueueRelease(p);
    }
}

namespace
{
    class ShakeData;
}

extern ShakeData* DAT_145a589e0;

template <class T>
class BSTSingletonSDM
{
public:
    ~BSTSingletonSDM()
    {
        DAT_145a589e0 = 0;
    }

    unsigned char unk00;
};

namespace
{
    class ShakeData : public BSTSingletonSDM<ShakeData>
    {
    public:
        ModelHandle hModel;
        NiPointer<NiNode> spNode;

        ~ShakeData();
    };

    // src: PC_PDB_2019 0x14082e420
    ShakeData::~ShakeData()
    {
        hModel = 0;
    }
}
}   // namespace f4m_14082e420

// @f4 0x14082e820
namespace f4m_14082e820 {
class NiNode;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    static void Release(T* apObject)
    {
        if (!_InterlockedDecrement(&apObject->iRefCount))
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pTemp = pPtr;
        if (pTemp)
            RefManager<T>::Release(pTemp);
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld) {
            if (apPtr)
                RefManager<T>::Acquire(apPtr);
            pPtr = apPtr;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;   // 0x0
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;   // 0x0
};

class TESCameraState
{
public:
    virtual ~TESCameraState();                                               // slot 0
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Begin();                                                    // slot 9 (+0x48)
    virtual void End();                                                      // slot 10 (+0x50)
    virtual void GetNextState(BSTSmartPointer<TESCameraState>& arNextState); // slot 11 (+0x58)

    uint64_t uiUnk08;   // 0x8
    long iRefCount;     // 0x10
};

template <class T>
class BSTPoint2
{
public:
    BSTPoint2& operator=(const BSTPoint2& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        return *this;
    }

    T x;   // 0x0
    T y;   // 0x4
};

template <class T>
class BSTPoint3
{
public:
    BSTPoint3& operator=(const BSTPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    T x;   // 0x0
    T y;   // 0x4
    T z;   // 0x8
};

extern BSTPoint2<float> DAT_143845a70;   // BSTPoint2<float> zero
extern BSTPoint3<float> DAT_143845b98;   // BSTPoint3<float> zero

class TESCamera
{
public:
    virtual ~TESCamera();
    virtual void SetCameraRoot(NiNode* apCameraRoot);
    virtual void SetEnabled(bool abEnabled);
    virtual void Update();

protected:
    void SetState(TESCameraState* apState)
    {
        if (spCurrentState)
            spCurrentState->End();
        spCurrentState = apState;
        if (spCurrentState)
            spCurrentState->Begin();
    }

public:
    BSTPoint2<float> RotationInput;                    // 0x8
    BSTPoint3<float> TranslationInput;                 // 0x10
    float fZoomInput;                                  // 0x1c
    NiPointer<NiNode> spCameraRoot;                    // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;    // 0x28
    bool bEnabled;                                     // 0x30
};

// src: PC_PDB_2019 0x14082e820
void TESCamera::Update()
{
    if (spCurrentState && bEnabled) {
        BSTSmartPointer<TESCameraState> spnextState;
        spCurrentState->GetNextState(spnextState);
        if (spnextState)
            SetState(spnextState);
    }
    RotationInput = DAT_143845a70;
    TranslationInput = DAT_143845b98;
    fZoomInput = 0.0f;
}
}   // namespace f4m_14082e820
