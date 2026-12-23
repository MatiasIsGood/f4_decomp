// src/f4staging/f4blk_1401b0000_e_f4_mbsfixedstring-bsintrusiverefcounted-nipoint3copy-nipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x1401becb0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_1401becb0 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
class BipedAnim;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<> class BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(BipedAnim* apPtr);
    ~BSTSmartPointer();
    BipedAnim* pPtr;
};

class NiNode;
class NiAVObject;
class TESObjectREFR;
class Actor;
class PlayerCharacter;
class AIProcess;
class HandleManager;
class BipedAnim;
class TESNPC;
class TESRace;
class TESObjectARMA;
class BGSArtObject;
class BGSModelMaterialSwap;
class BGSObjectInstanceExtra;
class BSTempEffect;
class ModelReferenceEffect;
class TBO_InstanceData;
class TESObjectWEAP;
class TESObjectLIGH;
class TESAmmo;
class WeaponAnimationGraphManagerHolder;
class IAnimationGraphManagerHolder;
struct BIPOBJECT;

template <class THandleObject, class THandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};

enum BIPED_OBJECT
{
    BIPED_OBJECT_NONE = -1
};

enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class NiCloningProcess;

class NiObject : public NiRefObject
{
public:
    virtual void unknown010();
    virtual void unknown018();
    virtual NiNode* IsNode();   // slot 4 (+0x20)
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(void* apData);   // slot 45 (+0x168)
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();

    NiObject* Clone(NiCloningProcess& arCloning);
};

class NiObjectNET : public NiObject
{
public:
    

    BSFixedString m_kName;   // 0x10
    NiObject* m_spControllers;   // 0x18
    void* pExtra;   // 0x20
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
};

class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (+0x1d0)
};

extern const NiTransform DAT_145c08db0;

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void* pHeap;
    Entry* pTable;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

extern const unsigned int DAT_1436d8ca8;
extern const unsigned int DAT_1436d8cac;

// Q14: stand-in for the kernel's per-instantiation end-of-chain sentinel
template <class Entry>
struct ScatterTableSentinel;

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiGood(0), pTerminator(ScatterTableSentinel<entry_type>::Get()) {}

    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    BSTScatterTableBase() { kAllocator.pTable = 0; }

protected:
    ~BSTScatterTableBase();

public:
    typename Traits::allocator_type kAllocator;
};

struct BSTScatterTableHeader
{
    void* unknown000;
};

template <class Key, class Value>
class BSTHashMapNiObject : public BSTScatterTableHeader, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 256> >
{
};

template <>
struct ScatterTableSentinel<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >
{
    static BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage>* Get() { return (BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage>*)&DAT_1436d8ca8; }
};

template <>
struct ScatterTableSentinel<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >
{
    static BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage>* Get() { return (BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage>*)&DAT_1436d8cac; }
};

extern unsigned int DAT_145c08ea0;
extern char DAT_1438488fc;

class NiCloningProcess
{
public:
    NiCloningProcess() : m_eCopyType(DAT_145c08ea0), m_cAppendChar(DAT_1438488fc) { m_kScale.z = 1.0f; m_kScale.y = 1.0f; m_kScale.x = 1.0f; }

    BSTHashMapNiObject<NiObject*, NiObject*> m_kCloneMap;   // 0x0
    BSTHashMapNiObject<NiObject*, bool> m_kProcessMap;   // 0x30
    unsigned int m_eCopyType;   // 0x60
    char m_cAppendChar;   // 0x64
    NiPoint3 m_kScale;   // 0x68
};

class TESModel
{
public:
    virtual ~TESModel();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual const char* GetModel() const;   // slot 7 (+0x38)
    virtual void unknown040();
    virtual BGSModelMaterialSwap* GetAsModelMaterialSwap();   // slot 9 (+0x48)

    BSFixedString cModel;   // 0x8
    void* pTextures;   // 0x10
    void* pMaterialSwaps;   // 0x18
    void* pFaceGenData;   // 0x20
    unsigned int uiTextureCount;   // 0x28
    unsigned char ucFlags;   // 0x2c
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance();

    TESForm* pObject;   // 0x0
    TBO_InstanceData* spInstanceData;   // 0x8
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance((TESForm*)apObject, apInstanceData) {}
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

inline BGSObjectInstance::~BGSObjectInstance()
{
    TBO_InstanceData* p = spInstanceData;
    if (p && p->DecRef() == 0)
        delete p;
}

namespace BSResource
{
    struct EntryBase
    {
        uint64_t unk00;   // 0x0
        uint64_t unk08;   // 0x8
        uint64_t unk10;   // 0x10
        uint64_t unk18;   // 0x18
    };

    template <class T, class TArgs>
    struct Entry : EntryBase
    {
        T data;   // 0x20
    };

    template <class TEntry>
    class EntryQueue
    {
    public:
        void Push(TEntry* apEntry);

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

struct ModelEntryArgs
{
};
typedef BSResource::Entry<NiPointer<NiNode>, ModelEntryArgs> ModelEntry;

struct ModelEntryDB;
extern ModelEntryDB* DAT_1458cd0a0;
void FUN_14000e6f0(BSResource::EntryQueue<ModelEntry>* apQueue, ModelEntry* apEntry);
struct ModelEntryDB
{
    void Release(ModelEntry* arpEntry)
    {
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(arpEntry))
        {
            unsigned int uiBucket = uiQueueIndex + 511U;
            FUN_14000e6f0(&aQueues[uiBucket % 512], arpEntry);
        }
    }
    ModelEntry* aEntryTable[0x110e0];   // 0x0
    BSResource::EntryQueue<ModelEntry> aQueues[512];   // 0x88700
    volatile unsigned int uiQueueIndex;   // 0x8b700 // Q14: volatile ring-buffer cursor.
};

// Q14: stand-in for the resource handle; releasing it queues the entry for the database
class ModelHandle
{
public:
    ModelHandle() : pEntry(0) {}
    ~ModelHandle()
    {
        ModelEntry* p = pEntry;
        if (p)
        {
            DAT_1458cd0a0->Release(p);
        }
    }

    ModelEntry* pEntry;
};

struct ModelArgsType
{
    unsigned int uiLODFadeMult;   // 0x0
    unsigned int uiTextureLoadLevel;   // 0x4
    unsigned char bPostProcess : 1;   // 0x8
    unsigned char bFaceGenModel : 1;
    unsigned char bCreateFadeNode : 1;
    unsigned char bLoadTextures : 1;
    unsigned char bErrorOnFail : 1;
    unsigned char bUseErrorMarker : 1;
};

int FUN_141c8de20(const char* apName, ModelHandle& arHandle, const ModelArgsType& arArgs, unsigned int auiPriority);
int FUN_141c8df60(const char* apName, ModelHandle& arHandle, const ModelArgsType& arArgs);

struct HandleListHead
{
    void* pHead;
};
void FUN_1401c81a0(HandleListHead* apList, ModelHandle& arHandle);

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};
void FUN_14081d450(IAnimationGraphManagerHolder* apHolder, bool abForce);

class WeaponAnimationGraphManagerHolder
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8(IAnimationGraphManagerHolder& arHolder);   // slot 27 (+0xd8)
};

