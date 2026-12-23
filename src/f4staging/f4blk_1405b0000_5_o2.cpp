// src/f4staging/f4blk_1405b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1405b5040
namespace f4m_1405b5040 {
// src: PC_PDB_2019 0x1405b5040 (function name)
// src: PDB 1.10.155 (class, member, method and enumerator names, bases, layouts)

class BGSColorForm;
class TESRace;

// src: PDB 1.10.155
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};

// src: PDB 1.10.155 (GetSex); a private stand-in until include/ has it
class TESActorBase
{
public:
    virtual ~TESActorBase();

    SEX GetSex() const;

private:
    uint8_t unknown008[0x1A8];
};

// src: PDB 1.10.155 (member, GetRace)
class TESRaceForm
{
public:
    virtual ~TESRaceForm();

    TESRace* GetRace() const { return pFormRace; }

private:
    TESRace* pFormRace;
};

// src: PDB 1.10.155 (members)
class TESRace
{
public:
    struct FaceRelatedData
    {
        uint8_t unknown000[0x28];
        BGSColorForm* pDefaultHairColor;
    };

    uint8_t unknown000[0x698];
    FaceRelatedData* pFaceRelatedData[2];
};

// src: PDB 1.10.155 (bases, members, GetHairColor)
class TESNPC : public TESActorBase, public TESRaceForm
{
public:
    struct HeadRelatedData
    {
        BGSColorForm* pHairColor;
    };

    const BGSColorForm* GetHairColor() const;

private:
    uint8_t unknown1c0[0x88];
    HeadRelatedData* pHeadRelatedData;
};

// The NPC's own hair colour when its head data has one, else the default hair colour of its race for its sex.
const BGSColorForm* TESNPC::GetHairColor() const
{
    const BGSColorForm* hairColor = pHeadRelatedData ? pHeadRelatedData->pHairColor : 0;
    if (!hairColor)
    {
        TESRace* race = GetRace();
        if (race)
        {
            TESRace::FaceRelatedData* faceData = race->pFaceRelatedData[GetSex()];
            hairColor = faceData ? faceData->pDefaultHairColor : 0;
        }
    }
    return hairColor;
}
}   // namespace f4m_1405b5040

// @f4 0x1405b50b0
namespace f4m_1405b50b0 {
struct Object;
struct Type1_248;
struct Result1;

struct Object
{
	char pad00[0x248];
	Type1_248* p248;
};

struct Type1_248
{
	unsigned __int64 u0;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

Type1_248* FUN_1405b50b0(Object* apThis, unsigned __int64 auiArg1)
{
	if (!apThis->p248)
	{
	if (auiArg1)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x18, 0, false));
	Result1* v0;
	if (r1)
	{
	r1->u0 = 0;
	r1->u8 = 0;
	r1->u10 = 0;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	apThis->p248 = (Type1_248*)v0;
	}
	}
	Type1_248* v1 = apThis->p248;
	if (v1)
	{
	v1->u0 = auiArg1;
	}
	return v1;
}
}   // namespace f4m_1405b50b0

// @f4 0x1405b5140
namespace f4m_1405b5140 {
// src: PC_PDB_2019 0x1405b5140

enum SEX
{
    MALE = 0,
    FEMALE = 1
};

struct BGSColorForm;

struct HeadRelatedData
{
    BGSColorForm* pHairColor;
    BGSColorForm* pFacialHairColor;
};

struct RaceHairDefaults
{
    char unknown00[0x28];
    BGSColorForm* pHairColor;
};

struct TESRace
{
    char unknown000[0x698];
    RaceHairDefaults* pHairDefaults[2];
};

struct TESNPC
{
    char unknown000[0x1b8];
    TESRace* pRace;
    char unknown1c0[0x248 - 0x1c0];
    HeadRelatedData* pHeadRelatedData;

    SEX GetSex();

    const BGSColorForm* GetFacialHairColorOnly() const
    {
        return pHeadRelatedData ? pHeadRelatedData->pFacialHairColor : 0;
    }

