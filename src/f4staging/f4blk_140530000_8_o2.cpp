// src/f4staging/f4blk_140530000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1405380d0
namespace f4m_1405380d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;

struct Object
{
    Object2* m0;
    void* m8;
    Object3* m10;
    Object9* m18;
    Object12* m20;
    void* m28;
    Object11* m30;
    void* m38;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
    Object7* m10;
};

struct Object4
{
    unsigned char m0;
};

struct Object5
{
    Object6* m0;
    void* m8;
};

struct Object6
{
    unsigned char m0;
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object9
{
    Object10* m0;
};

struct Object10
{
    unsigned char m0;
};

struct Object11
{
    void* m0;
};

struct Object12
{
    unsigned char m0;
};

extern void* DAT_1458e0ae0;
extern const char DAT_142c67454[];
extern const char DAT_142ca21d0[];
uint8_t FUN_140532e60(void*, void*, unsigned int, void*, void*);
void* FUN_1405330d0(void*);
void FUN_141262e90(void*, const char*, ...);
void* FUN_141b41fe0(void*);
unsigned char FUN_141b46ab0(void*, void*, int32_t);
int FUN_1426f4780(void*, void*);

int FUN_1405380d0(Object* apArg1, void* __restrict apArg2)
{
    if (apArg1->m0->m0 != 0)
    {
        void* result = FUN_141b41fe0(apArg1->m8);
        void* result2;
        result2 = FUN_141b41fe0(apArg2);
        unsigned char result3 = FUN_141b46ab0(result2, result, 0);
        if (0 == result3)
        {
            return 1;
        }
    }
    void* value11 = apArg1->m10;
    if (apArg1->m10->m0->m0 == 0)
    {
        Object3* value4 = apArg1->m10;
        apArg1->m10->m0->m0 = 1;
        if (value4->m8->m0->m0 == 0)
        {
            Object5* value7;
            value7 = value4->m8;
            value4->m8->m0->m0 = 1;
            FUN_1405330d0(value7->m8);
        }
        FUN_141262e90(DAT_1458e0ae0, DAT_142c67454, (FUN_141b41fe0(&value4->m10->m0->m10)));
        value11 = value4;
    }
    if (apArg1->m18->m0->m0 == 0)
    {
        apArg1->m18->m0->m0 = 1;
        FUN_141262e90(DAT_1458e0ae0, DAT_142ca21d0);
    }
    auto t2 = apArg1->m30->m0;
    unsigned char result9 = FUN_140532e60(apArg1->m28, apArg1->m30, (FUN_1426f4780(t2, apArg2)), apArg2, (apArg1->m38));
    int32_t value17;
    auto t1 = result9 == 0 && apArg1->m20->m0 == 0 ? 0 : 1;
    value17 = t1;
    apArg1->m20->m0 = value17;
    return 1;
}
}   // namespace f4m_1405380d0

// @f4 0x140538210
namespace f4m_140538210 {
extern "C" void FUN_140533220(void* self);
extern "C" void* FUN_141b41fe0(void* self);
extern "C" void FUN_141262e90(void* a, const char* fmt, void* b);
extern "C" void* DAT_1458e0ae0;
extern "C" const char DAT_142c67454[];

struct Cls_140537d90 {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
};

extern "C" void FUN_140538210(Cls_140537d90* self)
{
    uint8_t* p = self->unk00;
    if (*p != 0) {
        return;
    }
    *p = 1;
    uint8_t* q = self->unk08;
    uint8_t* r = *reinterpret_cast<uint8_t**>(q);
    if (*r == 0) {
        *r = 1;
        FUN_140533220(*reinterpret_cast<uint8_t**>(q + 8));
    }
    void* s = *reinterpret_cast<void**>(self->unk10);
    void* t = FUN_141b41fe0(static_cast<uint8_t*>(s) + 0x10);
    FUN_141262e90(DAT_1458e0ae0, DAT_142c67454, t);
}
}   // namespace f4m_140538210

// @f4 0x140538280
namespace f4m_140538280 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca2170[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140538280(void* apThis, int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, aiA, afB);
	return 1;
}
}   // namespace f4m_140538280

// @f4 0x1405382c0
namespace f4m_1405382c0 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca2170[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_1405382c0(int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, aiA, afB);
	return 1;
}
}   // namespace f4m_1405382c0

