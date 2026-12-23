// src/f4staging/f4blk_1402e0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1402ed140
namespace f4m_1402ed140 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }
    float x, y, z;
};
extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    uint64_t SourceFiles;          // 08
    uint32_t iFormFlags;           // 10
    uint32_t iFormID;              // 14
    uint16_t sInGameFormFlags;     // 18
    uint8_t cFormType;             // 1a
};

class TESBoundObject : public TESForm {
public:
    TESBoundObject();
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

class BGSLocalizedString {
public:
    BGSLocalizedString();
    void* pData;
};

class TESFullName : public BaseFormComponent {
public:
    TESFullName() {}
    BGSLocalizedString sFullName;   // 08
};

class TESModel : public BaseFormComponent {
public:
    TESModel();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class TESEnchantableForm : public BaseFormComponent {
public:
    TESEnchantableForm();
    uint64_t pFormEnchanting;       // 08
    uint16_t usAmountofEnchantment; // 10
};

class BGSPreloadable : public BaseFormComponent {
public:
    BGSPreloadable() {}
};

class TESImageSpaceModifiableForm : public BaseFormComponent {
public:
    TESImageSpaceModifiableForm();
    uint64_t pFormImageSpaceModifying;   // 08
};

class TESObjectLIGH;
class BGSSoundDescriptorForm;
class BGSImpactDataSet;
class BGSProjectile;

struct BGSExplosionData {
    BGSExplosionData()
        { Clear(); }
    void Clear() {
        pLight = 0;
        pSound1 = 0;
        pSound2 = 0;
        pImpactDataSet = 0;
        pImpactPlacedObject = 0;
        fForce = 0;
        fDamage = 0;
        fInnerRadius = 0;
        fOuterRadius = 0;
        fImageSpaceRadius = 0;
        fVerticalOffsetMult = 0;
        uiFlags = 0;
        pSpawnProjectile = 0;
        eSoundLevel = 1;
        ProjectileVector = DAT_145c08da0;
        fProjectileSpread = 0;
        uiProjectileCount = 0;
        fPlacedObjectAutoFadeDelay = 0;
        uiStagger = 0;
    }
    TESObjectLIGH* pLight;                  // 00
    BGSSoundDescriptorForm* pSound1;        // 08
    BGSSoundDescriptorForm* pSound2;        // 10
    BGSImpactDataSet* pImpactDataSet;       // 18
    TESBoundObject* pImpactPlacedObject;    // 20
    BGSProjectile* pSpawnProjectile;        // 28
    NiPoint3 ProjectileVector;              // 30
    float fProjectileSpread;                // 3c
    uint32_t uiProjectileCount;             // 40
    float fForce;                           // 44
    float fDamage;                          // 48
    float fInnerRadius;                     // 4c
    float fOuterRadius;                     // 50
    float fImageSpaceRadius;                // 54
    float fVerticalOffsetMult;              // 58
    uint32_t uiFlags;                       // 5c
    uint32_t eSoundLevel;                   // 60
    float fPlacedObjectAutoFadeDelay;       // 64
    uint32_t uiStagger;                     // 68
};

class BGSExplosion : public TESBoundObject, public TESFullName, public TESModel, public TESEnchantableForm, public BGSPreloadable, public TESImageSpaceModifiableForm {
public:
    BGSExplosion();
    ~BGSExplosion();
    BGSExplosionData Data;   // d8
};

// src: PC_PDB_2019 0x1402ed140
BGSExplosion::BGSExplosion() {
    cFormType = 0x5a;
    Data.Clear();
    usAmountofEnchantment = 1;
}
}   // namespace f4m_1402ed140

// @f4 0x1402ed960
namespace f4m_1402ed960 {
class NiNode;
class NiAVObject;
struct NiCloningProcess;
class TESObjectREFR;
struct ModelArgs;
template<class T> class NiPointer;

extern unsigned char DAT_1436d8ca8[];
extern unsigned char DAT_1436d8cac[];
extern unsigned char DAT_1438488fc;
extern unsigned __int64 DAT_1459d6f88;
extern unsigned DAT_145c08ea0;

extern "C" void FUN_140195230(void* table);
extern "C" void FUN_1401952f0(void* table);
extern "C" void FUN_140325560(void* self, TESObjectREFR* requester, NiPointer<NiAVObject>& result, bool deep);
extern "C" NiAVObject* FUN_141b94be0(NiAVObject* obj, NiCloningProcess& process);
extern "C" int FUN_141c8e0c0(const char* path, NiPointer<NiNode>& node, const ModelArgs& args);

template<class T> class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
        {
            long remaining = _InterlockedDecrement(&object->refCount);
            if (remaining == 0)
            {
                void** vtable = *(void***)object;
                ((void (*)(T*))vtable[1])(object);
            }
        }
    }

