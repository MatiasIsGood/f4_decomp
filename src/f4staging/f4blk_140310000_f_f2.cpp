// src/f4staging/f4blk_140310000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14031fec0
namespace f4m_14031fec0 {
// src: RTTI (TESObjectLIGH, virtual slot 9). Loads a light record from the
// plugin file: reads every chunk, then fixes old DATA values.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

struct FullNameText
{
    void* text;
};

class TESObjectLIGH
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual bool Load(TESFile* file);
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk008[12];
    uint8_t  model[0x30];        // +0x068
    uint64_t unk098;             // +0x098
    float    unk0a0;             // +0x0a0
    uint32_t unk0a4;
    uint8_t  texture0a8[0x10];   // +0x0a8
    uint8_t  icon[0x38];         // +0x0b8
    uint8_t  destructible[0x20]; // +0x0f0
    uint8_t  properties[0x18];   // +0x110
    uint8_t  keywords[0x20];     // +0x128
    uint8_t  data148[0x10];      // +0x148
    union {
        uint64_t data158;        // +0x158
        struct {
            float fade;          // +0x158
            float fov;           // +0x15c
        };
    };
    uint32_t unk160;
    float    nearClip;           // +0x164
    uint32_t unk168[2];
    float    unk170;             // +0x170
    float    unk174;             // +0x174
    float    unk178;             // +0x178
    uint32_t unk17c;
    uint32_t fnam;               // +0x180
    uint32_t unk184;
    uint64_t snam;               // +0x188
    uint8_t  texture190[0x20];   // +0x190
    uint64_t lnam;               // +0x1b0
    uint64_t wgdr;               // +0x1b8
};

uint8_t FUN_1401312a0(TESFile* file);
void    FUN_140154520(TESObjectLIGH* form, TESFile* file);
void    FUN_140153d70(TESObjectLIGH* form, uint32_t value);
int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_1401523a0(TESObjectLIGH* form, TESFile* file, void* buffer, uint32_t size);
void    FUN_140169570(void* texture, TESFile* file);
void    FUN_140154230(TESObjectLIGH* form, TESFile* file);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_140051400(void* objectTemplate, TESFile* file);
void    FUN_1401b2cf0(FullNameText* text);
void    FUN_1401b30b0(FullNameText* text, TESFile* file);
void    FUN_140159b90(TESObjectLIGH* form, FullNameText* text);
void    FUN_141b427e0(FullNameText* text);
void    FUN_140142610(void* icon, TESFile* file);
void    FUN_1401544d0(TESObjectLIGH* form, TESFile* file);
void    FUN_1401600f0(void* model, TESFile* file);
void    FUN_140054e20(void* properties, TESFile* file);
void    FUN_1401410d0(void* keywords, TESFile* file);
void    FUN_140139650(void* destructible, TESFile* file);

bool TESObjectLIGH::Load(TESFile* file)
{
    if (FUN_1401312a0(file) != 0x22)
        return false;
    FUN_140154520(this, file);
    FUN_140153d70(this, 0);
    data158 = 0;
    unk178 = -1.0f;
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        switch (chunk) {
        case 0x43444f4d:
            {
                float value = 0;
                FUN_1401317f0(file, &value, 4);
                unk0a0 = value;
            }
            break;
        case 0x41544144:
            FUN_1401523a0(this, file, data148, 0x38);
            break;
        case 0x304d414e:
            FUN_140169570(texture190, file);
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                FUN_1401317f0(file, text, file->chunkSize);
                SetFormEditorID(text);
                FUN_141b0ed40(&buffer);
                context.Restore();
            }
            break;
        case 0x44414d56:
            FUN_140154230(this, file);
            break;
        case 0x444e424f:
            LoadBounds(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    FUN_140051400(objectTemplate, file);
            }
            break;
        case 0x4c4c5546:
            {
                FullNameText name;
                FUN_1401b2cf0(&name);
                FUN_1401b30b0(&name, file);
                FUN_140159b90(this, &name);
                FUN_141b427e0(&name);
            }
            break;
        case 0x4d414e46:
            FUN_1401317f0(file, &fnam, 4);
            break;
        case 0x4e4f4349:
            FUN_140169570(texture0a8, file);
            break;
        case 0x4d414e53:
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                snam = value;
            }
            break;
        case 0x4d414e4c:
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                lnam = value;
            }
            break;
        case 0x4e525450:
            LoadPattern(file);
            break;
        case 0x50435453:
            FUN_1401544d0(this, file);
            break;
        case 0x4f43494d:
            FUN_140142610(icon, file);
            break;
        case 0x52444757:
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                wgdr = value;
            }
            break;
        case 0x44444f4d:
        case 0x4c444f4d:
        case 0x44534f4d:
        case 0x54444f4d:
            FUN_1401600f0(model, file);
            break;
        case 0x53505250:
            FUN_140054e20(properties, file);
            break;
        case 0x53444f4d:
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                unk098 = value;
            }
            break;
        case 0x5a49534b:
            FUN_1401410d0(keywords, file);
            break;
        case 0x434d4144:
        case 0x44545344:
        case 0x54534544:
            FUN_140139650(destructible, file);
            break;
        }
        if (chunk == 0x41544144) {
            if (fov == 0.0f)
                fov = 90.0f;
            if (fade == 0.0f)
                fade = 1.0f;
            if (unk178 == -1.0f) {
                unk170 = 0.0f;
                unk174 = 1.0f;
                unk178 = 2.0f;
            }
            if (nearClip > 1.0f)
                nearClip = 1.0f;
            else if (nearClip < 0.0f)
                nearClip = 0.0f;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }
    return true;
}
}   // namespace f4m_14031fec0
