// src/f4staging/f4blk_140060000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "TESForm.h"

// @f4 0x14006b000
namespace f4m_14006b000 {
// Always false (a trivial override).
bool FUN_14006b000()
{
    return false;
}
}   // namespace f4m_14006b000

// @f4 0x14006b010
namespace f4m_14006b010 {
// Always false (a trivial override).
bool FUN_14006b010()
{
    return false;
}
}   // namespace f4m_14006b010

// @f4 0x14006b020
namespace f4m_14006b020 {
// Always false (a trivial override).
bool FUN_14006b020()
{
    return false;
}
}   // namespace f4m_14006b020

// @f4 0x14006b030
namespace f4m_14006b030 {
// Always true (a trivial override).
bool FUN_14006b030()
{
    return true;
}
}   // namespace f4m_14006b030

// @f4 0x14006b040
namespace f4m_14006b040 {
// addr: 0x14006b040
// src: reasoned name

struct Result14006b040 { uint32_t field0; volatile uint32_t flags; };

struct Vtable14006b040 {
    char pad[0x400];
    Result14006b040* (*getResult)(void*);
};

struct Self14006b040 {
    Vtable14006b040* vtable;
};

uint32_t FUN_14006b040(Self14006b040* self)
{
    Result14006b040* result = self->vtable->getResult(self);
    return (result->flags >> 16) & 1u;
}
}   // namespace f4m_14006b040

// @f4 0x14006b060
namespace f4m_14006b060 {
// Always true (a trivial override).
bool FUN_14006b060()
{
    return true;
}
}   // namespace f4m_14006b060

// @f4 0x14006b070
namespace f4m_14006b070 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
};

uint32_t FUN_14006b070(I* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 0x11) & 1;
}
}   // namespace f4m_14006b070

// @f4 0x14006b090
namespace f4m_14006b090 {
// Returns zero.
int FUN_14006b090()
{
    return 0;
}
}   // namespace f4m_14006b090

// @f4 0x14006b0a0
namespace f4m_14006b0a0 {
// Returns zero.
int FUN_14006b0a0()
{
    return 0;
}
}   // namespace f4m_14006b0a0

// @f4 0x14006b0b0
namespace f4m_14006b0b0 {
// Always false (a trivial override).
bool FUN_14006b0b0()
{
    return false;
}
}   // namespace f4m_14006b0b0

// @f4 0x14006b0c0
namespace f4m_14006b0c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1401b30b0(void*);

void FUN_14006b0c0(Object* apArg1)
{
    FUN_1401b30b0(&apArg1->m20);
}
}   // namespace f4m_14006b0c0

// @f4 0x14006b0d0
namespace f4m_14006b0d0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void FUN_14006b0d0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace f4m_14006b0d0

// @f4 0x14006b0e0
namespace f4m_14006b0e0 {
// Always true (a trivial override).
bool FUN_14006b0e0()
{
    return true;
}
}   // namespace f4m_14006b0e0

// @f4 0x14006b0f0
namespace f4m_14006b0f0 {
// FUN_14006b0f0: 29 bytes, AlchemyItem, virtual function slot 63.
// Forwards its arguments to virtual slot 64 with the last two arguments set to 0 and 1.
// AlchemyItem is not in include/ yet, so it is declared here by name only (Q5).

struct AlchemyItem;

typedef void* (*AlchemyItemSlot64)(AlchemyItem* self, void* a, void* b, uint32_t c, uint32_t d);

void* FUN_14006b0f0(AlchemyItem* self, void* a, void* b)
{
    void** vtable = *reinterpret_cast<void***>(self);
    return reinterpret_cast<AlchemyItemSlot64>(vtable[64])(self, a, b, 0, 1);
}
}   // namespace f4m_14006b0f0

// @f4 0x14006b120
namespace f4m_14006b120 {
// Does nothing (an empty override or callback).
void FUN_14006b120()
{
}
}   // namespace f4m_14006b120

// @f4 0x14006b130
namespace f4m_14006b130 {
// Does nothing (an empty override or callback).
void FUN_14006b130()
{
}
}   // namespace f4m_14006b130

