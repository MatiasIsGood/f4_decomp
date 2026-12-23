#include "f4_common.h"
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace GFx {
class TextField;
}
namespace Render {
namespace Text {
class ParagraphFormat;
class StyledText;
class TextFormat;
}
}
}
namespace Scaleform {
namespace GFx {
class TextField {
public:
    void GetInitialFormats(::Scaleform::Render::Text::TextFormat *, ::Scaleform::Render::Text::ParagraphFormat *);
    void SetInitialFormatsAsDefault();
};
}
namespace Render {
namespace Text {
class ParagraphFormat {
public:
    void InitByDefaultValues();
};
class StyledText {
public:
    void SetDefaultParagraphFormat(::Scaleform::Render::Text::ParagraphFormat const &);
    void SetDefaultTextFormat(::Scaleform::Render::Text::TextFormat const &);
};
class TextFormat {
public:
    void InitByDefaultValues();
};
}
}
}

extern int64_t * DAT_146577eb0;
uint8_t FUN_14226e920(uint8_t *, uint8_t *);
void FUN_14226e9b0(uint8_t *);
void FUN_14226ea00(uint8_t *);
uint8_t * FUN_14226eb40(uint8_t *, uint8_t *);

uint8_t * FUN_142270a70(uint8_t *, uint8_t *, uint8_t *);
uint8_t * FUN_142270d30(uint8_t *, uint8_t *, uint8_t *);
uint8_t * FUN_142277550(uint8_t *, uint8_t *);

inline bool TestBit11(uint8_t *p)
{
    return (*(uint16_t *)(p + 0x80) >> 0xb) & 1;
}

// src: PC_PDB_2019 0x1422986d0
void Scaleform::GFx::TextField::SetInitialFormatsAsDefault()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *v3;
    struct { uint64_t f0; uint32_t f1; uint64_t f2; uint64_t f3; uint32_t f4; } m_s148;
    struct { uint64_t f0; uint32_t f1; uint64_t f2; uint64_t f3; uint32_t f4; } m_s120;
    uint8_t sf8[80];
    uint8_t sa8[80];
    uint8_t s58[80];

    v1 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x78)))(DAT_146577eb0,self);
    FUN_14226e920(sf8,v1);
    m_s148.f0 = 0;
    m_s148.f1 = 1;
    m_s148.f2 = 0;
    m_s148.f3 = 0;
    m_s148.f4 = 0;
    v2 = *(uint8_t **)(*(int64_t *)(*(int64_t *)(self + 0xe0) + 0x10) + 0x38);
    v3 = *(uint8_t **)(*(int64_t *)(*(int64_t *)(self + 0xe0) + 0x10) + 0x30);
    if (!TestBit11(*(uint8_t **)(self + 0xd8))) {
        ((::Scaleform::GFx::TextField *)(self))->GetInitialFormats((::Scaleform::Render::Text::TextFormat *)(sf8), (::Scaleform::Render::Text::ParagraphFormat *)((uint8_t *)&m_s148.f0));
        if (v2 != (uint8_t *)0x0) {
            v2 = FUN_142270d30(v2,sa8,sf8);
            FUN_142277550(sf8,v2);
            FUN_14226ea00(sa8);
        }
        if (v3 != (uint8_t *)0x0) {
            v3 = FUN_142270a70(v3,(uint8_t *)&m_s120.f0,(uint8_t *)&m_s148.f0);
            FUN_14226eb40((uint8_t *)&m_s148.f0,v3);
            FUN_14226e9b0((uint8_t *)&m_s120.f0);
        }
    }
    else {
        if (v2 != (uint8_t *)0x0) {
            FUN_142277550(sf8,v2);
        }
        if (v3 != (uint8_t *)0x0) {
            FUN_14226eb40((uint8_t *)&m_s148.f0,v3);
        }
        v1 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*DAT_146577eb0 + 0x78)))(DAT_146577eb0,self);
        FUN_14226e920(sa8,v1);
        m_s120.f0 = 0;
        m_s120.f1 = 1;
        m_s120.f2 = 0;
        m_s120.f3 = 0;
        m_s120.f4 = 0;
        ((::Scaleform::Render::Text::TextFormat *)(sa8))->InitByDefaultValues();
        ((::Scaleform::Render::Text::ParagraphFormat *)((uint8_t *)&m_s120.f0))->InitByDefaultValues();
        v2 = FUN_142270d30(sa8,s58,sf8);
        FUN_142277550(sf8,v2);
        FUN_14226ea00(s58);
        v3 = FUN_142270a70((uint8_t *)&m_s120.f0,(uint8_t *)s58,(uint8_t *)&m_s148.f0);
        FUN_14226eb40((uint8_t *)&m_s148.f0,v3);
        FUN_14226e9b0((uint8_t *)s58);
        FUN_14226e9b0((uint8_t *)&m_s120.f0);
        FUN_14226ea00(sa8);
    }
    ((::Scaleform::Render::Text::StyledText *)(*(uint8_t **)(*(int64_t *)(self + 0xe0) + 0x10)))->SetDefaultTextFormat(*(::Scaleform::Render::Text::TextFormat const *)(sf8));
    *(uint32_t *)(self + 0xfc) = *(uint32_t *)(self + 0xfc) | 0x10000;
    ((::Scaleform::Render::Text::StyledText *)(*(uint8_t **)(*(int64_t *)(self + 0xe0) + 0x10)))->SetDefaultParagraphFormat(*(::Scaleform::Render::Text::ParagraphFormat const *)((uint8_t *)&m_s148.f0));
    *(uint32_t *)(self + 0xfc) = *(uint32_t *)(self + 0xfc) | 0x10000;
    FUN_14226e9b0((uint8_t *)&m_s148.f0);
    FUN_14226ea00(sf8);
    return;
}