// @f4 0x140538310
namespace f4m_140538310 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca21a0[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140538310(void* apThis, int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, aiA, afB);
	return 1;
}
}   // namespace f4m_140538310

// @f4 0x140538350
namespace f4m_140538350 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca21a0[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140538350(int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, aiA, afB);
	return 1;
}
}   // namespace f4m_140538350

// @f4 0x1405383b0
namespace f4m_1405383b0 {
struct Target;
void FUN_140035720(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1405383b0(Target** slot)
{
    FUN_140035720(*slot);
    return 1;
}
}   // namespace f4m_1405383b0

// @f4 0x140538420
namespace f4m_140538420 {
// FUN_140538420: a visitor's step for one item. An item of the kind in DAT_1459da170 goes to FUN_14054b260 with the
// visitor's owner; any other is handed, with the six values the visitor carries, to FUN_1405446a0, whose answer is
// or-ed into the visitor's found flag. A null item is passed over. Always returns 1. The visitor and the item are
// private stand-ins in own words.

class ItemKind;
class Owner;

struct Item
{
    uint8_t unknown000[0x8];
    ItemKind* kind;
};

extern ItemKind* DAT_1459da170;

void FUN_14054b260(Owner* owner);
bool FUN_1405446a0(void* first, void* second, Item* const& item, void* third, void* fourth, void* fifth, void* sixth);

struct ItemVisitor
{
    int FUN_140538420(Item* const& item);

    Owner* owner;
    bool* found;
    void* forwarded[6];   // handed on to FUN_1405446a0
};

int ItemVisitor::FUN_140538420(Item* const& item)
{
    if (item)
    {
        if (item->kind == DAT_1459da170)
        {
            FUN_14054b260(owner);
            return 1;
        }
        *found = FUN_1405446a0(forwarded[0], forwarded[1], item, forwarded[2], forwarded[3], forwarded[4], forwarded[5]) || *found;
    }
    return 1;
}
}   // namespace f4m_140538420

// @f4 0x140538550
namespace f4m_140538550 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;

struct Object
{
    Object2* m0;
    void* m8;
    Object3* m10;
    Object9* m18;
    Object12* m20;
    void* m28;
    Object11* m30;
    void* m38;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
    Object7* m10;
};

struct Object4
{
    unsigned char m0;
};

struct Object5
{
    Object6* m0;
    void* m8;
};

struct Object6
{
    unsigned char m0;
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object9
{
    Object10* m0;
};

struct Object10
{
    unsigned char m0;
};

struct Object11
{
    void* m0;
};

struct Object12
{
    unsigned char m0;
};

extern void* DAT_1458e0ae0;
extern const char DAT_142c67454[];
extern const char DAT_142ca21d0[];
uint8_t FUN_140532e60(void*, void*, unsigned int, void*, void*);
void* FUN_140533220(void*);
void FUN_141262e90(void*, const char*, ...);
void* FUN_141b41fe0(void*);
unsigned char FUN_141b46ab0(void*, void*, int32_t);
int FUN_1426f4780(void*, void*);

int FUN_140538550(Object* apArg1, void* __restrict apArg2)
{
    if (apArg1->m0->m0 != 0)
    {
        void* result = FUN_141b41fe0(apArg1->m8);
        void* result2;
        result2 = FUN_141b41fe0(apArg2);
        unsigned char result3 = FUN_141b46ab0(result2, result, 0);
        if (0 == result3)
        {
            return 1;
        }
    }
    void* value11 = apArg1->m10;
    if (apArg1->m10->m0->m0 == 0)
    {
        Object3* value4 = apArg1->m10;
        apArg1->m10->m0->m0 = 1;
        if (value4->m8->m0->m0 == 0)
        {
            Object5* value7;
            value7 = value4->m8;
            value4->m8->m0->m0 = 1;
            FUN_140533220(value7->m8);
        }
        FUN_141262e90(DAT_1458e0ae0, DAT_142c67454, (FUN_141b41fe0(&value4->m10->m0->m10)));
        value11 = value4;
    }
    if (apArg1->m18->m0->m0 == 0)
    {
        apArg1->m18->m0->m0 = 1;
        FUN_141262e90(DAT_1458e0ae0, DAT_142ca21d0);
    }
    auto t2 = apArg1->m30->m0;
    unsigned char result9 = FUN_140532e60(apArg1->m28, apArg1->m30, (FUN_1426f4780(t2, apArg2)), apArg2, (apArg1->m38));
    int32_t value17;
    auto t1 = result9 == 0 && apArg1->m20->m0 == 0 ? 0 : 1;
    value17 = t1;
    apArg1->m20->m0 = value17;
    return 1;
}
}   // namespace f4m_140538550

// @f4 0x140538690
namespace f4m_140538690 {
struct Record
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Object
{
    uint8_t* unknown000;
    uint8_t** unknown008;
    Record** unknown010;
};

void FUN_141262e90(void* logger, const char* format, ...);
void* FUN_141b41fe0(uint8_t* field);

extern void* DAT_1458e0ae0;
extern char DAT_142c67454[];

void FUN_140538690(Object* object)
{
    if (*object->unknown000 == 0)
    {
        *object->unknown000 = 1;
        if (**object->unknown008 == 0)
        {
            **object->unknown008 = 1;
            FUN_141262e90(DAT_1458e0ae0, "--- Papyrus ---------------------------------");
        }
        Record* record = *object->unknown010;
        void* result = FUN_141b41fe0(&record->unknown010);
        FUN_141262e90(DAT_1458e0ae0, DAT_142c67454, result);
    }
}
}   // namespace f4m_140538690

// @f4 0x140538700
namespace f4m_140538700 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca2170[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140538700(void* apThis, int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, aiA, afB);
	return 1;
}
}   // namespace f4m_140538700

