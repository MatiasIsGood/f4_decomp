// src/f4staging/f4blk_140ec0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x140ec5090
namespace f4m_140ec5090 {
extern "C" int FUN_140ed0c90(void* self, void* out, uint32_t flags);
extern "C" void FUN_141025f10(void* self, void* arg);
extern "C" void* DAT_145aa4388;

extern "C" int FUN_140ec5090(void* self, void* arg)
{
    void* local;
    if (FUN_140ed0c90(arg, &local, 0)) {
        FUN_141025f10(arg, DAT_145aa4388);
    }
    return 1;
}
}   // namespace f4m_140ec5090

// @f4 0x140ec50d0
namespace f4m_140ec50d0 {
extern "C" int FUN_140ed0c90(void* self, void* out, uint32_t flags);
extern "C" void FUN_141025f10(void* self, void* arg);
extern "C" void* DAT_145aa4388;

extern "C" int FUN_140ec50d0(void* self)
{
    void* local;
    if (FUN_140ed0c90(self, &local, 0)) {
        FUN_141025f10(self, DAT_145aa4388);
    }
    return 1;
}
}   // namespace f4m_140ec50d0

// @f4 0x140ec5120
namespace f4m_140ec5120 {
class NegatedCheckSubject;
bool FUN_1403f4d70(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when FUN_1403f4d70 fails for the second argument, else 0.
uint32_t FUN_140ec5120(void* owner, NegatedCheckSubject* subject)
{
    return FUN_1403f4d70(subject) ? 0 : 1;
}
}   // namespace f4m_140ec5120

// @f4 0x140ec5140
namespace f4m_140ec5140 {
class NegatedCheckSubject;
bool FUN_1403f4d70(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when FUN_1403f4d70 fails for the argument, else 0.
uint32_t FUN_140ec5140(NegatedCheckSubject* subject)
{
    return FUN_1403f4d70(subject) ? 0 : 1;
}
}   // namespace f4m_140ec5140

// @f4 0x140ec51e0
namespace f4m_140ec51e0 {
extern "C" {
    void FUN_140fc7320(void* param_rcx, float param_xmm1, void* param_r8);
}

int32_t FUN_140ec51e0(void* param_rcx, void* param_rdx)
{
    void* param_rax = *(void**)param_rcx;
    void* param_r8 = *(void**)((uint8_t*)param_rcx + 8);
    float param_xmm1 = *(float*)param_rax;

    FUN_140fc7320(param_rdx, param_xmm1, param_r8);

    return 1;
}
}   // namespace f4m_140ec51e0

// @f4 0x140ec56a0
namespace f4m_140ec56a0 {
extern unsigned __int64 DAT_145aa4388;
float FUN_14040f6f0(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char);

unsigned int FUN_140ec56a0(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 v0 = DAT_145aa4388;
	float r0 = FUN_14040f6f0(auiArg1, v0, 0, 0, 1);
	float r1 = FUN_14040f6f0(auiArg2, v0, 0, 0, 1);
	return (int)(r0 - r1);
}
}   // namespace f4m_140ec56a0

// @f4 0x140ec5710
namespace f4m_140ec5710 {
extern "C" float FUN_14040f6f0(void* self, void* a, int b, int c, uint8_t d);
extern "C" void* DAT_145aa4388;

extern "C" int FUN_140ec5710(void* self, void* arg)
{
    void* g = DAT_145aa4388;
    float f1 = FUN_14040f6f0(self, g, 0, 0, 1);
    float f2 = FUN_14040f6f0(arg, g, 0, 0, 1);
    return static_cast<int>(f1 - f2);
}
}   // namespace f4m_140ec5710

// @f4 0x140ec57b0
namespace f4m_140ec57b0 {
extern "C" {
    void FUN_140fc7320(void* param_rcx, float param_xmm1, void* param_r8);
}

int32_t FUN_140ec57b0(void* param_rcx, void* param_rdx)
{
    void* param_rax = *(void**)param_rcx;
    void* param_r8 = *(void**)((uint8_t*)param_rcx + 8);
    float param_xmm1 = *(float*)param_rax;

    FUN_140fc7320(param_rdx, param_xmm1, param_r8);

    return 1;
}
}   // namespace f4m_140ec57b0

// @f4 0x140ec57e0
namespace f4m_140ec57e0 {
struct Obj;

// Return value of the 0x400 slot.  src: reasoned name
struct A {
    char pad000[4];
    uint32_t flags;     // +4
};

// Return value of the 0x3d0 slot.  src: reasoned name
struct B {
    char pad000[0x170];
    int32_t field170;   // +0x170
};

// Virtual table of the object (slots 0x3d0 and 0x400).  src: reasoned name
struct Vtbl {
    char pad000[0x3d0];
    B* (*slot3d0)(Obj* self);       // +0x3d0
    char pad3d8[0x28];
    A* (*slot400)(Obj* self);       // +0x400
};

struct Obj {
    Vtbl* vtbl;         // +0
};

// Interface method used to read the scalar value.  src: reasoned name
struct SubVtbl {
    char pad000[8];
    float (*get)(void* sub, B* b);  // +8
};

struct Sub {
    SubVtbl* vtbl;      // +0
};

// Global interface object with the sub-object at +0x58.  src: reasoned name
struct Iface {
    char pad000[0x58];
    Sub sub;            // +0x58
};

extern "C" Iface* DAT_145aa4388;
extern "C" int32_t DAT_14372a650;
extern "C" void FUN_140e10890(void* iface, Obj* self);

// Tests the flag and distance before reporting the object.  src: reasoned name
int FUN_140ec57e0(Obj* self)
{
    A* a = self->vtbl->slot400(self);
    if ((a->flags & 0x20000) == 0)
        return 1;

    B* b = self->vtbl->slot3d0(self);
    if (b->field170 == 2) {
        Iface* iface = DAT_145aa4388;
        Sub* sub = (Sub*)((char*)iface + 0x58);
        float value = sub->vtbl->get(sub, b);
        if ((int)value < DAT_14372a650)
            return 1;
    }

    FUN_140e10890(DAT_145aa4388, self);
    return 1;
}
}   // namespace f4m_140ec57e0

// @f4 0x140ec5860
namespace f4m_140ec5860 {
class NiNode;

class NiAVObject {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual NiNode* IsNode(); // 0x20
};

class NiNode : public NiAVObject {
public:
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t pad130;
    uint16_t childCount;
};

static __forceinline NiAVObject* GetFirstChild(NiAVObject* obj) {
    if (!obj) {
        return nullptr;
    }
    NiNode* node = obj->IsNode();
    if (node && node->childCount > 0) {
        return node->children[0];
    }
    return nullptr;
}

extern "C" NiAVObject* FUN_140ec5860(NiAVObject* obj) {
    NiAVObject* first = GetFirstChild(obj);
    return first ? first : obj;
}
}   // namespace f4m_140ec5860

// @f4 0x140ec5aa0
namespace f4m_140ec5aa0 {
// src: PC_PDB_2019 0x140ec5aa0

class NiAVObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiAVObject* GetAudioObject();
};

class BSAudioManager
{
public:
    void UnRegisterObjectOutputOverride(const NiAVObject* apObject);
    void ClearLocationOverride(const NiAVObject* apObject);
};

BSAudioManager* FUN_141ac9a70();


namespace {
 NiAVObject* FindAudioObject(NiAVObject* apObject)
{
    NiAVObject* pFound;
    if (apObject == 0)
        return 0;
    pFound = apObject->GetAudioObject();
    if (pFound == 0 || *(unsigned short*)((char*)pFound + 0x132) <= 0)
        return 0;
    return **(NiAVObject***)((char*)pFound + 0x128);
}
} // namespace

void FUN_140ec5aa0(NiAVObject* apFirst, NiAVObject* apThird)
{
    NiAVObject* pFirst = FindAudioObject(apFirst);
    FUN_141ac9a70()->UnRegisterObjectOutputOverride(pFirst ? pFirst : apFirst);
    NiAVObject* pThird = FindAudioObject(apThird);
    FUN_141ac9a70()->UnRegisterObjectOutputOverride(pThird ? pThird : apThird);
    FUN_141ac9a70()->UnRegisterObjectOutputOverride(apFirst);
    FUN_141ac9a70()->UnRegisterObjectOutputOverride(apThird);
    NiAVObject* pLast = FindAudioObject(apFirst);
    FUN_141ac9a70()->ClearLocationOverride(pLast ? pLast : apFirst);
    FUN_141ac9a70()->ClearLocationOverride(apFirst);
}
}   // namespace f4m_140ec5aa0

// @f4 0x140ec5bd0
namespace f4m_140ec5bd0 {
// The element list a node hands out.
struct ElementList_140ec5bd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    void** items;          // 0x128
    uint16_t unk130;
    uint16_t count;        // 0x132