    const BGSColorForm* GetHairColor() const
    {
        const BGSColorForm* color = pHeadRelatedData ? pHeadRelatedData->pHairColor : 0;
        if (!color)
        {
            TESRace* race = pRace;
            if (race)
            {
                RaceHairDefaults* defaults = race->pHairDefaults[const_cast<TESNPC*>(this)->GetSex()];
                color = defaults ? defaults->pHairColor : 0;
            }
        }
        return color;
    }

    const BGSColorForm* FUN_1405b5140() const;
};

const BGSColorForm* TESNPC::FUN_1405b5140() const
{
    const BGSColorForm* facialColor = GetFacialHairColorOnly();
    if (facialColor)
        return facialColor;
    return GetHairColor();
}
}   // namespace f4m_1405b5140

// @f4 0x1405b51c0
namespace f4m_1405b51c0 {
// The object owning the lazily allocated record.  src: reasoned name
struct Object
{
    uint8_t pad000[0x248];
    void*   field248;   // +0x248
};

// The lazily allocated record.  src: reasoned name
struct Entry
{
    void* field0;    // +0x00
    void* field8;    // +0x08
    void* field10;   // +0x10
};

// The heap and its file/line info.  src: reasoned name
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint8_t DAT_1438cce00[];

extern "C" void FUN_141b0f450(void* heap, void* info);
extern "C" void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t flags, uint32_t align);

// Allocates the record on first use and stores the argument.  src: reasoned name
void FUN_1405b51c0(Object* self, void* argument)
{
    if (self->field248 == NULL && argument != NULL)
    {
        if (*(int32_t*)DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);

        Entry* entry = (Entry*)FUN_141b0efd0(DAT_1438cc980, 0x18, 0, 0);
        if (entry != NULL)
        {
            entry->field0 = 0;
            entry->field8 = 0;
            entry->field10 = 0;
        }
        else
        {
            entry = NULL;
        }
        self->field248 = entry;
    }

    Entry* entry = (Entry*)self->field248;
    if (entry != NULL)
        entry->field8 = argument;
}
}   // namespace f4m_1405b51c0

// @f4 0x1405b5250
namespace f4m_1405b5250 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void FUN_141b0f450(void *cbuffer, unsigned *initState);
extern void *FUN_141b0efd0(void *cbuffer, unsigned size, unsigned alignment, bool clear);

struct HeadRelatedData
{
    void *pHairColor;
    void *pFacialHairColor;
    void *pFaceDetails;
};

struct TESNPC
{
    char pad0[0x248];
    HeadRelatedData *pHeadRelatedData;

    // src: PDB 1.10.155
    void SetFaceDetails(void *apFaceDetails);
};

void TESNPC::SetFaceDetails(void *apFaceDetails)
{
    if (pHeadRelatedData == nullptr && apFaceDetails != nullptr)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        HeadRelatedData *data = (HeadRelatedData *)FUN_141b0efd0(DAT_1438cc980, 0x18, 0, false);
        if (data != nullptr)
        {
            data->pHairColor = nullptr;
            data->pFacialHairColor = nullptr;
            data->pFaceDetails = nullptr;
        }
        else
        {
            data = nullptr;
        }
        pHeadRelatedData = data;
    }

    HeadRelatedData *headData = pHeadRelatedData;
    if (headData != nullptr)
        headData->pFaceDetails = apFaceDetails;
}
}   // namespace f4m_1405b5250

// @f4 0x1405b5730
namespace f4m_1405b5730 {
// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
    // The kind of a head part.  src: PC_PDB_2019 BGSHeadPart::HeadPartType
    enum HeadPartType {
        HPT_MISC = 0
    };

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    char cFlags;
    HeadPartType eType;
};

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType aeType);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Returns the character's head part of a type, or null.  src: PC_PDB_2019 0x1405b5730
BGSHeadPart* TESNPC::GetHeadPart(BGSHeadPart::HeadPartType aeType)
{
    BGSHeadPart* pPart = nullptr;
    for (uint32_t i = 0; !pPart && i < uiNumHeadParts; ++i) {
        BGSHeadPart* pHeadPart = pHeadPartsA[i];
        if (pHeadPart && pHeadPart->eType == aeType) {
            pPart = pHeadPart;
        }
    }
    return pPart;
}
}   // namespace f4m_1405b5730