// @f4 0x140538740
namespace f4m_140538740 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca2170[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140538740(int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, aiA, afB);
	return 1;
}
}   // namespace f4m_140538740

// @f4 0x140538790
namespace f4m_140538790 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca21a0[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140538790(void* apThis, int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, aiA, afB);
	return 1;
}
}   // namespace f4m_140538790

// @f4 0x1405387d0
namespace f4m_1405387d0 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca21a0[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_1405387d0(int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, aiA, afB);
	return 1;
}
}   // namespace f4m_1405387d0

// @f4 0x140538830
namespace f4m_140538830 {
struct Target;
void FUN_140035720(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140538830(Target** slot)
{
    FUN_140035720(*slot);
    return 1;
}
}   // namespace f4m_140538830

// @f4 0x1405388a0
namespace f4m_1405388a0 {
// FUN_1405388a0: a visitor's step for one item. An item of the kind in DAT_1459da170 goes to FUN_14054b260 with the
// visitor's owner; any other is handed, with the six values the visitor carries, to FUN_140544590, whose answer is
// or-ed into the visitor's found flag. A null item is passed over. Always returns 1. The visitor and the item are
// private stand-ins in own words.

class ItemKind;
class Owner;

struct Item
{
    uint8_t unknown000[0x8];
    ItemKind* kind;
};

extern ItemKind* DAT_1459da170;

void FUN_14054b260(Owner* owner);
bool FUN_140544590(void* first, void* second, Item* const& item, void* third, void* fourth, void* fifth, void* sixth);

struct ItemVisitor
{
    int FUN_1405388a0(Item* const& item);