    // The element at index, or null when index is out of range.
    void* GetAt(uint32_t index) const { return count > index ? items[index] : 0; }
};

struct Node_140ec5bd0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual ElementList_140ec5bd0* unk20();
};

struct Manager_140ec5bd0;

Manager_140ec5bd0* FUN_141ac9a70();
void FUN_141acc7e0(Manager_140ec5bd0* manager, Node_140ec5bd0* first, Node_140ec5bd0* second);

// The first element of the node's list, or null.
static inline Node_140ec5bd0* FirstElement_140ec5bd0(Node_140ec5bd0* node)
{
    if (node != 0)
    {
        ElementList_140ec5bd0* list = node->unk20();
        if (list != 0)
            return (Node_140ec5bd0*)list->GetAt(0);
    }
    return 0;
}

// Links the two nodes' first elements (or the nodes themselves when they have none), then the nodes.
void FUN_140ec5bd0(Node_140ec5bd0* first, Node_140ec5bd0* second)
{
    Node_140ec5bd0* secondInner = FirstElement_140ec5bd0(second);
    Node_140ec5bd0* firstInner = FirstElement_140ec5bd0(first);
    Node_140ec5bd0* a = secondInner ? secondInner : second;
    Node_140ec5bd0* b = firstInner ? firstInner : first;
    FUN_141acc7e0(FUN_141ac9a70(), b, a);
    FUN_141acc7e0(FUN_141ac9a70(), first, second);
}
}   // namespace f4m_140ec5bd0

