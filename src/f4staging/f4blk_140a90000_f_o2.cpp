// src/f4staging/f4blk_140a90000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <emmintrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x140a9f000
namespace f4m_140a9f000 {
// src: reasoned name. The record the lookup returns; its byte at +0xb2 is cached.
struct CachedByteSourceRecordb2 {
    char unk00[0xb2];
    uint8_t value;   // b2
};

class CachedByteKey;

CachedByteSourceRecordb2* FUN_140a9f040(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* FUN_140a9f000(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, FUN_140a9f040(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140a9f000

// @f4 0x140a9f040
namespace f4m_140a9f040 {
extern "C" void FUN_140a8f960(void* self, const void* other);
extern "C" void FUN_140a8fa60(void* self, const void* other);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_140a8c770(void* self);

struct Cls_140a9f040 {
    uint8_t unk00[0xb8];
    uint8_t unk_b8;
    uint8_t unk_b9[7];
    void* unk_c0;
};

extern "C" void* FUN_140a9f040(Cls_140a9f040* self)
{
    if (self->unk_b8 == 0) {
        uint8_t buf[0xc0];
        FUN_140a8f960(buf, reinterpret_cast<uint8_t*>(self->unk_c0) + 0x48);
        if (self->unk_b8 != 0) {
            FUN_140a8fa60(self, buf);
        } else {
            FUN_140a8f960(self, buf);
            self->unk_b8 = 1;
        }
        FUN_141b427e0(buf + 0xa0);
        FUN_141b41e60(buf + 0x98);
        FUN_141b427e0(buf + 0x90);
        FUN_140a8c770(buf);
    }
    return self;
}
}   // namespace f4m_140a9f040

// @f4 0x140a9f0d0
namespace f4m_140a9f0d0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140a9f0d0();
};

uint8_t FUN_140a940a0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9f0d0()
{
    if (!ready) {
        value = FUN_140a940a0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f0d0

// @f4 0x140a9f110
namespace f4m_140a9f110 {
class CachedByteKey;

uint8_t FUN_140a955f0(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* FUN_140a9f110(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, FUN_140a955f0(cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9f110

// @f4 0x140a9f150
namespace f4m_140a9f150 {
class LazySource;

// src: reasoned name. The object found through the slot: its flags word at +0x10.
struct SlotFlags {
    char unk00[0x10];
    uint32_t flags;  // 10
};

void* const* FUN_140a9e8b0(LazySource* source);  // the slot for the source

// src: reasoned name. A bool computed on first use from the source held at +8.
struct LazySlotBit {
    bool value;           // 00
    bool present;         // 01
    char unk02[6];
    LazySource* source;   // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazySlotBit* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads bit 23 of the found object's flags the first
// time and returns the cache.
LazySlotBit* FUN_140a9f150(LazySlotBit* cache)
{
    if (!cache->present) {
        AssignCached(cache, (static_cast<SlotFlags*>(*FUN_140a9e8b0(cache->source))->flags >> 23) & 1);
    }
    return cache;
}
}   // namespace f4m_140a9f150

// @f4 0x140a9f1c0
namespace f4m_140a9f1c0 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x88.
struct CacheRecord_88 {
    char unk00[0x88];
    uint32_t field;  // 88
};

CacheRecord_88* FUN_140a9f040(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_88 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_88* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_88* FUN_140a9f1c0(CachedFieldU32_88* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140a9f040(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140a9f1c0

// @f4 0x140a9f200
namespace f4m_140a9f200 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140a9f200();
};

uint8_t FUN_140a95090(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9f200()
{
    if (!ready) {
        value = FUN_140a95090(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f200

// @f4 0x140a9f260
namespace f4m_140a9f260 {
struct Object;
struct Type1_10;
struct Result0;
struct Local8;

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	Type1_10* p10;
};

struct Type1_10
{
	unsigned int u0;
	unsigned char u4;
	char pad05[0x3];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Result0
{
	unsigned __int64 u0;
};

struct Local8
{
	char pad00[0x8];
};

Result0* FUN_140a9e540(unsigned __int64);
unsigned int FUN_140a91cd0(unsigned __int64, unsigned __int64);
unsigned __int64 FUN_140a933b0(unsigned int);
void FUN_141b42770(void*, unsigned __int64);
void FUN_141b428c0(Object*, void*);
void FUN_141b427e0(void*);
void FUN_141b427c0(Object*, void*);

Object* FUN_140a9f260(Object* apThis)
{
	Local8 kLocal8;
	if (!apThis->u8)
	{
	Type1_10* v0 = apThis->p10;
	if (!v0->u4)
	{
	Result0* r0 = FUN_140a9e540(v0->u10);
	unsigned int r1 = FUN_140a91cd0(v0->u8, r0->u0);
	v0->u0 = (unsigned int)r1;
	if (!v0->u4)
	{
	v0->u4 = 1;
	}
	}
	unsigned __int64 r2 = FUN_140a933b0(v0->u0);
	FUN_141b42770(&kLocal8, r2);
	if (apThis->u8)
	{
	FUN_141b428c0(apThis, &kLocal8);
	FUN_141b427e0(&kLocal8);
	return apThis;
	}
	FUN_141b427c0(apThis, &kLocal8);
	apThis->u8 = 1;
	FUN_141b427e0(&kLocal8);
	}
	return apThis;
}
}   // namespace f4m_140a9f260

// @f4 0x140a9f300
namespace f4m_140a9f300 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140a9f300();
};

uint8_t FUN_140a949d0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9f300()
{
    if (!ready) {
        value = FUN_140a949d0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f300

// @f4 0x140a9f340
namespace f4m_140a9f340 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140a9f340();
};

uint8_t FUN_140a944e0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9f340()
{
    if (!ready) {
        value = FUN_140a944e0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f340

// @f4 0x140a9f380
namespace f4m_140a9f380 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140a9f380();
};

uint8_t FUN_140a941b0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9f380()
{
    if (!ready) {
        value = FUN_140a941b0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f380

// @f4 0x140a9f3c0
namespace f4m_140a9f3c0 {
// addr: 0x140a9f3c0
// src: PC_PDB_2019 0x140a9f3c0
// src: reasoned from disassembly
class TBO_InstanceData;
struct ExtraDataListBase_140a9f3c0 { char pad[8]; };
class ExtraDataList : public ExtraDataListBase_140a9f3c0 { public: TBO_InstanceData* GetInstanceData() const; };
struct Sub_140a9f3c0 { virtual void v0(); virtual bool Check(void* a, TBO_InstanceData* b); };
struct Obj_140a9f3c0 { char pad[0x50]; Sub_140a9f3c0 sub; char pad2[0xA8]; ExtraDataList* extra; };
struct Cache_140a9f3c0 { bool value; bool valid; Obj_140a9f3c0** a; void** b; };
bool* FUN_140a9f3c0(Cache_140a9f3c0* self)
{
    if (!self->valid) {
        auto calc = [](Cache_140a9f3c0* c) -> bool {
            if (*c->a && *c->b) {
                TBO_InstanceData* inst = (*c->a)->extra->GetInstanceData();
                if ((*c->a)->sub.Check(*c->b, inst))
                    return true;
            }
            return false;
        };
        self->value = calc(self);
        if (!self->valid)
            self->valid = true;
    }
    return &self->value;
}
}   // namespace f4m_140a9f3c0

// @f4 0x140a9f440
namespace f4m_140a9f440 {
// Lazily evaluated flag: on first use, true when the manager (DAT_145aa4388) has a current entry and does not report
// the item's key (FUN_140a9e8b0 of +8) via FUN_140eb71f0; the result is cached. Real names unknown.

struct Manager140a9f440;
extern Manager140a9f440* DAT_145aa4388;
void* FUN_140eb5ce0(Manager140a9f440* manager);
bool FUN_140eb71f0(Manager140a9f440* manager, void* key);

struct Item140a9f440;
void** FUN_140a9e8b0(Item140a9f440* item);

struct LazyFlag140a9f440
{
    LazyFlag140a9f440& Evaluate();
    bool Compute() const
    {
        if (FUN_140eb5ce0(DAT_145aa4388) && !FUN_140eb71f0(DAT_145aa4388, *FUN_140a9e8b0(item)))
            return true;
        return false;
    }

    bool value;             // 00
    bool evaluated;         // 01
    Item140a9f440* item;    // 08
};

LazyFlag140a9f440& LazyFlag140a9f440::Evaluate()
{
    if (!evaluated) {
        value = Compute();
        if (!evaluated)
            evaluated = true;
    }
    return *this;
}
}   // namespace f4m_140a9f440

// @f4 0x140a9f4a0
namespace f4m_140a9f4a0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140a9f4a0();
};

uint8_t FUN_140a93af0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9f4a0()
{
    if (!ready) {
        value = FUN_140a93af0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f4a0

// @f4 0x140a9f530
namespace f4m_140a9f530 {
class LazySource;
class LazyGlobalOwner;
extern LazyGlobalOwner* DAT_1458d0780;  // the object asked

bool FUN_141b20ce0(LazyGlobalOwner* owner, uint32_t which);  // the test

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b {
    bool value;  // 00
    bool present;  // 1
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b* FUN_140a9f530(LazyFlag_1_b* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_141b20ce0(DAT_1458d0780, 12));
    }
    return cache;
}
}   // namespace f4m_140a9f530

// @f4 0x140a9f570
namespace f4m_140a9f570 {
// src: reasoned name. The global object asked (virtual slot 254).
class FlagSource254 {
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
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual void UnkC0();
    virtual void UnkC1();
    virtual void UnkC2();
    virtual void UnkC3();
    virtual void UnkC4();
    virtual void UnkC5();
    virtual void UnkC6();
    virtual void UnkC7();
    virtual void UnkC8();
    virtual void UnkC9();
    virtual void UnkCA();
    virtual void UnkCB();
    virtual void UnkCC();
    virtual void UnkCD();
    virtual void UnkCE();
    virtual void UnkCF();
    virtual void UnkD0();
    virtual void UnkD1();
    virtual void UnkD2();
    virtual void UnkD3();
    virtual void UnkD4();
    virtual void UnkD5();
    virtual void UnkD6();
    virtual void UnkD7();
    virtual void UnkD8();
    virtual void UnkD9();
    virtual void UnkDA();
    virtual void UnkDB();
    virtual void UnkDC();
    virtual void UnkDD();
    virtual void UnkDE();
    virtual void UnkDF();
    virtual void UnkE0();
    virtual void UnkE1();
    virtual void UnkE2();
    virtual void UnkE3();
    virtual void UnkE4();
    virtual void UnkE5();
    virtual void UnkE6();
    virtual void UnkE7();
    virtual void UnkE8();
    virtual void UnkE9();
    virtual void UnkEA();
    virtual void UnkEB();
    virtual void UnkEC();
    virtual void UnkED();
    virtual void UnkEE();
    virtual void UnkEF();
    virtual void UnkF0();
    virtual void UnkF1();
    virtual void UnkF2();
    virtual void UnkF3();
    virtual void UnkF4();
    virtual void UnkF5();
    virtual void UnkF6();
    virtual void UnkF7();
    virtual void UnkF8();
    virtual void UnkF9();
    virtual void UnkFA();
    virtual void UnkFB();
    virtual void UnkFC();
    virtual void UnkFD();
    virtual bool GetFlag();  // FE (reasoned name)
};

extern FlagSource254* DAT_145aa4388;  // the object asked

// src: reasoned name. A bool computed on first use.
struct LazyFlagGlobal {
    bool value;    // 00
    bool present;  // 01
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlagGlobal* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Asks the global object the first time and returns the
// cache.
LazyFlagGlobal* FUN_140a9f570(LazyFlagGlobal* cache)
{
    if (!cache->present) {
        AssignCached(cache, DAT_145aa4388->GetFlag());
    }
    return cache;
}
}   // namespace f4m_140a9f570

// @f4 0x140a9f5b0
namespace f4m_140a9f5b0 {
extern "C" uint32_t FUN_140a93640(void* self, uint32_t* out);

struct Cls_140a9eec0 {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    void* unk08;
};

extern "C" Cls_140a9eec0* FUN_140a9f5b0(Cls_140a9eec0* self)
{
    if (self->unk04 == 0) {
        uint32_t val;
        FUN_140a93640(self->unk08, &val);
        uint32_t v = val;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        bool flag = (self->unk04 == 0);
        self->unk00 = v;
        if (flag) {
            self->unk04 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a9f5b0

// @f4 0x140a9f5f0
namespace f4m_140a9f5f0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140a9f5f0();
};

uint8_t FUN_140a94f20(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140a9f5f0()
{
    if (!ready) {
        value = FUN_140a94f20(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f5f0

// @f4 0x140a9f630
namespace f4m_140a9f630 {
class CachedByteKey;

uint8_t FUN_140a932e0(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* FUN_140a9f630(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, FUN_140a932e0(cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9f630

// @f4 0x140a9f690
namespace f4m_140a9f690 {
extern "C" void FUN_140a98c50(void* a, void* b);

struct Cls_140a9f690 {
    uint8_t unk00[0x10];
    void* unk10;
    float unk18;
    uint32_t unk1c;
};

extern "C" uint32_t FUN_140a9f690(Cls_140a9f690* self, void* arg)
{
    self->unk10 = arg;
    self->unk1c = 0;
    FUN_140a98c50(arg, self);
    return 100.0f > self->unk18;
}
}   // namespace f4m_140a9f690

// @f4 0x140a9f6d0
namespace f4m_140a9f6d0 {
uint64_t FUN_1409cb2f0(uint64_t);
float FUN_14008b320(uint64_t);

extern float DAT_14372a848;

uint64_t FUN_140a9f6d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101);
    const uint64_t callResult231 = FUN_1409cb2f0(value201);
    if (!(static_cast<uint8_t>(callResult231) == 0)) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
        const float callResult361 = FUN_14008b320(value321);
        if (callResult361 >= _mm_cvtss_f32(_mm_setzero_ps())) {
            const float value571 = *reinterpret_cast<const float*>(arg1 + 0x18);
            if (!(!(callResult361 > value571))) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value631);
                const uint32_t value701 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
                *reinterpret_cast<float*>(arg1 + 0x18) = callResult361;
                *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value701;
                *reinterpret_cast<uint64_t*>(arg1) = value671;
            }
        } else {
            const float value491 = DAT_14372a848;
            const float value571 = *reinterpret_cast<const float*>(arg1 + 0x18);
            if (!(!(value491 > value571))) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value631);
                const uint32_t value701 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
                *reinterpret_cast<float*>(arg1 + 0x18) = value491;
                *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value701;
                *reinterpret_cast<uint64_t*>(arg1) = value671;
            }
        }
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x1c) + 1);
    const float value871 = DAT_14372a848;
    const float value971 = *reinterpret_cast<const float*>(arg1 + 0x18);
    return static_cast<uint8_t>(value871 > value971);
}
}   // namespace f4m_140a9f6d0

// @f4 0x140a9f790
namespace f4m_140a9f790 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a9f790(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a9f790

// @f4 0x140a9f7e0
namespace f4m_140a9f7e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct ClearQuickContainerEvent;

// src: RTTI (BSTEventSink<ClearQuickContainerEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a9f7e0(unsigned int flags);
};

template <>
void* BSTEventSink<ClearQuickContainerEvent>::FUN_140a9f7e0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a9f7e0

// @f4 0x140a9f830
namespace f4m_140a9f830 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct OpenContainerMenuEventData;

// src: RTTI (BSTEventSink<OpenContainerMenuEventData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a9f830(unsigned int flags);
};

template <>
void* BSTEventSink<OpenContainerMenuEventData>::FUN_140a9f830(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a9f830

// @f4 0x140a9f880
namespace f4m_140a9f880 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESContainerChangedEvent;

// src: RTTI (BSTEventSink<TESContainerChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a9f880(unsigned int flags);
};

template <>
void* BSTEventSink<TESContainerChangedEvent>::FUN_140a9f880(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a9f880

// @f4 0x140a9f8d0
namespace f4m_140a9f8d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d18a70[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a9f8d0(void** self, uint32_t flags) {
    *self = DAT_142d18a70;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a9f8d0

// @f4 0x140a9f920
namespace f4m_140a9f920 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d18a10[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a9f920(void** self, uint32_t flags) {
    *self = DAT_142d18a10;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a9f920

// @f4 0x140a9f970
namespace f4m_140a9f970 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d18a40[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a9f970(void** self, uint32_t flags) {
    *self = DAT_142d18a40;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a9f970

// @f4 0x140a9f9c0
namespace f4m_140a9f9c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class IsPipboyActiveEvent;

// src: RTTI (BSTEventSink<IsPipboyActiveEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a9f9c0(unsigned int flags);
};

template <>
void* BSTEventSink<IsPipboyActiveEvent>::FUN_140a9f9c0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a9f9c0

// @f4 0x140a9fa10
namespace f4m_140a9fa10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MenuModeChangeEvent;

// src: RTTI (BSTEventSink<MenuModeChangeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a9fa10(unsigned int flags);
};

template <>
void* BSTEventSink<MenuModeChangeEvent>::FUN_140a9fa10(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a9fa10

// @f4 0x140a9fa60
namespace f4m_140a9fa60 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class ViewCasterUpdateEvent;

// src: RTTI (BSTEventSink<ViewCasterUpdateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a9fa60(unsigned int flags);
};

template <>
void* BSTEventSink<ViewCasterUpdateEvent>::FUN_140a9fa60(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a9fa60

// @f4 0x140a9fab0
namespace f4m_140a9fab0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Small-array block: one pointer inline (flag bit 31 set), otherwise on the heap.
struct SmallPointerAllocator
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void** heapItems;
        void* localItems[1];
    };  // 0x08

    void** data() { return (capacityAndFlags & 0x80000000) ? localItems : heapItems; }
};

void FUN_141b11be0(SmallPointerAllocator* allocator);
void FUN_141b10fc0(uint32_t* arrayBase);

// Small pointer array: the block followed by the element count.
struct SmallPointerArray
{
    SmallPointerAllocator allocator;  // 0x00
    uint32_t size;                    // 0x10

    ~SmallPointerArray()
    {
        if (allocator.data())
        {
            FUN_141b11be0(&allocator);
            size = 0;
        }
        FUN_141b10fc0(&size);
    }
};

// Heap object holding a small pointer array.
struct PointerListHolder
{
    void* owner;
    SmallPointerArray items;  // 0x08

    PointerListHolder* FUN_140a9fab0(uint32_t flags);
};

// Deleting destructor: frees the array's heap block, then the holder itself when asked to.
PointerListHolder* PointerListHolder::FUN_140a9fab0(uint32_t flags)
{
    items.~SmallPointerArray();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140a9fab0

// @f4 0x140a9fb40
namespace f4m_140a9fb40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (IsPipboyActiveEvent): the event; its value is one byte.
class IsPipboyActiveEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<IsPipboyActiveEvent>* DAT_145a65b28;  // the event's value source

void FUN_140aa6a40(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<IsPipboyActiveEvent>::~BSTValueEventSink()
{
    if (DAT_145a65b28) {
        FUN_140aa6a40(DAT_145a65b28->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<IsPipboyActiveEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<IsPipboyActiveEvent>* FUN_140a9fb40(BSTValueEventSink<IsPipboyActiveEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<IsPipboyActiveEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a9fb40

// @f4 0x140a9fbd0
namespace f4m_140a9fbd0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* DAT_145a5f758;
extern int DAT_1438cce00;
extern unsigned char DAT_142d18aa0[];
extern unsigned char DAT_142d18ab8[];
extern unsigned char DAT_1438cc980[];
void* FUN_140aa6d80(void*, void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140a9fbd0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d18ab8;
    if (DAT_145a5f758 != 0)
    {
        FUN_140aa6d80(&DAT_145a5f758->m10, apArg1);
    }
    if (apArg1->m40 != 0)
    {
        if (apArg1->m38 != 0)
        {
            apArg1->m38 = 0;
        }
        apArg1->m40 = 0;
    }
    apArg1->m0 = DAT_142d18aa0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a9fbd0

// @f4 0x140a9fc70
namespace f4m_140a9fc70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a9d6d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a9fc70(void* apArg1, int apArg2)
{
    FUN_140a9d6d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a9fc70

// @f4 0x140a9fcd0
namespace f4m_140a9fcd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a9d760(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a9fcd0(void* apArg1, int apArg2)
{
    FUN_140a9d760(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a9fcd0

// @f4 0x140a9fd30
namespace f4m_140a9fd30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a9d7f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a9fd30(void* apArg1, int apArg2)
{
    FUN_140a9d7f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a9fd30

// @f4 0x140a9fd90
namespace f4m_140a9fd90 {
extern void* DAT_145a65b08;
extern const void* const DAT_142c4b900[];
void FUN_140a9cdc0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfOpenContainerMenuEventData; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfOpenContainerMenuEventData(void* object, uint32_t flags) {
    FUN_140a9cdc0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b08 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a9fd90

// @f4 0x140a9fe00
namespace f4m_140a9fe00 {
extern void* DAT_145a65b20;
extern const void* const DAT_142c4b900[];
void FUN_140a9ce60(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventBlockPipboyOpeningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventBlockPipboyOpeningEvent(void* object, uint32_t flags) {
    FUN_140a9ce60(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b20 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a9fe00

// @f4 0x140a9fe70
namespace f4m_140a9fe70 {
extern void* DAT_145a65b30;
extern const void* const DAT_142c4b900[];
void FUN_140a9cf00(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventIsPipboyActiveEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventIsPipboyActiveEvent(void* object, uint32_t flags) {
    FUN_140a9cf00(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b30 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a9fe70

// @f4 0x140a9fee0
namespace f4m_140a9fee0 {
extern void* DAT_145a65b18;
extern const void* const DAT_142c4b900[];
void FUN_140a9cfa0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventRolloverSuppressedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventRolloverSuppressedEvent(void* object, uint32_t flags) {
    FUN_140a9cfa0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b18 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a9fee0

// @f4 0x140a9ff50
namespace f4m_140a9ff50 {
extern void* DAT_145a65b40;
extern const void* const DAT_142c4b900[];
void FUN_140a9d040(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfBlockPipboyOpeningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfBlockPipboyOpeningEvent(void* object, uint32_t flags) {
    FUN_140a9d040(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b40 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a9ff50

// @f4 0x140a9ffc0
namespace f4m_140a9ffc0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a65b28;

struct EventSource140a9ffc0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a9ffc0* FUN_140a9ffc0(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a9d0e0(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a9ffc0* EventSource140a9ffc0::FUN_140a9ffc0(uint32_t flags)
{
    FUN_140a9d0e0(source);
    vftable = DAT_142c4b900;
    DAT_145a65b28 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a9ffc0
