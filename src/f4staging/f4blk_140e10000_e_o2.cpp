// src/f4staging/f4blk_140e10000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e1e000
namespace f4m_140e1e000 {
struct ConditionTarget;

// Visitor result.
enum VisitResult
{
    kStop = 0,
    kContinue = 1
};

// Item visited by the functor; its parameter is at 0x10.
struct VisitedItem
{
    uint8_t pad00[0x10];
    void* parameter;  // 0x10
};

bool FUN_1403fb640(ConditionTarget* target, VisitedItem* item, void* parameter);

// Visitor that keeps checking items against a target while all checks pass.
struct AllItemsPassFunctor
{
    bool* allPass;
    ConditionTarget** target;  // 0x08

    VisitResult FUN_140e1e000(VisitedItem* item);
};

// Checks one item; keeps visiting while every item so far has passed.
VisitResult AllItemsPassFunctor::FUN_140e1e000(VisitedItem* item)
{
    *allPass = *allPass && FUN_1403fb640(*target, item, item->parameter);
    return *allPass ? kContinue : kStop;
}
}   // namespace f4m_140e1e000

// @f4 0x140e1e060
namespace f4m_140e1e060 {
extern void* DAT_145aa4388;
void FUN_140effa60(void*);

int FUN_140e1e060()
{
    FUN_140effa60(DAT_145aa4388);
    return 1;
}
}   // namespace f4m_140e1e060

// @f4 0x140e1e080
namespace f4m_140e1e080 {
extern void* DAT_145aa4388;
void FUN_140effa60(void*, void*);

int FUN_140e1e080(void* apArg1)
{
    FUN_140effa60(DAT_145aa4388, apArg1);
    return 1;
}
}   // namespace f4m_140e1e080

// @f4 0x140e1e0e0
namespace f4m_140e1e0e0 {
// addr: 0x140e1e0e0
// src: public symbols, PC_PDB_2019 0x140e1e0e0 (lambda call operator, param apContObj)

struct Holder_140e1e0e0 {
    uint8_t unk00[0x20];
    uint32_t count;
};

struct Target_140e1e0e0 {
    void* object;
    Holder_140e1e0e0* holder;
};

struct Source_140e1e0e0 {
    uint32_t value;
    void* pointer;
};

struct DispatchObject_140e1e0e0 {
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
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72(void* apObject, bool abFlag);
};


bool HasIndexedStackActivity(const void* apItem, unsigned int aiIndex);

struct Captures_140e1e0e0 {
    void** ppObject;
    DispatchObject_140e1e0e0** ppDispatch;
    bool* pFlag;

    uint32_t operator()(Target_140e1e0e0* apItem) const
    {
        uint32_t uiResult = 1;
        if (apItem->object == *ppObject && HasIndexedStackActivity(apItem, 0))
        {
            (*ppDispatch)->Unk72(*ppObject, *pFlag);
            uiResult = 0;
        }
        return uiResult;
    }
};

struct Lambda_140e1e0e0 {
    Target_140e1e0e0* pTarget;
    Captures_140e1e0e0* pCaptures;

    uint32_t FUN_140e1e0e0(Source_140e1e0e0* apContObj) const;
};



uint32_t Lambda_140e1e0e0::FUN_140e1e0e0(Source_140e1e0e0* apContObj) const
{
    uint32_t uiResult = 1;
    if (apContObj)
    {
        Target_140e1e0e0* pItem = pTarget;
        uint32_t uiCount = apContObj->value;
        pItem->object = apContObj->pointer;
        if (pItem->holder)
            pItem->holder->count = uiCount < 1 ? 1 : uiCount;
        uiResult = (*pCaptures)(pTarget);
    }
    return uiResult;
}
}   // namespace f4m_140e1e0e0

// @f4 0x140e1e190
namespace f4m_140e1e190 {
struct Owner;
bool FUN_140df7870(Owner* owner, void* package);
bool FUN_140ca6ce0(Owner* owner);

struct PackageItem {
    uint8_t unk00[0x40];
    void* package;
};

struct PackageCheckFunctor {
    uint32_t FUN_140e1e190(PackageItem* item);

    bool* result;
    Owner** owner;
};

// Records whether the item's package applies; stops on the first match.
uint32_t PackageCheckFunctor::FUN_140e1e190(PackageItem* item) {
    void* package = item->package;
    *result = package && FUN_140df7870(*owner, package) && !FUN_140ca6ce0(*owner);
    return *result == false;
}
}   // namespace f4m_140e1e190

// @f4 0x140e1e210
namespace f4m_140e1e210 {
struct Target_140e1e210
{
    void* data;
};

struct Event_140e1e210
{
    char pad00[0x10];
    void* key;          // 0x10
};

bool FUN_1403fb640(Target_140e1e210* target, Event_140e1e210* event, void* key);

// Lambda closure: captures an accumulated flag and the target by reference.
struct Closure_140e1e210
{
    bool* ok;
    Target_140e1e210** target;
    int FUN_140e1e210(Event_140e1e210* event);
};
int Closure_140e1e210::FUN_140e1e210(Event_140e1e210* event)
{
    *ok = *ok && FUN_1403fb640(*target, event, event->key);
    return *ok != 0;
}
}   // namespace f4m_140e1e210

// @f4 0x140e1e270
namespace f4m_140e1e270 {
extern void* DAT_145aa4388;
void FUN_140effa60(void*);

int FUN_140e1e270()
{
    FUN_140effa60(DAT_145aa4388);
    return 1;
}
}   // namespace f4m_140e1e270

// @f4 0x140e1e290
namespace f4m_140e1e290 {
extern void* DAT_145aa4388;
void FUN_140effa60(void*, void*);

int FUN_140e1e290(void* apArg1)
{
    FUN_140effa60(DAT_145aa4388, apArg1);
    return 1;
}
}   // namespace f4m_140e1e290

// @f4 0x140e1e2e0
namespace f4m_140e1e2e0 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_140e20840(void*, void*);
int FUN_140e1e2e0(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_140e20840(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140e1e2e0

// @f4 0x140e1e350
namespace f4m_140e1e350 {
struct Form_140e1e350
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e1e350
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140e1e350** form);

struct Functor_140e1e350
{
    const uint8_t* formType;
    Collector_140e1e350** collector;

    uint32_t operator()(Form_140e1e350** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140e1e350(Functor_140e1e350* self, Form_140e1e350** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e1e350