// @f4 0x140ec5ca0
namespace f4m_140ec5ca0 {
uint64_t FUN_140ed5140(uint64_t, uint64_t);

uint64_t FUN_140ec5ca0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    localState2 = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    localState1.value1 = reinterpret_cast<uintptr_t>(&localState2);
    localState1.value2 = arg1;
    FUN_140ed5140(arg2, reinterpret_cast<uintptr_t>(&localState1));
    if (arg3 == 0) {
        return arg1;
    }
    const uint64_t value6 = localState2;
    if (value6 == 0) {
        return arg1;
    }
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value7 == 0) {
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg3) = value6;
    return arg1;
}
}   // namespace f4m_140ec5ca0

// @f4 0x140ec5d30
namespace f4m_140ec5d30 {
// <lambda_72a26a413cb70dcf0f29017c9129f7af>::operator()
// src: PC_PDB_2019 0x140ec5d30
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

extern NiRTTI DAT_145fff100; // BSValueNode::ms_RTTI

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

class NiAVObject_140ec5d30
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual const NiRTTI* GetRTTI() const;
    char pad08[0x13c];
    unsigned int uiValue; // +0x144
};

class NiNode;
template <class T> class NiPointer
{
public:
    NiPointer& operator=(T* p); // FUN_1400ace10
    T* pObject;
};

struct AddonTarget_140ec5d30
{
    char pad[0x154];
    unsigned int uiFlags; // +0x154
    bool IsFlag5() const { return (uiFlags >> 5) & 1; }
};

class BGSAddonNode
{
public:
    char pad[0xb8];
    AddonTarget_140ec5d30* pTarget; // +0xb8
};

class TESDataHandler
{
public:
    BGSAddonNode* GetAddonNode(unsigned int auiIndex);
};
extern TESDataHandler* DAT_1458cf080; // TESDataHandler::pinstanceS

struct Lambda_140ec5d30
{
    AddonTarget_140ec5d30*& rpTarget;
    NiPointer<NiNode>& rspNode;
    BSVisit::BSVisitControl operator()(NiAVObject_140ec5d30* apObject) const;
};

BSVisit::BSVisitControl Lambda_140ec5d30::operator()(NiAVObject_140ec5d30* apObject) const
{
    if (apObject)
    {
        for (const NiRTTI* rtti = apObject->GetRTTI(); rtti; rtti = rtti->pBaseRTTI)
        {
            if (rtti == &DAT_145fff100)
            {
                BGSAddonNode* addon = DAT_1458cf080->GetAddonNode(apObject->uiValue);
                if (addon)
                {
                    rpTarget = addon->pTarget;
                    if (rpTarget && rpTarget->IsFlag5())
                        rspNode = (NiNode*)apObject;
                }
                break;
            }
        }
    }
    return rpTarget ? BSVisit::kStop : BSVisit::kContinue;
}
}   // namespace f4m_140ec5d30

// @f4 0x140ec5e40
namespace f4m_140ec5e40 {
struct Vtbl_140ec5e40 {
    uint8_t unk00[0x470];
    bool (__fastcall* fn470)(void* self);
};

struct Obj_140ec5e40 {
    void* vtable;
};

struct Arg_140ec5e40 {
    uint8_t unk00[0x18];
    uint8_t flag18;
};

extern "C" uint32_t FUN_140ec5e40(Obj_140ec5e40* self, Arg_140ec5e40* arg, uint8_t* out)
{
    void* inner = *reinterpret_cast<void**>(self);
    Vtbl_140ec5e40* vtbl = *reinterpret_cast<Vtbl_140ec5e40**>(inner);
    bool r = vtbl->fn470(inner);
    uint32_t expected = r ? 0U : 1U;
    *out = (arg->flag18 != expected) ? 1 : 0;
    return 1;
}
}   // namespace f4m_140ec5e40

// @f4 0x140ec5eb0
namespace f4m_140ec5eb0 {
struct Object;
struct Type1_18;
struct Type2_10;
struct Type3_8;

struct Object
{
	unsigned __int64 u0;
	Type3_8* p8;
	Type2_10* p10;
	Type1_18* p18;
};

struct Type1_18
{
	unsigned __int64 u0;
};

struct Type2_10
{
	unsigned __int64 u0;
};

struct Type3_8
{
	unsigned __int64 u0;
};

void FUN_140e9fd60(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int FUN_140ec5eb0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140e9fd60(apThis->u0, auiArg1, apThis->p8->u0, apThis->p10->u0, apThis->p18->u0);
	return 1;
}
}   // namespace f4m_140ec5eb0
