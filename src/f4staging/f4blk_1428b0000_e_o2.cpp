// src/f4staging/f4blk_1428b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1428be020
namespace f4m_1428be020 {
// src: PC_PDB_2019 0x1428be020 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_14309c398[];
void FUN_141bb6640(uint8_t*);

uint64_t FUN_1428be020(uint64_t a0)
{
    uint64_t t0;
    int32_t r1;
    FUN_141bb6640((uint8_t*)a0);
    *(uint64_t*)((uint8_t*)(uint8_t*)a0) = (uint64_t)DAT_14309c398;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x170) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x178) = 0;
    ((uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x1c0))[0] = (uint64_t)0;
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x1c8) = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x1cc) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x1d4) = (uint64_t)0;
    ((uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x1dc))[0] = (uint64_t)0;
    t0 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x1c0);
    if ((t0 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x1c0) = (uint64_t)0;
        r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((r1 == 0)) {
            ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x158) = (uint8_t)0x7;
    return a0;
}
}   // namespace f4m_1428be020

// @f4 0x1428be0a0
namespace f4m_1428be0a0 {
extern "C" void* DAT_14309c398;
extern "C" char DAT_1461e0900;
extern "C" void FUN_141d0d920(void* a, void* b);
extern "C" void FUN_141bb6680(void* self);

struct Ref_1428be0a0 {
    virtual void Unk00();
    virtual void Unk08();
    volatile long refCount;
};

struct Cls_1428be0a0 {
    void* vtable;
    uint8_t unk08[0x168];
    void* ptr170;
    uint8_t unk178[0x48];
    Ref_1428be0a0* ptr1c0;
};

extern "C" void FUN_1428be0a0(Cls_1428be0a0* self)
{
    void* p = self->ptr170;
    self->vtable = &DAT_14309c398;
    if (p != nullptr) {
        FUN_141d0d920(&DAT_1461e0900, p);
        self->ptr170 = nullptr;
    }
    Ref_1428be0a0* ref = self->ptr1c0;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->Unk08();
        }
    }
    FUN_141bb6680(self);
}
}   // namespace f4m_1428be0a0

// @f4 0x1428be110
namespace f4m_1428be110 {
struct Pool_1428be110 { char pad[8]; };
extern Pool_1428be110 DAT_1461e0900;
void FUN_141d0d910(Pool_1428be110* pool, void* obj);
void FUN_141d0d920(Pool_1428be110* pool, void* obj);

struct Owner_1428be110 {
    char pad[0x170];
    void* object;
    uint32_t value;
};

void FUN_1428be110(Owner_1428be110* self, uint32_t value, void* object)
{
    if (self->object)
        FUN_141d0d920(&DAT_1461e0900, self->object);
    FUN_141d0d910(&DAT_1461e0900, object);
    self->value = value;
    self->object = object;
}
}   // namespace f4m_1428be110

// @f4 0x1428be180
namespace f4m_1428be180 {
extern char DAT_1461e0900[];
struct Object_1428be180 {
    char pad00[0x170];
    void* entry;  // 170
};
void FUN_141d0d920(void* table, void* entry);

// Removes the object's entry (+0x170) from the table at 0x1461e0900 and clears it.
void FUN_1428be180(Object_1428be180* object)
{
    if (object->entry) {
        FUN_141d0d920(DAT_1461e0900, object->entry);
        object->entry = 0;
    }
}
}   // namespace f4m_1428be180

// @f4 0x1428be1c0
namespace f4m_1428be1c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object*);
};

struct Object2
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
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void* vf42(void*);
    int m8; // +0x8
    uint8_t padc[0x4c];
    Object6* m58; // +0x58
};

struct Object3
{
    uint8_t pad0[0x138];
    Object4* m138; // +0x138
    uint8_t pad140[0x80];
    Object9* m1c0; // +0x1c0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
    uint8_t pad8[0x28];
    unsigned __int64 m30; // +0x30
    uint8_t pad38[0x20];
    Object5* m58; // +0x58
};