struct WeaponGraphPointer
{
    WeaponAnimationGraphManagerHolder* pPtr;
};
void FUN_1401c7840(WeaponGraphPointer* apDst, const WeaponGraphPointer& arSrc);

struct HitEffectPointer
{
    ModelReferenceEffect* pPtr;
};
void FUN_1401c7900(HitEffectPointer* apDst, ModelReferenceEffect* apEffect);

struct PartClonePointer
{
    NiAVObject* pPtr;
};
void FUN_140042a70(PartClonePointer* apDst, NiAVObject* apObject);

struct BIPOBJECT
{
    BGSObjectInstance parent;   // 0x0
    TESForm* pPart;   // 0x10
    TESObjectARMA* pAddon;   // 0x18
    TESModel* pPartModel;   // 0x20
    void* pSkinTexture;   // 0x28
    PartClonePointer spPartClone;   // 0x30
    HandleListHead kHandleList;   // 0x38
    WeaponGraphPointer spGraphManager;   // 0x40
    HitEffectPointer spHitEffect;   // 0x48
    bool bSkinned;   // 0x50
};
void FUN_1401bd900(BIPOBJECT* apDst, const BIPOBJECT& arSrc);
void FUN_1401bd7d0(BIPOBJECT* apObject);
void FUN_1401bd8b0(BIPOBJECT* apObject, const BGSObjectInstanceExtra* apExtra);

class TESObjectARMA : public TESForm
{
public:
    uint64_t unk020;   // 0x20
    uint64_t unk028;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t unk098;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t unk0a8;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    uint64_t unk0b8;   // 0xb8
    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    uint64_t unk0e0;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t unk0f0;   // 0xf0
    uint64_t unk0f8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    uint64_t unk1d0;   // 0x1d0
    uint64_t unk1d8;   // 0x1d8
    uint64_t unk1e0;   // 0x1e0
    uint64_t unk1e8;   // 0x1e8
    uint64_t unk1f0;   // 0x1f0
    uint64_t unk1f8;   // 0x1f8
    uint64_t unk200;   // 0x200
    uint64_t unk208;   // 0x208
    BGSArtObject* pArtObject;   // 0x210
};

class TESObjectWEAP : public TESForm
{
public:
    uint64_t unk020;   // 0x20
    uint64_t unk028;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t unk098;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t unk0a8;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    uint64_t unk0b8;   // 0xb8
    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    uint64_t unk0e0;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t unk0f0;   // 0xf0
    uint64_t unk0f8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    uint64_t unk1d0;   // 0x1d0
    uint64_t unk1d8;   // 0x1d8
    uint64_t unk1e0;   // 0x1e0
    uint64_t unk1e8;   // 0x1e8
    uint64_t unk1f0;   // 0x1f0
    uint64_t unk1f8;   // 0x1f8
    uint64_t unk200;   // 0x200
    uint64_t unk208;   // 0x208
    uint64_t unk210;   // 0x210
    uint64_t unk218;   // 0x218
    uint64_t unk220;   // 0x220
    uint64_t unk228;   // 0x228
    uint64_t unk230;   // 0x230
    uint64_t unk238;   // 0x238
    uint64_t unk240;   // 0x240
    uint64_t unk248;   // 0x248
    uint64_t unk250;   // 0x250
    uint64_t unk258;   // 0x258
    uint64_t unk260;   // 0x260
    uint64_t unk268;   // 0x268
    uint64_t unk270;   // 0x270
    uint64_t unk278;   // 0x278
    uint64_t unk280;   // 0x280
    uint64_t unk288;   // 0x288
    uint64_t unk290;   // 0x290
    uint64_t unk298;   // 0x298
    uint64_t unk2a0;   // 0x2a0
    uint64_t unk2a8;   // 0x2a8
    uint64_t unk2b0;   // 0x2b0
    uint64_t unk2b8;   // 0x2b8
    uint64_t unk2c0;   // 0x2c0
    unsigned char unk2c8;   // 0x2c8
    unsigned char unk2c9;   // 0x2c9
    unsigned char unk2ca;   // 0x2ca
    unsigned char unk2cb;   // 0x2cb
    unsigned char unk2cc;   // 0x2cc
    unsigned char unk2cd;   // 0x2cd
    unsigned char unk2ce;   // 0x2ce
    unsigned char cWeaponType;   // 0x2cf
};

class RaceBipedObjects
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual bool IsBipedObjectVisible(int aeBipedObject);   // slot 7 (+0x38)
};

class TESRace
{
public:
    uint64_t unk000;   // 0x0
    uint64_t unk008;   // 0x8
    uint64_t unk010;   // 0x10
    uint64_t unk018;   // 0x18
    uint64_t unk020;   // 0x20
    uint64_t unk028;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    RaceBipedObjects kBipedObjects;   // 0x68
};

class TESNPC : public TESForm
{
public:
    SEX GetSex();

    uint64_t unk020;   // 0x20
    uint64_t unk028;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t unk098;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t unk0a8;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    uint64_t unk0b8;   // 0xb8
    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    uint64_t unk0e0;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t unk0f0;   // 0xf0
    uint64_t unk0f8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    TESRace* pFormRace;   // 0x1b8
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
    friend class BipedAnim;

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
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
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
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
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
    virtual bool unknown470();   // slot 142 (+0x470)
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arInstance, BGSEquipIndex aEquipIndex);   // slot 165 (+0x528)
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
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual bool unknown600(bool abFlag);   // slot 192 (+0x600)

    void AttachTorch(TESObjectLIGH* apLight, BGSEquipIndex aEquipIndex);
    void AttachAmmo(TESAmmo* apAmmo, BGSEquipIndex aEquipIndex);

    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    IAnimationGraphManagerHolder kGraphHolder;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t unk098;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t unk0a8;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    uint64_t unk0b8;   // 0xb8
    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    TESNPC* pObjectReference;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t unk0f0;   // 0xf0
    uint64_t unk0f8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120

private:
    static TESObjectREFR* pPlayerRefr;
};
inline bool IsRefDeleted(const TESObjectREFR* apRef) { return ((apRef->iFormFlags >> 14) & 1) != 0; }
int FUN_1403f5f00(TESObjectREFR* apRef);
TESNPC* FUN_1405b3770(TESNPC* apNPC);
void FUN_140dae080(Actor* apActor, NiAVObject* apObject, const void* apScaleMap);
bool FUN_1403f62f0(NiNode* apNode, bool abFlag);

