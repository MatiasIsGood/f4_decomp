// src/f4staging/f4blk_140400000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140402270
namespace f4m_140402270 {
extern void* DAT_145ac64f0;
void FUN_140d5c590(void*, void*, void*);

void FUN_140402270(void* apArg1, void* apArg2)
{
    FUN_140d5c590(DAT_145ac64f0, apArg1, apArg2);
}
}   // namespace f4m_140402270

// @f4 0x140402290
namespace f4m_140402290 {
extern "C" void* DAT_145ac64f0;
extern "C" void FUN_140d5c590(void* self, void* a, void* b);

extern "C" void FUN_140402290(void* a, void* b, void* c, void* d)
{
    struct Local {
        void* p20;
        void* p28;
        void* p30;
        uint64_t q38;
        uint32_t d40;
        uint8_t b44;
    } local;
    local.p20 = b;
    local.p28 = c;
    local.q38 = 0;
    local.d40 = 0;
    local.b44 = 0;
    local.p30 = d;
    FUN_140d5c590(DAT_145ac64f0, a, &local);
}
}   // namespace f4m_140402290

// @f4 0x1404022e0
namespace f4m_1404022e0 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    struct {
        uint32_t : 24;
        uint32_t destructible : 1;
        uint32_t : 1;
        uint32_t invertVATSTarget : 1;
    } flags;
    bool InvertsVATSTarget() const { return flags.invertVATSTarget != 0; }
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};
class DestructibleObjectData {
public:
    uint32_t health;
    uint8_t stageCount;
    uint8_t flags;
};
class BGSDestructibleObjectForm {
public:
    virtual ~BGSDestructibleObjectForm();
    DestructibleObjectData* data;
    static BGSDestructibleObjectForm* GetDestructionForm(TESForm*);
};
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm {
public:
    TESBoundObject* BaseObject() const {
        return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const char*>(this) + 0xe0);
    }
    bool GetVATStarget();
};

// src: PC_PDB_2019 0x1404022e0
bool TESObjectREFR::GetVATStarget()
{
    bool targetable = false;
    if (flags.destructible) {
        BGSDestructibleObjectForm* destructible = BGSDestructibleObjectForm::GetDestructionForm(BaseObject());
        if (destructible)
            targetable = destructible->data && (destructible->data->flags & 1) > 0;
        if (InvertsVATSTarget())
            targetable = !targetable;
    }
    return targetable;
}
}   // namespace f4m_1404022e0

// @f4 0x140402350
namespace f4m_140402350 {
class TESObjectREFR;

bool FUN_140402350(const TESObjectREFR*)
{
    return false;
}
}   // namespace f4m_140402350

// @f4 0x140402360
namespace f4m_140402360 {
// A point in space.  src: Gamebryo naming
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) throw() : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

class TESObjectCELL;
bool FUN_1403b4b60(TESObjectCELL* cell, const NiPoint3* position, float* height) throw();

// src: RTTI
class TESObjectREFR {
public:
    bool FUN_140402360() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    TESObjectCELL* parentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    NiPoint3 position;
};

void FUN_14040c060(TESObjectREFR* reference, const NiPoint3* position) throw();

