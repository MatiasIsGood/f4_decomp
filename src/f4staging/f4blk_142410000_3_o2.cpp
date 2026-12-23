// src/f4staging/f4blk_142410000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>

// @f4 0x142413040
namespace f4m_142413040 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    char pad8[0x38];
    __int64 m40; // +0x40
    __int64 m48; // +0x48
    __int64 m50; // +0x50
    __int64 m58; // +0x58
    __int64 m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142f187c0[];
Object* FUN_142080150(void*, void*);
void FUN_142166f40(Object*, void*);

void* FUN_142413040(Object2* __restrict apArg1, void* apArg2)
{
    Object* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142166f40(result, apArg2);
        result->m40 = -1;
        result->m0 = DAT_142f187c0;
        result->m48 = -1;
        result->m50 = -1;
        result->m58 = -1;
        result->m60 = -1;
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142413040

// @f4 0x1424130e0
namespace f4m_1424130e0 {
// Stand-in layouts: named fields at the offsets the engine object uses.
struct N {
    void* vtable;   // 0x00
    void* n08;
    void* n10;
    void* n18;
    void* n20;
    void* n28;      // 0x28
    void* n30;
    void* n38;
    void* n40;
    void* n48;
    void* n50;
    void* n58;
    void* n60;      // 0x60
};

struct T {
    void* t00; void* t08; void* t10; void* t18; void* t20;
    void* t28; void* t30; void* t38; void* t40; void* t48;
    void* t50; void* t58; void* t60; void* t68; void* t70;
    void* t78;
    void* t80;      // 0x80
};

struct A {
    void* a00;
    void* a08;
    void* a10;      // 0x10
};

struct B {
    void* b000; void* b008; void* b010; void* b018; void* b020;
    void* b028; void* b030; void* b038; void* b040; void* b048;
    void* b050; void* b058; void* b060; void* b068; void* b070;
    void* b078; void* b080; void* b088; void* b090; void* b098;
    void* b0a0; void* b0a8; void* b0b0; void* b0b8; void* b0c0;
    void* b0c8; void* b0d0; void* b0d8; void* b0e0; void* b0e8;
    void* b0f0; void* b0f8; void* b100; void* b108; void* b110;
    void* b118; void* b120; void* b128; void* b130; void* b138;
    void* b140; void* b148; void* b150; void* b158; void* b160;
    void* b168; void* b170; void* b178; void* b180; void* b188;
    void* b190; void* b198; void* b1a0; void* b1a8; void* b1b0;
    void* b1b8; void* b1c0; void* b1c8; void* b1d0; void* b1d8;
    void* b1e0; void* b1e8; void* b1f0; void* b1f8;
    void* b200;
    void* b208;      // 0x208
};

struct C {
    uint32_t c00; uint32_t c04; uint32_t c08; uint32_t c0c;
    uint32_t c10; uint32_t c14;
    uint32_t c18;    // 0x18
};

extern "C" char DAT_142f184a0;
extern "C" N* FUN_142080150(void* input);
extern "C" void FUN_142216d30(N* object, void* input);

// FUN_1424130e0: 139 bytes.
N** FUN_1424130e0(N** __restrict out, void* __restrict input)
{
    N* object = FUN_142080150(input);
    if (object) {
        FUN_142216d30(object, input);

        T* holder = (T*)object->n28;
        object->vtable = &DAT_142f184a0;
        A* a = (A*)holder->t80;
        *out = object;
        B* b = (B*)a->a10;
        void* raw = b->b208;
        void* slot = (char*)raw + 0x40;
        object->n60 = slot;
        ++((C*)slot)->c18;
    } else {
        *out = 0;
    }
    return out;
}
}   // namespace f4m_1424130e0

// @f4 0x142413170
namespace f4m_142413170 {
uint64_t FUN_142080150(uint64_t);
uint64_t FUN_1422175f0(uint64_t, uint64_t);

extern unsigned char DAT_142f17b50[];

uint64_t FUN_142413170(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_142080150(arg2);
    if (!(callResult1 == 0)) {
        FUN_1422175f0(callResult1, arg2);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x78) = 0;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f17b50);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_142413170

// @f4 0x1424131f0
namespace f4m_1424131f0 {
extern "C" const void* const DAT_142f17240[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    volatile int RefCount;
};

struct ASStringNodeHolder
{
    ASStringNode* pNode;

    ASStringNodeHolder& operator=(ASStringNode* node)
    {
        pNode = node;
        ASStringNode* n = pNode;
        ++n->RefCount;
        return *this;
    }
};

class ASStringManager
{
public:
    char mgrState[0x40];
    ASStringNode Builtin;
};

namespace AS3
{
class MovieRoot
{
public:
    char rootState[0x208];
    ASStringManager* pStringMgr;
};

class VM
{
public:
    char vmState[0x10];
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_gfx { class MouseCursorEvent; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl_events
{
class Event : public Traits {};
}
namespace fl_gfx
{
class MouseCursorEvent : public fl_events::Event
{
public:
    static Pickable<Instances::fl_gfx::MouseCursorEvent> MakeInstance(MouseCursorEvent& t);
};
}
}

namespace Instances
{
namespace fl_events
{
class Event
{
protected:
    __declspec(nothrow) Event(InstanceTraits::Traits& traits);
    const void* const* vtable;

    char eventState[0x20];
    AS3::Traits* pTraits;
    char eventTail[0x2c];
    unsigned char field5c;
    char field5dPad[3];
};
}

namespace fl_gfx
{
class MouseCursorEvent : public fl_events::Event
{
public:
    __forceinline __declspec(nothrow) explicit MouseCursorEvent(InstanceTraits::Traits& traits) : Event(traits)
    {
        const void* const** vt = (const void* const**)this;
        *vt = DAT_142f17240;
        ASStringManager* mgr = pTraits->pVM->pMovieRoot->pStringMgr;
        field60 = &mgr->Builtin;
        field5c &= 0xfe;
        field5c |= 2;
        field68 = 0;
    }

private:
    ASStringNodeHolder field60;
    int field68;
};
}
}

namespace InstanceTraits
{
namespace fl_gfx
{
// src: PC_PDB_2019 0x1424131f0
Pickable<Instances::fl_gfx::MouseCursorEvent> MouseCursorEvent::MakeInstance(MouseCursorEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_gfx::MouseCursorEvent>(
        storage ? new (storage) Instances::fl_gfx::MouseCursorEvent(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1424131f0

// @f4 0x142413310
namespace f4m_142413310 {
// src: PC_PDB_2019 0x142413310 (declaration types; members are read and written at byte offsets)

extern const void* const DAT_142f18230[];
uint8_t* FUN_142080150(uint8_t*);
void FUN_142218150(void*, uint8_t*) throw();

struct Base142413310 {
    const void* vt;
    uint8_t pad08[0x60];
    Base142413310(uint8_t* t) { FUN_142218150(this, t); }
};
struct Obj142413310 : Base142413310 {
    uint32_t m68;
    uint32_t m6c;
    Obj142413310(uint8_t* t) : Base142413310(t) {
        vt = DAT_142f18230;
        m68 = 0;
        m6c = 0;
    }
};

struct Pickable142413310 {
    Obj142413310* pV;
    explicit Pickable142413310(Obj142413310* p) : pV(p) {}
};

Pickable142413310 FUN_142413310(uint8_t* a1)
{
    return Pickable142413310(new (FUN_142080150(a1)) Obj142413310(a1));
}
}   // namespace f4m_142413310

// @f4 0x142413380
namespace f4m_142413380 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x68];
	unsigned int u70;
};

extern char DAT_142f18090[];
Result0* FUN_142080150(unsigned __int64);
void FUN_142216fa0(Result0*, unsigned __int64);
void FUN_1420be0d0(unsigned __int64, Result0*);

void FUN_142413380(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = FUN_142080150(auiArg2);
	Result0* v0;
	if (r0)
	{
	FUN_142216fa0(r0, auiArg2);
	r0->u70 = 0;
	r0->p0 = DAT_142f18090;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	FUN_1420be0d0(auiArg1, v0);
}
}   // namespace f4m_142413380

// @f4 0x1424133e0
namespace f4m_1424133e0 {
extern unsigned char DAT_142f17e20[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142216d30(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_1424133e0(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142216d30(created, source);
        created->unknown000 = DAT_142f17e20;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_1424133e0

// @f4 0x142413440
namespace f4m_142413440 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
};

extern char DAT_142f187c0[];
Result0* FUN_142080150(unsigned __int64);
void FUN_142166f40(Result0*, unsigned __int64);
void FUN_1420be0d0(unsigned __int64, Result0*);

void FUN_142413440(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = FUN_142080150(auiArg2);
	Result0* v0;
	if (r0)
	{
	FUN_142166f40(r0, auiArg2);
	r0->u40 = 0xffffffffffffffff;
	r0->p0 = DAT_142f187c0;
	r0->u48 = 0xffffffffffffffff;
	r0->u50 = 0xffffffffffffffff;
	r0->u58 = 0xffffffffffffffff;
	r0->u60 = 0xffffffffffffffff;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	FUN_1420be0d0(auiArg1, v0);
}
}   // namespace f4m_142413440

// @f4 0x1424134c0
namespace f4m_1424134c0 {
extern "C" void* FUN_142080150(void* t);
extern "C" void FUN_142216d30(void* obj, void* t);
extern "C" void FUN_1420be0d0(void* result, void* obj);

extern const uint8_t DAT_142f184a0[];

// src: PC_PDB_2019 0x1424134c0
void FUN_1424134c0(void* self, void* result, void* t)
{
    void* rdi = t;
    void* rsi = result;
    void* storage = FUN_142080150(t);
    void* rbx = storage;
    if (storage) {
        FUN_142216d30(storage, rdi);
        *(const void**)storage = DAT_142f184a0;
        void* rax = *(void**)((uint8_t*)storage + 0x28);
        void* rcx = *(void**)((uint8_t*)rax + 0x80);
        rax = *(void**)((uint8_t*)rcx + 0x10);
        rcx = *(void**)((uint8_t*)rax + 0x208);
        rcx = (uint8_t*)rcx + 0x40;
        *(void**)((uint8_t*)storage + 0x60) = rcx;
        ++*(uint32_t*)((uint8_t*)rcx + 0x18);
    } else {
        rbx = nullptr;
    }
    FUN_1420be0d0(rsi, rbx);
}
}   // namespace f4m_1424134c0

// @f4 0x142413540
namespace f4m_142413540 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x70];
	unsigned int u78;
};

extern char DAT_142f17b50[];
Result0* FUN_142080150(unsigned __int64);
void FUN_1422175f0(Result0*, unsigned __int64);
void FUN_1420be0d0(unsigned __int64, Result0*);

void FUN_142413540(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = FUN_142080150(auiArg2);
	Result0* v0;
	if (r0)
	{
	FUN_1422175f0(r0, auiArg2);
	r0->u78 = 0;
	r0->p0 = DAT_142f17b50;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	FUN_1420be0d0(auiArg1, v0);
}
}   // namespace f4m_142413540

// @f4 0x1424135a0
namespace f4m_1424135a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    uint8_t pad30[0x2c];
    unsigned char m5c; // +0x5c
    uint8_t pad5d[0x3];
    void* m60; // +0x60
    int m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char DAT_142f17240[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void FUN_142216d30(Object*, void*);

void FUN_1424135a0(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value6;
    if (result != 0)
    {
        FUN_142216d30(result, apArg3);
        result->m0 = DAT_142f17240;
        unsigned char* hoist0 = &result->m28->m80->m10->m208->m40;
        result->m60 = hoist0;
        Object6* sub = (Object6*)hoist0;
        ++sub->m18;
        result->m5c &= -2;
        result->m5c |= 2;
        result->m68 = 0;
        value6 = result;
    }
    else
    {
        value6 = 0;
    }
    FUN_1420be0d0(apArg2, value6);
}
}   // namespace f4m_1424135a0

// @f4 0x142413630
namespace f4m_142413630 {
// src: PC_PDB_2019 0x142413630 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142f178e0[];
uint8_t* FUN_142080150(uint8_t*);
void FUN_1420be0d0(uint8_t*, uint8_t*);
void FUN_1422178b0(uint8_t*, uint8_t*);

void FUN_142413630(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    r0 = FUN_142080150(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_1422178b0(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142f178e0;
        *(uint32_t*)((uint8_t*)(r0 + 0x88) + 4) = (uint32_t)0x0; *(uint32_t*)(r0 + 0x88) = (uint32_t)0x0;
        *(uint32_t*)(r0 + 0x90) = 0;
        v0 = 0;
        v1 = r0;
    } else {
        v0 = 0;
        v1 = 0;
    }
    FUN_1420be0d0(a1, v1);
}
}   // namespace f4m_142413630

// @f4 0x1424136a0
namespace f4m_1424136a0 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x60];
	unsigned __int64 u68;
};

extern char DAT_142f18230[];
Result0* FUN_142080150(unsigned __int64);
void FUN_142218150(Result0*, unsigned __int64);
void FUN_1420be0d0(unsigned __int64, Result0*);

void FUN_1424136a0(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = FUN_142080150(auiArg2);
	Result0* v0;
	if (r0)
	{
	FUN_142218150(r0, auiArg2);
	r0->u68 = 0;
	r0->p0 = DAT_142f18230;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	FUN_1420be0d0(auiArg1, v0);
}
}   // namespace f4m_1424136a0

// @f4 0x142413730
namespace f4m_142413730 {
namespace Scaleform {
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void FUN_14210ec90();       // RefCountVImpl::Release
    int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr(C* p) : pObject(p) {}
    ~Ptr() { if (pObject) pObject->FUN_14210ec90(); }
    operator C*() const { return pObject; }
    C* pObject;
};
}

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class ASString;

class Item : public RefCountVImpl {
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void SendMessage(void* target, const void* command, const void* message);   // slot 20
};

class Provider {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual Item* GetItem(unsigned int id);   // slot 3
};

struct Holder {
    char pad00[0x10];
    Provider provider;        // 0x10
};

struct Registry {
    char pad00[0x10];
    Holder* pHolder;          // 0x10
};

struct Owner {
    char pad00[0x2d0];
    Registry* pRegistry;      // 0x2d0
};

struct VM {
    char pad00[0x80];
    Owner* pOwner;            // 0x80
};

class Class {
public:
    char pad00[0x28];
    VM* pVM;                  // 0x28
};

namespace Instances { namespace fl_display {
class Sprite {
public:
    char pad00[0x60];
    void* pTarget;            // 0x60
};
}}

namespace Classes { namespace fl_gfx {

class IMEEx : public Class {
public:
    void SendLangBarMessage(const Value& result, Instances::fl_display::Sprite* mc, const ASString& command, const ASString& message);
};

// src: PC_PDB_2019 0x142413730
void IMEEx::SendLangBarMessage(const Value& result, Instances::fl_display::Sprite* mc, const ASString& command, const ASString& message)
{
    Holder* holder = pVM->pOwner->pRegistry->pHolder;
    if (!holder)
        return;
    Item* item = Ptr<Item>(holder->provider.GetItem(0x1b));
    if (item)
        item->SendMessage(mc->pTarget, &command, &message);
}

}}
}}}
}   // namespace f4m_142413730

// @f4 0x1424139d0
namespace f4m_1424139d0 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Flag_VerboseAction = 0x04 };
    bool IsVerboseAction() const { return (flags & Flag_VerboseAction) != 0; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class SystemEx
{
public:
    void actionVerboseGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "actionVerbose" (property getter of the ActionScript class SystemEx)
void SystemEx::actionVerboseGet(bool& result)
{
    result = traits->GetVM().GetMovieRoot().GetMovieImpl()->IsVerboseAction();
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_1424139d0

// @f4 0x142413a00
namespace f4m_142413a00 {
struct E
{
    uint8_t unknown000[0xc];
    uint8_t unknown00c;
};

struct D
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220(uint8_t value);
};

struct C
{
    uint8_t unknown000[0x10];
    D* unknown010;
};

struct B
{
    uint8_t unknown000[0x20];
    E* unknown020;
    uint8_t unknown028[0x2a8];
    C* unknown2d0;
};

struct A
{
    uint8_t unknown000[0x80];
    B* unknown080;
};

struct Object
{
    uint8_t unknown000[0x28];
    A* unknown028;
};

void FUN_142413a00(Object* object, uint32_t index, uint8_t value)
{
    object->unknown028->unknown080->unknown2d0->unknown010->unknown220(value);
    object->unknown028->unknown080->unknown020->unknown00c = value;
}
}   // namespace f4m_142413a00

// @f4 0x142413a60
namespace f4m_142413a60 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Shift_AlwaysEnableArrowKeys = 24, Mask_AlwaysEnableArrowKeys = 3 };   // two bits: 0 not set, 1 on, 3 stands for -1
    int GetAlwaysEnableArrowKeys() const
    {
        unsigned state = (flags >> Shift_AlwaysEnableArrowKeys) & Mask_AlwaysEnableArrowKeys;
        return state == 3 ? -1 : static_cast<int>(state);
    }
    void SetAlwaysEnableArrowKeys(int state)
    {
        flags = (flags & ~(static_cast<unsigned>(Mask_AlwaysEnableArrowKeys) << Shift_AlwaysEnableArrowKeys)) | ((state & Mask_AlwaysEnableArrowKeys) << Shift_AlwaysEnableArrowKeys);
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void alwaysEnableArrowKeysGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "alwaysEnableArrowKeys" (property getter of the ActionScript class FocusManager)
void FocusManager::alwaysEnableArrowKeysGet(bool& result)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        const MovieImpl* movie = vm.GetMovieRoot().GetMovieImpl();
        if (movie->GetAlwaysEnableArrowKeys() != 0)
            result = movie->GetAlwaysEnableArrowKeys() == 1;
        else
            result = false;
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413a60

// @f4 0x142413ac0
namespace f4m_142413ac0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142413ac0;
struct Object2_142413ac0;
struct Object3_142413ac0;
struct Object4_142413ac0;
struct Object5_142413ac0;

struct Object_142413ac0
{
    uint8_t pad0[0x28];
    Object2_142413ac0* m28; // +0x28
};

struct Object2_142413ac0
{
    uint8_t pad0[0x80];
    Object3_142413ac0* m80; // +0x80
};

struct Object3_142413ac0
{
    uint8_t pad0[0x2d0];
    Object4_142413ac0* m2d0; // +0x2d0
    uint8_t pad2d8[0xe8];
    unsigned char m3c0; // +0x3c0
};

struct Object4_142413ac0
{
    uint8_t pad0[0x10];
    Object5_142413ac0* m10; // +0x10
};

struct Object5_142413ac0
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};


void FUN_142413ac0(Object_142413ac0* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg1->m28->m80->m3c0 != 0)
    {
        Object5_142413ac0* value = apArg1->m28->m80->m2d0->m10;
        apArg1->m28->m80->m2d0->m10->m2f80 &= -0x3000001;
        value->m2f80 |= (apArg3 & 3) * 0x1000000;
    }
}
}   // namespace f4m_142413ac0

// @f4 0x142413b00
namespace f4m_142413b00 {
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
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x3c0];
    unsigned char m3c0;
};

struct Object5
{
    uint8_t pad0[0x60];
    Object9* m60;
};

struct Object6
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
    virtual void* vf12(void*);
    virtual void vf13();
    virtual void vf14();
    virtual void* vf15(void*);
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    void* m0;
};

