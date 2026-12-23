// src/f4staging/f4blk_140ec0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <intrin.h>
#include <new>

// @f4 0x140ec4a10
namespace f4m_140ec4a10 {
// src: PC_PDB_2019 0x140ec4a10 (function name, the locals queuedModels and queuedTextures)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, virtual function and template
// argument names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumerators)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (enumerator)
enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0
};

enum MEM_CONTEXT : int;
class QueuedFile;
class QueuedChildren;
class TESModel;
class ActorValueInfo;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion, the dereference and the
// assignment from a pointer); the bodies as the game's own copies have them
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (members, IncRefCount and DecRefCount); the count is the task's own reference count
class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        const int ires1 = _InterlockedDecrement(&iRefCount);
        if (ires1 == 0) delete this;
    }

    uint8_t unknown008[0x28];
    volatile long iRefCount;   // 30
    int eState;               // 34
    bool bPausable;           // 38
    uint8_t unknown039[0x7];
};

// src: PDB 1.10.155 (base, members, the constructor, QueueMe); the size, 0x60
class QueuedFile : public IOTask
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);
    void QueueMe();

    MEM_CONTEXT eContext;                 // 40
    uint8_t unknown044[0x4];
    NiPointer<QueuedFile> spParent;       // 48
    QueuedChildren* pChildren;            // 50
    volatile unsigned int uiState;        // 58
};

// src: PDB 1.10.155 (Acquire and Release over the task's reference count)
template <class T>
struct BSTSmartPointerGamebryoRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRefCount();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr) apPtr->DecRefCount();
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        RefCountPolicy<T>::Acquire(apPtr);
        pPtr = apPtr;
        RefCountPolicy<T>::Release(pOldPtr);
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (members, the constructor, the destructor, the dereference; the size, 0x20)
template <class T>
class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : spCollection(0), pParent(apParent), ePriority(aePriority)
    {
    }
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (spCollection.GetPtr()) spCollection->QueueMe();
    }

    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->();

    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;   // 08
    QueuedFile* pParent;                                                     // 10
    IO_TASK_PRIORITY ePriority;                                              // 18
};

// src: PDB 1.10.155 (size, 0x30)
class TESModel
{
public:
    virtual ~TESModel();

    uint8_t unknown008[0x28];
};

// src: PDB 1.10.155 (base, the size, 0x40)
class BGSModelMaterialSwap : public TESModel
{
public:
    uint8_t unknown030[0x10];
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (bases, the size, 0xe8)
class TESObjectSTAT : public TESBoundObject, public BGSModelMaterialSwap
{
public:
    uint8_t unknown0A8[0x40];
};

// src: PDB 1.10.155 (member, the size, 0x10)
class TESTexture
{
public:
    uint8_t unknown000[0x8];
    BSFixedString TextureName;   // 08
};

// src: PDB 1.10.155 (the size, 0xa8)
struct EffectShaderData
{
    uint8_t unknown000[0xA8];
};

// src: PDB 1.10.155 (bases, members, the getters returning their textures; the size, 0x130)
class TESEffectShader : public TESForm, public TESModel
{
public:
    TESTexture* GetTextureShaderTexture() { return &TextureShaderTexture; }
    TESTexture* GetBlockOutTexture() { return &BlockOutTexture; }
    TESTexture* GetPaletteTexture() { return &PaletteTexture; }

    EffectShaderData Data;                // 50
    TESTexture TextureShaderTexture;      // f8
    TESTexture BlockOutTexture;           // 108
    TESTexture PaletteTexture;            // 118
    uint8_t unknown128[0x8];
};

// src: PDB 1.10.155 (base, members, QForm and QFormT; the size, 0x38)
class BGSDefaultObject : public TESForm
{
public:
    TESForm* QForm() const { return pForm; }
    template <class T>
    T* QFormT() const
    {
        return static_cast<T*>(pForm);
    }

    TESForm* pForm;               // 20
    unsigned char eType;          // 28
    uint8_t unknown029[0x7];
    BSFixedString cFormEditorID;  // 30
};

// the default object holding the grenade trajectory's model (DAT_145a01548,
// src: PDB 1.10.155): a .data global the shared map does not name
extern BGSDefaultObject DAT_145a01548;
// the default object holding the grenade trajectory's shader (DAT_145a01580,
// src: PDB 1.10.155): a .data global the shared map does not name
extern BGSDefaultObject DAT_145a01580;

namespace BSModelDB
{
    // src: PDB 1.10.155 (struct, members, the constructors)
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType();
            ArgsType(ENUM_LOD_MULT aeLODFadeMult, bool abPrepareAfterLoad, bool abFaceGenModel,
                     unsigned int auiTextureLoadLevel, bool abUseErrorMarker, bool abPerformProcess,
                     bool abCreateFadeNode, bool abLoadTextures)
                : eLODFadeMult(aeLODFadeMult), uiLoadLevel(auiTextureLoadLevel),
                  bPrepareAfterLoad(abPrepareAfterLoad), bFaceGenModel(abFaceGenModel),
                  bUseErrorMarker(abUseErrorMarker), bPerformProcess(abPerformProcess),
                  bCreateFadeNode(abCreateFadeNode), bLoadTextures(abLoadTextures)
            {
            }