class ActorStateView
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual int unknown120();   // slot 36 (+0x120)
};

class Actor : public TESObjectREFR
{
public:
    void HideShield(bool abHide);
    void ScaleSkinBones(NiAVObject* apObject, const void* apScaleMap);

    ActorStateView kState;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    uint64_t unk1d0;   // 0x1d0
    uint64_t unk1d8;   // 0x1d8
    uint64_t unk1e0;   // 0x1e0
    uint64_t unk1e8;   // 0x1e8
    uint64_t unk1f0;   // 0x1f0
    uint64_t unk1f8;   // 0x1f8
    uint64_t unk200;   // 0x200
    uint64_t unk208;   // 0x208
    uint64_t unk210;   // 0x210
    uint64_t unk218;   // 0x218
    uint64_t unk220;   // 0x220
    uint64_t unk228;   // 0x228
    uint64_t unk230;   // 0x230
    uint64_t unk238;   // 0x238
    uint64_t unk240;   // 0x240
    uint64_t unk248;   // 0x248
    uint64_t unk250;   // 0x250
    uint64_t unk258;   // 0x258
    uint64_t unk260;   // 0x260
    uint64_t unk268;   // 0x268
    uint64_t unk270;   // 0x270
    uint64_t unk278;   // 0x278
    uint64_t unk280;   // 0x280
    uint64_t unk288;   // 0x288
    uint64_t unk290;   // 0x290
    uint64_t unk298;   // 0x298
    uint64_t unk2a0;   // 0x2a0
    uint64_t unk2a8;   // 0x2a8
    uint64_t unk2b0;   // 0x2b0
    uint64_t unk2b8;   // 0x2b8
    uint64_t unk2c0;   // 0x2c0
    uint64_t unk2c8;   // 0x2c8
    uint64_t unk2d0;   // 0x2d0
    uint64_t unk2d8;   // 0x2d8
    uint64_t unk2e0;   // 0x2e0
    uint64_t unk2e8;   // 0x2e8
    uint64_t unk2f0;   // 0x2f0
    uint64_t unk2f8;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
    uint64_t unk308;   // 0x308
    uint64_t unk310;   // 0x310
    uint64_t unk318;   // 0x318
    uint64_t unk320;   // 0x320
    uint64_t unk328;   // 0x328
    uint64_t unk330;   // 0x330
    uint64_t unk338;   // 0x338
    uint64_t unk340;   // 0x340
    uint64_t unk348;   // 0x348
    uint64_t unk350;   // 0x350
    uint64_t unk358;   // 0x358
    uint64_t unk360;   // 0x360
    uint64_t unk368;   // 0x368
    uint64_t unk370;   // 0x370
    uint64_t unk378;   // 0x378
    uint64_t unk380;   // 0x380
    uint64_t unk388;   // 0x388
    uint64_t unk390;   // 0x390
    uint64_t unk398;   // 0x398
    uint64_t unk3a0;   // 0x3a0
    uint64_t unk3a8;   // 0x3a8
    uint64_t unk3b0;   // 0x3b0
    uint64_t unk3b8;   // 0x3b8
    uint64_t unk3c0;   // 0x3c0
    uint64_t unk3c8;   // 0x3c8
    uint64_t unk3d0;   // 0x3d0
    uint64_t unk3d8;   // 0x3d8
    uint64_t unk3e0;   // 0x3e0
    uint64_t unk3e8;   // 0x3e8
    uint64_t unk3f0;   // 0x3f0
    uint64_t unk3f8;   // 0x3f8
    uint64_t unk400;   // 0x400
    uint64_t unk408;   // 0x408
    uint64_t unk410;   // 0x410
    uint64_t unk418;   // 0x418
    uint64_t unk420;   // 0x420
    uint64_t unk428;   // 0x428
    uint64_t unk430;   // 0x430
    uint64_t unk438;   // 0x438
    uint64_t unk440;   // 0x440
    uint64_t unk448;   // 0x448
    uint64_t unk450;   // 0x450
    uint64_t unk458;   // 0x458
    uint64_t unk460;   // 0x460
    uint64_t unk468;   // 0x468
    uint64_t unk470;   // 0x470
    uint64_t unk478;   // 0x478
    uint64_t unk480;   // 0x480
    uint64_t unk488;   // 0x488
    uint64_t unk490;   // 0x490
    uint64_t unk498;   // 0x498
    uint64_t unk4a0;   // 0x4a0
    uint64_t unk4a8;   // 0x4a8
    uint64_t unk4b0;   // 0x4b0
    uint64_t unk4b8;   // 0x4b8
    uint64_t unk4c0;   // 0x4c0
    uint64_t unk4c8;   // 0x4c8
    uint64_t unk4d0;   // 0x4d0
    uint64_t unk4d8;   // 0x4d8
    uint64_t unk4e0;   // 0x4e0
    uint64_t unk4e8;   // 0x4e8
    uint64_t unk4f0;   // 0x4f0
    uint64_t unk4f8;   // 0x4f8
    uint64_t unk500;   // 0x500
    uint64_t unk508;   // 0x508
    uint64_t unk510;   // 0x510
    uint64_t unk518;   // 0x518
    uint64_t unk520;   // 0x520
    uint64_t unk528;   // 0x528
    uint64_t unk530;   // 0x530
    uint64_t unk538;   // 0x538
    uint64_t unk540;   // 0x540
    uint64_t unk548;   // 0x548
    uint64_t unk550;   // 0x550
    uint64_t unk558;   // 0x558
    uint64_t unk560;   // 0x560
    uint64_t unk568;   // 0x568
    uint64_t unk570;   // 0x570
    uint64_t unk578;   // 0x578
    uint64_t unk580;   // 0x580
    uint64_t unk588;   // 0x588
    uint64_t unk590;   // 0x590
    uint64_t unk598;   // 0x598
    uint64_t unk5a0;   // 0x5a0
    uint64_t unk5a8;   // 0x5a8
    uint64_t unk5b0;   // 0x5b0
    uint64_t unk5b8;   // 0x5b8
    uint64_t unk5c0;   // 0x5c0
    uint64_t unk5c8;   // 0x5c8
    uint64_t unk5d0;   // 0x5d0
    uint64_t unk5d8;   // 0x5d8
    uint64_t unk5e0;   // 0x5e0
    uint64_t unk5e8;   // 0x5e8
    uint64_t unk5f0;   // 0x5f0
    uint64_t unk5f8;   // 0x5f8
    uint64_t unk600;   // 0x600
    uint64_t unk608;   // 0x608
    uint64_t unk610;   // 0x610
    uint64_t unk618;   // 0x618
    uint64_t unk620;   // 0x620
    uint64_t unk628;   // 0x628
    uint64_t unk630;   // 0x630
    uint64_t unk638;   // 0x638
    uint64_t unk640;   // 0x640
    uint64_t unk648;   // 0x648
    uint64_t unk650;   // 0x650
    uint64_t unk658;   // 0x658
    uint64_t unk660;   // 0x660
    uint64_t unk668;   // 0x668
    uint64_t unk670;   // 0x670
    uint64_t unk678;   // 0x678
    uint64_t unk680;   // 0x680
    uint64_t unk688;   // 0x688
    uint64_t unk690;   // 0x690
    uint64_t unk698;   // 0x698
    uint64_t unk6a0;   // 0x6a0
    uint64_t unk6a8;   // 0x6a8
    uint64_t unk6b0;   // 0x6b0
    uint64_t unk6b8;   // 0x6b8
    uint64_t unk6c0;   // 0x6c0
    uint64_t unk6c8;   // 0x6c8
    uint64_t unk6d0;   // 0x6d0
    uint64_t unk6d8;   // 0x6d8
    uint64_t unk6e0;   // 0x6e0
    uint64_t unk6e8;   // 0x6e8
    uint64_t unk6f0;   // 0x6f0
    uint64_t unk6f8;   // 0x6f8
    uint64_t unk700;   // 0x700
    uint64_t unk708;   // 0x708
    uint64_t unk710;   // 0x710
    uint64_t unk718;   // 0x718
    uint64_t unk720;   // 0x720
    uint64_t unk728;   // 0x728
    uint64_t unk730;   // 0x730
    uint64_t unk738;   // 0x738
    uint64_t unk740;   // 0x740
    uint64_t unk748;   // 0x748
    uint64_t unk750;   // 0x750
    uint64_t unk758;   // 0x758
    uint64_t unk760;   // 0x760
    uint64_t unk768;   // 0x768
    uint64_t unk770;   // 0x770
    uint64_t unk778;   // 0x778
    uint64_t unk780;   // 0x780
    uint64_t unk788;   // 0x788
    uint64_t unk790;   // 0x790
    uint64_t unk798;   // 0x798
    uint64_t unk7a0;   // 0x7a0
    uint64_t unk7a8;   // 0x7a8
    uint64_t unk7b0;   // 0x7b0
    uint64_t unk7b8;   // 0x7b8
    uint64_t unk7c0;   // 0x7c0
    uint64_t unk7c8;   // 0x7c8
    uint64_t unk7d0;   // 0x7d0
    uint64_t unk7d8;   // 0x7d8
    uint64_t unk7e0;   // 0x7e0
    uint64_t unk7e8;   // 0x7e8
    uint64_t unk7f0;   // 0x7f0
    uint64_t unk7f8;   // 0x7f8
    uint64_t unk800;   // 0x800
    uint64_t unk808;   // 0x808
    uint64_t unk810;   // 0x810
    uint64_t unk818;   // 0x818
    uint64_t unk820;   // 0x820
    uint64_t unk828;   // 0x828
    uint64_t unk830;   // 0x830
    uint64_t unk838;   // 0x838
    uint64_t unk840;   // 0x840
    uint64_t unk848;   // 0x848
    uint64_t unk850;   // 0x850
    uint64_t unk858;   // 0x858
    uint64_t unk860;   // 0x860
    uint64_t unk868;   // 0x868
    uint64_t unk870;   // 0x870
    uint64_t unk878;   // 0x878
    uint64_t unk880;   // 0x880
    uint64_t unk888;   // 0x888
    uint64_t unk890;   // 0x890
    uint64_t unk898;   // 0x898
    uint64_t unk8a0;   // 0x8a0
    uint64_t unk8a8;   // 0x8a8
    uint64_t unk8b0;   // 0x8b0
    uint64_t unk8b8;   // 0x8b8
    uint64_t unk8c0;   // 0x8c0
    uint64_t unk8c8;   // 0x8c8
    uint64_t unk8d0;   // 0x8d0
    uint64_t unk8d8;   // 0x8d8
    uint64_t unk8e0;   // 0x8e0
    uint64_t unk8e8;   // 0x8e8
    uint64_t unk8f0;   // 0x8f0
    uint64_t unk8f8;   // 0x8f8
    uint64_t unk900;   // 0x900
    uint64_t unk908;   // 0x908
    uint64_t unk910;   // 0x910
    uint64_t unk918;   // 0x918
    uint64_t unk920;   // 0x920
    uint64_t unk928;   // 0x928
    uint64_t unk930;   // 0x930
    uint64_t unk938;   // 0x938
    uint64_t unk940;   // 0x940
    uint64_t unk948;   // 0x948
    uint64_t unk950;   // 0x950
    uint64_t unk958;   // 0x958
    uint64_t unk960;   // 0x960
    uint64_t unk968;   // 0x968
    uint64_t unk970;   // 0x970
    uint64_t unk978;   // 0x978
    uint64_t unk980;   // 0x980
    uint64_t unk988;   // 0x988
    uint64_t unk990;   // 0x990
    uint64_t unk998;   // 0x998
    uint64_t unk9a0;   // 0x9a0
    uint64_t unk9a8;   // 0x9a8
    uint64_t unk9b0;   // 0x9b0
    uint64_t unk9b8;   // 0x9b8
    uint64_t unk9c0;   // 0x9c0
    uint64_t unk9c8;   // 0x9c8
    uint64_t unk9d0;   // 0x9d0
    uint64_t unk9d8;   // 0x9d8
    uint64_t unk9e0;   // 0x9e0
    uint64_t unk9e8;   // 0x9e8
    uint64_t unk9f0;   // 0x9f0
    uint64_t unk9f8;   // 0x9f8
    uint64_t unka00;   // 0xa00
    uint64_t unka08;   // 0xa08
    uint64_t unka10;   // 0xa10
    uint64_t unka18;   // 0xa18
    uint64_t unka20;   // 0xa20
    uint64_t unka28;   // 0xa28
    uint64_t unka30;   // 0xa30
    uint64_t unka38;   // 0xa38
    uint64_t unka40;   // 0xa40
    uint64_t unka48;   // 0xa48
    uint64_t unka50;   // 0xa50
    uint64_t unka58;   // 0xa58
    uint64_t unka60;   // 0xa60
    uint64_t unka68;   // 0xa68
    uint64_t unka70;   // 0xa70
    uint64_t unka78;   // 0xa78
    uint64_t unka80;   // 0xa80
    uint64_t unka88;   // 0xa88
    uint64_t unka90;   // 0xa90
    uint64_t unka98;   // 0xa98
    uint64_t unkaa0;   // 0xaa0
    uint64_t unkaa8;   // 0xaa8
    uint64_t unkab0;   // 0xab0
    uint64_t unkab8;   // 0xab8
    uint64_t unkac0;   // 0xac0
    uint64_t unkac8;   // 0xac8
    uint64_t unkad0;   // 0xad0
    uint64_t unkad8;   // 0xad8
    uint64_t unkae0;   // 0xae0
    uint64_t unkae8;   // 0xae8
    uint64_t unkaf0;   // 0xaf0
    uint64_t unkaf8;   // 0xaf8
    uint64_t unkb00;   // 0xb00
    uint64_t unkb08;   // 0xb08
    uint64_t unkb10;   // 0xb10
    uint64_t unkb18;   // 0xb18
    uint64_t unkb20;   // 0xb20
    uint64_t unkb28;   // 0xb28
    uint64_t unkb30;   // 0xb30
    uint64_t unkb38;   // 0xb38
    uint64_t unkb40;   // 0xb40
    uint64_t unkb48;   // 0xb48
    uint64_t unkb50;   // 0xb50
    uint64_t unkb58;   // 0xb58
    uint64_t unkb60;   // 0xb60
    uint64_t unkb68;   // 0xb68
    uint64_t unkb70;   // 0xb70
    uint64_t unkb78;   // 0xb78
    uint64_t unkb80;   // 0xb80
    uint64_t unkb88;   // 0xb88
    uint64_t unkb90;   // 0xb90
    uint64_t unkb98;   // 0xb98
    uint64_t unkba0;   // 0xba0
    uint64_t unkba8;   // 0xba8
    uint64_t unkbb0;   // 0xbb0
    uint64_t unkbb8;   // 0xbb8
    uint64_t unkbc0;   // 0xbc0
    uint64_t unkbc8;   // 0xbc8
    uint64_t unkbd0;   // 0xbd0
    uint64_t unkbd8;   // 0xbd8
    uint64_t unkbe0;   // 0xbe0
    uint64_t unkbe8;   // 0xbe8
    uint64_t unkbf0;   // 0xbf0
    uint64_t unkbf8;   // 0xbf8
    uint64_t unkc00;   // 0xc00
    uint64_t unkc08;   // 0xc08
    uint64_t unkc10;   // 0xc10
    uint64_t unkc18;   // 0xc18
    uint64_t unkc20;   // 0xc20
    uint64_t unkc28;   // 0xc28
    uint64_t unkc30;   // 0xc30
    uint64_t unkc38;   // 0xc38
    uint64_t unkc40;   // 0xc40
    uint64_t unkc48;   // 0xc48
    uint64_t unkc50;   // 0xc50
    uint64_t unkc58;   // 0xc58
    uint64_t unkc60;   // 0xc60
    uint64_t unkc68;   // 0xc68
    uint64_t unkc70;   // 0xc70
    uint64_t unkc78;   // 0xc78
    uint64_t unkc80;   // 0xc80
    uint64_t unkc88;   // 0xc88
    uint64_t unkc90;   // 0xc90
    uint64_t unkc98;   // 0xc98
    uint64_t unkca0;   // 0xca0
    uint64_t unkca8;   // 0xca8
    uint64_t unkcb0;   // 0xcb0
    uint64_t unkcb8;   // 0xcb8
    uint64_t unkcc0;   // 0xcc0
    uint64_t unkcc8;   // 0xcc8
    uint64_t unkcd0;   // 0xcd0
    uint64_t unkcd8;   // 0xcd8
    uint64_t unkce0;   // 0xce0
    uint64_t unkce8;   // 0xce8
    uint64_t unkcf0;   // 0xcf0
    uint64_t unkcf8;   // 0xcf8
    uint64_t unkd00;   // 0xd00
    uint64_t unkd08;   // 0xd08
    uint64_t unkd10;   // 0xd10
    uint64_t unkd18;   // 0xd18
    uint64_t unkd20;   // 0xd20
    uint64_t unkd28;   // 0xd28
    uint64_t unkd30;   // 0xd30
    uint64_t unkd38;   // 0xd38
    uint64_t unkd40;   // 0xd40
    uint64_t unkd48;   // 0xd48
    uint64_t unkd50;   // 0xd50
    uint64_t unkd58;   // 0xd58
    uint64_t unkd60;   // 0xd60
    uint64_t unkd68;   // 0xd68
    uint64_t unkd70;   // 0xd70
    uint64_t unkd78;   // 0xd78
    uint64_t unkd80;   // 0xd80
    uint64_t unkd88;   // 0xd88
    uint64_t unkd90;   // 0xd90
    uint64_t unkd98;   // 0xd98
    uint64_t unkda0;   // 0xda0
    uint64_t unkda8;   // 0xda8
    uint64_t unkdb0;   // 0xdb0
    uint64_t unkdb8;   // 0xdb8
    uint64_t unkdc0;   // 0xdc0
    uint64_t unkdc8;   // 0xdc8
    uint64_t unkdd0;   // 0xdd0
    uint64_t unkdd8;   // 0xdd8
    uint64_t unkde0;   // 0xde0
    uint64_t unkde8;   // 0xde8
    uint64_t unkdf0;   // 0xdf0
    unsigned char unkdf8;   // 0xdf8
    unsigned char unkdf9;   // 0xdf9
    unsigned char unkdfa;   // 0xdfa
    unsigned char unkdfb;   // 0xdfb
    unsigned char unkdfc;   // 0xdfc
    unsigned char unkdfd;   // 0xdfd
    unsigned char ucPlayerFlags;   // 0xdfe
};

