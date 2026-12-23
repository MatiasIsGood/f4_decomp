// src/f4staging/f4blk_140600000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140605480
namespace f4m_140605480 {
// Stand-in for the form base class; only the editor ID accessor (vtable slot 0x3A) is used here.
struct TESForm
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    // src: modding community
    virtual const char* GetFormEditorID();
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

// Sex names, "Male" and "Female".
extern const char* DAT_1437152b0[2];

// Builds the bone modifier text file path for this form and the given sex.
// src: reasoned name (formats the "%sBoneModifiers%s.txt" path)
void BuildBoneModifiersPath(TESForm* form, int sex, char* buffer, size_t bufferSize)
{
    FormatTextBuffer(buffer, bufferSize, "Meshes\\Actors\\Character\\CharacterAssets\\%sBoneModifiers%s.txt",
        form->GetFormEditorID(), DAT_1437152b0[sex]);
}
}   // namespace f4m_140605480

// @f4 0x140605a40
namespace f4m_140605a40 {
enum SEX {};
class TESRace;
namespace BGSCharacterMorph {
enum WeightComponent {};
}
int BSsprintf(char *, unsigned __int64, char const *, ...);
char const * GetBodyMorphName(int);
class TESRace {
public:
    void GetBodyMorphBoneBaseScalesFilename(SEX aeSex, BGSCharacterMorph::WeightComponent aeComponent, char * apBuffer, unsigned __int64 auiBufferSize) const;
};

extern uint8_t* DAT_1437152b0;

// src: PC_PDB_2019 0x140605a40
void TESRace::GetBodyMorphBoneBaseScalesFilename(SEX aeSex, BGSCharacterMorph::WeightComponent aeComponent, char * apBuffer, unsigned __int64 auiBufferSize) const
{
    uint8_t *self = (uint8_t *)this;
    uint32_t a1 = (uint32_t)aeSex;
    uint32_t a2 = (uint32_t)aeComponent;
    char *v1;

    v1 = ((char *)(GetBodyMorphName(a2)));
    BSsprintf(apBuffer, auiBufferSize, (char const *)("Meshes\\Actors\\Character\\CharacterAssets\\%sBoneScales%s%s.txt"), ((*(uint64_t (**)(uint8_t *))(*(int64_t *)self + 0x1d0))(self)), (&DAT_1437152b0)[(int)a1], v1);
    return;
}
}   // namespace f4m_140605a40
