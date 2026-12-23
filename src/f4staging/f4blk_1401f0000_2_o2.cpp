// src/f4staging/f4blk_1401f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401f2c20
namespace f4m_1401f2c20 {
extern uint8_t DAT_1458df5e5;
extern uint8_t DAT_1436dba81;
extern uint32_t DAT_1438cce04;
extern uint32_t DAT_1458df96c;
extern uint8_t DAT_1458df5f0;

struct Inner {
    void** vtbl;
    long refCount;
};

struct Result {
    uint32_t val;
    Result() {}
};

Result FUN_14022c550(void*, bool);
void FUN_14000ab60(void*, void**);
bool FUN_1403f4070(void*);
Result FUN_14022b970(void*, bool);

void FUN_1401f2c20(void* arg)
{
    void* out;
    if (DAT_1458df5e5 != 0)
    {
        if (DAT_1436dba81 != 0)
        {
            if (DAT_1458df96c == DAT_1438cce04 || DAT_1458df5f0 == 0)
            {
                FUN_14022c550(arg, true);
            }
        }
        out = nullptr;
        FUN_14000ab60(&DAT_1458df96c, &out);
        void* obj = out;
        if (obj != nullptr)
        {
            if (FUN_1403f4070(obj))
            {
                FUN_14022b970(arg, false);
            }
            Inner* inner = (Inner*)((uint8_t*)obj + 0x20);
            if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0)
            {
                ((void(*)(Inner*))inner->vtbl[1])(inner);
            }
        }
    }
}
}   // namespace f4m_1401f2c20

// @f4 0x1401f2ce0
namespace f4m_1401f2ce0 {
struct Interface
{
    virtual void unknown000();
    virtual bool unknown008(void* pointer, uint32_t value);
};

struct Object
{
    uint8_t unknown000[0x50];
    Interface unknown050;
};

extern void* DAT_1458dfde8;

bool FUN_1401f2ce0(Object* object)
{
    void* pointer = DAT_1458dfde8;
    if (pointer != NULL && object->unknown050.unknown008(pointer, 0))
        return true;
    return false;
}
}   // namespace f4m_1401f2ce0

// @f4 0x1401f2e00
namespace f4m_1401f2e00 {
class BGSKeyword;
class ExtraDataList;
class TESObjectREFR;

extern BGSKeyword* DAT_1458dff40;
extern BGSKeyword* DAT_1458dfde8;

extern TESObjectREFR* FUN_14008dc80(const ExtraDataList* list, BGSKeyword* keyword, bool allowEmpty);

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, void* instanceData) const;
};

