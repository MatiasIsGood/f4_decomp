// src/f4staging/f4blk_1402e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1402ed340
namespace f4m_1402ed340 {
extern uint8_t DAT_142c4bf38;
extern uint8_t DAT_142c700f8;
extern uint8_t DAT_142c70438;
extern uint8_t DAT_142c70488;
void FUN_14015fd60(uint8_t *);
void FUN_140324400(uint8_t *);
void FUN_141b427e0(uint8_t *);

void FUN_1402ed340(uint8_t *self)
{
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c700f8);
    *(uint8_t ***)(self + 0x68) = (uint8_t **)(&DAT_142c70438);
    *(uint8_t ***)(self + 0x78) = (uint8_t **)(&DAT_142c70488);
    *(uint8_t ***)(self + 200) = (uint8_t **)(&DAT_142c4bf38);
    *(uint8_t ***)(self + 0xc0) = (uint8_t **)(&DAT_142c4bf38);
    *(uint8_t ***)(self + 0xa8) = (uint8_t **)(&DAT_142c4bf38);
    FUN_14015fd60((uint8_t *)(self + 0x78));
    FUN_141b427e0((uint8_t *)(self + 0x70));
    *(uint8_t ***)(self + 0x68) = (uint8_t **)(&DAT_142c4bf38);
    FUN_140324400((uint8_t *)self);
    return;
}
}   // namespace f4m_1402ed340

// @f4 0x1402ed3c0
namespace f4m_1402ed3c0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402ed3c0(Obj* self) { return (Obj*)((char*)self + 0xd8); }
}   // namespace f4m_1402ed3c0

// @f4 0x1402ed3d0
namespace f4m_1402ed3d0 {
// src: PC_PDB_2019 0x1402ed3d0 (declaration types; members are read and written at byte offsets)

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_1402ed3d0(uint8_t* self)
{
    *(uint32_t*)(self + 0x138) = 1;
    *(uint64_t*)(self + 0xd8) = (uint64_t)0;
    *(uint64_t*)(self + 0xe0) = (uint64_t)0;
    *(uint64_t*)(self + 0xe8) = (uint64_t)0;
    *(uint64_t*)(self + 0xf0) = (uint64_t)0;
    *(uint64_t*)(self + 0xf8) = (uint64_t)0;
    *(uint64_t*)(self + 0x11c) = (uint64_t)0;
    *(uint64_t*)(self + 0x124) = (uint64_t)0;
    *(uint64_t*)(self + 0x12c) = (uint64_t)0;
    *(uint32_t*)(self + 0x134) = 0;
    *(uint64_t*)(self + 0x100) = (uint64_t)0;
    *(float*)(self + 0x108) = DAT_145c08da0;
    *(float*)(self + 0x10c) = DAT_145c08da4;
    ((float*)(self + 0x110))[0] = DAT_145c08da8;
    *(uint64_t*)(self + 0x114) = (uint64_t)0;
    *(uint64_t*)(self + 0x13c) = (uint64_t)0;
}
}   // namespace f4m_1402ed3d0

// @f4 0x1402ed470
namespace f4m_1402ed470 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_EITM = 0x4D544945,
    CHUNK_EAMT = 0x544D4145,
    CHUNK_MNAM = 0x4D414E4D,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class EnchantmentItem;
class TESImageSpaceModifier;

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class TESEnchantableForm
{
public:
    virtual ~TESEnchantableForm();

    EnchantmentItem* m_enchantment;     // 08
    uint16_t m_castingType;             // 10
    uint16_t m_amountOfEnchantment;     // 12
};

class BGSPreloadable
{
public:
    virtual ~BGSPreloadable();
};

class BGSImageSpaceModifiableForm
{
public:
    virtual ~BGSImageSpaceModifiableForm();

    TESImageSpaceModifier* m_imageSpaceModifier;    // 08
};

// DATA of an explosion.  src: modding community (BGSExplosionData)
struct BGSExplosionData
{
    uint8_t pad00[0x10];

    static void FUN_1402edfc0(TESFile* file, BGSExplosionData* data);   // reads DATA
};

class BGSExplosion : public TESBoundObject, public TESFullName, public TESModel, public TESEnchantableForm,
    public BGSPreloadable, public BGSImageSpaceModifiableForm
{
public:
    bool Load(TESFile* file);

    BGSExplosionData m_data;            // d8
};

