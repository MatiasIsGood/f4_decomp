// src/f4staging/f4blk_140480000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140489cd0
namespace f4m_140489cd0 {
struct TESWaterForm;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct TESWaterForm
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0x3f];
    unsigned char m68; // +0x68
    uint8_t pad69[0xf];
    unsigned char m78; // +0x78
    uint8_t pad79[0xf];
    unsigned char m88; // +0x88
    uint8_t pad89[0x147];
    Object2* m1d0; // +0x1d0
    Object3* m1d8; // +0x1d8
    Object4* m1e0; // +0x1e0
    Object5* pPlaceableAutoWater; // +0x1e8
    Object6* pPlaceableLODWater; // +0x1f0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void* vf0(int);
};

struct Object6
{
    virtual void* vf0(int);
};


extern unsigned char DAT_142c4bf38[];
extern unsigned char DAT_142c8a028[];
extern unsigned char DAT_142c8a288[];
void FUN_140152030(void*);
void* FUN_1401690c0(void*);
void* FUN_141b427e0(void*);

void FUN_140489cd0(TESWaterForm* apThis)
{
    apThis->m0 = DAT_142c8a028;
    apThis->m20 = DAT_142c8a288;
    if (apThis->m1d0 != 0)
    {
        Object2* value = apThis->m1d0;
        apThis->m1d0 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m1d8 != 0)
    {
        Object3* value3 = apThis->m1d8;
        apThis->m1d8 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apThis->m1e0 != 0)
    {
        Object4* value5 = apThis->m1e0;
        apThis->m1e0 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apThis->pPlaceableAutoWater != 0)
    {
        apThis->pPlaceableAutoWater->vf0(1);
    }
    Object6* value8 = apThis->pPlaceableLODWater;
    apThis->pPlaceableAutoWater = 0;
    if (value8 != 0)
    {
        value8->vf0(1);
    }
    Object4* value10 = apThis->m1e0;
    apThis->pPlaceableLODWater = 0;
    if (value10 != 0)
    {
        if (_InterlockedDecrement((long*)&value10->m8) == 0)
        {
            value10->vf1();
        }
    }
    if (apThis->m1d8 != 0)
    {
        Object3* value12 = apThis->m1d8;
        if (_InterlockedDecrement((long*)&apThis->m1d8->m8) == 0)
        {
            value12->vf1();
        }
    }
    if (apThis->m1d0 != 0)
    {
        Object2* value14 = apThis->m1d0;
        if (_InterlockedDecrement((long*)&apThis->m1d0->m8) == 0)
        {
            value14->vf1();
        }
    }
    FUN_1401690c0(&apThis->m88);
    FUN_1401690c0(&apThis->m78);
    FUN_1401690c0(&apThis->m68);
    FUN_141b427e0(&apThis->m28);
    apThis->m20 = DAT_142c4bf38;
    FUN_140152030(apThis);
}
}   // namespace f4m_140489cd0

// @f4 0x140489e30
namespace f4m_140489e30 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Sub_140489e30;

void FUN_140488470(Sub_140489e30* sub);

struct Sub_140489e30
{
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint32_t rawX;
    uint32_t rawY;
    uint32_t rawZ;
    float posX;
    float posY;
    float posZ;
};

struct Object_140489e30
{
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
    uint8_t unk98;
    uint8_t unk98_hi;
    uint16_t unk9a;
    uint32_t unk9c;
    uint64_t unka0;
    uint64_t unka8;
    Sub_140489e30 sub;
};

void FUN_140489e30(Object_140489e30* object)
{
    object->unk98 = 0x4b; object->unk98_hi = 0x0;
    object->unka8 = 0;
    object->unka0 = 0;
    object->sub.unk158 = 0;
    object->sub.posX = DAT_145c08da0;
    object->sub.posY = DAT_145c08da4;
    object->sub.posZ = DAT_145c08da8;
    (&object->sub.rawX)[0] = *(uint32_t*)&object->sub.posX;
    object->sub.rawY = *(uint32_t*)&object->sub.posY;
    object->sub.rawZ = *(uint32_t*)&object->sub.posZ;
    FUN_140488470(&object->sub);
    object->sub.unkd0 = 0;
    object->sub.unkd8 = 0;
    object->sub.unke0 = 0;
}
}   // namespace f4m_140489e30