// @f4 0x1405b5780
namespace f4m_1405b5780 {
enum SEX { SEX_MALE, SEX_FEMALE };

struct Other_1405b5780
{
    char pad00[0x70];
    signed char flags;      // 0x70
};

class TESNPC
{
public:
    SEX GetSex();

    bool FUN_1405b5780(Other_1405b5780* other);

    char pad00[0x1b8];
    void* unknown1b8;       // 0x1b8
};

bool FUN_140566bf0(Other_1405b5780* other, void* arg);

bool TESNPC::FUN_1405b5780(Other_1405b5780* other)
{
    if (other && FUN_140566bf0(other, unknown1b8))
    {
        bool result;
        if (GetSex() == SEX_MALE)
            result = ((~((uint32_t)other->flags >> 2)) & 1) != 0;
        else
            result = ((~((uint32_t)other->flags >> 1)) & 1) != 0;
        if (result)
            return true;
    }
    return false;
}
}   // namespace f4m_1405b5780

// @f4 0x1405b57f0
namespace f4m_1405b57f0 {
struct SourceFile
{
    const char* Filename() const
    {
        const size_t filenameOffset = 0x70;
        return reinterpret_cast<const char*>(this) + filenameOffset;
    }
};

struct FaceTemplate
{
    void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;

    FaceTemplate* Parent() const
    {
        const size_t parentOffset = 0x270;
        return *reinterpret_cast<FaceTemplate* const*>(reinterpret_cast<const char*>(this) + parentOffset);
    }