class PlayerCharacter : public Actor
{
public:
    bool Is1stPersonBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped);
};
extern PlayerCharacter* DAT_145aa4388;

class AIProcess
{
public:
    void RefreshClothExtraDataCache(const Actor& arActor);
    void ForceWeaponDrawnSheathed(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped, Actor* apActor, BIPED_OBJECT aeBipedObject);
};

class ProcessLists
{
public:
    BSTempEffect* FindBipedAnimHitEffect(BSPointerHandle<TESObjectREFR> ahActor, BGSArtObject* apArt);
};
extern ProcessLists* DAT_1458cee98;

ModelReferenceEffect* FUN_1401c6740(TESObjectREFR* apRef, BGSArtObject* apArt);

class TaskQueueInterface
{
public:
    void QueueAttachWeapon(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arInstance, BGSEquipIndex aEquipIndex);
    void QueueAttachTorch(Actor* apActor, TESObjectLIGH* apLight, BGSEquipIndex aEquipIndex);
    void QueueAttachAmmo(Actor* apActor, TESAmmo* apAmmo, BGSEquipIndex aEquipIndex);
};
extern TaskQueueInterface* DAT_145ac64f0;

extern __declspec(thread) Actor* DAT_146a8c720;
extern __declspec(thread) unsigned int DAT_146a8c6d4;