// @f4 0x14006b140
namespace f4m_14006b140 {
// Does nothing (an empty override or callback).
void FUN_14006b140()
{
}
}   // namespace f4m_14006b140

// @f4 0x14006b150
namespace f4m_14006b150 {
// Does nothing (an empty override or callback).
void FUN_14006b150()
{
}
}   // namespace f4m_14006b150

// @f4 0x14006b160
namespace f4m_14006b160 {
struct SharedEffectResources;
extern SharedEffectResources* FUN_14006b1f0();

void* FUN_14006b160()
{
    SharedEffectResources* resources = FUN_14006b1f0();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x28);
}
}   // namespace f4m_14006b160

// @f4 0x14006b1a0
namespace f4m_14006b1a0 {
// Always true (a trivial override).
bool FUN_14006b1a0()
{
    return true;
}
}   // namespace f4m_14006b1a0

// @f4 0x14006b1b0
namespace f4m_14006b1b0 {
struct SharedEffectResources;

void* FUN_14006b1b0(const SharedEffectResources* resources)
{
    return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(resources) + 0x1c0);
}
}   // namespace f4m_14006b1b0

// @f4 0x14006b1c0
namespace f4m_14006b1c0 {
struct Object_14006b1c0
{
    uint8_t unk00[0x18];
    uint64_t value; // 0x18
};

// Returns the 64-bit field at offset 0x18.
uint64_t FUN_14006b1c0(const Object_14006b1c0* object)
{
    return object->value;
}
}   // namespace f4m_14006b1c0

// @f4 0x14006b1d0
namespace f4m_14006b1d0 {
struct SharedEffectResources;

// src: reasoned name; selects a resource from the indexed pointer table.
void* GetEffectResourceByIndex(const SharedEffectResources* resources, int32_t index)
{
    void* const* entries = reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(resources) + 0x20);
    return entries[index];
}
}   // namespace f4m_14006b1d0

// @f4 0x14006b1e0
namespace f4m_14006b1e0 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;      // 0x08
    unsigned int formFlags; // 0x10
    unsigned int formID;    // 0x14
};

class AlchemyItem : public TESForm {
public:
    bool IsFlagged() const;
};

// src: RTTI â€” AlchemyItem, virtual function slot 33: tests formFlags bit 19.
bool AlchemyItem::IsFlagged() const
{
    if (formFlags & 0x80000)
        return true;
    return false;
}
}   // namespace f4m_14006b1e0

// @f4 0x14006b1f0
namespace f4m_14006b1f0 {
struct LS { volatile long v; };
extern LS DAT_1458cffe4;
extern "C" {
    extern int DAT_1458d0468;
    extern char DAT_1458cfff0;
    extern char DAT_142b52a80;
    void FUN_14069b050(void*);
    void FUN_142936bcc(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* FUN_14006b1f0();
};

void* Factory::FUN_14006b1f0()
{
    long state = DAT_1458cffe4.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&DAT_1458cffe4.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = DAT_1458cffe4.v;
                if (state != 1) break;
            }
        }
    }
    int flags = DAT_1458d0468;
    void* obj = &DAT_1458cfff0;
    if (!(flags & 1)) {
        flags |= 1;
        DAT_1458d0468 = flags;
        FUN_14069b050(obj);
        FUN_142936bcc(&DAT_142b52a80);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_1458cffe4.v = 2;
    }
    return obj;
}
}   // namespace f4m_14006b1f0