struct Object9
{
    uint8_t pad0[0xe0];
    void* me0;
    uint8_t pade8[0x14];
    int mfc;
};

struct StackObj30
{
    void* m0;
    Object3* m8;
    void* m10;
    void* m18;
};

extern "C" Object6* DAT_146577eb0;
extern "C" void* FUN_14205fb80(void*, int, void*);
extern "C" void* FUN_1420d83e0(void*, void*);
extern "C" void FUN_1421aca00(void*);
extern "C" void FUN_142284070(void*, void*, __int64, int, void*);
extern "C" void FUN_142292a20(void*, unsigned __int64);
extern "C" unsigned char FUN_142295270(void*);
extern "C" void FUN_142296640(void*, void*);
extern "C" void FUN_1422982b0(void*);

void FUN_142413b00(Object* apArg1, void* apArg2, Object5* apArg3, Object7* apArg4)
{
    StackObj30 tmp;
    if (apArg3 == 0)
    {
        void* value = apArg1->m28->m80;
        void* result = FUN_14205fb80(&tmp, 0x5e3, apArg1->m28->m80);
        FUN_1420d83e0(value, result);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            FUN_1421aca00(node);
        }
        return;
    }
    if (apArg1->m28->m80->m3c0 != 0)
    {
        Object9* value5 = apArg3->m60;
        unsigned char result4 = FUN_142295270(value5);
        if (result4 == 0)
        {
            void* result5 = DAT_146577eb0->vf15(value5);
            Object8* value8 = apArg4->m0;
            void* zero = 0;
            tmp.m0 = zero;
            tmp.m18 = result5;
            tmp.m8 = (Object3 *)(zero);
            tmp.m10 = zero;
            FUN_142284070(value5->me0, value8->m0, -1, 0, &tmp);
            value5->mfc |= 0x10000;
            if (tmp.m8 > 0)
            {
                FUN_142296640(value5, &tmp);
            }
            FUN_1422982b0(value5);
            FUN_142292a20(tmp.m0, (unsigned __int64)(tmp.m8));
            DAT_146577eb0->vf12(tmp.m0);
        }
    }
}
}   // namespace f4m_142413b00