// Moves the reference to the height its cell reports for where it stands; false when there is no cell or no height.
bool TESObjectREFR::FUN_140402360() throw()
{
    TESObjectCELL* cell = parentCell;
    if (cell) {
        NiPoint3 point(position);
        float height;
        if (FUN_1403b4b60(cell, &point, &height)) {
            point.z = height;
            FUN_14040c060(this, &point);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140402360

// @f4 0x140402520
namespace f4m_140402520 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;
class NiAVObject;
class TESObjectCELL;

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const throw();

    void* pHead;
    void* ppTail;
    void* pPresence;
};

// src: PC_PDB_2019 (ExtraDataList: the base list at 0x8, its lock at 0x20)
class ExtraDataList;

namespace BGSWaterCollisionManager
{
    class BGSWaterUpdateI;
}

class ExtraDataList
{
public:
    virtual ~ExtraDataList();

    BGSWaterCollisionManager::BGSWaterUpdateI* GetWater() const;
    void SetWater(BGSWaterCollisionManager::BGSWaterUpdateI* apWater);

    BaseExtraList kList;                    // 0x08
    mutable BSReadWriteLock kExtraRWLock;   // 0x20
};

class TESObjectREFR;

// A listener told when the reference's physics goes away (names assumed).
class HavokDetachListener
{
public:
    virtual ~HavokDetachListener();
    virtual void unresolved_vfunc_1();
    virtual void OnDetachHavok(TESObjectREFR* apRef);   // slot 2 (+0x10)

    HavokDetachListener* pNext;   // 0x08
};

// The extra data of type 0x16: its listeners at 0x18 (names assumed).
class ExtraHavokDetachListeners
{
public:
    char cExtraData[0x18];
    HavokDetachListener* pListeners;   // 0x18
};

enum
{
    EXTRA_HAVOK_DETACH_LISTENERS = 0x16,
    FORM_TYPE_ACOUSTIC_SPACE = 0x13
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    void RemoveWaterObject(BGSWaterCollisionManager::BGSWaterUpdateI& arWater);
};

// src: PC_PDB_2019 (TESForm: its form type at 0x1a)
class TESForm
{
public:
    char cData00[0x1a];
    unsigned char ucFormType;   // 0x1a
};

// src: PC_PDB_2019 (LOADED_REF_DATA: its flags at 0x20)
struct LOADED_REF_DATA
{
    char cData00[0x20];
    unsigned short usFlags;   // 0x20: bit 0 = the physics is attached (name assumed)
};

namespace TESAudio
{
    void ExitAcousticSpaceBound(TESObjectREFR& arRef);
}

namespace BGSAcousticSpaceListener
{
    void Evict(TESObjectREFR& arRef);
}

// The visitor (a lambda in the game) that detaches the physics of each object of the scene graph.
struct DetachHavokVisitor
{
    bool bUnused;
};

bool FUN_1404238b0(NiAVObject* apRoot, DetachHavokVisitor& arVisitor);   // BSVisit::TraverseScenegraphAVObjects<lambda>

// src: PC_PDB_2019 (TESObjectREFR: Get3D in vtable slot 140; the parent cell at 0xb8, the base object at 0xe0, the
// loaded data at 0xf0, the extra data list at 0x100)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
    virtual bool DetachHavok(NiAVObject* ap3d);

    bool GeneratePhysicsSaveExtra();
    void ReleaseTriggers();

    // The detach listeners kept in the extra data, read under the list's lock.
    ExtraHavokDetachListeners* GetHavokDetachListeners() const
    {
        ExtraDataList* pList = spExtraList;
        BSAutoReadLock kLock(&pList->kExtraRWLock);
        return reinterpret_cast<ExtraHavokDetachListeners*>(pList->kList.GetExtraData(EXTRA_HAVOK_DETACH_LISTENERS));
    }

    char cRefData[0xb8 - 0x08];
    TESObjectCELL* pParentCell;          // 0xb8
    char cRefDataC0[0xe0 - 0xc0];
    TESForm* pObjectReference;           // 0xe0
    char cRefDataE8[0xf0 - 0xe8];
    LOADED_REF_DATA* pLoadedData;        // 0xf0
    char cRefDataF8[0x100 - 0xf8];
    ExtraDataList* spExtraList;          // 0x100
};

// Detaches the reference's physics: unless another object than its own 3D is given, it saves the physics state and
// releases what depends on it first.
// src: PC_PDB_2019 0x140402520
bool TESObjectREFR::DetachHavok(NiAVObject* ap3d)
{
    NiAVObject* pCurrent3D = Get3D();
    const bool bOther3D = ap3d && pCurrent3D && pCurrent3D != ap3d;
    NiAVObject* p3D = ap3d ? ap3d : pCurrent3D;
    if (!bOther3D)
    {
        GeneratePhysicsSaveExtra();
        if (pObjectReference && pObjectReference->ucFormType == FORM_TYPE_ACOUSTIC_SPACE)
        {
            TESAudio::ExitAcousticSpaceBound(*this);
            BGSAcousticSpaceListener::Evict(*this);
        }
        ReleaseTriggers();
        BGSWaterCollisionManager::BGSWaterUpdateI* pWater = spExtraList->GetWater();
        if (pWater)
        {
            if (pParentCell)
                pParentCell->RemoveWaterObject(*pWater);
            spExtraList->SetWater(0);
        }
        ExtraHavokDetachListeners* pListeners = GetHavokDetachListeners();
        if (pListeners)
        {
            for (HavokDetachListener* pListener = pListeners->pListeners; pListener; pListener = pListener->pNext)
                pListener->OnDetachHavok(this);
        }
        if (pLoadedData)
            pLoadedData->usFlags &= ~1;
    }
    if (p3D)
    {
        DetachHavokVisitor kVisitor = {};
        FUN_1404238b0(p3D, kVisitor);
        return true;
    }
    return false;
}
}   // namespace f4m_140402520
