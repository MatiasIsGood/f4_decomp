// src/f4staging/f4blk_142170000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14217d460
namespace f4m_14217d460 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

void __declspec(noalias) FUN_1420c6790(void*);
void __declspec(noalias) FUN_1421740e0(void*, void*);

void FUN_14217d460(void* apArg1, Object* apArg2)
{
    Object2* pobj = 0;
    FUN_1421740e0(apArg1, &pobj);
    apArg2->m0 = (pobj != 0);
    if (pobj == 0)
        return;
    if ((((unsigned __int64)pobj) & 1) != 0)
        return;
    if ((pobj->m20 & 0x3fffff) == 0)
        return;
    pobj->m20 = pobj->m20 - 1;
    return FUN_1420c6790(pobj);
}
}   // namespace f4m_14217d460

// @f4 0x14217d4c0
namespace f4m_14217d4c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14217d4e0(void*, Object*);

void* FUN_14217d4c0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14217d4e0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14217d4c0

// @f4 0x14217d4e0
namespace f4m_14217d4e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36(Object6*, int, int);
    uint8_t pad8[0x20];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x38];
    Object4* m38;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual Object5* vf12(void*, void*);
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8;
};

struct Object6
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char DAT_142ec25a0[];
void FUN_142060270(void*, void*);
void* FUN_142080150(void*);
void FUN_1420c6790(void*);

void FUN_14217d4e0(Object* apArg1, Object7* apArg2)
{
    Object5* result = (Object5*)(apArg1->m28->m80->m38->vf12(apArg2, apArg1->m28->m80));
    void* value2 = result->mc8;
    Object6* result2;
    Object6* created = (Object6*)FUN_142080150(value2);
    if (created != 0)
    {
        FUN_142060270(created, value2);
        created->m0 = DAT_142ec25a0;
        created->m40 = 0;
        created->m48 = 0;
        created->m50 = 0;
        created->m58 = 0;
        created->m60 = 0;
        created->m68 = 0;
        result2 = created;
    }
    else
    {
        result2 = created;
    }
    if ((void*)result2 != (void*)apArg2->m0)
    {
        if (apArg2->m0 != 0)
        {
            if ((((unsigned __int64)apArg2->m0) & 1) != 0)
            {
                apArg2->m0 = (Object8*)((uint8_t*)apArg2->m0 - 1);
            }
            else
            {
                if ((apArg2->m0->m20 & 0x3fffff) != 0)
                {
                    void* value7 = apArg2->m0;
                    apArg2->m0->m20 = apArg2->m0->m20 - 1;
                    FUN_1420c6790(value7);
                }
            }
        }
        apArg2->m0 = (Object8*)result2;
    }
    apArg1->vf36(result2, 0 + 2, 0);
}
}   // namespace f4m_14217d4e0

// @f4 0x14217dc40
namespace f4m_14217dc40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14217d760();

void FUN_14217dc40(void)
{
    FUN_14217d760();
    return;
}
}   // namespace f4m_14217dc40

// @f4 0x14217dcd0
namespace f4m_14217dcd0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14217e220();

void FUN_14217dcd0(void)
{
    FUN_14217e220();
    return;
}
}   // namespace f4m_14217dcd0

// @f4 0x14217dce0
namespace f4m_14217dce0 {
void FUN_14217e380();

void FUN_14217dce0(void)
{
    FUN_14217e380();
    return;
}
}   // namespace f4m_14217dce0

// @f4 0x14217dcf0
namespace f4m_14217dcf0 {
void FUN_14217ec30();

void FUN_14217dcf0(void)
{
    FUN_14217ec30();
    return;
}
}   // namespace f4m_14217dcf0

// @f4 0x14217dd80
namespace f4m_14217dd80 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {

    unsigned char reserved[0x18];
    unsigned int RefCount;
    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString {
public:
    ASStringNode* pNode;
};

class ASConstString : public ASString {
public:
    ASStringNode* ToLowerNode() const;
};

class ASStringManager {
public:
    unsigned char reserved[0x40];
    ASStringNode EmptyNode;
};

class StringManager {
public:
    unsigned char reserved[0x208];
    ASStringManager* pManager;
};

namespace AS3 {

class CheckResult {
public:
    unsigned char flag;
    operator bool() const { return flag != 0; }
};

class Value {
public:
    unsigned long Flags;
    unsigned char Bonus[8];
    union {
        void* pObject;
        unsigned char bytes[16];
    } value;
    CheckResult Convert2String(ASString&) const;
    void Assign(const ASString&);
};

class VM {
public:
    unsigned char reserved0[0x10];
    StringManager& StringManagerRef;
    unsigned char reserved1[0x1f0];
};

class ThunkInfo {
public:
    unsigned char reserved[48];
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14217dd80
void FUN_14217dd80(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                   unsigned int argc, const Value* argv)
{
    ASConstString thisStr;
    thisStr.pNode = &vm.StringManagerRef.pManager->EmptyNode;
    ++thisStr.pNode->RefCount;

    if (_this.Convert2String(thisStr)) {
        ASString lowered;
        lowered.pNode = thisStr.ToLowerNode();
        ++lowered.pNode->RefCount;
        result.Assign(lowered);
        lowered.pNode->Release();
    }
    thisStr.pNode->Release();
    (void)ti;
    (void)argc;
    (void)argv;
}
}   // namespace f4m_14217dd80