    Owner* owner;
    bool* found;
    void* forwarded[6];   // handed on to FUN_140544590
};

int ItemVisitor::FUN_1405388a0(Item* const& item)
{
    if (item)
    {
        if (item->kind == DAT_1459da170)
        {
            FUN_14054b260(owner);
            return 1;
        }
        *found = FUN_140544590(forwarded[0], forwarded[1], item, forwarded[2], forwarded[3], forwarded[4], forwarded[5]) || *found;
    }
    return 1;
}
}   // namespace f4m_1405388a0

// @f4 0x1405389d0
namespace f4m_1405389d0 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca21d0;

// Object with a flag pointer at +0x00 and several handle and pointer fields.
struct Owner {
    uint8_t* flag00;
    void* value08;
    void* value10;
    uint8_t** flagPointer18;
    uint8_t* flag20;
    void* value28;
    void** value30;
    void* value38;
};

void* FUN_141b41fe0(void* value);
bool FUN_141b46ab0(void* first, void* second, bool flag);
bool FUN_140532e60(void* first, void** second, int code, void* third, void* fourth);
void FUN_140538690(void* value);
void FUN_141262e90(void* singleton, const char* message);
int FUN_1426f4780(void* first, void* second);

// Generic step: validates the argument pair, then records the outcome in the flag at +0x20.
int FUN_1405389d0(Owner* owner, void* argument)
{
    bool proceed = true;
    if (*owner->flag00 != 0) {
        void* first = FUN_141b41fe0(owner->value08);
        void* second = FUN_141b41fe0(argument);
        proceed = FUN_141b46ab0(second, first, false);
    }

    if (proceed) {
        FUN_140538690(owner->value10);

        uint8_t* loggedFlag = *owner->flagPointer18;
        if (*loggedFlag == 0) {
            *loggedFlag = 1;
            FUN_141262e90(DAT_1458e0ae0, &DAT_142ca21d0);
        }

        void* head = *owner->value30;
        int matched;
        if (FUN_140532e60(owner->value28, owner->value30, FUN_1426f4780(head, argument), argument, owner->value38) || *owner->flag20 != 0) {
            matched = true;
        } else {
            matched = false;
        }
        *owner->flag20 = matched;
    }
    return 1;
}
}   // namespace f4m_1405389d0

// @f4 0x140538ac0
namespace f4m_140538ac0 {
extern "C" void FUN_140534550(void* self);
extern "C" void FUN_141262e90(void* a, const char* fmt, ...);
extern "C" void* FUN_141b41fe0(void* self);
extern "C" void* DAT_1458e0ae0;
extern "C" const char DAT_142c67454[];

struct Cls_140538ac0 {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
};

extern "C" void FUN_140538ac0(Cls_140538ac0* self)
{
    uint8_t* rax = self->unk00;
    if (*rax != 0) {
        return;
    }
    *rax = 1;
    uint8_t* rcx = self->unk08;
    uint8_t* rax2 = *reinterpret_cast<uint8_t**>(rcx);
    if (*rax2 == 0) {
        *rax2 = 1;
        uint8_t* rcx2 = *reinterpret_cast<uint8_t**>(rcx + 8);
        void* rcx3 = *reinterpret_cast<void**>(rcx2);
        FUN_140534550(rcx3);
        FUN_141262e90(DAT_1458e0ae0, "--- Papyrus ---------------------------------");
    }
    uint8_t* rax3 = self->unk10;
    void* rcx4 = *reinterpret_cast<void**>(rax3);
    void* rax4 = FUN_141b41fe0(reinterpret_cast<uint8_t*>(rcx4) + 0x10);
    FUN_141262e90(DAT_1458e0ae0, DAT_142c67454, rax4);
}
}   // namespace f4m_140538ac0

// @f4 0x140538b40
namespace f4m_140538b40 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca2170[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140538b40(void* apThis, int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, aiA, afB);
	return 1;
}
}   // namespace f4m_140538b40

// @f4 0x140538b80
namespace f4m_140538b80 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca2170[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140538b80(int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, aiA, afB);
	return 1;
}
}   // namespace f4m_140538b80

// @f4 0x140538bd0
namespace f4m_140538bd0 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca21a0[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140538bd0(void* apThis, int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, aiA, afB);
	return 1;
}
}   // namespace f4m_140538bd0

// @f4 0x140538c10
namespace f4m_140538c10 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca21a0[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140538c10(int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, aiA, afB);
	return 1;
}
}   // namespace f4m_140538c10