    FaceTemplate* Root()
    {
        FaceTemplate* root = this;
        while (FaceTemplate* parent = root->Parent())
            root = parent;
        return root;
    }
};

SourceFile* FUN_140153690(FaceTemplate* form, uint32_t fileIndex);
bool FUN_140131f80(SourceFile* file);
int FUN_1400431d0(char* output, size_t capacity, const char* format, ...);

bool FUN_1405b57f0(FaceTemplate* face, char* output, uint32_t capacity, uint32_t textureType)
{
    while (face->Parent())
        face = face->Root();

    SourceFile* file = FUN_140153690(face, 0);
    if (file)
    {
        const char* filename = file->Filename();
        const uint32_t formMask = FUN_140131f80(file) ? 0xfff : 0xffffff;
        switch (textureType)
        {
        case 0:
            FUN_1400431d0(output, capacity, "data\\Textures\\Actors\\Character\\FaceCustomization\\%s\\%08X_d.dds", filename, face->formId & formMask);
            break;
        case 1:
            FUN_1400431d0(output, capacity, "data\\Textures\\Actors\\Character\\FaceCustomization\\%s\\%08X_msn.dds", filename, face->formId & formMask);
            break;
        case 7:
            FUN_1400431d0(output, capacity, "data\\Textures\\Actors\\Character\\FaceCustomization\\%s\\%08X_s.dds", filename, face->formId & formMask);
            break;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1405b57f0

// @f4 0x1405b5bb0
namespace f4m_1405b5bb0 {
class BGSTextureSet;
class TESForm;
enum SEX : int;
enum BIPED_OBJECT : int;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* owner);
    virtual void UnknownComponentOperation();
    virtual void CopyComponent(BaseFormComponent* source);
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    virtual bool ContainsBipedObject(BIPED_OBJECT) const;

    unsigned int bipedModelData;
};

class TESObjectARMA {
    unsigned char formAndRace[48];
public:
    BGSBipedObjectForm bipedObjectForm;
    unsigned char modelState[400];
    BGSTextureSet* pSkinTexturesA[2];
};

template<class T>
class BSTArrayConstIterator {
    const T* pCurrent;
public:
    BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        return size == 0 ? nullptr : static_cast<const T*>(this->data);
    }
    BSTArrayConstIterator<T> end() const {
        return size == 0 ? nullptr : static_cast<const T*>(this->data) + size;
    }
};

class TESObjectARMO {
    unsigned char armorState[680];
public:
    struct ArmorAddon {
        unsigned short usIndex;
        TESObjectARMA* pArmorAddon;
    };

    BSTArray<ArmorAddon> ModelArray;
};

class TESRace {
    unsigned char formState[96];
public:
    TESObjectARMO* pFormSkin;
    unsigned char raceState[348];
    BIPED_OBJECT eBodyObject;
};

class TESNPC {
    unsigned char actorState[336];
public:
    TESObjectARMO* pFormSkin;
    unsigned char actorStateAfterSkin[96];
    TESRace* pRace;

    // src: PC_PDB_2019 0x1405b4f50
    TESObjectARMO* GetSkin() const {
        TESObjectARMO* skin = pFormSkin;
        if (!skin && pRace)
            skin = pRace->pFormSkin;
        return skin;
    }

    SEX GetSex();
    BGSTextureSet* GetBodyTextureSet() const;
};

// src: PC_PDB_2019 0x1405b5bb0
BGSTextureSet* TESNPC::GetBodyTextureSet() const
{
    BGSTextureSet* result = nullptr;
    if (const TESObjectARMO* skin = GetSkin()) {
        for (const auto addon : skin->ModelArray) {
            TESObjectARMA* armorAddon = addon.pArmorAddon;
            if (armorAddon && armorAddon->bipedObjectForm.ContainsBipedObject(pRace->eBodyObject)) {
                BGSTextureSet* texture = armorAddon->pSkinTexturesA[const_cast<TESNPC*>(this)->GetSex()];
                // Q14: A direct return here uses a different epilogue.
                result = texture ? texture : armorAddon->pSkinTexturesA[0];
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_1405b5bb0

// @f4 0x1405b5cb0
namespace f4m_1405b5cb0 {
// Does nothing (an empty override or callback).
void FUN_1405b5cb0()
{
}
}   // namespace f4m_1405b5cb0

// @f4 0x1405b5cc0
namespace f4m_1405b5cc0 {
// Does nothing (an empty override or callback).
void FUN_1405b5cc0()
{
}
}   // namespace f4m_1405b5cc0

// @f4 0x1405b5cd0
namespace f4m_1405b5cd0 {
class BGSHeadPart;
class BSFaceGenNiNode;
class TESRace;
class TESNPC;
template <class T> class BSScrapArray;

struct MorphEntry {
    unsigned morphID;
    float weight;
    MorphEntry* next;
};

static inline bool IsOccupiedOrEnd(MorphEntry* entry, MorphEntry* end)
{
    return entry >= end || entry->next != 0;
}

struct MorphSliderMap {
    char pad00[0xC];
    unsigned capacity;
    char pad10[0x18];
    MorphEntry* entries;
};

struct ApplyMorph {
    TESRace** race;
    const TESNPC* npc;
    const BSScrapArray<BGSHeadPart*>* headParts;
    BSFaceGenNiNode** node;
};

extern "C" int FUN_1405c1fa0(ApplyMorph*, unsigned, float);

class TESNPC {
public:
    char pad00[0x1B8];
    TESRace* race;
    char pad1C0[0x138];
    MorphSliderMap* pMorphSliderValues;

    void ApplyAllCustomizationMorphs(const BSScrapArray<BGSHeadPart*>& arHeadPartA, BSFaceGenNiNode* apHeadNode) const;
};

// src: PC_PDB_2019 0x1405b5cd0
void TESNPC::ApplyAllCustomizationMorphs(const BSScrapArray<BGSHeadPart*>& arHeadPartA, BSFaceGenNiNode* apHeadNode) const
{
    TESRace* prace = race;
    if (!prace || !pMorphSliderValues)
        return;

    ApplyMorph apply;
    MorphSliderMap* map = pMorphSliderValues;
    // Q14: Preserve the order of the visitor captures and the first entry lookup.
    apply.npc = this;
    apply.node = &apHeadNode;
    MorphEntry* first = map->entries;
    apply.race = &prace;
    apply.headParts = &arHeadPartA;

    MorphEntry* current = 0;
    MorphEntry* limit = 0;
    if (first) {
        current = first;
        limit = current + map->capacity;
        while (!IsOccupiedOrEnd(current, limit))
            ++current;
    }
    MorphEntry* end = 0;
    if (first)
        end = first + map->capacity;

    int result = 1;
    while (current != end && result == 1) {
        result = FUN_1405c1fa0(&apply, current->morphID, current->weight);
        do {
            ++current;
        } while (current < limit && !current->next);
    }
}
}   // namespace f4m_1405b5cd0
