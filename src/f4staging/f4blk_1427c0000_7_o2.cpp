// src/f4staging/f4blk_1427c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427c7da0
namespace f4m_1427c7da0 {
struct StringToken141489d30 {
    StringToken141489d30* InitFromString(const char* str);
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
};

struct Source_1427c7da0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual const char* getName(int index);
};

extern "C" {
    extern char DAT_142c4bb83;
}

void* FUN_14148b6d0(void* manager, void* key);
void FUN_14148aae0(void* holder, StringToken141489d30* token);
StringToken141489d30* FUN_141489ea0(StringToken141489d30* token, bool flag);

void FUN_1427c7da0(void* arg1, void* arg2, void* arg3, Source_1427c7da0* arg4, int index)
{
    StringToken141489d30 token;
    const char* name = arg4->getName(index);
    StringToken141489d30* first = token.InitFromString(name ? name : &DAT_142c4bb83);
    FUN_14148aae0(FUN_14148b6d0(arg1, arg2), first);
    int empty = (name == 0) || (*name == 0);
    StringToken141489d30* second = FUN_141489ea0(&token, !(uint8_t)empty);
    FUN_14148aae0(FUN_14148b6d0(arg1, arg3), second);
}
}   // namespace f4m_1427c7da0

// @f4 0x1427c7e70
namespace f4m_1427c7e70 {
struct JsonValue {
    uint64_t data;
    uint32_t kind;
    void* comments;
    intptr_t start;
    intptr_t limit;
};

struct Material {
    uint8_t stateBeforeWetnessControlScreenSpaceReflections[0x54];
    bool wetnessControlScreenSpaceReflections;
    uint8_t stateBeforeAlpha[0xb];
    float alpha;
    uint8_t stateBeforeBlending[0x14];
    bool blending;
    uint8_t stateBeforeSourceBlend[0x3];
    uint32_t sourceBlend;
    uint32_t destinationBlend;
    bool alphaTest;
    uint8_t stateBeforeAlphaTestRef[0x7];
    uint8_t alphaTestRef;
    uint8_t stateBeforeDecal[0x4];
    bool decal;
    uint8_t stateBeforeDecalNoFade[0x2];
    bool decalNoFade;
    uint8_t stateBeforeTwoSided[0x4];
    bool twoSided;
    uint8_t stateBeforeScreenSpaceReflections[0x9];
    bool screenSpaceReflections;
    bool nonOccluder;
    bool skewSpecularAlpha;
    uint8_t stateBeforeZBufferWrite[0x13];
    bool zBufferWrite;
    bool zBufferTest;
    bool refraction;
    float refractionPower;
    bool refractionFalloff;
    uint8_t stateBeforeEnvironmentMapping[0xb9];
    bool environmentMapping;
    uint8_t stateBeforeEnvironmentMappingMaskScale[0x5];
    float environmentMappingMaskScale;
    uint8_t stateBeforeUOffset[0x28];
    float uOffset;
    float vOffset;
    float uScale;
    float vScale;
    bool grayscaleToPaletteColor;
    uint8_t stateBeforeTilingMode[0x1b];
    uint32_t tilingMode;
};

extern const char* DAT_1438c4758;
extern const char* DAT_1438c4760;
extern const char* DAT_1438c4768;
extern const char* DAT_1438c4770;
extern const char* DAT_1438c4778;
extern const char* DAT_1438c4780;
extern const char* DAT_1438c4788;
extern const char* DAT_1438c4790;
extern const char* DAT_1438c4798;
extern const char* DAT_1438c47a0;
extern const char* DAT_1438c47d8;
extern const char* DAT_1438c47e0;
extern const char* DAT_1438c47e8;
extern const char* DAT_1438c47f0;
extern const char* DAT_1438c4878;
extern const char* DAT_1438c4880;
extern const char* DAT_1438c4898;
extern const char* DAT_1438c48d0;
extern const char* DAT_1438c48d8;
extern const char* DAT_1438c48e0;
extern const char* DAT_1438c4920;
extern const char* DAT_1438c4928;
extern const char* DAT_1438c4a10;
extern const char* DAT_1438c4a78;
extern const char* DAT_1438c4a80;
extern const char* DAT_1438c4b28;
extern const char* DAT_1438c4b30;
extern const char* DAT_1438c4b38;
extern const char* DAT_1438c4b40;

JsonValue* FUN_141489d30(JsonValue* value, const char* text);
JsonValue* FUN_141489cc0(JsonValue* value, double number);
JsonValue* FUN_141489ea0(JsonValue* value, bool flag);
JsonValue* FUN_141489c60(JsonValue* value, unsigned number);
JsonValue* FUN_14148b6d0(JsonValue* object, const char* key);
JsonValue* FUN_14148aae0(JsonValue* value, const JsonValue* other);

void FUN_1427c7e70(JsonValue* root, const Material* material)
{
    JsonValue value;
    bool tileU = false;
    bool tileV = false;
    switch (material->tilingMode) {
        case 1: tileV = true; break;
        case 2: tileU = true; break;
        case 3: tileU = tileV = true; break;
    }
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4758), FUN_141489ea0(&value, tileU));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4760), FUN_141489ea0(&value, tileV));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4768), FUN_141489cc0(&value, material->uOffset));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4770), FUN_141489cc0(&value, material->vOffset));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4778), FUN_141489cc0(&value, material->uScale));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4780), FUN_141489cc0(&value, material->vScale));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4788), FUN_141489cc0(&value, material->alpha));
    const char* blendMode = DAT_1438c4b28;
    if (material->blending) {
        if (material->sourceBlend == 6) {
            if (material->destinationBlend == 7)
                blendMode = DAT_1438c4b30;
            else if (material->destinationBlend == 0)
                blendMode = DAT_1438c4b38;
        } else if (material->sourceBlend == 4 && material->destinationBlend == 1) {
            blendMode = DAT_1438c4b40;
        }
    }
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4790), FUN_141489d30(&value, blendMode));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4798), FUN_141489c60(&value, material->alphaTestRef));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c47a0), FUN_141489ea0(&value, material->alphaTest));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c47d8), FUN_141489ea0(&value, material->zBufferWrite));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c47e0), FUN_141489ea0(&value, material->zBufferTest));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c47e8), FUN_141489ea0(&value, material->screenSpaceReflections));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c47f0), FUN_141489ea0(&value, material->wetnessControlScreenSpaceReflections));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4878), FUN_141489ea0(&value, material->decal));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4880), FUN_141489ea0(&value, material->twoSided));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4898), FUN_141489ea0(&value, material->decalNoFade));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a78), FUN_141489ea0(&value, material->nonOccluder));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a80), FUN_141489ea0(&value, material->skewSpecularAlpha));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c48d0), FUN_141489ea0(&value, material->refraction));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c48d8), FUN_141489ea0(&value, material->refractionFalloff));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c48e0), FUN_141489cc0(&value, material->refractionPower));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4920), FUN_141489ea0(&value, material->environmentMapping));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4928), FUN_141489cc0(&value, material->environmentMappingMaskScale));
    FUN_14148aae0(FUN_14148b6d0(root, DAT_1438c4a10), FUN_141489ea0(&value, material->grayscaleToPaletteColor));
}
}   // namespace f4m_1427c7e70