// @f4 0x140489ef0
namespace f4m_140489ef0 {
class TESFile
{
public:
    int32_t lastError;
    TESFile* parent;
    unsigned char threadFileMap[0x30];
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};

struct ScratchChunk
{
    void* data;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};

struct WaterTexture
{
    void* textureClass;
    const char* textureName;
};

struct WaterVisuals
{
    float depth;
    uint32_t shallowColor;
    uint32_t deepColor;
    float colorRanges[2];
    float depthAlphas[2];
    float alphaRanges[2];
    uint32_t underwaterColor;
    float underwaterFog[3];
    float normalMagnitudes[3];
    float reflectivity;
    float fresnel;
    float surfaceFalloff;
    float displacement[5];
    uint32_t reflectionColor;
    float sunSpecular[2];
    float sunSparkle[2];
    float interiorSpecular[3];
    float noiseWindDirections[3];
    float noiseWindSpeeds[3];
    float noiseAmplitudes[3];
    float noiseScales[3];
    float noiseFalloffs[3];
    float silt;
    uint32_t lightSilt;
    uint32_t darkSilt;
};

struct FullName
{
    void** dispatch;
    const char* name;
};

struct WaterVelocity
{
    float x, y, z;
};

struct Water : ObjectForm, FullName
{
    bool FUN_140489ef0(TESFile* file);
    uint64_t waterState30;
    uint64_t waterState38;
    uint64_t waterState40;
    uint64_t waterState48;
    uint64_t waterState50;
    uint64_t waterState58;
    uint64_t waterState60;
    WaterTexture noiseTextures[3];
    unsigned char opacity, flags;

    uint64_t material;
    uint64_t ambientSound;
    WaterVisuals visuals;
    uint64_t waterState178;
    uint64_t variations[3];
    uint64_t waterState198;
    uint64_t waterState1A0;
    uint64_t waterState1A8;
    uint64_t waterState1B0;
    uint64_t waterState1B8;
    uint64_t consumeSpell;
    uint64_t contactSpell;
    uint64_t waterState1D0;
    uint64_t waterState1D8;
    uint64_t waterState1E0;
    uint64_t waterState1E8;
    uint64_t waterState1F0;
    uint64_t waterState1F8;
    uint64_t waterState200;
    uint64_t imageSpace;
    WaterVelocity linearVelocity, angularVelocity;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
void FUN_140154520(Water*, TESFile*);
int32_t FUN_1401316e0(TESFile*);
bool FUN_140131730(TESFile*);
bool FUN_1401317f0(TESFile*, void*, uint32_t);
void FUN_140154230(Water*, TESFile*);
void FUN_141b0ecc0(ScratchChunk*, uint64_t, uint64_t);
void FUN_141b0ed40(ScratchChunk*);
void FUN_140051400(void*, TESFile*);
void FUN_1401544d0(Water*, TESFile*);

unsigned char FUN_1401312a0(TESFile*);
void FUN_140153d70(Water*, bool);
void FUN_140159870(FullName*, TESFile*);
void FUN_140169570(WaterTexture*, TESFile*);
bool FUN_14048b500(TESFile*, WaterVisuals*);
enum SubrecordType
{
    kVMAD = 0x44414d56,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450,
    kDATA = 0x41544144,
    kDNAM = 0x4d414e44,
    kFULL = 0x4c4c5546,
    kNAM0 = 0x304d414e,
    kNAM1 = 0x314d414e,
    kNAM2 = 0x324d414e,
    kNAM3 = 0x334d414e,
    kNAM4 = 0x344d414e,
    kANAM = 0x4d414e41,
    kFNAM = 0x4d414e46,
    kGNAM = 0x4d414e47,
    kINAM = 0x4d414e49,
    kNNAM = 0x4d414e4e,
    kSNAM = 0x4d414e53,
    kTNAM = 0x4d414e54,
    kXNAM = 0x4d414e58,
    kYNAM = 0x4d414e59
};
struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

bool Water::FUN_140489ef0(TESFile* file)
{
    if (FUN_1401312a0(file) != 87)
        return false;
    FUN_140154520(this, file);
    FUN_140153d70(this, false);
    int32_t chunk = FUN_1401316e0(file);
    typedef void (*ReadComponent)(Water*, TESFile*);
    typedef void (*SetEditorID)(Water*, const char*);
    typedef void* (*GetObjectTemplate)(Water*);
    while (chunk) {
        switch (chunk) {
        case kVMAD:
            FUN_140154230(this, file);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, file);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk text;
            FUN_141b0ecc0(&text, file->chunkSize, 8);
            char* name = static_cast<char*>(text.data);
            FUN_1401317f0(file, name, file->chunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            FUN_141b0ed40(&text);
            context.Leave();
            break;
        }
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                FUN_140051400(objectTemplate, file);
            break;
        }
        case kSTCP:
            FUN_1401544d0(this, file);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, file);
            break;