struct GameSettingsFlags
{
    unsigned int bFlag0 : 1;
    unsigned int bFlag1 : 1;
    unsigned int bFlag2 : 1;
    unsigned int bFlag3 : 1;
    unsigned int bFlag4 : 1;
    unsigned int bFlag5 : 1;
    unsigned int bFlag6 : 1;
    unsigned int bFlag7 : 1;
    unsigned int bFlag8 : 1;
    unsigned int bFlag9 : 1;
    unsigned int bFlag10 : 1;
    unsigned int bFlag11 : 1;
    unsigned int bFlag12 : 1;
    unsigned int bFlag13 : 1;
    unsigned int bFlag14 : 1;
    unsigned int bFlag15 : 1;
    unsigned int bFlag16 : 1;
    unsigned int bFlag17 : 1;
    unsigned int bFlag18 : 1;
    unsigned int bFlag19 : 1;
    unsigned int bFlag20 : 1;
    unsigned int bFlag21 : 1;
    unsigned int bFlag22 : 1;
    unsigned int bFlag23 : 1;
    unsigned int bFlag24 : 1;
    unsigned int bFlag25 : 1;
    unsigned int bFlag26 : 1;
    unsigned int bFlag27 : 1;
    unsigned int bFlag28 : 1;
    unsigned int bFlag29 : 1;
    unsigned int bFlag30 : 1;
    unsigned int bFlag31 : 1;
};