// src: RTTI (BGSExplosion vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSExplosion::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x5a)
        return false;
    ClearData();
    FUN_140154520(file);
    FUN_140153d70(false);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_FULL:
            TESFullName::FUN_140159870(file);
            break;
        case CHUNK_MODL:
        case CHUNK_MODT:
            TESModel::FUN_1401600f0(file);
            break;
        case CHUNK_EITM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_enchantment = (EnchantmentItem*)(uintptr_t)formID;
            break;
        }
        case CHUNK_EAMT: {
            uint16_t amount = 0;
            file->FUN_1401317f0(&amount, 2);
            m_amountOfEnchantment = amount;
            break;
        }
        case CHUNK_MNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_imageSpaceModifier = (TESImageSpaceModifier*)(uintptr_t)formID;
            break;
        }
        case CHUNK_DATA:
            BGSExplosionData::FUN_1402edfc0(file, &m_data);
            break;
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_1402ed470

// @f4 0x1402ed750
namespace f4m_1402ed750 {
class TESFile;
class TESForm;
class TESBoundObject;
class TESObjectLIGH;
class BGSSoundDescriptorForm;
class BGSImpactDataSet;
class BGSProjectile;

extern TESForm* FUN_140152c90(uint32_t formID);
extern void FUN_140153d70(TESForm* form, bool initialized);
extern BGSSoundDescriptorForm* FUN_14082f6b0(uint32_t formID);

class TESForm {
public:
    virtual void InitItemImpl();

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    bool IsInitialized() const {
        return ((formFlags >> 3) & 1) != 0;
    }

    template <class T>
    void ResolveForm(T*& field) {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(field));
        if (formID != 0) {
            TESForm::AddCompileIndex(formID, GetFile(-1));
            field = dynamic_cast<T*>(FUN_140152c90(formID));
        }
    }

    void ResolveSound(BGSSoundDescriptorForm*& field) {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(field));
        if (formID != 0) {
            TESForm::AddCompileIndex(formID, GetFile(-1));
            field = FUN_14082f6b0(formID);
        }
    }

    uint8_t pad08[0x08];
    uint32_t formFlags;
    uint8_t pad14[0x0C];
};

class TESBoundObject : public TESForm {};
class TESObjectLIGH : public TESForm {};
class BGSImpactDataSet : public TESForm {};
class BGSProjectile : public TESForm {};

struct BGSExplosionData {
    TESObjectLIGH* light;
    BGSSoundDescriptorForm* sound1;
    BGSSoundDescriptorForm* sound2;
    BGSImpactDataSet* impactDataSet;
    TESBoundObject* impactPlacedObject;
    BGSProjectile* spawnProjectile;
    uint8_t pad30[0x1C];
    float innerRadius;
    float outerRadius;
};

class BGSExplosion : public TESBoundObject {
public:
    virtual void InitItemImpl();

    uint8_t pad20[0xB8];
    BGSExplosionData data;
};

static inline float MaxFloat(float a, float b) {
    return (a > b) ? a : b;
}

// src: RTTI (BGSExplosion, virtual function slot 22; modding community: TESForm::InitItemImpl)
void BGSExplosion::InitItemImpl() {
    if (IsInitialized()) {
        return;
    }

    data.outerRadius = MaxFloat(data.innerRadius, data.outerRadius);

    ResolveForm(data.light);
    ResolveSound(data.sound1);
    ResolveSound(data.sound2);
    ResolveForm(data.impactDataSet);
    ResolveForm(data.impactPlacedObject);
    ResolveForm(data.spawnProjectile);

    FUN_140153d70(this, true);
}
}   // namespace f4m_1402ed750

// @f4 0x1402edae0
namespace f4m_1402edae0 {
// Releases the explosion's cloned 3D through TESObject's version, unless bit 5 of the explosion's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
};

// src: RTTI (Explosion), flags after CommonLibF4 TESObjectREFRs.h
class Explosion : public TESObjectREFR
{
public:
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown008[0x5F0];
    uint32_t flags;   // 5F8
};

// src: RTTI (TESObject)
class TESObject
{
public:
    virtual ~TESObject();

    void FUN_1403235d0(TESObjectREFR* requester);   // TESObject::UnClone3D (src: CommonLibF4 TESForms.h, TESObject slot 4F)
};

// src: RTTI (BGSExplosion; TESObject's line first)
class BGSExplosion : public TESObject
{
public:
    void UnClone3D(TESObjectREFR* requester);   // src: CommonLibF4 TESForms.h (TESObject slot 4F; vtable from the f4decomp symbol map)
};

void BGSExplosion::UnClone3D(TESObjectREFR* requester)
{
    if (!static_cast<Explosion*>(requester)->IsFlagSet(5))
        FUN_1403235d0(requester);
}
}   // namespace f4m_1402edae0