// @f4 0x142413c20
namespace f4m_142413c20 {
class DispatchInterface142413c20_18 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_1422253d0(uint64_t, uint64_t);
uint64_t FUN_1420c6790(uint64_t);

uint64_t FUN_142413c20(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    *reinterpret_cast<uint64_t*>(arg2) = 0;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142413c20_18*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(callResult1);
    FUN_1422253d0(arg2, value4);
    const uint64_t value6 = outputValue1;
    if (value6 == 0) {
        return arg2;
    }
    if ((static_cast<uint8_t>(value6) & 1) != 0) {
        return arg2;
    }
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value6 + 0x20);
    if ((value7 & 0x3fffff) == 0) {
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(value6 + 0x20) = (value7 - 1);
    FUN_1420c6790(value6);
    return arg2;
}
}   // namespace f4m_142413c20

// @f4 0x142413c80
namespace f4m_142413c80 {
class DispatchInterface142413c80_11 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_1422253d0(uint64_t, uint64_t);
uint64_t FUN_1420c6790(uint64_t);

uint64_t FUN_142413c80(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142413c80_11*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1);
    const uint64_t callResult2 = FUN_1422253d0(arg2, value3);
    const uint64_t value5 = outputValue1;
    if (value5 == 0) {
        return callResult2;
    }
    if ((static_cast<uint8_t>(value5) & 1) != 0) {
        return callResult2;
    }
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5 + 0x20);
    if ((value6 & 0x3fffff) == 0) {
        return static_cast<uint64_t>(value6);
    }
    *reinterpret_cast<uint32_t*>(value5 + 0x20) = (value6 - 1);
    const uint64_t callResult3 = FUN_1420c6790(value5);
    return callResult3;
}
}   // namespace f4m_142413c80

