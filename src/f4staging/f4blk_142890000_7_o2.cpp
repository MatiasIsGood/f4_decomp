// src/f4staging/f4blk_142890000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428975c0
namespace f4m_1428975c0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428975c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428975c0

// @f4 0x142897650
namespace f4m_142897650 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142897650(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142897650

// @f4 0x142897670
namespace f4m_142897670 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142897670(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142897670

// @f4 0x142897730
namespace f4m_142897730 {
// Initialises an image-space blur effect and its inherited effect arrays.
// src: RTTI (??_7ImageSpaceEffectBlur@@6B@)

void FUN_1428ce0b0(void* effect);
void FUN_142805d00(void* array, uint16_t count);

class __declspec(novtable) ImageSpaceEffect {
public:
    ImageSpaceEffect() { FUN_1428ce0b0(this); }
    virtual void update();

    unsigned char m_gap[0x38];
    unsigned char m_array[0x70];
};

class ImageSpaceEffectBlur : public ImageSpaceEffect {
public:
    ImageSpaceEffectBlur();
    virtual void update();

    int32_t m_blurAmount;
    struct {
        char m_passLow : 8;
        char m_passHigh : 8;
    };
    uint8_t m_enabled;
};

ImageSpaceEffectBlur::ImageSpaceEffectBlur() {
    FUN_142805d00(m_array, 4);
    m_blurAmount = -1;
    m_passLow = 0;
    m_passHigh = 1;
    m_enabled = 0;
}
}   // namespace f4m_142897730

// @f4 0x142897780
namespace f4m_142897780 {
extern "C" void* DAT_14309a428;
extern "C" void FUN_1428ce190(void* self);

struct Cls_142897780 {
    void* vtable;
    uint8_t unk08[0x28];
    void** unk30;
    uint8_t unk38[2];
    uint16_t unk3a;
    uint16_t unk3c;
};

extern "C" void FUN_142897780(Cls_142897780* self)
{
    self->vtable = &DAT_14309a428;
    void** slot = self->unk30;
    void* obj = slot[0];
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(obj, 1);
        if (0 >= self->unk3a) {
            self->unk3a = 1;
        } else {
            void** s = self->unk30;
            if (s[0] != nullptr) {
                self->unk3c += 0xffff;
            }
        }
        void** s2 = self->unk30;
        s2[0] = nullptr;
    }
    void** slot2 = self->unk30;
    void* obj2 = slot2[1];
    if (obj2 != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(obj2);
        reinterpret_cast<void(*)(void*, int)>(vtbl2[0])(obj2, 1);
        if (1 >= self->unk3a) {
            self->unk3a = 2;
        } else {
            void** s = self->unk30;
            if (s[1] != nullptr) {
                self->unk3c += 0xffff;
            }
        }
        void** s2 = self->unk30;
        s2[1] = nullptr;
    }
    FUN_1428ce190(self);
}
}   // namespace f4m_142897780