struct GameSettingsView
{
    uint64_t unk000;   // 0x0
    uint64_t unk008;   // 0x8
    uint64_t unk010;   // 0x10
    uint64_t unk018;   // 0x18
    uint64_t unk020;   // 0x20
    uint64_t unk028;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t unk098;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t unk0a8;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    uint64_t unk0b8;   // 0xb8
    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    uint64_t unk0e0;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t unk0f0;   // 0xf0
    uint64_t unk0f8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    uint64_t unk1d0;   // 0x1d0
    uint64_t unk1d8;   // 0x1d8
    uint64_t unk1e0;   // 0x1e0
    uint64_t unk1e8;   // 0x1e8
    uint64_t unk1f0;   // 0x1f0
    uint64_t unk1f8;   // 0x1f8
    uint64_t unk200;   // 0x200
    uint64_t unk208;   // 0x208
    uint64_t unk210;   // 0x210
    uint64_t unk218;   // 0x218
    uint64_t unk220;   // 0x220
    uint64_t unk228;   // 0x228
    uint64_t unk230;   // 0x230
    uint64_t unk238;   // 0x238
    uint64_t unk240;   // 0x240
    uint64_t unk248;   // 0x248
    uint64_t unk250;   // 0x250
    uint64_t unk258;   // 0x258
    uint64_t unk260;   // 0x260
    uint64_t unk268;   // 0x268
    uint64_t unk270;   // 0x270
    uint64_t unk278;   // 0x278
    uint64_t unk280;   // 0x280
    uint64_t unk288;   // 0x288
    uint64_t unk290;   // 0x290
    uint64_t unk298;   // 0x298
    uint64_t unk2a0;   // 0x2a0
    uint64_t unk2a8;   // 0x2a8
    uint64_t unk2b0;   // 0x2b0
    uint64_t unk2b8;   // 0x2b8
    uint64_t unk2c0;   // 0x2c0
    uint64_t unk2c8;   // 0x2c8
    uint64_t unk2d0;   // 0x2d0
    uint64_t unk2d8;   // 0x2d8
    uint64_t unk2e0;   // 0x2e0
    uint64_t unk2e8;   // 0x2e8
    uint64_t unk2f0;   // 0x2f0
    uint64_t unk2f8;   // 0x2f8
    uint64_t unk300;   // 0x300
    uint64_t unk308;   // 0x308
    uint64_t unk310;   // 0x310
    uint64_t unk318;   // 0x318
    uint64_t unk320;   // 0x320
    uint64_t unk328;   // 0x328
    uint64_t unk330;   // 0x330
    uint64_t unk338;   // 0x338
    uint64_t unk340;   // 0x340
    uint64_t unk348;   // 0x348
    uint64_t unk350;   // 0x350
    uint64_t unk358;   // 0x358
    GameSettingsFlags kFlags;   // 0x360
};
extern GameSettingsView* DAT_145a73360;

struct LoadStateView
{
    uint64_t unk000;   // 0x0
    uint64_t unk008;   // 0x8
    uint64_t unk010;   // 0x10
    uint64_t unk018;   // 0x18
    uint64_t unk020;   // 0x20
    uint64_t unk028;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t unk098;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t unk0a8;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    uint64_t unk0b8;   // 0xb8
    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    uint64_t unk0e0;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t unk0f0;   // 0xf0
    uint64_t unk0f8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    bool bLoading;   // 0x1d0
};
extern LoadStateView* DAT_145aa4278;
extern bool DAT_1458d08b3;
extern bool DAT_1458d4b00;

bool FUN_141c944d0(NiObjectNET* apObject);
void FUN_141b97820(NiObjectNET* apObject, const BSFixedString& arName);

namespace bhkWorld_
{
}
bool FUN_141d70e90(NiAVObject* apObject, int aePreset, bool abA, bool abB, bool abC);
void FUN_140053080(NiAVObject* apObject, const BGSModelMaterialSwap* apSwap, const void* apMaterialSwap, const TBO_InstanceData* apData, void* apQueued);
const BGSObjectInstanceExtra* FUN_1401c4cd0(BIPED_OBJECT aeBipedObject, Actor& arActor, NiNode* apNode, const ModelArgsType& arArgs, bool abFirstPerson, const BGSObjectInstance& arInstance, HandleListHead* apList);
int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObj;
};
extern HandleEntry DAT_1438cd030[];

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        uint32_t bits = arHandle.iBits;
        if (bits)
        {
            uint32_t idx = bits & 0x1fffff;
            uint32_t age = bits & 0x3e00000;
            HandleEntry& entry = DAT_1438cd030[idx];
            BSHandleRefObject* hobj = entry.pObj;
            T* ptr = hobj ? reinterpret_cast<T*>(reinterpret_cast<uint8_t*>(hobj) - 0x20) : 0;
            arspSmartPointerOut = ptr;
            if (!(entry.uiFlags & 0x4000000) || (entry.uiFlags & 0x3e00000) != age ||
                (arspSmartPointerOut->m_uiRefCount >> 11) != idx)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return static_cast<T*>(arspSmartPointerOut) != 0;
    }
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void LoadBipedParts();
    void RemoveAllParts();
    void RemovePart(BIPOBJECT* apObject, bool abQueue);
    void HideShowBufferedSkin(NiAVObject* apObject, BIPED_OBJECT aeBipedObject, bool abFirstPerson);
    NiAVObject* ApplySkinnedObjects(NiNode* apNode, BIPED_OBJECT aeBipedObject, bool abFirstPerson);
    static void AttachToParent(NiNode* apRoot, NiNode* apNode, NiNode* apParent, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped, BIPED_OBJECT aeBipedObject);
    static void AddAddonNodes(NiNode* apModel, NiNode* apNode, BIPED_OBJECT aeBipedObject, TESObjectREFR* apRef, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped);