// @f4 0x142413cd0
namespace f4m_142413cd0 {
// Same code as 0x1422cfb80 (matched). Original name unknown.

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class Object {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

namespace fl_vec {

template <typename T>
class VectorBase {
public:
    T* Data;
    unsigned Count;
    unsigned Capacity;
    void* unk50;
    void* unk58;
    unsigned long Length;
    unsigned long unk64;
    unsigned long unk68;
    unsigned long unk6c;
    void* unk70;
};

class Vector_uint : public Object {
public:
    VectorBase<unsigned long> V;
    void FUN_142413cd0(unsigned long& result);
};

void Vector_uint::FUN_142413cd0(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace f4m_142413cd0

// @f4 0x142413ce0
namespace f4m_142413ce0 {
struct Record_142413ce0
{
    unsigned char unknown[0x60];
    unsigned value;
};

void FUN_142413ce0(Record_142413ce0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142413ce0

// @f4 0x142413cf0
namespace f4m_142413cf0 {
struct Record_142413cf0
{
    unsigned char unknown[0x64];
    unsigned value;
};

void FUN_142413cf0(const Record_142413cf0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_142413cf0

// @f4 0x142413d00
namespace f4m_142413d00 {
struct Record_142413d00
{
    unsigned char unknown[0x64];
    unsigned value;
};

void FUN_142413d00(Record_142413d00* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142413d00

// @f4 0x142413d10
namespace f4m_142413d10 {
// A reference-counted object whose count sits at +0x18.  src: reasoned name
struct RefObject {
    char pad00[0x18];
    uint32_t refCount;  // +0x18
};

// The table the object is looked up in.  src: reasoned name
struct ObjectTable {
    char pad00[0x80];
    void* head;         // +0x80
};

// The owner of the table.  src: reasoned name
struct ObjectOwner {
    char pad00[0x28];
    ObjectTable* table;  // +0x28
};

RefObject** FUN_1420dc4c0(void* table, RefObject** out);
void FUN_1421aca00(RefObject* object);

// Drops one reference and frees the object on the last one.  src: reasoned name
static inline void Release(RefObject* object)
{
    if (--object->refCount == 0)
        FUN_1421aca00(object);
}

// Points the destination at the first object of the owner's table.  src: reasoned name
void FUN_142413d10(ObjectOwner* self, RefObject** dest)
{
    RefObject* temp;
    void* head = self->table->head;
    RefObject** slot = FUN_1420dc4c0(head, &temp);
    RefObject* value = *slot;
    ++value->refCount;

    Release(*dest);
    *dest = value;
    Release(temp);
}
}   // namespace f4m_142413d10

// @f4 0x142413d70
namespace f4m_142413d70 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    void DisableBatching(bool disable);
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class DisplayObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class DisplayObjectEx
{
public:
    void disableBatching(const Value& result, Instances::fl_display::DisplayObject* object, bool disable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "disableBatching" (method of the ActionScript class DisplayObjectEx)
void DisplayObjectEx::disableBatching(const Value& result, Instances::fl_display::DisplayObject* object, bool disable)
{
    if (object)
        object->pDispObj->DisableBatching(disable);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413d70

// @f4 0x142413d90
namespace f4m_142413d90 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Shift_DisableFocusKeys = 30, Mask_DisableFocusKeys = 3 };   // two bits: 0 not set, 1 on, 3 stands for -1
    int GetDisableFocusKeys() const
    {
        unsigned state = (flags >> Shift_DisableFocusKeys) & Mask_DisableFocusKeys;
        return state == 3 ? -1 : static_cast<int>(state);
    }
    void SetDisableFocusKeys(int state)
    {
        flags = (flags & ~(static_cast<unsigned>(Mask_DisableFocusKeys) << Shift_DisableFocusKeys)) | ((state & Mask_DisableFocusKeys) << Shift_DisableFocusKeys);
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void disableFocusKeysGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "disableFocusKeys" (property getter of the ActionScript class FocusManager)
void FocusManager::disableFocusKeysGet(bool& result)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        const MovieImpl* movie = vm.GetMovieRoot().GetMovieImpl();
        if (movie->GetDisableFocusKeys() != 0)
            result = movie->GetDisableFocusKeys() == 1;
        else
            result = false;
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413d90

// @f4 0x142413df0
namespace f4m_142413df0 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Shift_DisableFocusKeys = 30, Mask_DisableFocusKeys = 3 };   // two bits: 0 not set, 1 on, 3 stands for -1
    int GetDisableFocusKeys() const
    {
        unsigned state = (flags >> Shift_DisableFocusKeys) & Mask_DisableFocusKeys;
        return state == 3 ? -1 : static_cast<int>(state);
    }
    void SetDisableFocusKeys(int state)
    {
        flags = (flags & ~(static_cast<unsigned>(Mask_DisableFocusKeys) << Shift_DisableFocusKeys)) | ((state & Mask_DisableFocusKeys) << Shift_DisableFocusKeys);
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
};

namespace AS3 {

class Value;
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void disableFocusKeysSet(const Value& result, bool enable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "disableFocusKeys" (property setter of the ActionScript class FocusManager)
void FocusManager::disableFocusKeysSet(const Value& result, bool enable)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        vm.GetMovieRoot().GetMovieImpl()->SetDisableFocusKeys(enable);
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413df0

// @f4 0x142413e30
namespace f4m_142413e30 {
namespace Scaleform { namespace GFx {

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class Extensions
{
public:
    void enabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "enabled" (property getter of the ActionScript class Extensions)
void Extensions::enabledGet(bool& result)
{
    result = traits->GetVM().extensionsEnabled;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413e30

// @f4 0x142413e50
namespace f4m_142413e50 {
namespace Scaleform { namespace GFx {

namespace AS3 {

class Value;
class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class Extensions
{
public:
    void enabledSet(const Value& result, bool enable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "enabled" (property setter of the ActionScript class Extensions)
void Extensions::enabledSet(const Value& result, bool enable)
{
    traits->GetVM().extensionsEnabled = enable;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413e50
