// src/f4staging/f4blk_141270000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141278080
namespace f4m_141278080 {
struct HelpMessageManager_Data;  // HelpMessageManager::Data

// BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>
struct HelpMessageManager_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void HelpMessageManager_DataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 64  /* sizeof(HelpMessageManager::Data) */);
}
}   // namespace f4m_141278080

// @f4 0x1412780c0
namespace f4m_1412780c0 {
class BGSMessage;
class BSFixedString;
extern void FUN_141b41e60(BSFixedString*);
class BSFixedString {
    const char* data;
public:
    ~BSFixedString() throw() { FUN_141b41e60(this); }
};
class HelpMessageManager {
public:
    class Data {
        const BGSMessage* pMessageForm;
        BSFixedString strEvent, strMsg, strContext;
        float fDuration, fInterval, fTimeElapsed;
        unsigned uiShowingsLeft, uiMessageConversionFailures;
        int iGroup;
        bool bActive, bGenerateCompletionEvent;
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x1412780c0
void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef HelpMessageManager::Data Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace f4m_1412780c0

// @f4 0x141278360
namespace f4m_141278360 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141278360(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141278360

// @f4 0x1412783b0
namespace f4m_1412783b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412783b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412783b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412783b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1412783b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412783b0(void* context, Entry1412783b0** item)
{
    EntryManager1412783b0* manager = DAT_1458cd0a0;
    Entry1412783b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412783b0

// @f4 0x141278420
namespace f4m_141278420 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_141278420(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_141278420

// @f4 0x141278480
namespace f4m_141278480 {
// FUN_141278480: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_141278480;

class Checker_141278480 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_141278480* a_item);  // 20
};

struct Callback_141278480 {
    bool*              result;   // 00
    Checker_141278480* checker;  // 08

    uint32_t FUN_141278480(void* a_key, Item_141278480* a_item);
};

uint32_t Callback_141278480::FUN_141278480(void* a_key, Item_141278480* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_141278480

// @f4 0x1412784c0
namespace f4m_1412784c0 {
struct Float3 {
    float x;
    float y;
    float z;
};

extern uint8_t DAT_143806738;
extern uint8_t DAT_143806750;
extern uint8_t DAT_143806768;
extern float DAT_142c5b73c;

// FUN_1412784c0: scales three byte globals into a three-float vector.
Float3 FUN_1412784c0() {
    Float3 result;
    result.x = DAT_143806738 * DAT_142c5b73c;
    result.y = DAT_143806750 * DAT_142c5b73c;
    result.z = DAT_143806768 * DAT_142c5b73c;
    return result;
}
}   // namespace f4m_1412784c0

// @f4 0x141278520
namespace f4m_141278520 {
struct NiColor
{
    float r;
    float g;
    float b;
};
extern float DAT_1438ca488;
extern float DAT_1438ca4a0;
extern float DAT_1438ca4b8;

struct HUDMenuUtils
{
    static NiColor GetPowerArmorHUDColor();
};

// src: PC_PDB_2019 0x141278520
NiColor HUDMenuUtils::GetPowerArmorHUDColor()
{
    NiColor result;
    float level = 0.003921569f;
    float scale = 255.0f;
    int64_t red = (int64_t)(DAT_1438ca488 * scale);
    int64_t green = (int64_t)(DAT_1438ca4a0 * scale);
    int64_t blue = (int64_t)(DAT_1438ca4b8 * scale);
    uint8_t redByte = (uint8_t)red;
    uint8_t greenByte = (uint8_t)green;
    uint8_t blueByte = (uint8_t)blue;
    result.r = (float)redByte * level;
    result.g = (float)greenByte * level;
    result.b = (float)blueByte * level;
    return result;
}
}   // namespace f4m_141278520

// @f4 0x1412785b0
namespace f4m_1412785b0 {
// src: PC_PDB_2019 0x1412785b0
// HUDMenuUtils::GetGameplayHUDColor

class NiColor
{
public:
    float r;
    float g;
    float b;

    NiColor(float afR = 0.0f, float afG = 0.0f, float afB = 0.0f) : r(afR), g(afG), b(afB) {}
};

class Actor;

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

extern unsigned char DAT_145aa425d;
extern void* DAT_145aa4388;
extern const float DAT_142c75d78;
extern const float DAT_142c5b73c;
extern const float DAT_1438ca488;
extern const float DAT_1438ca4a0;
extern const float DAT_1438ca4b8;
extern unsigned char DAT_143806738;
extern unsigned char DAT_143806750;
extern unsigned char DAT_143806768;

namespace HUDMenuUtils
{
    NiColor GetGameplayHUDColor();
}

NiColor HUDMenuUtils::GetGameplayHUDColor()
{
    NiColor kColor(0.0f, 0.0f, 0.0f);

    if (DAT_145aa425d)
    {
        Actor* pActor = (Actor*)DAT_145aa4388;
        if (pActor && PowerArmor::QActorInPowerArmor(*pActor))
        {
            float fScale = DAT_142c75d78;
            kColor = NiColor((float)(unsigned char)(__int64)(DAT_1438ca488 * fScale) * DAT_142c5b73c,
                             (float)(unsigned char)(__int64)(DAT_1438ca4a0 * fScale) * DAT_142c5b73c,
                             (float)(unsigned char)(__int64)(DAT_1438ca4b8 * fScale) * DAT_142c5b73c);
            return kColor;
        }
    }

    kColor = NiColor((float)DAT_143806738 * DAT_142c5b73c,
                     (float)DAT_143806750 * DAT_142c5b73c,
                     (float)DAT_143806768 * DAT_142c5b73c);
    return kColor;
}
}   // namespace f4m_1412785b0

// @f4 0x1412786d0
namespace f4m_1412786d0 {
struct Float3 {
    float x;
    float y;
    float z;
};

extern uint8_t DAT_143806780;
extern uint8_t DAT_143806798;
extern uint8_t DAT_1438067b0;
extern float DAT_142c5b73c;

// FUN_1412786d0: scales three byte globals into a three-float vector.
Float3 FUN_1412786d0() {
    Float3 result;
    result.x = DAT_143806780 * DAT_142c5b73c;
    result.y = DAT_143806798 * DAT_142c5b73c;
    result.z = DAT_1438067b0 * DAT_142c5b73c;
    return result;
}
}   // namespace f4m_1412786d0

// @f4 0x141278730
namespace f4m_141278730 {
struct Float3 {
    float x;
    float y;
    float z;
};

extern uint8_t DAT_1438067c8;
extern uint8_t DAT_1438067e0;
extern uint8_t DAT_1438067f8;
extern float DAT_142c5b73c;

// FUN_141278730: scales three byte globals into a three-float vector.
Float3 FUN_141278730() {
    Float3 result;
    result.x = DAT_1438067c8 * DAT_142c5b73c;
    result.y = DAT_1438067e0 * DAT_142c5b73c;
    result.z = DAT_1438067f8 * DAT_142c5b73c;
    return result;
}
}   // namespace f4m_141278730

// @f4 0x141278790
namespace f4m_141278790 {
extern SettingT<INIPrefSettingCollection> DAT_143806730, DAT_143806748, DAT_143806760;
extern SettingT<INISettingCollection> fShadedBackgroundDimFactor;

class NiColor
{
public:
    float r, g, b;
    NiColor() {}
    NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
    NiColor& operator/=(float divisor)
    {
        const float inverse = 1.0f / divisor;
        r *= inverse;
        g *= inverse;
        b *= inverse;
        return *this;
    }
};

namespace HUDMenuUtils
{
    inline void GetPlayerColor(NiColor& color) {
        const float scale = 1.0f / 255.0f;
        color = NiColor(static_cast<unsigned char>(DAT_143806730.uValue.i) * scale,
                      static_cast<unsigned char>(DAT_143806748.uValue.i) * scale,
                      static_cast<unsigned char>(DAT_143806760.uValue.i) * scale);
    }
    // src: PC_PDB_2019 0x141278790
    NiColor GetPlayerSetBackgroundColor()
    {
        NiColor color;
        GetPlayerColor(color);
        color /= fShadedBackgroundDimFactor.uValue.f;
        return color;
    }
}
}   // namespace f4m_141278790

// @f4 0x141278820
namespace f4m_141278820 {

extern SettingT<INISettingCollection> DAT_1438ca480, fPAEffectColorG, fPAEffectColorB;
extern SettingT<INISettingCollection> fShadedBackgroundDimFactor;

class NiColor
{
public:
    float r, g, b;
    NiColor() {}
    NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
    NiColor& operator/=(float divisor)
    {
        const float inverse = 1.0f / divisor;
        r *= inverse;
        g *= inverse;
        b *= inverse;
        return *this;
    }
};

namespace HUDMenuUtils
{
    inline void GetPowerArmorColor(NiColor& color) {
        const float scale = 1.0f / 255.0f;
        color = NiColor(static_cast<unsigned char>(DAT_1438ca480.uValue.f * 255.0f) * scale,
                      static_cast<unsigned char>(fPAEffectColorG.uValue.f * 255.0f) * scale,
                      static_cast<unsigned char>(fPAEffectColorB.uValue.f * 255.0f) * scale);
    }
    // src: PC_PDB_2019 0x141278820
    NiColor GetPowerArmorBackgroundColor()
    {
        NiColor color;
        GetPowerArmorColor(color);
        color /= fShadedBackgroundDimFactor.uValue.f;
        return color;
    }
}
}   // namespace f4m_141278820

// @f4 0x1412788f0
namespace f4m_1412788f0 {
// NiColor: NetImmerse 3-component RGB float color
class NiColor {
public:
    float r;
    float g;
    float b;

    NiColor() {}
    NiColor(float _r, float _g, float _b) : r(_r), g(_g), b(_b) {}

    NiColor& operator/=(float fScalar)
    {
        float fInvScalar = 1.0f / fScalar;
        r *= fInvScalar;
        g *= fInvScalar;
        b *= fInvScalar;
        return *this;
    }

    NiColor operator/(float fScalar) const
    {
        NiColor kResult;
        kResult = *this;
        kResult /= fScalar;
        return kResult;
    }
};

extern float DAT_1438068b8;

namespace HUDMenuUtils {
    NiColor GetGameplayHUDColor();

    // src: PC_PDB_2019 0x1412788f0
    // Returns the gameplay HUD background color by scaling HUD color.
    NiColor GetGameplayHUDBackgroundColor()
    {
        return GetGameplayHUDColor() / DAT_1438068b8;
    }
}
}   // namespace f4m_1412788f0

// @f4 0x141278d00
namespace f4m_141278d00 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct HUDMenu;
struct Object2_141278d00;
struct Object3_141278d00;
struct Object4_141278d00;

struct HUDMenu
{
    ~HUDMenu();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc8];
    void* me0; // +0xe0
    void* me8; // +0xe8
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x10f];
    unsigned char m200; // +0x200
    uint8_t pad201[0x17];
    int m218; // +0x218
};

struct Object2_141278d00
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3_141278d00
{
    virtual void* vf0(int);
};

struct Object4_141278d00
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern Object2_141278d00* DAT_145adbc48;
extern Object3_141278d00* DAT_145a601b0;
extern unsigned char DAT_142d28e30[];
extern unsigned char DAT_142d87868[];
extern unsigned char DAT_142d87888[];
extern unsigned char DAT_142d87938[];
extern unsigned char DAT_142d87988[];
extern unsigned char DAT_142d879a0[];
extern void* DAT_1458d0780;
void* FUN_140ae1f10();
void FUN_140b325a0(void*);
void* FUN_141282cd0(void*);
void* FUN_141288fe0(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(Object4_141278d00*);
void* FUN_141b11250(Object4_141278d00*);
void* FUN_141b208e0(void*, void*);
void* FUN_141b41e60(void*);

// src: PC_PDB_2019 0x141278d00
HUDMenu::~HUDMenu()
{
    this->m0 = DAT_142d87888;
    this->m10 = DAT_142d87938;
    this->me0 = DAT_142d87988;
    this->me8 = DAT_142d879a0;
    if (DAT_145adbc48 != 0)
    {
        FUN_141288fe0(&DAT_145adbc48->m10, &this->me8);
    }
    if (DAT_145a601b0 != 0)
    {
        DAT_145a601b0->vf0(0);
        DAT_145a601b0 = 0;
    }
    FUN_141b208e0(DAT_1458d0780, &this->me0);
    if (this->m218 == 3)
    {
        FUN_140ae1f10();
    }
    Object4_141278d00* sub = (Object4_141278d00*)&this->m200;
    void* value13 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value11 = sub->m0;
        if (sub->m10 != 0)
        {
            int value6 = sub->m10;
            void* value7 = sub->m0;
            void* cur = value7;
            unsigned __int64 cur2 = (unsigned int)value6;
            do
            {
                FUN_141b41e60(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value11 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value13 = value11;
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
    FUN_141282cd0(&this->mf0);
    this->me8 = DAT_142d87868;
    this->me0 = DAT_142d28e30;
    FUN_140b325a0(this);
}
}   // namespace f4m_141278d00