    NiPointer& operator=(T* p)
    {
        T* old = m_pObject;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            m_pObject = p;
            if (old)
            {
                long remaining = _InterlockedDecrement(&old->refCount);
                if (remaining == 0)
                {
                    void** vtable = *(void***)old;
                    ((void (*)(T*))vtable[1])(old);
                }
            }
        }
        return *this;
    }
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

class NiObject : public NiRefObject
{
public:
    NiAVObject* Clone(NiCloningProcess& process);
};

class NiAVObject : public NiObject
{
public:
};

class NiNode : public NiAVObject
{
public:
};

struct CloneTable
{
    char prefix[4];
    unsigned int size;
    unsigned int freeSlots;
    unsigned int lastFree;
    void* terminator;
    char gap[8];
    void* table;
};

struct CloneMap
{
    char prefix[8];
    CloneTable table;
};

struct NiCloningProcess
{
    CloneMap cloneMap;
    CloneMap processMap;
    unsigned int copyType;
    char appendChar;
    char gap[3];
    float scaleX;
    float scaleY;
    float scaleZ;

    NiCloningProcess()
    {
        cloneMap.table.size = 0;
        cloneMap.table.freeSlots = 0;
        cloneMap.table.terminator = (void*)DAT_1436d8ca8;
        cloneMap.table.lastFree = 0;
        processMap.table.terminator = (void*)DAT_1436d8cac;
        cloneMap.table.table = nullptr;
        copyType = DAT_145c08ea0;
        processMap.table.size = 0;
        processMap.table.freeSlots = 0;
        processMap.table.lastFree = 0;
        processMap.table.table = nullptr;
        scaleZ = 1.0f;
        appendChar = (char)DAT_1438488fc;
        scaleY = 1.0f;
        scaleX = 1.0f;
    }

    ~NiCloningProcess()
    {
        FUN_1401952f0(&processMap.table);
        FUN_140195230(&cloneMap.table);
    }
};

class TESObjectREFR
{
public:
    char gap[0x5F8];
    unsigned int flags;
};

inline bool HasWaterFlag(const TESObjectREFR* ref)
{
    unsigned int flags = ref->flags;
    return ((unsigned char)(flags >> 5) & 1) != 0;
}

class TESModel
{
public:
    virtual ~TESModel();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual const char* GetModel();
};

struct WaterExplosionHolder
{
    char gap[0x78];
    TESModel model;
};

class BGSExplosion
{
public:
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d, bool aDeepCopy);
};

struct ModelArgs
{
    unsigned int eLODFadeMult;
    unsigned int uiLoadLevel;
    unsigned char bPrepareAfterLoad : 1;
    unsigned char bFaceGenModel : 1;
    unsigned char bUseErrorMarker : 1;
    unsigned char bPerformProcess : 1;
    unsigned char bCreateFadeNode : 1;
    unsigned char bLoadTextures : 1;
};

// src: PC_PDB_2019 0x1402ed960
void BGSExplosion::Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d, bool aDeepCopy)
{
    arsp3d = (NiAVObject*)nullptr;

    if (!HasWaterFlag(apRequester))
    {
        FUN_140325560(this, apRequester, arsp3d, aDeepCopy);
    }
    else
    {
        const char* modelPath = ((WaterExplosionHolder*)DAT_1459d6f88)->model.GetModel();
        NiPointer<NiNode> sploadedArt;

        ModelArgs arArgs;
        arArgs.eLODFadeMult = 0;
        arArgs.uiLoadLevel = 0;
        arArgs.bPrepareAfterLoad = 1;
        arArgs.bFaceGenModel = 0;
        arArgs.bUseErrorMarker = 1;
        arArgs.bPerformProcess = 1;
        arArgs.bCreateFadeNode = 0;
        arArgs.bLoadTextures = 1;

        FUN_141c8e0c0(modelPath, sploadedArt, arArgs);

        if (sploadedArt.m_pObject)
        {
            NiCloningProcess cloneData;
            arsp3d = FUN_141b94be0(sploadedArt.m_pObject, cloneData);
        }
    }
}
}   // namespace f4m_1402ed960