protected:
    void AdjustSkinComplexion(NiAVObject* apObject, BIPED_OBJECT aeBipedObject);

private:
    bool CreateAnimationGraphManagerHolder(BIPED_OBJECT aeBipedObject, TESObjectREFR& arRef);

public:
    NiNode* pRoot;   // 0x8
    BIPOBJECT object[44];   // 0x10
    BIPOBJECT bufferedObjects[44];   // 0xf30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;   // 0x1e50
};

// Q14: stand-in for the cloth-refresh lambda the scene-graph walk calls (its operator() is out of line in the game)
struct ClothRefreshVisitor_1401c6ac0
{
    BipedAnim* pBiped;
    bool* pRefreshClothCache;
};
int FUN_1401c6ac0(NiAVObject* apObject, ClothRefreshVisitor_1401c6ac0& arVisitor);

inline BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BipedAnim* apPtr) : pPtr(apPtr)
{
    if (pPtr) _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
}
inline BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer()
{
    BipedAnim* p = pPtr;
    if (p && p->DecRef() == 0)
        delete p;
}
// src: PC_PDB_2019 0x1401becb0
void BipedAnim::LoadBipedParts()
{
    NiPointer<TESObjectREFR> spactorRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
    if (!spactorRef)
        return;
    if (!pRoot)
        return;

    TESNPC* pNPC = spactorRef->pObjectReference;
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spthis(this);

    Actor* pActor = spactorRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spactorRef)) : 0;
    bool bFirstPerson;
    if (spactorRef == DAT_145aa4388 && DAT_145aa4388->Is1stPersonBiped(spthis))
    {
        bFirstPerson = true;
        if (DAT_145aa4388->ucPlayerFlags & 0x20)
        {
            RemoveAllParts();
            return;
        }
    }
    else
    {
        bFirstPerson = false;
    }
    {
        bool bRetarget = false;
        bool refreshClothCache = false;
        for (int i = 0; i < 44; ++i)
        {
            if (object[i].pPartModel && bufferedObjects[i].spPartClone.pPtr && bufferedObjects[i].spPartClone.pPtr->m_pkParent
                && object[i].pPartModel == bufferedObjects[i].pPartModel
                && bufferedObjects[i].parent.pObject == object[i].parent.pObject
                && bufferedObjects[i].parent.spInstanceData == object[i].parent.spInstanceData)
            {
                bufferedObjects[i].pSkinTexture = object[i].pSkinTexture;
                FUN_1401bd900(&object[i], bufferedObjects[i]);
                HideShowBufferedSkin(object[i].spPartClone.pPtr, (BIPED_OBJECT)i, bFirstPerson);
                FUN_1401bd7d0(&bufferedObjects[i]);
                if (DAT_1458d4b00 && object[i].spPartClone.pPtr)
                    AdjustSkinComplexion(object[i].spPartClone.pPtr, (BIPED_OBJECT)i);
                bool bFlag1 = (DAT_145a73360->kFlags.bFlag1 != 0);
                if (object[i].pAddon && object[i].pAddon->pArtObject
                    && !bFlag1
                    && !pActor->unknown600(false))
                {
                    BGSArtObject* pArt = object[i].pAddon->pArtObject;
                    FUN_1401c7900(&object[i].spHitEffect, (ModelReferenceEffect*)DAT_1458cee98->FindBipedAnimHitEffect(hActorRef, pArt));
                    if (!object[i].spHitEffect.pPtr)
                        { BGSArtObject* pArt2 = object[i].pAddon->pArtObject; FUN_1401c7900(&object[i].spHitEffect, FUN_1401c6740(pActor, pArt2)); }
                }
                continue;
            }

            if (bufferedObjects[i].spPartClone.pPtr)
            {
                RemovePart(&bufferedObjects[i], false);
            }
            else if (object[i].pPartModel && bufferedObjects[i].spGraphManager.pPtr
                && object[i].pPartModel == bufferedObjects[i].pPartModel
                && bufferedObjects[i].parent.pObject == object[i].parent.pObject
                && bufferedObjects[i].parent.spInstanceData == object[i].parent.spInstanceData)
            {
                FUN_1401c7840(&object[i].spGraphManager, bufferedObjects[i].spGraphManager);
                FUN_1401bd7d0(&bufferedObjects[i]);
            }
            else
            {
                if (bufferedObjects[i].spGraphManager.pPtr)
                    bufferedObjects[i].spGraphManager.pPtr->unknown0d8(spactorRef->kGraphHolder);
                FUN_1401bd7d0(&bufferedObjects[i]);
            }

            BGSEquipIndex equipIndex;
            equipIndex.uiIndex = i == FUN_1403f5f00(spactorRef);
            TESForm* pForm = object[i].parent.pObject;
            if (pForm && pForm->cFormType == 0x2b)
            {
                BGSObjectInstanceT<TESObjectWEAP> instance((TESObjectWEAP*)pForm, object[i].parent.spInstanceData);
                unsigned char cType = static_cast<TESObjectWEAP*>(instance.pObject)->cWeaponType;
                if (cType != 10 && cType != 11)
                {
                    if (pActor != DAT_146a8c720)
                        DAT_145ac64f0->QueueAttachWeapon(pActor, instance, equipIndex);
                    else
                        spactorRef->AttachWeapon(instance, equipIndex);
                }
                continue;
            }
            if (object[i].parent.pObject && object[i].parent.pObject->cFormType == 0x22)
            {
                if (pActor != DAT_146a8c720)
                    DAT_145ac64f0->QueueAttachTorch(pActor, (TESObjectLIGH*)pForm, equipIndex);
                else
                    spactorRef->AttachTorch((TESObjectLIGH*)pForm, equipIndex);
                continue;
            }
            if (i == 40 && pForm && pForm->cFormType == 0x2c)
            {
                if (pActor != DAT_146a8c720)
                    DAT_145ac64f0->QueueAttachAmmo(pActor, (TESAmmo*)pForm, equipIndex);
                else
                    spactorRef->AttachAmmo((TESAmmo*)pForm, equipIndex);
                continue;
            }

            if (!bFirstPerson || !pNPC || pNPC->pFormRace->kBipedObjects.IsBipedObjectVisible(i))
            {
                TESModel* pModel = object[i].pPartModel;
                if (pModel && object[i].parent.pObject && (object[i].parent.pObject->cFormType == 0x1d || object[i].parent.pObject->cFormType == 0x22) && pModel != (TESModel*)-1)
                {
                    if (!pModel->cModel.QLength())
                        continue;

                    NiPointer<NiNode> spNode;
                    unsigned int uiTexLevel = DAT_146a8c6d4;
                    unsigned int bFaceGen = (object[i].pPartModel && (object[i].pPartModel->ucFlags & 1)) ? 1u : 0u;
                    ModelArgsType argstype;
                    argstype.uiLODFadeMult = 3;
                    argstype.uiTextureLoadLevel = uiTexLevel;
                    argstype.bPostProcess = false;
                    argstype.bFaceGenModel = bFaceGen;
                    argstype.bCreateFadeNode = true;
                    argstype.bLoadTextures = true;
                    argstype.bErrorOnFail = false;
                    argstype.bUseErrorMarker = true;
                    bool bDemand = true;
                    ModelHandle handle;
                    if (!DAT_1458d08b3 && !DAT_145aa4278->bLoading && FUN_141c8de20(object[i].pPartModel->GetModel(), handle, argstype, 1) != 0)
                    {
                        if (bDemand && IsRefDeleted(spactorRef))
                            bDemand = false;
                    }
                    const char* pModelName = object[i].pPartModel->GetModel();
                    ModelHandle demandHandle;
                    if (bDemand)
                    {
                        int hres = FUN_141c8df60(pModelName, demandHandle, argstype);
                        if (hres == 0)
                        {
                            NiCloningProcess cloneData;
                            spNode = demandHandle.pEntry->data;
                            FUN_1401c81a0(&object[i].kHandleList, demandHandle);
                            pNPC = FUN_1405b3770(pNPC);
                            char cfinalName[260];
                            uint32_t uiObjID = object[i].parent.pObject->iFormID;
                            uint32_t uiAddonID = object[i].pAddon->iFormID;
                            FormatTextBuffer(cfinalName, 260, "%s (%08X)[%d]/%s (%08X)", object[i].pAddon->GetFormEditorID(), uiAddonID, pNPC->GetSex(), object[i].parent.pObject->GetFormEditorID(), uiObjID);
                            if (!FUN_141c944d0(spNode))
                            {
                                NiPointer<NiObject> spClone = spNode->Clone(cloneData);
                                if (spClone)
                                {
                                    NiNode* pNode = spClone->IsNode();
                                    if (pNode)
                                    {
                                        pNode->m_kLocal = DAT_145c08db0;
                                        pNode->unknown168(0);
                                        FUN_141d70e90(pNode, 2, true, true, true);
                                        FUN_140053080(pNode, object[i].pPartModel ? object[i].pPartModel->GetAsModelMaterialSwap() : 0, 0, object[i].parent.spInstanceData, 0);
                                        NiAVObject* pAttached = ApplySkinnedObjects(pNode, (BIPED_OBJECT)i, bFirstPerson);
                                        if (pAttached || !object[i].bSkinned)
                                        {
                                            if (!pAttached)
                                            {
                                                pAttached = pNode;
                                                AttachToParent(pRoot, pNode, 0, spthis, (BIPED_OBJECT)i);
                                                if (spactorRef != TESObjectREFR::pPlayerRefr || (DAT_145aa4388->unknown470() ^ bFirstPerson) != 0)
                                                    FUN_1403f62f0(pNode, false);
                                                if (i >= 32 && (i <= 39 || (unsigned int)(i - 41) <= 2) && pActor->pCurrentProcess)
                                                    pActor->pCurrentProcess->ForceWeaponDrawnSheathed(spthis, pActor, (BIPED_OBJECT)i);
                                            }
                                            FUN_141b97820(pAttached, BSFixedString(cfinalName));
                                            AddAddonNodes(spNode, pNode, (BIPED_OBJECT)i, spactorRef, spthis);
                                            if (!object[i].bSkinned && pAttached->IsNode() && !pAttached->m_pkParent)
                                                pRoot->AttachChild(pAttached, true);
                                            bool bFlag2 = (DAT_145a73360->kFlags.bFlag1 != 0);
                                            if (object[i].pAddon && object[i].pAddon->pArtObject
                                                && !bFlag2
                                                && !pActor->unknown600(false))
                                            {
                                                BGSArtObject* pArt = object[i].pAddon->pArtObject;
                                                FUN_1401c7900(&object[i].spHitEffect, (ModelReferenceEffect*)DAT_1458cee98->FindBipedAnimHitEffect(hActorRef, pArt));
                                                if (!object[i].spHitEffect.pPtr)
                                                    { BGSArtObject* pArt2 = object[i].pAddon->pArtObject; FUN_1401c7900(&object[i].spHitEffect, FUN_1401c6740(pActor, pArt2)); }
                                            }
                                            if (object[i].parent.pObject && object[i].parent.pObject->IsBoundObject())
                                                FUN_1401bd8b0(&object[i], FUN_1401c4cd0((BIPED_OBJECT)i, *pActor, pAttached->IsNode(), argstype, bFirstPerson, object[i].parent, &object[i].kHandleList));
                                            FUN_140042a70(&object[i].spPartClone, pAttached);
                                            CreateAnimationGraphManagerHolder((BIPED_OBJECT)i, *spactorRef);
                                            if (!refreshClothCache)
                                            {
                                                ClothRefreshVisitor_1401c6ac0 kVisitor = { this, &refreshClothCache };
                                                FUN_1401c6ac0(pAttached, kVisitor);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            bRetarget = bRetarget || (((unsigned int)(i - 32) <= 7 || i == 41) && object[i].spPartClone.pPtr);
        }

        if (bRetarget)
            FUN_14081d450(&spactorRef->kGraphHolder, true);
        if (refreshClothCache && pActor && pActor->pCurrentProcess)
            pActor->pCurrentProcess->RefreshClothExtraDataCache(*pActor);

        int iShield = FUN_1403f5f00(spactorRef);
        if (iShield != -1 && object[iShield].spPartClone.pPtr && object[iShield].parent.pObject && object[iShield].parent.pObject->cFormType == 0x1d && pActor->kState.unknown120())
            pActor->HideShield(true);
        FUN_140dae080(pActor, 0, 0);
    }


}
}   // namespace f4m_1401becb0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