struct Object5
{
    uint8_t pad0[0x50];
    Object7* m50; // +0x50
};

struct Object6
{
    uint8_t pad0[0x50];
    Object8* m50; // +0x50
};

struct Object7
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object8
{
    virtual void vf0();
    virtual void* vf1(void*);
    int m8; // +0x8
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_146721908[];
Object2* FUN_141b94b00(Object*);
void* FUN_1427bc3e0(Object2*, int, bool);
void* FUN_1427bc560(Object2*, void*, unsigned char);

void FUN_1428be1c0(Object3* apArg1, Object* apArg2)
{
    if (apArg2 != 0)
    {
        void* result = apArg2->vf2(apArg2);
        void* value16 = apArg2;
        if (result == DAT_146721908)
        {
            Object2* result2 = (Object2*)FUN_141b94b00(apArg2);
            FUN_1427bc560(result2, result2->m58, 1);
            void* value12 = apArg2;
            if (apArg1->m138 != 0)
            {
                void* result4 = apArg1->m138->vf2();
                void* value11 = apArg2;
                if (result4 == DAT_146721908)
                {
                    Object4* value5 = apArg1->m138;
                    FUN_1427bc3e0(result2, 0x25, ((unsigned __int64)(apArg1->m138->m30 & 0x2000000000) > 0));
                    if (value5->m58->m50 != 0 && (void*)result2->m58->m50 != (void*)value5->m58->m50)
                    {
                        Object6* value7 = result2->m58;
                        void* value8 = value5->m58->m50;
                        Object8* value9 = result2->m58->m50;
                        _InterlockedIncrement((long*)&value5->m58->m50->m8);
                        value7->m50 = (Object8*)value8;
                        if (value9 != 0)
                        {
                            long count0 = _InterlockedDecrement((long*)&value9->m8);
                            if (count0 == 0)
                            {
                                value9->vf1(value8);
                            }
                        }
                    }
                    value11 = value5;
                }
                value12 = value11;
            }
            result2->vf42(apArg1);
            if ((void*)apArg1->m1c0 != (void*)result2)
            {
                Object9* value14 = apArg1->m1c0;
                _InterlockedIncrement((long*)&result2->m8);
                apArg1->m1c0 = (Object9*)result2;
                if (value14 != 0)
                {
                    if (_InterlockedDecrement((long*)&value14->m8) == 0)
                    {
                        value14->vf1();
                    }
                }
            }
            value16 = value12;
        }
    }
}
}   // namespace f4m_1428be1c0

// @f4 0x1428be2e0
namespace f4m_1428be2e0 {
class BSMultiIndexTriShape;

BSMultiIndexTriShape* FUN_1428be2e0(BSMultiIndexTriShape* self)
{
    return self;
}
}   // namespace f4m_1428be2e0

// @f4 0x1428be2f0
namespace f4m_1428be2f0 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x1c0.  src: reasoned name
struct Holder {
    char unknown000[0x1c0];
    RefObject* object;