// @f4 0x1402edb00
namespace f4m_1402edb00 {
struct Object;

struct Object
{
	char pad00[0x138];
	unsigned int u138;
};

void FUN_14065cb60(unsigned int, float);

void FUN_1402edb00(Object* apThis)
{
	FUN_14065cb60(apThis->u138, 1.0f);
}
}   // namespace f4m_1402edb00

// @f4 0x1402edb20
namespace f4m_1402edb20 {
// An object with 32-bit flags at +0x134.  src: reasoned name
struct Flags {
    char unknown000[0x134];
    uint32_t bits;

    void FUN_1402edb20(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::FUN_1402edb20(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace f4m_1402edb20

// @f4 0x1402edb40
namespace f4m_1402edb40 {
uint64_t FUN_1404ace70(uint64_t);

uint64_t FUN_1402edb40(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf0);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FUN_1404ace70(value1);
        if (!(callResult1 == 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x68);
            return value3;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1402edb40

// @f4 0x1402edb90
namespace f4m_1402edb90 {
extern "C" int FUN_141b42170(void* self);
extern "C" void FUN_1402eb200(void* self);

extern "C" void FUN_1402edb90(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (FUN_141b42170(p + 0x80)) {
        void** obj = reinterpret_cast<void**>(p + 0x78);
        void** vtable = reinterpret_cast<void**>(*obj);
        typedef void* (__fastcall *VFunc)(void*);
        void* result = reinterpret_cast<VFunc>(vtable[7])(obj);
        FUN_1402eb200(result);
    }
}
}   // namespace f4m_1402edb90

// @f4 0x1402edbd0
namespace f4m_1402edbd0 {
// addr: 0x1402edbd0
// src: reasoned name, PC_PDB_2019 0x1402edbd0
// BGSExplosion::QueueModelsImpl: the explosion queues its own model, hands the
// request on to the object it is attached to, and queues the model of the
// shared default explosion. The preload interface this virtual belongs to sits
// 0xc0 bytes into the form, after the object and model bases.

// IO_TASK_PRIORITY
enum IO_TASK_PRIORITY_1402edbd0
{
    kPriorityLow_1402edbd0 = 0
};

// ENUM_LOD_MULT
enum ENUM_LOD_MULT_1402edbd0
{
    kLODMultNone_1402edbd0 = 0
};

// BSFixedString
class BSFixedString_1402edbd0
{
public:
    // QLength
    unsigned int FUN_141b42170() const;

    const char* pString;
};

// TESObject
class TESObject_1402edbd0
{
public:
    virtual ~TESObject_1402edbd0();
    char pad08[0x70];
};

// TESModel
class TESModel_1402edbd0
{
public:
    virtual ~TESModel_1402edbd0();
    BSFixedString_1402edbd0 Name;   // 0x08
    char pad10[0x38];
};

class QueuedFile_1402edbd0;
class TBO_InstanceData_1402edbd0;

// BSModelDB::DBTraits::ArgsType
struct ArgsType_1402edbd0
{
    ArgsType_1402edbd0(uint32_t auiLODMult) : uiLODMult(auiLODMult), uiUnk04(0)
    {
        bFlag0 = true;
        bFlag1 = false;
        bFlag2 = true;
        bFlag3 = true;
        bFlag4 = true;
        bFlag5 = true;
    }

    uint32_t uiLODMult;   // 0x00
    uint32_t uiUnk04;     // 0x04
    uint8_t bFlag0 : 1;   // 0x08
    uint8_t bFlag1 : 1;
    uint8_t bFlag2 : 1;
    uint8_t bFlag3 : 1;
    uint8_t bFlag4 : 1;
    uint8_t bFlag5 : 1;
};

// TESModelDB::TESQueuedHandles
class TESQueuedHandles_1402edbd0
{
public:
    // AddRequest
    void FUN_1401376b0(TESModel_1402edbd0* apModel, const ArgsType_1402edbd0& arArgs);
};

// BSTSmartPointer<AnimationSystemUtils::TESModelAndAnimationHandles>
class HandlesPointer_1402edbd0
{
public:
    TESQueuedHandles_1402edbd0* operator->() const
    {
        return pObject;
    }

    TESQueuedHandles_1402edbd0* pObject;
};

// BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>
class QueuedCollection_1402edbd0
{
public:
    // operator->
    const HandlesPointer_1402edbd0& FUN_14007a5e0();
};

// The object an explosion is attached to; its queue interface sits at +0x20.
class QueueModelsTarget_1402edbd0
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void QueueModelsImpl(QueuedCollection_1402edbd0& arQueued, IO_TASK_PRIORITY_1402edbd0 aePriority,
                                 QueuedFile_1402edbd0* apParent, const TBO_InstanceData_1402edbd0* apInstance);
};

class QueueModelsHolder_1402edbd0
{
public:
    char pad00[0x20];
    QueueModelsTarget_1402edbd0 Target;   // 0x20
};

// The model preload interface.
class BSResourcePreload_1402edbd0
{
public:
    virtual void Slot00();
    virtual void FUN_1402edbd0(QueuedCollection_1402edbd0& arQueued, IO_TASK_PRIORITY_1402edbd0 aePriority,
                               QueuedFile_1402edbd0* apParent, const TBO_InstanceData_1402edbd0*) = 0;
    char pad08[0x28];
    QueueModelsHolder_1402edbd0* pHolder;   // 0x30
};

// TES
class TES_1402edbd0
{
public:
    // GetLODMult
    static ENUM_LOD_MULT_1402edbd0 FUN_1400fead0(TESObject_1402edbd0* apObject);
};

// BGSExplosion
class BGSExplosion_1402edbd0 : public TESObject_1402edbd0, public TESModel_1402edbd0, public BSResourcePreload_1402edbd0
{
public:
    virtual void FUN_1402edbd0(QueuedCollection_1402edbd0& arQueued, IO_TASK_PRIORITY_1402edbd0 aePriority,
                               QueuedFile_1402edbd0* apParent, const TBO_InstanceData_1402edbd0*);
};

// The shared default explosion.
extern BGSExplosion_1402edbd0* DAT_1459d6f88;

void BGSExplosion_1402edbd0::FUN_1402edbd0(QueuedCollection_1402edbd0& arQueued, IO_TASK_PRIORITY_1402edbd0 aePriority,
                                           QueuedFile_1402edbd0* apParent, const TBO_InstanceData_1402edbd0*)
{
    if (Name.FUN_141b42170() != 0)
        arQueued.FUN_14007a5e0()->FUN_1401376b0(this, ArgsType_1402edbd0(TES_1402edbd0::FUN_1400fead0(this)));

    if (pHolder)
        pHolder->Target.QueueModelsImpl(arQueued, aePriority, apParent, 0);

    BGSExplosion_1402edbd0* pShared = DAT_1459d6f88;
    if (pShared)
        arQueued.FUN_14007a5e0()->FUN_1401376b0(pShared, ArgsType_1402edbd0(TES_1402edbd0::FUN_1400fead0(this)));
}
}   // namespace f4m_1402edbd0

// @f4 0x1402edcf0
namespace f4m_1402edcf0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402edcf0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402edcf0

// @f4 0x1402edd70
namespace f4m_1402edd70 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402edd70(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402edd70

// @f4 0x1402ede00
namespace f4m_1402ede00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402ede00(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402ede00

// @f4 0x1402ede50
namespace f4m_1402ede50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402ede50(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402ede50

// @f4 0x1402eded0
namespace f4m_1402eded0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402eded0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402eded0

// @f4 0x1402edef0
namespace f4m_1402edef0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402edef0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402edef0

// @f4 0x1402edfc0
namespace f4m_1402edfc0 {
struct PluginFile;
struct RecordDestination;

struct ChunkView
{
    void* data;
    uint16_t type;
};

struct ScratchBuffer
{
    void* data;
    uint32_t length;
    ChunkView view;
};

struct PluginFile
{
    uint8_t readerState[0x2b0];
    uint16_t chunkType;
    uint8_t chunkState[6];
    uint32_t chunkLength;

    bool FUN_1402edfc0(RecordDestination* destination);
};

void FUN_141b47f50(ScratchBuffer* buffer);
void FUN_141b47fb0(ScratchBuffer* buffer);
bool FUN_1401317f0(PluginFile* reader, void* destination, uint32_t bytes);
void FUN_1402ecbe0(RecordDestination* destination, ScratchBuffer* buffer);

inline bool ReadChunk(PluginFile* reader, const ChunkView& view, uint32_t bytes)
{
    return FUN_1401317f0(reader, view.data, bytes);
}

bool PluginFile::FUN_1402edfc0(RecordDestination* destination)
{
    ScratchBuffer buffer;
    buffer.length = chunkLength;
    FUN_141b47f50(&buffer);

    buffer.view.data = buffer.data;
    buffer.view.type = chunkType;
    const bool loaded = ReadChunk(this, buffer.view, buffer.length);
    if (loaded)
    {
        FUN_1402ecbe0(destination, &buffer);
    }
    FUN_141b47fb0(&buffer);
    return loaded;
}
}   // namespace f4m_1402edfc0