class TESObjectREFR {
public:
    virtual void VFunc000() {}
    virtual void VFunc001() {}
    virtual void VFunc002() {}
    virtual void VFunc003() {}
    virtual void VFunc004() {}
    virtual void VFunc005() {}
    virtual void VFunc006() {}
    virtual void VFunc007() {}
    virtual void VFunc008() {}
    virtual void VFunc009() {}
    virtual void VFunc00A() {}
    virtual void VFunc00B() {}
    virtual void VFunc00C() {}
    virtual void VFunc00D() {}
    virtual void VFunc00E() {}
    virtual void VFunc00F() {}
    virtual void VFunc010() {}
    virtual void VFunc011() {}
    virtual void VFunc012() {}
    virtual void VFunc013() {}
    virtual void VFunc014() {}
    virtual void VFunc015() {}
    virtual void VFunc016() {}
    virtual void VFunc017() {}
    virtual void VFunc018() {}
    virtual void VFunc019() {}
    virtual void VFunc01A() {}
    virtual void VFunc01B() {}
    virtual void VFunc01C() {}
    virtual void VFunc01D() {}
    virtual void VFunc01E() {}
    virtual void VFunc01F() {}
    virtual void VFunc020() {}
    virtual void VFunc021() {}
    virtual void VFunc022() {}
    virtual void VFunc023() {}
    virtual void VFunc024() {}
    virtual void VFunc025() {}
    virtual void VFunc026() {}
    virtual void VFunc027() {}
    virtual void VFunc028() {}
    virtual void VFunc029() {}
    virtual void VFunc02A() {}
    virtual void VFunc02B() {}
    virtual void VFunc02C() {}
    virtual void VFunc02D() {}
    virtual void VFunc02E() {}
    virtual void VFunc02F() {}
    virtual void VFunc030() {}
    virtual void VFunc031() {}
    virtual void VFunc032() {}
    virtual void VFunc033() {}
    virtual void VFunc034() {}
    virtual void VFunc035() {}
    virtual void VFunc036() {}
    virtual void VFunc037() {}
    virtual void VFunc038() {}
    virtual void VFunc039() {}
    virtual void VFunc03A() {}
    virtual void VFunc03B() {}
    virtual void VFunc03C() {}
    virtual void VFunc03D() {}
    virtual void VFunc03E() {}
    virtual void VFunc03F() {}
    virtual void VFunc040() {}
    virtual void VFunc041() {}
    virtual void VFunc042() {}
    virtual void VFunc043() {}
    virtual void VFunc044() {}
    virtual void VFunc045() {}
    virtual void VFunc046() {}
    virtual void VFunc047() {}
    virtual void VFunc048() {}
    virtual void VFunc049() {}
    virtual void VFunc04A() {}
    virtual void VFunc04B() {}
    virtual void VFunc04C() {}
    virtual void VFunc04D() {}
    virtual void VFunc04E() {}
    virtual void VFunc04F() {}
    virtual void VFunc050() {}
    virtual void VFunc051() {}
    virtual void VFunc052() {}
    virtual void VFunc053() {}
    virtual void VFunc054() {}
    virtual void VFunc055() {}
    virtual void VFunc056() {}
    virtual void VFunc057() {}
    virtual void VFunc058() {}
    virtual void VFunc059() {}
    virtual void VFunc05A() {}
    virtual void VFunc05B() {}
    virtual void VFunc05C() {}
    virtual void VFunc05D() {}
    virtual void VFunc05E() {}
    virtual void VFunc05F() {}
    virtual void VFunc060() {}
    virtual void VFunc061() {}
    virtual void VFunc062() {}
    virtual void VFunc063() {}
    virtual void VFunc064() {}
    virtual void VFunc065() {}
    virtual void VFunc066() {}
    virtual void VFunc067() {}
    virtual void VFunc068() {}
    virtual void VFunc069() {}
    virtual void VFunc06A() {}
    virtual void VFunc06B() {}
    virtual void VFunc06C() {}
    virtual void VFunc06D() {}
    virtual void VFunc06E() {}
    virtual void VFunc06F() {}
    virtual void VFunc070() {}
    virtual void VFunc071() {}
    virtual void VFunc072() {}
    virtual void VFunc073() {}
    virtual void VFunc074() {}
    virtual void VFunc075() {}
    virtual void VFunc076() {}
    virtual void VFunc077() {}
    virtual void VFunc078() {}
    virtual void VFunc079() {}
    virtual void VFunc07A() {}
    virtual void VFunc07B() {}
    virtual void VFunc07C() {}
    virtual void VFunc07D() {}
    virtual void VFunc07E() {}
    virtual void VFunc07F() {}
    virtual void VFunc080() {}
    virtual void VFunc081() {}
    virtual void VFunc082() {}
    virtual void VFunc083() {}
    virtual void VFunc084() {}
    virtual void VFunc085() {}
    virtual void VFunc086() {}
    virtual void VFunc087() {}
    virtual void VFunc088() {}
    virtual void VFunc089() {}
    virtual void VFunc08A() {}
    virtual void VFunc08B() {}
    virtual void VFunc08C() {}
    virtual void VFunc08D() {}
    virtual void VFunc08E() {}
    virtual void VFunc08F() {}
    virtual void VFunc090() {}
    virtual void VFunc091() {}
    virtual void VFunc092() {}
    virtual void VFunc093() {}
    virtual void VFunc094() {}
    virtual void VFunc095() {}
    virtual void VFunc096() {}
    virtual void VFunc097() {}
    virtual void VFunc098() {}
    virtual void VFunc099() {}
    virtual void VFunc09A() {}
    virtual void VFunc09B() {}
    virtual void VFunc09C() {}
    virtual void VFunc09D() {}
    virtual void VFunc09E() {}
    virtual void VFunc09F() {}
    virtual void VFunc0A0() {}
    virtual void VFunc0A1() {}
    virtual void VFunc0A2() {}
    virtual void VFunc0A3() {}
    virtual void VFunc0A4() {}
    virtual void VFunc0A5() {}
    virtual void VFunc0A6() {}
    virtual void VFunc0A7() {}
    virtual void VFunc0A8() {}
    virtual void VFunc0A9() {}
    virtual void VFunc0AA() {}
    virtual void VFunc0AB() {}
    virtual void VFunc0AC() {}
    virtual void VFunc0AD() {}
    virtual void VFunc0AE() {}
    virtual void VFunc0AF() {}
    virtual void VFunc0B0() {}
    virtual void VFunc0B1() {}
    virtual void VFunc0B2() {}
    virtual void VFunc0B3() {}
    virtual void VFunc0B4() {}
    virtual void VFunc0B5() {}
    virtual void VFunc0B6() {}
    virtual void VFunc0B7() {}
    virtual void VFunc0B8() {}
    virtual void VFunc0B9() {}
    virtual void VFunc0BA() {}
    virtual void VFunc0BB() {}
    virtual void VFunc0BC() {}
    virtual void VFunc0BD() {}
    virtual void VFunc0BE() {}
    virtual void VFunc0BF() {}
    virtual bool IsDead(bool notEssential) const;

    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1b[0x35];
    IKeywordFormBase keywordBase;
    uint8_t pad58[0xa8];
    ExtraDataList* extraList;