        case kFULL:
            FUN_140159870(static_cast<FullName*>(this), file);
            break;
        case kDATA:
        case kDNAM:
            if (file->chunkSize > 2)
                FUN_14048b500(file, &visuals);
            break;
        case kNNAM:
            FUN_140169570(&noiseTextures[0], file);
            FUN_140169570(&noiseTextures[1], file);
            FUN_140169570(&noiseTextures[2], file);
            break;
        case kNAM2:
            FUN_140169570(&noiseTextures[0], file);
            break;
        case kNAM3:
            FUN_140169570(&noiseTextures[1], file);
            break;
        case kNAM4:
            FUN_140169570(&noiseTextures[2], file);
            break;
        case kNAM0: {
            WaterVelocity velocity;
            FUN_1401317f0(file, &velocity, sizeof(velocity));
            linearVelocity.x = velocity.x;
            linearVelocity.y = velocity.y;
            linearVelocity.z = velocity.z;
            break;
        }
        case kNAM1: {
            WaterVelocity velocity;
            FUN_1401317f0(file, &velocity, sizeof(velocity));
            angularVelocity.x = velocity.x;
            angularVelocity.y = velocity.y;
            angularVelocity.z = velocity.z;
            break;
        }
        case kANAM:
            FUN_1401317f0(file, &opacity, sizeof(opacity));
            break;
        case kFNAM:
            FUN_1401317f0(file, &flags, sizeof(flags));
            break;
        case kTNAM: {
            uint32_t formID = 0;
            FUN_1401317f0(file, &formID, sizeof(formID));
            material = formID;
            break;
        }
        case kSNAM: {
            uint32_t formID = 0;
            FUN_1401317f0(file, &formID, sizeof(formID));
            ambientSound = formID;
            break;
        }
        case kINAM: {
            uint32_t formID = 0;
            FUN_1401317f0(file, &formID, sizeof(formID));
            imageSpace = formID;
            break;
        }
        case kXNAM: {
            uint32_t formID = 0;
            FUN_1401317f0(file, &formID, sizeof(formID));
            consumeSpell = formID;
            break;
        }
        case kYNAM: {
            uint32_t formID = 0;
            FUN_1401317f0(file, &formID, sizeof(formID));
            contactSpell = formID;
            break;
        }
        case kGNAM: {
            uint32_t formIDs[3];
            FUN_1401317f0(file, formIDs, sizeof(formIDs));
            variations[0] = formIDs[0];
            variations[1] = formIDs[1];
            variations[2] = formIDs[2];
            break;
        }
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }

    return true;
}
}   // namespace f4m_140489ef0