// @f4 0x14006b2a0
namespace f4m_14006b2a0 {
// The default-object manager singleton; only its address and constructor matter here.
// src: PDB 1.10.155 BGSDefaultObjectManager
struct BGSDefaultObjectManager {
    unsigned char storage[0x10];
};

extern "C" {
    // src: PDB 1.10.155 BGSDefaultObjectManager::BGSDefaultObjectManager
    void __fastcall FUN_1404a8e80(BGSDefaultObjectManager* instance);
    // Register a cleanup callback to run at process exit.
    int __cdecl FUN_142936bcc(void (__cdecl* cleanup)());
    // src: PDB 1.10.155 `dynamic atexit destructor for 'instance'`
    void __cdecl FUN_142b52a90();
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
}

// Thread-safe initialization state of the function-local static.
extern "C" volatile long DAT_1458cf1d4;                // init barrier: 0 idle, 1 initializing, 2 ready
extern "C" int DAT_1458cffe0;                          // local static guard
extern "C" BGSDefaultObjectManager DAT_1458cf1e0;      // the singleton instance

// src: PDB 1.10.155 BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance
extern "C" BGSDefaultObjectManager* FUN_14006b2a0()
{
    long state = DAT_1458cf1d4;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&DAT_1458cf1d4, 1, 0);
        if (state == 1)
        {
            unsigned int spin = 0;
            do
            {
                Sleep(spin < 10000 ? (++spin, 0u) : 1u);
                state = DAT_1458cf1d4;
            } while (state == 1);
        }
    }

    int guard = DAT_1458cffe0;
    if ((guard & 1) == 0)
    {
        DAT_1458cffe0 = guard | 1;
        FUN_1404a8e80(&DAT_1458cf1e0);
        FUN_142936bcc(FUN_142b52a90);
    }

    BGSDefaultObjectManager* instance = &DAT_1458cf1e0;
    if (state == 0)
    {
        _mm_mfence();
        DAT_1458cf1d4 = 2;
    }
    return instance;
}
}   // namespace f4m_14006b2a0

// @f4 0x14006b350
namespace f4m_14006b350 {
// Always false (a trivial override).
bool FUN_14006b350()
{
    return false;
}
}   // namespace f4m_14006b350

// @f4 0x14006b360
namespace f4m_14006b360 {
// Always false (a trivial override).
bool FUN_14006b360()
{
    return false;
}
}   // namespace f4m_14006b360

// @f4 0x14006b370
namespace f4m_14006b370 {
// Does nothing (an empty override or callback).
void FUN_14006b370()
{
}
}   // namespace f4m_14006b370

// @f4 0x14006b380
namespace f4m_14006b380 {
// Does nothing (an empty override or callback).
void FUN_14006b380()
{
}
}   // namespace f4m_14006b380