// @f4 0x140538c70
namespace f4m_140538c70 {
struct Target;
void FUN_140035720(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140538c70(Target** slot)
{
    FUN_140035720(*slot);
    return 1;
}
}   // namespace f4m_140538c70

// @f4 0x140538ce0
namespace f4m_140538ce0 {
struct ResourceData
{
    uint32_t referenceCount;
    const char* typeName;
};

struct ResourcePointer
{
    ResourceData* resource;
};

struct ResourceQuery;
struct ResourceFilter;
struct ResourceResults;
struct ResourcePolicy;
struct ResourceDictionary;
struct ResourceOptions;

struct ResourceVisitor
{
    ResourcePointer* preferred;
    bool* found;
    ResourceQuery* query;
    ResourceFilter* filter;
    ResourceResults* results;
    ResourcePolicy* policy;
    ResourceDictionary* dictionary;
    ResourceOptions* options;
};

extern const char* DAT_1459da170;

ResourcePointer* FUN_14054b260(ResourcePointer* destination, const ResourcePointer& source);
bool FUN_1405447b0(ResourceQuery* query, ResourceFilter* filter, const ResourcePointer& candidate,
                   ResourceResults* results, ResourcePolicy* policy, ResourceDictionary* dictionary,
                   ResourceOptions* options);

enum VisitResult
{
    ContinueVisit = 1
};

VisitResult FUN_140538ce0(ResourceVisitor* visitor, const ResourcePointer& candidate)
{
    if (candidate.resource)
    {
        if (candidate.resource->typeName == DAT_1459da170)
        {
            FUN_14054b260(visitor->preferred, candidate);
            return ContinueVisit;
        }

        *visitor->found = FUN_1405447b0(visitor->query, visitor->filter, candidate,
                                       visitor->results, visitor->policy, visitor->dictionary,
                                       visitor->options) || *visitor->found;
    }
    return ContinueVisit;
}
}   // namespace f4m_140538ce0

// @f4 0x140538e10
namespace f4m_140538e10 {
class BSFixedString;
class ScriptObject;

struct ObjectRef
{
    ScriptObject* object;

    ScriptObject* Get() const { return object; }
};
class TypeInfo;
class VariableDumper;
class DumpContext;

struct ConsoleLog
{
    void FUN_141262e90(const char* format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

const char* FUN_141b41fe0(const BSFixedString* name);
bool FUN_141b46ab0(const char* text, const char* pattern, bool caseSensitive);
void FUN_140538ac0(VariableDumper* dumper);
uint32_t FUN_1426f4780(ScriptObject* object, const BSFixedString* name);
bool FUN_140532e60(DumpContext* context, ObjectRef* object, uint32_t index, const BSFixedString* name, TypeInfo* type);

struct VariableVisitor
{
    bool* filtered;
    const BSFixedString* filter;
    VariableDumper* dumper;
    bool** headerPrinted;
    bool* anyChanged;
    DumpContext* context;
    ObjectRef* object;
    TypeInfo* type;

    int FUN_140538e10(const BSFixedString* name);
};

int VariableVisitor::FUN_140538e10(const BSFixedString* name)
{
    if (!*filtered || FUN_141b46ab0(FUN_141b41fe0(name), FUN_141b41fe0(filter), false))
    {
        FUN_140538ac0(dumper);
        bool* printed = *headerPrinted;
        if (!*printed)
        {
            *printed = true;
            DAT_1458e0ae0->FUN_141262e90("\tVariables:");
        }
        *anyChanged = FUN_140532e60(context, object, FUN_1426f4780(object->Get(), name), name, type) || *anyChanged;
    }
    return 1;
}
}   // namespace f4m_140538e10

// @f4 0x140538f00
namespace f4m_140538f00 {
struct Record
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Object
{
    uint8_t* unknown000;
    uint8_t** unknown008;
    Record** unknown010;
};

void FUN_141262e90(void* logger, const char* format, ...);
void* FUN_141b41fe0(uint8_t* field);

extern void* DAT_1458e0ae0;
extern char DAT_142c67454[];

void FUN_140538f00(Object* object)
{
    if (*object->unknown000 == 0)
    {
        *object->unknown000 = 1;
        if (**object->unknown008 == 0)
        {
            **object->unknown008 = 1;
            FUN_141262e90(DAT_1458e0ae0, "--- Papyrus ---------------------------------");
        }
        Record* record = *object->unknown010;
        void* result = FUN_141b41fe0(&record->unknown010);
        FUN_141262e90(DAT_1458e0ae0, DAT_142c67454, result);
    }
}
}   // namespace f4m_140538f00

// @f4 0x140538f70
namespace f4m_140538f70 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca2170[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140538f70(void* apThis, int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, aiA, afB);
	return 1;
}
}   // namespace f4m_140538f70

// @f4 0x140538fb0
namespace f4m_140538fb0 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca2170[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140538fb0(int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, aiA, afB);
	return 1;
}
}   // namespace f4m_140538fb0
