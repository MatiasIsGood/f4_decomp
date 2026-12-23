// src/f4staging/f4blk_1428d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428da500
namespace f4m_1428da500 {
class Target_1428da500 {
public:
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
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Handle(void* value);  // slot 45
};
struct Item_1428da500 {
    char pad00[0x10];
    void* value;     // 10
    uint32_t flags;  // 18
};

// Hands the item's value to slot 45 of the target unless bit 0 of its flags is set; answers true.
bool FUN_1428da500(Target_1428da500*** holder, Item_1428da500* item)
{
    if (!(item->flags & 1)) {
        (**holder)->Handle(item->value);
    }
    return true;
}
}   // namespace f4m_1428da500

// @f4 0x1428da540
namespace f4m_1428da540 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428da540(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428da540

// @f4 0x1428da5d0
namespace f4m_1428da5d0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428da5d0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428da5d0

// @f4 0x1428da5f0
namespace f4m_1428da5f0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428da5f0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428da5f0

// @f4 0x1428da620
namespace f4m_1428da620 {
struct Handler_1428da620
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void Handle(void* key);
};

struct Entry_1428da620
{
    char pad00[0x10];
    void* key;                      // 0x10
    uint8_t flags;                  // 0x18
    char pad19[7];
};

struct Owner_1428da620
{
    char pad00[0x168];
    Entry_1428da620* data;          // 0x168
    char pad170[8];
    uint32_t size;                  // 0x178

    Entry_1428da620* begin() { return size == 0 ? 0 : data; }
    Entry_1428da620* end() { return size == 0 ? 0 : data + size; }

    void FUN_1428da620(Handler_1428da620*** target);
};

void Owner_1428da620::FUN_1428da620(Handler_1428da620*** target)
{
    Entry_1428da620* it = begin();
    Entry_1428da620* last = end();
    for (; it != last; ++it)
    {
        if (!(it->flags & 1))
            (**target)->Handle(it->key);
    }
}
}   // namespace f4m_1428da620

// @f4 0x1428da6a0
namespace f4m_1428da6a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct BSShadowFrustumLight
{
    void FUN_1428d9510();
    BSShadowFrustumLight* FUN_1428da6a0(uint32_t deletionFlags);
};

BSShadowFrustumLight* BSShadowFrustumLight::FUN_1428da6a0(uint32_t deletionFlags)
{
    FUN_1428d9510();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, true);
    }
    return this;
}
}   // namespace f4m_1428da6a0

// @f4 0x1428da700
namespace f4m_1428da700 {
class BSShadowFrustumLight;

bool FUN_1428da700(const BSShadowFrustumLight*)
{
    return true;
}
}   // namespace f4m_1428da700

// @f4 0x1428da710
namespace f4m_1428da710 {
// Store six floats into the record's value block. src: reasoned name

struct Set1428da710 {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38, u40, u48;
    uint64_t u50, u58, u60, u68, u70, u78, u80, u88, u90, u98;  // up to 0xa0
    float value[6];                                              // 0xa0
};

void FUN_1428da710(Set1428da710* self, float a, float b, float c,
                   float d, float e, float f)
{
    self->value[0] = a;
    self->value[1] = b;
    self->value[2] = c;
    self->value[3] = d;
    self->value[4] = e;
    self->value[5] = f;
}
}   // namespace f4m_1428da710

// @f4 0x1428dad50
namespace f4m_1428dad50 {
uint64_t FUN_1428c92e0(uint64_t);
class DispatchInterface1428dad50_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_14309e608[];

uint64_t FUN_1428dad50(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14309e608);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(value191 + 0xe0);
    if (!(value261 == 0)) {
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value261);
        reinterpret_cast<DispatchInterface1428dad50_2e*>(value261)->Invoke(1);
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    *reinterpret_cast<uint64_t*>(value521 + 0xe0) = static_cast<uint64_t>(0);
    const uint32_t value681 = *reinterpret_cast<const uint32_t*>(arg1 + 0x190);
    *reinterpret_cast<uint64_t*>(arg1 + 0x140) = static_cast<uint64_t>(0);
    if (!(value681 != 2)) {
        const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
        *reinterpret_cast<uint64_t*>(value841 + 0x1d0) = static_cast<uint64_t>(0);
    }
    return FUN_1428c92e0(arg1);
}
}   // namespace f4m_1428dad50