// @f4 0x14006b390
namespace f4m_14006b390 {
struct Obj {
    char m_pad_0x0[0x1b0];
    void* m_value;
};

void FUN_14006b390(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14006b390

// @f4 0x14006b3a0
namespace f4m_14006b3a0 {
struct Object
{
    uint64_t unk00;
    void*    unk08;
};

void FUN_14006b3a0(Object* self, void* value)
{
    self->unk08 = value;
}
}   // namespace f4m_14006b3a0

// @f4 0x14006b3b0
namespace f4m_14006b3b0 {
class TESObject;

// src: RTTI and CommonLibF4, TESObject::SetAutoCalc, slot 0x4D.
extern "C" void FUN_14006b3b0(TESObject*, bool)
{
}
}   // namespace f4m_14006b3b0

// @f4 0x14006b3c0
namespace f4m_14006b3c0 {
// FUN_14006b3c0: float setter at offset 0x38.
// src: reasoned â€” movss setter shape.
struct Self14006b3c0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    float value;
};
void FUN_14006b3c0(Self14006b3c0* self, float v) { self->value = v; }
}   // namespace f4m_14006b3c0

// @f4 0x14006b3d0
namespace f4m_14006b3d0 {
struct Obj {
    char m_pad_0x0[0x1c0];
    void* m_value;
};

void FUN_14006b3d0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14006b3d0

// @f4 0x14006b3e0
namespace f4m_14006b3e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_14006b3e0(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_14006b3e0

// @f4 0x14006b3f0
namespace f4m_14006b3f0 {
// Writes a 32-bit value through the given pointer.
void FUN_14006b3f0(int* target, int value)
{
    *target = value;
}
}   // namespace f4m_14006b3f0

// @f4 0x14006b400
namespace f4m_14006b400 {
struct ObjectB
{
    uint64_t unk00;
    void*    unk08;
};

void FUN_14006b400(ObjectB* self, void* value)
{
    self->unk08 = value;
}
}   // namespace f4m_14006b400

// @f4 0x14006b410
namespace f4m_14006b410 {
// Stores a 32-bit value in the field after the first one in the object.
void FUN_14006b410(int* object, int value)
{
    object[1] = value;
}
}   // namespace f4m_14006b410

// @f4 0x14006b420
namespace f4m_14006b420 {
// Always true (a trivial override).
bool FUN_14006b420()
{
    return true;
}
}   // namespace f4m_14006b420

// @f4 0x14006b430
namespace f4m_14006b430 {
// Stores a byte flag in the object's field at offset 0x1A.
void FUN_14006b430(uint8_t* object, uint8_t value)
{
    object[0x1A] = value;
}
}   // namespace f4m_14006b430

// @f4 0x14006b440
namespace f4m_14006b440 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void FUN_14006b440(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace f4m_14006b440

// @f4 0x14006b450
namespace f4m_14006b450 {
// Does nothing (an empty override or callback).
void FUN_14006b450()
{
}
}   // namespace f4m_14006b450

// @f4 0x14006b460
namespace f4m_14006b460 {
struct ObjectC
{
    void* unk00;
    void* unk08;
};

void FUN_14006b460(ObjectC* self, void* value)
{
    self->unk08 = value;
}
}   // namespace f4m_14006b460

// @f4 0x14006b470
namespace f4m_14006b470 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void FUN_14006b470(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace f4m_14006b470

// @f4 0x14006b480
namespace f4m_14006b480 {
// src: PC_PDB_2019 0x14006b480
// src: PC_PDB_2019 0x14006b480

struct LoadBuf_14006b480 {
    uint64_t f0;
    uint64_t f8;
    uint8_t* m_ptr;

    void Read(void* dst, uint32_t size) {
        for (uint32_t i = 0; i < size; ++i) {
            ((uint8_t*)dst)[i] = *m_ptr++;
        }
    }
};

struct BGSDualCastDataDEF_14006b480 {
    uint64_t pProjectile;
    uint64_t pExplosion;
    uint64_t pEffectShader;
    uint64_t pHitEffectArt;
    uint64_t pImpactDataSet;
    uint32_t uiFlags;

    void LoadFrom(LoadBuf_14006b480* buf);
};

void BGSDualCastDataDEF_14006b480::LoadFrom(LoadBuf_14006b480* buf) {
    uint32_t f1 = 0;
    uint32_t f2 = 0;
    uint32_t f3 = 0;
    uint32_t f4 = 0;
    uint32_t f5 = 0;
    buf->Read(&f1, 4);
    buf->Read(&f2, 4);
    buf->Read(&f3, 4);
    buf->Read(&f4, 4);
    buf->Read(&f5, 4);
    buf->Read((uint8_t*)&uiFlags + 0, 1);
    buf->Read((uint8_t*)&uiFlags + 1, 1);
    buf->Read((uint8_t*)&uiFlags + 2, 1);
    buf->Read((uint8_t*)&uiFlags + 3, 1);
    pProjectile = f1;
    pExplosion = f2;
    pEffectShader = f3;
    pHitEffectArt = f4;
    pImpactDataSet = f5;
}
}   // namespace f4m_14006b480

// @f4 0x14006b620
namespace f4m_14006b620 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char u1a;
	char pad1b[0x4d];
	volatile unsigned __int64 u68;
	volatile unsigned __int64 u70;
	volatile unsigned __int64 u78;
	volatile unsigned __int64 u80;
	volatile unsigned __int64 u88;
	volatile unsigned int u90;
};
extern void* DAT_142c4d8a8[];
void FUN_140324310(Object* apThis);

Object* FUN_14006b620(Object* apThis)
{
	FUN_140324310(apThis);
	apThis->pVtable = DAT_142c4d8a8;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u1a = 0x85;
	return apThis;
}
}   // namespace f4m_14006b620

// @f4 0x14006b670
namespace f4m_14006b670 {
extern "C" {
    void FUN_140152220(void*);
    void* FUN_140324400(void*);
}

class BGSDualCastData {
public:
    virtual ~BGSDualCastData() {}
};

void* FUN_14006b670(BGSDualCastData* self)
{
    self->BGSDualCastData::BGSDualCastData();
    FUN_140152220(self);
    return FUN_140324400(self);
}
}   // namespace f4m_14006b670

// @f4 0x14006b6a0
namespace f4m_14006b6a0 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

// src: PC_PDB_2019 (layout only)
class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

// src: PC_PDB_2019 (size only)
struct BGSDualCastDataDEF
{
    uint8_t pad[0x30];
};

// src: PC_PDB_2019
class BGSDualCastData : public TESBoundObject
{
public:
    virtual bool Load(TESFile* file);

    BGSDualCastDataDEF Data;                // 68 DATA
};

// src: PC_PDB_2019 (BGSDualCastData::Load)
bool BGSDualCastData::Load(TESFile* file)
{
    FUN_140154520(file);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_DATA:
            file->GetChunkDataStructStream(Data);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_14006b6a0

// @f4 0x14006b870
namespace f4m_14006b870 {
struct TESFile;

struct TESFile
{
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cef10[];
extern unsigned char DAT_1436cef38[];
extern unsigned char DAT_1436cef60[];
extern unsigned char DAT_1436cef88[];
extern unsigned char DAT_1436cefb0[];
void* FUN_140152c90(int);
void FUN_1401549f0(unsigned int& uiID, TESFile* apFile);
void FUN_140153d70(void*, unsigned char);
extern "C" TESFile* FUN_140153690(void* apForm, int aiIndex);
extern "C" void* __RTDynamicCast(void*, long, void*, void*, int);

struct BGSDualCastData
{
    uint8_t pad0[0x10];
    uint32_t flags;
    uint8_t pad14[0x54];
    uint32_t m68;
    uint8_t pad6c[0x4];
    uint32_t m70;
    uint8_t pad74[0x4];
    uint32_t m78;
    uint8_t pad7c[0x4];
    uint32_t m80;
    uint8_t pad84[0x4];
    uint32_t m88;
};

void FUN_14006b870(BGSDualCastData* apThis)
{
    unsigned int uiID;
    uint8_t bFlag;
    uiID = apThis->flags;
    bFlag = (uint8_t)(uiID >> 3);
    if ((bFlag & 1) == 0)
    {
        uiID = apThis->m68;
        if (uiID != 0)
        {
            TESFile* pkFile = FUN_140153690(apThis, -1);
            FUN_1401549f0(uiID, pkFile);
            void* pkForm = FUN_140152c90(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, DAT_1436cb140, DAT_1436cef10, 0);
            (*(void**)&apThis->m68) = pkCast;
        }
        uiID = apThis->m70;
        if (uiID != 0)
        {
            TESFile* pkFile = FUN_140153690(apThis, -1);
            FUN_1401549f0(uiID, pkFile);
            void* pkForm = FUN_140152c90(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, DAT_1436cb140, DAT_1436cef38, 0);
            (*(void**)&apThis->m70) = pkCast;
        }
        uiID = apThis->m78;
        if (uiID != 0)
        {
            TESFile* pkFile = FUN_140153690(apThis, -1);
            FUN_1401549f0(uiID, pkFile);
            void* pkForm = FUN_140152c90(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, DAT_1436cb140, DAT_1436cef60, 0);
            (*(void**)&apThis->m78) = pkCast;
        }
        uiID = apThis->m80;
        if (uiID != 0)
        {
            TESFile* pkFile = FUN_140153690(apThis, -1);
            FUN_1401549f0(uiID, pkFile);
            void* pkForm = FUN_140152c90(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, DAT_1436cb140, DAT_1436cef88, 0);
            (*(void**)&apThis->m80) = pkCast;
        }
        uiID = apThis->m88;
        if (uiID != 0)
        {
            TESFile* pkFile = FUN_140153690(apThis, -1);
            FUN_1401549f0(uiID, pkFile);
            void* pkForm = FUN_140152c90(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, DAT_1436cb140, DAT_1436cefb0, 0);
            (*(void**)&apThis->m88) = pkCast;
        }
        FUN_140153d70(apThis, 1);
    }
}
}   // namespace f4m_14006b870

// @f4 0x14006ba40
namespace f4m_14006ba40 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14006ba40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14006ba40

// @f4 0x14006bab0
namespace f4m_14006bab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14006bab0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14006bab0

// @f4 0x14006bb00
namespace f4m_14006bb00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14006bb00(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14006bb00

// @f4 0x14006bb60
namespace f4m_14006bb60 {
extern "C" {
    void FUN_141b47f50(void*);
    uint8_t FUN_1401317f0(void*, void*, uint32_t);
    void FUN_14006b480(void*, void*);
    void FUN_141b47fb0(void*);
}

struct Local {
    void* f0;
    uint32_t f8;
    void* f10;
    uint16_t f18;
    char pad[6];
};

uint8_t FUN_14006bb60(void* self, void* arg)
{
    Local loc;
    loc.f8 = *(uint32_t*)((char*)self + 0x2b8);
    FUN_141b47f50(&loc);
    uint16_t w = *(uint16_t*)((char*)self + 0x2b0);
    loc.f10 = loc.f0;
    loc.f18 = w;
    uint8_t r = FUN_1401317f0(self, loc.f0, loc.f8);
    if (r)
        FUN_14006b480(arg, &loc);
    FUN_141b47fb0(&loc);
    return r;
}
}   // namespace f4m_14006bb60

// @f4 0x14006bcd0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSArtObject_DEFINED")
namespace f4m_14006bcd0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSArtObject_DEFINED
#define F4_FORM_REFERENCE_BGSArtObject_DEFINED
class BGSArtObject : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_14006bcd0(FormReference<BGSArtObject>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSArtObject*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14006bcd0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSArtObject_DEFINED")

// @f4 0x14006bd50
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSExplosion_DEFINED")
namespace f4m_14006bd50 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSExplosion_DEFINED
#define F4_FORM_REFERENCE_BGSExplosion_DEFINED
class BGSExplosion : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_14006bd50(FormReference<BGSExplosion>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSExplosion*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14006bd50
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSExplosion_DEFINED")

// @f4 0x14006bdd0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSImpactDataSet_DEFINED")
namespace f4m_14006bdd0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSImpactDataSet_DEFINED
#define F4_FORM_REFERENCE_BGSImpactDataSet_DEFINED
class BGSImpactDataSet : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_14006bdd0(FormReference<BGSImpactDataSet>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSImpactDataSet*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14006bdd0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSImpactDataSet_DEFINED")

// @f4 0x14006be50
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSProjectile_DEFINED")
namespace f4m_14006be50 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSProjectile_DEFINED
#define F4_FORM_REFERENCE_BGSProjectile_DEFINED
class BGSProjectile : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_14006be50(FormReference<BGSProjectile>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSProjectile*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14006be50
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSProjectile_DEFINED")

// @f4 0x14006bed0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESEffectShader_DEFINED")
namespace f4m_14006bed0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESEffectShader_DEFINED
#define F4_FORM_REFERENCE_TESEffectShader_DEFINED
class TESEffectShader : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_14006bed0(FormReference<TESEffectShader>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESEffectShader*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14006bed0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESEffectShader_DEFINED")

// @f4 0x14006bf50
namespace f4m_14006bf50 {
class BGSDualCastData;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<BGSDualCastData, 133>; registers the named form factory.
template <>
ConcreteFormFactory<BGSDualCastData, 133>::ConcreteFormFactory(const char* name) : name(name)
{
    FUN_140151bd0(133, this);
}
}   // namespace f4m_14006bf50

// @f4 0x14006bf80
namespace f4m_14006bf80 {
class BGSDualCastData;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { FUN_140151bd0(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the alchemy-item object factory specialization.
template <>
ConcreteObjectFormFactory<BGSDualCastData, 133, 95, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<BGSDualCastData, 133>(name)
{}
}   // namespace f4m_14006bf80

// @f4 0x14006bfe0
namespace f4m_14006bfe0 {
class BGSDualCastData;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<BGSDualCastData, 133>; unregisters the form factory.
template <>
ConcreteFormFactory<BGSDualCastData, 133>::~ConcreteFormFactory()
{
    FUN_140151c30(133);
    FUN_140151af0(this);
}
}   // namespace f4m_14006bfe0
