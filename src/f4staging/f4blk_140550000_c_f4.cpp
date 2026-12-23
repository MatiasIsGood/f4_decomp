// src/f4staging/f4blk_140550000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14055c0d0
namespace f4m_14055c0d0 {
class TESForm;
// A string kept once in the global string table.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    void* pData;
};
// A string from a localized strings file.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    void* pData;
};
// The base of the parts a form is built from.  src: PC_PDB_2019 (class name); virtual functions src: modding
// community (CommonLibF4)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};
// A model file name with its texture data.  src: PC_PDB_2019 (class name); layout src: reasoned
class TESModel : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESModel();
    char unk08[0x28];
};
// The values of one body part.  src: PC_PDB_2019 (class name); layout src: reasoned
class PART_DATA {
public:
    PART_DATA()
    {
        memset(this, 0, sizeof(*this));
        Initialize();
    }
    // src: PC_PDB_2019 (bound name)
    void Initialize();
    char unk00[0xa8];
};

class BGSArtObject;
class BGSMaterialType;
class BGSTextureSet;
// src: PC_PDB_2019 (namespace name)
namespace BGSBodyPartDefs {
    // The animation variables of a hit reaction.  src: PC_PDB_2019 (struct name); layout src: reasoned (five strings)
    struct HitReactionData {
        BSFixedString unk00;
        BSFixedString unk08;
        BSFixedString unk10;
        BSFixedString unk18;
        BSFixedString unk20;
    };
}

// One part of a body: its names, model and gore data.  src: PC_PDB_2019 (class name, field names)
class BGSBodyPart {
public:
    // src: PC_PDB_2019 (bound name)
    BGSBodyPart();
    BSFixedString NodeName;
    BSFixedString TargetName;
    BSFixedString HitReactionVariablePrefix;
    BGSBodyPartDefs::HitReactionData RuntimeHitReactionData;
    BGSLocalizedString PartName;
    BSFixedString GoreObjectName;
    TESModel ExplosionSpecialDebris;
    PART_DATA Data;
    BGSArtObject* pDismemberBlood;
    BGSMaterialType* pBloodImpactMaterial;
    BGSMaterialType* pOnCrippleBloodImpactMaterial;
    BGSTextureSet* pMeatCapTextureSet;
    BGSTextureSet* pMeatCollarTextureSet;
};

BGSBodyPart::BGSBodyPart()
{
    TESModel* pModel = &ExplosionSpecialDebris;
    pModel->InitializeDataComponent();
    pBloodImpactMaterial = 0;
    pOnCrippleBloodImpactMaterial = 0;
    pDismemberBlood = 0;
    pMeatCapTextureSet = 0;
    pMeatCollarTextureSet = 0;
}
}   // namespace f4m_14055c0d0

// @f4 0x14055c2d0
namespace f4m_14055c2d0 {
// Loads one body part (name, node names, part data, model, gore names) from
// the plugin file; old files use an older data layout that is converted.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

struct ScrapBuffer
{
    char* data;
};

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

struct Point3
{
    float x, y, z;
};
extern Point3 DAT_145c08da0;

struct OldPartData
{
    OldPartData()
        : damageMult(1.0f), unk08(0), unk10(0), scale18(1.0f), unk20(0), unk28(0), scale30(1.0f),
          translate(DAT_145c08da0), rotate(DAT_145c08da0), unk50(0), unk58(0), scale60(1.0f),
          flags(0), partType(0xff), healthPercent(5), actorValue(0xff), toHitChance(100),
          unk69(0), unk6a(0), unk6b(0), unk6c(0), unk6d(0), unk6e(0)
    {
    }

    float   damageMult;          // +0x00
    void*   unk08;
    void*   unk10;
    float   scale18;
    void*   unk20;
    void*   unk28;
    float   scale30;             // +0x30
    Point3  translate;           // +0x34
    Point3  rotate;              // +0x40
    void*   unk50;
    void*   unk58;
    float   scale60;             // +0x60
    uint8_t flags;               // +0x64
    uint8_t partType;
    uint8_t healthPercent;
    uint8_t actorValue;
    uint8_t toHitChance;         // +0x68
    uint8_t unk69;
    uint8_t unk6a;
    uint8_t unk6b;
    uint8_t unk6c;
    uint8_t unk6d;
    uint8_t unk6e;
};

class PartModel
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void SetModel(const char* path);   // +0x40
    uint64_t unk08[5];
};