    bool HasKeyword(const BGSKeyword* keyword) const {
        return keyword && keywordBase.HasKeyword(keyword, 0);
    }
};

namespace Workshop {
// src: PC_PDB_2019 0x1401f2e00
bool IsWorkshopItem(const TESObjectREFR& arRefr) {
    bool isWorkshop = true;
    const TESObjectREFR* actor = (arRefr.formType == 0x41) ? &arRefr : 0;
    if (actor) {
        isWorkshop = !arRefr.IsDead(true);
    }
    if (isWorkshop) {
        TESObjectREFR* linked = FUN_14008dc80(arRefr.extraList, DAT_1458dff40, true);
        if (linked) {
            isWorkshop = linked->HasKeyword(DAT_1458dfde8);
        } else {
            isWorkshop = false;
        }
    }
    return isWorkshop;
}
}
}   // namespace f4m_1401f2e00

// @f4 0x1401f2e80
namespace f4m_1401f2e80 {
extern "C" bool FUN_14014f2a0(void* self);

struct Cls_1401f2e80 {
    void** vtable;
    uint8_t unk08[0xd8];
    void* ptr0e0;
};

extern "C" bool FUN_1401f2e80(Cls_1401f2e80* self)
{
    void* result = reinterpret_cast<void*(*)(Cls_1401f2e80*)>(self->vtable[0x5a8 / 8])(self);
    bool flag = (result == nullptr);
    bool other = FUN_14014f2a0(self->ptr0e0);
    if (other && flag) {
        return true;
    }
    return false;
}
}   // namespace f4m_1401f2e80

// @f4 0x1401f2ee0
namespace f4m_1401f2ee0 {
struct Local10;
struct Result0;

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

extern unsigned char DAT_1458df5f0;
extern unsigned int DAT_1438cce04;
extern unsigned int DAT_1458df96c;
Result0* FUN_140411410(unsigned __int64, void*);

unsigned char FUN_1401f2ee0(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	if (DAT_1458df5f0)
	{
	if (DAT_1458df96c != DAT_1438cce04)
	{
	Result0* r0 = FUN_140411410(auiArg0, &kLocal10);
	if (DAT_1458df96c == r0->u0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1401f2ee0

// @f4 0x1401f2f30
namespace f4m_1401f2f30 {
extern uint32_t DAT_1458df96c;

uint32_t* FUN_140411410(void* object, uint32_t* handle);

// True when the handle FUN_140411410 produces for the object equals DAT_1458df96c.
bool FUN_1401f2f30(void* object)
{
    uint32_t handle;
    return *FUN_140411410(object, &handle) == DAT_1458df96c;
}
}   // namespace f4m_1401f2f30