            ENUM_LOD_MULT eLODFadeMult;      // 00
            unsigned int uiLoadLevel;        // 04
            bool bPrepareAfterLoad : 1;      // 08 bit 0
            bool bFaceGenModel : 1;          // bit 1
            bool bUseErrorMarker : 1;        // bit 2
            bool bPerformProcess : 1;        // bit 3
            bool bCreateFadeNode : 1;        // bit 4
            bool bLoadTextures : 1;          // bit 5
        };
    };

    // src: PDB 1.10.155 (base, the size, 0x70)
    class QueuedHandles : public QueuedFile
    {
    public:
        uint8_t unknown060[0x10];
    };
}

namespace TESModelDB
{
    // src: PDB 1.10.155 (base, AddRequest; the size, 0xd0)
    class TESQueuedHandles : public BSModelDB::QueuedHandles
    {
    public:
        void AddRequest(TESModel* apTESModel, const BSModelDB::DBTraits::ArgsType& arArgs);

        uint8_t unknown070[0x60];
    };
}

namespace BSTextureDB
{
    // src: PDB 1.10.155 (base, AddRequest; the size, 0xd0)
    class QueuedHandles : public QueuedFile
    {
    public:
        void AddRequest(const char* apNameText, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel,
                        bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);

        uint8_t unknown060[0x70];
    };
}

class TESObjectCELL;

// src: PDB 1.10.155 (bases, the member, the size, 0x110); the slots before the derived classes by their offset
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    TESObjectCELL* pParentCell;   // b8
    uint8_t unknown0C0[0x50];
};

// src: PDB 1.10.155 (base, HasPerkEntries, the size, 0x490); the slots before it by their offset
class Actor : public TESObjectREFR
{
public:
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6A0();
    virtual void unknown6A8();
    virtual void unknown6B0();
    virtual void unknown6B8();
    virtual void unknown6C0();
    virtual void unknown6C8();
    virtual void unknown6D0();
    virtual void unknown6D8();
    virtual void unknown6E0();
    virtual void unknown6E8();
    virtual void unknown6F0();
    virtual void unknown6F8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7A0();
    virtual void unknown7A8();
    virtual void unknown7B0();
    virtual void unknown7B8();
    virtual void unknown7C0();
    virtual void unknown7C8();
    virtual void unknown7D0();
    virtual void unknown7D8();
    virtual void unknown7E0();
    virtual void unknown7E8();
    virtual void unknown7F0();
    virtual void unknown7F8();
    virtual void unknown800();
    virtual void unknown808();
    virtual void unknown810();
    virtual void unknown818();
    virtual void unknown820();
    virtual void unknown828();
    virtual void unknown830();
    virtual void unknown838();
    virtual void unknown840();
    virtual void unknown848();
    virtual void unknown850();
    virtual bool HasPerkEntries(unsigned char acEntryPoint) const;

    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (base, the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    uint8_t unknown490[0x980];
};

// the player (pPlayer, src: PDB 1.10.155): a .data global the shared map does not name
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// the queued grenade trajectory preload (PerkUtilities::spGrenadeTrajectoryPreload, src: PDB 1.10.155):
// a .data global the shared map does not name
extern NiPointer<QueuedFile> DAT_145ac7c48;

namespace PerkUtilities
{
    // src: PC_PDB_2019 0x140ec4a10
    void PreloadGrenadeTrajectory()
    {
        if (DAT_145aa4388->HasPerkEntries(0x85))
        {
            TESObjectSTAT* pGrenadeModel = DAT_145a01548.QFormT<TESObjectSTAT>();
            TESEffectShader* pGrenadeShader = DAT_145a01580.QFormT<TESEffectShader>();
            if (!DAT_145ac7c48 && pGrenadeModel && pGrenadeShader)
            {
                DAT_145ac7c48 = new QueuedFile(IO_TASK_PRIORITY_CRITICAL, 0, true);

                BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queuedModels(
                    IO_TASK_PRIORITY_CRITICAL, DAT_145ac7c48);
                queuedModels->AddRequest(pGrenadeModel,
                                         BSModelDB::DBTraits::ArgsType(LOD_MULT_NONE, true, false, 0, true, true, true, true));
                queuedModels->AddRequest(pGrenadeShader,
                                         BSModelDB::DBTraits::ArgsType(LOD_MULT_NONE, true, false, 0, true, true, false, true));

                BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> queuedTextures(
                    IO_TASK_PRIORITY_CRITICAL, DAT_145ac7c48);
                if (pGrenadeShader->GetTextureShaderTexture())
                {
                    const char* pTextureName = pGrenadeShader->TextureShaderTexture.TextureName.QString();
                    queuedTextures->AddRequest(pTextureName, true, false, 0, false, false, true);
                }
                if (pGrenadeShader->GetBlockOutTexture())
                {
                    const char* pTextureName = pGrenadeShader->BlockOutTexture.TextureName.QString();
                    queuedTextures->AddRequest(pTextureName, true, false, 0, false, false, true);
                }
                if (pGrenadeShader->GetPaletteTexture())
                {
                    const char* pTextureName = pGrenadeShader->PaletteTexture.TextureName.QString();
                    queuedTextures->AddRequest(pTextureName, true, false, 0, false, false, true);
                }
            }
        }
        else
        {
            DAT_145ac7c48 = 0;
        }
    }
}
}   // namespace f4m_140ec4a10