int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_140131a50(TESFile* file, char* buffer);
void    FUN_1401b30b0(void* list, TESFile* file);
void    FUN_141b0ecc0(ScrapBuffer* buffer, size_t size, size_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_141b41fc0(BSFixedString* dst, const BSFixedString& src);
const char* FUN_141b41fe0(BSFixedString* text);
int     FUN_141b42170(BSFixedString* text);
void    FUN_14055de80(TESFile* file, OldPartData* data);
void    FUN_14055e6f0(OldPartData* from, void* to);
void    FUN_14055df00(TESFile* file, void* data);
void    FUN_1401601e0(PartModel* model, TESFile* file);
int     FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

extern BSFixedString DAT_1458d52e0;
extern BSFixedString DAT_1458d52e8;
extern BSFixedString DAT_1458d52f0;

struct BodyPart
{
    bool FUN_14055c2d0(TESFile* file);

    BSFixedString partNode;      // +0x00
    BSFixedString targetName;    // +0x08
    BSFixedString goreBase;      // +0x10
    BSFixedString unk18;
    BSFixedString unk20;
    BSFixedString goreName1;     // +0x28
    BSFixedString goreName2;     // +0x30
    BSFixedString goreName3;     // +0x38
    uint64_t      unk40;         // +0x40
    BSFixedString limbName;      // +0x48
    PartModel     model;         // +0x50
    uint8_t       data[0xa8];    // +0x80
    uint64_t      unk128;
    uint64_t      unk130;
    uint64_t      unk138;
    uint64_t      unk140;
    uint64_t      unk148;
};

bool BodyPart::FUN_14055c2d0(TESFile* file)
{
    if (!file)
        return false;

    if (FUN_1401316e0(file) == 0x4e545042)
    {
        FUN_1401b30b0(&unk40, file);
        if (!FUN_140131730(file))
            return false;
    }
    if (FUN_1401316e0(file) == 0x4d414e50)
    {
        if (!FUN_140131730(file))
            return false;
    }
    if (FUN_1401316e0(file) != 0x4e4e5042)
        return false;

    {
        ScrapBuffer buffer;
        FUN_141b0ecc0(&buffer, file->chunkSize, 8);
        char* text = buffer.data;
        FUN_140131a50(file, text);
        FUN_141b41fc0(&partNode, BSFixedString(text));
        FUN_141b0ed40(&buffer);
    }

    if (!FUN_140131730(file))
        return false;
    if (FUN_1401316e0(file) != 0x544e5042)
        return false;

    {
        ScrapBuffer buffer;
        FUN_141b0ecc0(&buffer, file->chunkSize, 8);
        char* text = buffer.data;
        FUN_140131a50(file, text);
        FUN_141b41fc0(&targetName, BSFixedString(text));
        FUN_141b0ed40(&buffer);
    }

    if (!FUN_140131730(file))
        return false;
    if (FUN_1401316e0(file) == 0x494e5042)
    {
        if (!FUN_140131730(file))
            return false;
    }
    if (FUN_1401316e0(file) != 0x444e5042)
        return false;

    if (file->version < 0x4e)
    {
        OldPartData old;
        FUN_14055de80(file, &old);
        FUN_14055e6f0(&old, data);
    }
    else
    {
        FUN_14055df00(file, data);
    }

    if (!FUN_140131730(file))
        return false;
    if (FUN_1401316e0(file) != 0x314d414e)
        return false;

    if (file->chunkSize)
    {
        ScrapBuffer buffer;
        FUN_141b0ecc0(&buffer, file->chunkSize, 8);
        char* text = buffer.data;
        FUN_140131a50(file, text);
        model.SetModel(text);
        FUN_141b0ed40(&buffer);
    }

    if (file->version < 3)
    {
        if (!FUN_140131730(file) || FUN_1401316e0(file) != 0x324d414e)
            return file->version < 2;
        if (file->chunkSize)
        {
            ScrapBuffer buffer;
            FUN_141b0ecc0(&buffer, file->chunkSize, 8);
            FUN_140131a50(file, buffer.data);
            FUN_141b0ed40(&buffer);
        }
        if (!FUN_140131730(file) || FUN_1401316e0(file) != 0x334d414e)
            return file->version < 2;
        if (file->chunkSize)
        {
            ScrapBuffer buffer;
            FUN_141b0ecc0(&buffer, file->chunkSize, 8);
            FUN_140131a50(file, buffer.data);
            FUN_141b0ed40(&buffer);
        }
    }

    if (!FUN_140131730(file) || FUN_1401316e0(file) != 0x344d414e)
        return file->version < 2;

    if (file->chunkSize)
    {
        ScrapBuffer buffer;
        FUN_141b0ecc0(&buffer, file->chunkSize, 8);
        char* text = buffer.data;
        FUN_140131a50(file, text);
        FUN_141b41fc0(&limbName, BSFixedString(text));
        FUN_141b0ed40(&buffer);
    }

    if (!FUN_140131730(file) || FUN_1401316e0(file) != 0x354d414e)
        return true;

    if (file->chunkSize != 0)
        FUN_1401601e0(&model, file);

    if (file->version < 0x2a)
        return true;

    char text[0x104];
    char path[0x104];

    if (FUN_140131730(file) && FUN_1401316e0(file) == 0x4d414e45)
    {
        FUN_140131a50(file, text);
        FUN_141b41fc0(&unk18, BSFixedString(text));
    }
    if (FUN_140131730(file) && FUN_1401316e0(file) == 0x4d414e46)
    {
        FUN_140131a50(file, text);
        FUN_141b41fc0(&unk20, BSFixedString(text));
    }
    if (FUN_140131730(file))
    {
        if (FUN_1401316e0(file) == 0x4d414e42)
        {
            uint32_t value = 0;
            FUN_1401317f0(file, &value, 4);
            unk128 = value;
            FUN_140131730(file);
        }
        if (FUN_1401316e0(file) == 0x4d414e49)
        {
            uint32_t value = 0;
            FUN_1401317f0(file, &value, 4);
            unk130 = value;
            FUN_140131730(file);
        }
        if (FUN_1401316e0(file) == 0x4d414e4a)
        {
            uint32_t value = 0;
            FUN_1401317f0(file, &value, 4);
            unk138 = value;
            FUN_140131730(file);
        }
        if (FUN_1401316e0(file) == 0x4d414e43)
        {
            uint32_t value = 0;
            FUN_1401317f0(file, &value, 4);
            unk140 = value;
            FUN_140131730(file);
        }
        if (FUN_1401316e0(file) == 0x324d414e)
        {
            uint32_t value = 0;
            FUN_1401317f0(file, &value, 4);
            unk148 = value;
            FUN_140131730(file);
        }
    }

    if (FUN_1401316e0(file) != 0x4d414e44)
        return true;

    FUN_140131a50(file, text);
    FUN_141b41fc0(&goreBase, BSFixedString(text));
    if (FUN_141b42170(&goreBase) != 0)
    {
        FormatTextBuffer(path, 0x104, "%s%s", FUN_141b41fe0(&goreBase), FUN_141b41fe0(&DAT_1458d52e0));
        FUN_141b41fc0(&goreName1, BSFixedString(path));
        FormatTextBuffer(path, 0x104, "%s%s", FUN_141b41fe0(&goreBase), FUN_141b41fe0(&DAT_1458d52e8));
        FUN_141b41fc0(&goreName2, BSFixedString(path));
        FormatTextBuffer(path, 0x104, "%s%s", FUN_141b41fe0(&goreBase), FUN_141b41fe0(&DAT_1458d52f0));
        FUN_141b41fc0(&goreName3, BSFixedString(path));
    }
    return true;
}
}   // namespace f4m_14055c2d0