    void FUN_1428be2f0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_1428be2f0(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1428be2f0

// @f4 0x1428be330
namespace f4m_1428be330 {
// The part's setting at +0x48.  src: reasoned name
struct Part {
    char unknown000[0x48];
    void* setting;
};

// An object with an optional part at +0x1c0.  src: reasoned name
struct Owner {
    char unknown000[0x1c0];
    Part* part;

    void FUN_1428be330(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_1428be330(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_1428be330

// @f4 0x1428be350
namespace f4m_1428be350 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1428be350(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428be350

// @f4 0x1428be360
namespace f4m_1428be360 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428be360(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428be360

// @f4 0x1428be3f0
namespace f4m_1428be3f0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428be3f0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428be3f0

// @f4 0x1428be410
namespace f4m_1428be410 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428be410(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428be410

// @f4 0x1428be470
namespace f4m_1428be470 {
struct RefCounted
{
    virtual ~RefCounted();
    virtual void DeleteThis();
    long references;
};

struct ResourcePointer
{
    RefCounted* resource;

    ResourcePointer& FUN_1428be470(RefCounted* replacement);
};

ResourcePointer& ResourcePointer::FUN_1428be470(RefCounted* replacement)
{
    RefCounted* previous = resource;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        resource = replacement;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
            previous->DeleteThis();
    }
    return *this;
}
}   // namespace f4m_1428be470

// @f4 0x1428be4b0
namespace f4m_1428be4b0 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;extern void* DAT_14309c398[];struct Manager{void FUN_141d0d920(void*);};extern Manager DAT_1461e0900;struct Ref{virtual void v0();virtual void DeleteThis();long count;};struct Object{void* vtable;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* handle;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;Ref* reference;void FUN_141bb6680();Object* FUN_1428be4b0(unsigned);};Object* Object::FUN_1428be4b0(unsigned flags){void* h=handle;vtable=DAT_14309c398;if(h){DAT_1461e0900.FUN_141d0d920(h);handle=0;}Ref* r=reference;if(r && !_InterlockedDecrement(&r->count))r->DeleteThis();FUN_141bb6680();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(this,true);}return this;}
}   // namespace f4m_1428be4b0

// @f4 0x1428be560
namespace f4m_1428be560 {
class NiRTTI;
class BSMultiIndexTriShape;
extern const NiRTTI DAT_1467331d0;

// src: RTTI identifies the receiver of FUN_1428be560. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSMultiIndexTriShape_GetRTTI(const BSMultiIndexTriShape*)
{
    return &DAT_1467331d0;
}
}   // namespace f4m_1428be560

// @f4 0x1428be570
namespace f4m_1428be570 {
// FUN_1428be570: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1428be570 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1428be570 {
    uint64_t unk00;  // 00

    void FUN_1428be570(Inner_1428be570* a_object);
};

void Object_1428be570::FUN_1428be570(Inner_1428be570* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1428be570

// @f4 0x1428be590
namespace f4m_1428be590 {
class RefObject_1428be590 {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Data_1428be590 {
    char pad00[0x50];
    RefObject_1428be590* object;  // 50
};
struct Owner_1428be590 {
    char pad00[0x58];
    Data_1428be590* data;  // 58
};

// Sets the reference-counted object at +0x50 of the data.
void FUN_1428be590(Owner_1428be590* owner, RefObject_1428be590* object)
{
    Data_1428be590* data = owner->data;
    RefObject_1428be590* old = data->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        data->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_1428be590

// @f4 0x1428be6d0
namespace f4m_1428be6d0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	float f14c;
	unsigned char u150;
};

struct Arg1
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	float f14c;
	unsigned char u150;
};

void FUN_141cd4700();

void FUN_1428be6d0(Object* apThis, Arg1* apArg1)
{
	FUN_141cd4700();
	float v0 = apThis->f14c;
	apArg1->u140 = apThis->u140;
	apArg1->u144 = apThis->u144;
	apArg1->u148 = apThis->u148;
	apArg1->f14c = v0;
	unsigned char v1 = apThis->u150;
	apArg1->u150 = (unsigned char)v1;
}
}   // namespace f4m_1428be6d0

// @f4 0x1428be7f0
namespace f4m_1428be7f0 {
void FUN_141b985b0();

void FUN_1428be7f0(void)
{
    FUN_141b985b0();
    return;
}
}   // namespace f4m_1428be7f0

// @f4 0x1428be800
namespace f4m_1428be800 {
unsigned char FUN_141b98650();

bool FUN_1428be800()
{
    unsigned char result = FUN_141b98650();
    return result != 0;
}
}   // namespace f4m_1428be800

// @f4 0x1428be820
namespace f4m_1428be820 {
extern "C" void FUN_141b986e0(void* self, void* arg);
extern "C" void FUN_141bb2570(void* self, void* arg);

struct Cls_1428be820 {
    uint8_t unk00[0x140];
    uint8_t field140[0x10];
    uint8_t field150[0x250];
};

struct Cls_1428be820_arg {
    uint8_t unk00[0x3a0];
    void* field3a0;
};

extern "C" void FUN_1428be820(Cls_1428be820* self, Cls_1428be820_arg* arg)
{
    FUN_141b986e0(self, arg);
    FUN_141bb2570(self->field140, arg);
    void* obj = arg->field3a0;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef uint64_t(__fastcall* Fn)(void*, void*, uint32_t);
    uint64_t result = reinterpret_cast<Fn>(vtable[6])(obj, self->field150, 1);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(obj) + 8) += result;
}
}   // namespace f4m_1428be820

// @f4 0x1428beb80
namespace f4m_1428beb80 {
class NiBound { public: float x, y, z, r; };
class NiCullingProcess;
class NiAVObject
{
public:
    virtual void av00();
    char unk08[0xa8];
    NiBound kWorldBound;
};
class NiNode : public NiAVObject
{
public:
    virtual void OnVisible(NiCullingProcess& arCuller);
};
class BSNiNode : public NiNode
{
public:
    char unk[0x30];
};
class NiCullingProcess
{
public:
    virtual void cv00();
    virtual void cv01();
    virtual void cv02();
    virtual void cv03();
    virtual void cv04();
    virtual void cv05();
    virtual void cv06();
    virtual void cv07();
    virtual void cv08();
    virtual void cv09();
    virtual void cv0a();
    virtual void cv0b();
    virtual void cv0c();
    virtual void cv0d();
    virtual void cv0e();
    virtual void cv0f();
    virtual void cv10();
    virtual void cv11();
    virtual void cv12();
    virtual void cv13();
    virtual void cv14();
    virtual void cv15();
    virtual void cv16();
    virtual void cv17();
    virtual void cv18();
    virtual void cv19();
    virtual void cv1a();
    virtual void cv1b();
    virtual void cv1c();
    virtual void cv1d();
    virtual void cv1e();
    virtual void cv1f();
    virtual void cv20();
    virtual void cv21();
    virtual void cv22();
    virtual void cv23();
    virtual void cv24();
    virtual void cv25();
    virtual void cv26();
    virtual void cv27();
    virtual void cv28();
    virtual void cv29();
    virtual void cv2a();
    virtual void BeginVisit(const NiBound* apBound, unsigned int auiFlags);
    virtual void EndVisit();
    char unk08[0x188];
    NiCullingProcess* pSubProcess;
    char unk198[0x80];
    NiBound* pCurBound;
    int iIndex;
    unsigned char ucFlagA;
    unsigned char ucFlagB;
};
class BSOrderedNode : public BSNiNode
{
public:
    char unk[0x38];
    virtual void OnVisible(NiCullingProcess& arCuller);
};
// src: PC_PDB_2019 0x1428beb80
void BSOrderedNode::OnVisible(NiCullingProcess& arCuller)
{
    NiCullingProcess* pSub = arCuller.pSubProcess;
    if (pSub)
    {
        pSub->BeginVisit(&kWorldBound, 0);
    }
    else
    {
        arCuller.iIndex = -1;
        arCuller.ucFlagA = 0;
        arCuller.ucFlagB = 1;
        arCuller.pCurBound = &kWorldBound;
    }
    NiNode::OnVisible(arCuller);
    if (pSub)
        pSub->EndVisit();
    else
        arCuller.ucFlagB = 0;
}
}   // namespace f4m_1428beb80

// @f4 0x1428bec30
namespace f4m_1428bec30 {
void FUN_141b99210(void*);
void FUN_1428bec90(void*);

void FUN_1428bec30(void* apArg1)
{
    FUN_141b99210(apArg1);
    FUN_1428bec90(apArg1);
}
}   // namespace f4m_1428bec30

// @f4 0x1428bec60
namespace f4m_1428bec60 {
void FUN_141b99400(void*);
void FUN_1428bec90(void*);

void FUN_1428bec60(void* apArg1)
{
    FUN_141b99400(apArg1);
    FUN_1428bec90(apArg1);
}
}   // namespace f4m_1428bec60

// @f4 0x1428bede0
namespace f4m_1428bede0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1428be910();

void FUN_1428bede0(void)
{
    FUN_1428be910();
    return;
}
}   // namespace f4m_1428bede0

// @f4 0x1428bedf0
namespace f4m_1428bedf0 {
extern const void* const DAT_14309c5c8[];
void FUN_141cd4a20(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSOrderedNode; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSOrderedNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_14309c5c8;
    FUN_141cd4a20(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_1428bedf0

// @f4 0x1428bee50
namespace f4m_1428bee50 {
class NiRTTI;
class BSOrderedNode;
extern const NiRTTI DAT_1467331e0;

// src: RTTI identifies the receiver of FUN_1428bee50. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSOrderedNode_GetRTTI(const BSOrderedNode*)
{
    return &DAT_1467331e0;
}
}   // namespace f4m_1428bee50

// @f4 0x1428bee60
namespace f4m_1428bee60 {
struct Object;

struct Object
{
	char pad00[0x218];
	unsigned __int64 u218;
	unsigned int u220;
	unsigned char u224;
	unsigned char u225;
};



void FUN_1428bee60(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	apThis->u220 = 0xffffffff;
	apThis->u225 = 1;
	apThis->u218 = auiArg1;
	apThis->u224 = (unsigned char)auiArg2;
}
}   // namespace f4m_1428bee60

// @f4 0x1428bee80
namespace f4m_1428bee80 {
uint64_t FUN_142890c10(uint64_t, uint64_t);

extern unsigned char DAT_14309c870[];
extern unsigned char DAT_14309c7f8[];
extern unsigned char DAT_14309c868[];
extern uint64_t DAT_1467331f0;

uint64_t FUN_1428bee80(uint64_t arg1)
{
    FUN_142890c10(arg1, reinterpret_cast<uintptr_t>(DAT_14309c870));
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 3;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14309c7f8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_14309c868);
    DAT_1467331f0 = arg1;
    return arg1;
}
}   // namespace f4m_1428bee80

// @f4 0x1428beed0
namespace f4m_1428beed0 {
extern void* DAT_14309c7f8[]; // ??_7BSParticleShader@@6B@
extern void* DAT_14309c868[]; // the vtable of the reload interface part at 0x10

class BSParticleShader;
extern BSParticleShader* DAT_1467331f0; // BSParticleShader::pInstance

void FUN_142891bf0();                         // releases the shared particle resources
void FUN_142890d10(BSParticleShader* shader); // BSShader destructor

// src: RTTI
class BSParticleShader
{
public:
    void FUN_1428beed0();

    void**   vtable;       // 0x00
    uint64_t unk08;
    void**   reloadVtable; // 0x10, the BSReloadShaderI part
};

// Destructor: reinstalls this class's vtables, clears the instance pointer, releases the shared resources, then
// destroys the base part.
void BSParticleShader::FUN_1428beed0()
{
    vtable = DAT_14309c7f8;
    reloadVtable = DAT_14309c868;
    DAT_1467331f0 = NULL;
    FUN_142891bf0();
    FUN_142890d10(this);
}
}   // namespace f4m_1428beed0

// @f4 0x1428bef20
namespace f4m_1428bef20 {
// Shader virtual function slot 3: render state setup for a technique,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(DAT_1461ddc68, stateOffset);
}

struct BSParticleShader {
    void FUN_1428bef20(uint32_t technique);
};

void FUN_142892020(BSParticleShader* shader);

void BSParticleShader::FUN_1428bef20(uint32_t technique)
{
    if (technique != 4 && technique != 5) {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.BlendMode() != 3) {
            state.Dirty() |= 4;
            state.BlendMode() = 3;
        }
    }
    FUN_142892020(this);
}
}   // namespace f4m_1428bef20

// @f4 0x1428bef80
namespace f4m_1428bef80 {
struct RenderPassState {
  unsigned int dirty;
  unsigned char stateData[0xa8 - 4];
  unsigned int depthMode;
  unsigned char pipelineBindings[0x620 - 0xac];
  void *geometryConstantBuffer;
};

struct RenderPassContext {
  unsigned char contextData[0x1b70];
  RenderPassState state;
};

struct ContextMethods {
  void *deviceMethods[7];
  void (*VSSetConstantBuffers)(void *, unsigned, unsigned, void **);
  void *shaderMethods[7];
  void (*Unmap)(void *, void *, unsigned);
};
struct DeviceContext {
  ContextMethods *methods;
};

struct ConstantGroup {
  void *buffer;
  float *data;
};
struct VertexShaderInfo {
  unsigned char shaderData[0x73];
  unsigned char constantIndex;
};

extern __declspec(thread) RenderPassContext *DAT_146a8cb20;
extern __declspec(thread) DeviceContext *DAT_146a8cb18;
extern RenderPassContext *DAT_1461ddc68;
extern VertexShaderInfo *DAT_146732e10;
extern char DAT_1461e0900;
extern float DAT_146722200[];
extern unsigned DAT_14384fd50;
extern unsigned DAT_14384fd54;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
extern float DAT_1438caf6c;

inline RenderPassState &CurrentPassState() {
  return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

class BSShader;
extern unsigned int FUN_14291bdb0(unsigned int auiID);
extern unsigned int FUN_14291bdd0(unsigned int auiID);
extern bool FUN_142891db0(BSShader *self, unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
extern ConstantGroup *FUN_142803d20(void *self, void *apShader, int aeLevel);
extern void FUN_141d1ebb0();

class BSShader {
public:
  virtual void Destroy();
  unsigned char shaderData[0x110];
};
class BSParticleShader : public BSShader {
public:
  unsigned int uiCurrentTechniqueID;
  virtual bool SetupTechnique(unsigned int auiCurrentPass);
};

// src: PC_PDB_2019 0x1428bef80
bool BSParticleShader::SetupTechnique(unsigned int auiCurrentPass) {
  unsigned int vertexShaderID = FUN_14291bdb0(auiCurrentPass);
  unsigned int pixelShaderID = FUN_14291bdd0(auiCurrentPass);
  bool result = FUN_142891db0(this, vertexShaderID, 0, 0, pixelShaderID);
  if (result) {
    ConstantGroup *group = FUN_142803d20(&DAT_1461e0900, DAT_146732e10, 0);
    uiCurrentTechniqueID = auiCurrentPass;
    unsigned int width = (unsigned int)((float)DAT_14384fd50 * DAT_143850cb8);
    unsigned int height = (unsigned int)((float)DAT_14384fd54 * DAT_143850cbc);
    float aspect = (float)width / (float)height;
    unsigned char index = DAT_146732e10->constantIndex;
    float *constants = index != 0xff ? group->data + index : DAT_146722200;
    float scale = 1.0f / DAT_1438caf6c;
    constants[0] = scale;
    constants[1] = scale * aspect;
    constants[2] = 1.0f;
    constants[3] = 1.0f;
    if (auiCurrentPass - 4 > 1) {
      RenderPassState &state = CurrentPassState();
      if (state.depthMode != 1) {
        state.dirty |= 4;
        state.depthMode = 1;
      }
    }
    FUN_141d1ebb0();
    if (group->buffer)
      DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, group->buffer, 0);
    FUN_141d1ebb0();
    RenderPassState &state = CurrentPassState();
    if (group->buffer != state.geometryConstantBuffer) {
      DAT_146a8cb18->methods->VSSetConstantBuffers(DAT_146a8cb18, 0, 1, &group->buffer);
      state.geometryConstantBuffer = group->buffer;
    }
  }
  return result;
}
}   // namespace f4m_1428bef80
