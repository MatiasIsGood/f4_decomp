// src/f4staging/f4blk_140de0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x140deb060
namespace f4m_140deb060 {
struct Obj {
    char m_pad_0x0[0x2f8];
    void* m_value;
};

void* FUN_140deb060(Obj* self) { return self->m_value; }
}   // namespace f4m_140deb060

// @f4 0x140deb070
namespace f4m_140deb070 {
// Returns zero.
int FUN_140deb070() { return 0; }
}   // namespace f4m_140deb070

// @f4 0x140deb080
namespace f4m_140deb080 {
uint64_t FUN_140dd7880(uint64_t, uint8_t, uint64_t);

uint32_t FUN_140deb080(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = arg2;
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    FUN_140dd7880(arg1, 0x2b, reinterpret_cast<uintptr_t>(&outputValue2));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    return value4;
}
}   // namespace f4m_140deb080

// @f4 0x140deb0b0
namespace f4m_140deb0b0 {
// Tests the object's state.  src: reasoned name
extern "C" bool FUN_140024370(void* self);

// Computes the fallback value.  src: reasoned name
extern "C" float FUN_140dc3f20(void* self);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x3ac];
    float m_f3ac;  // 0x3ac
};

// Returns the object's value, or a fallback.
// src: reasoned name
float FUN_140deb0b0(Self* self)
{
    if (FUN_140024370(self))
        return 0.0f;

    if (self->m_f3ac >= 0.0f)
        return self->m_f3ac;

    return FUN_140dc3f20(self);
}
}   // namespace f4m_140deb0b0

// @f4 0x140deb100
namespace f4m_140deb100 {
struct Obj {
    char m_pad_0x0[0x370];
    void* m_value;
};

void* FUN_140deb100(Obj* self) { return self->m_value; }
}   // namespace f4m_140deb100

// @f4 0x140deb110
namespace f4m_140deb110 {
// movzx eax, byte ptr [rcx + 0x118]. // src: reasoned name

unsigned char FUN_140deb110(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x118);
}
}   // namespace f4m_140deb110

// @f4 0x140deb120
namespace f4m_140deb120 {
struct UnkObject {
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
    uint8_t unk50;
};

void* FUN_140deb120(UnkObject* self) {
    return &self->unk50;
}
}   // namespace f4m_140deb120

// @f4 0x140deb130
namespace f4m_140deb130 {
float FUN_140deb130(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x110);
}
}   // namespace f4m_140deb130

// @f4 0x140deb140
namespace f4m_140deb140 {
// src: reasoned name (a flag test: bit 6 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t FUN_140deb140(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x40) != 0;
}
}   // namespace f4m_140deb140

// @f4 0x140deb150
namespace f4m_140deb150 {
struct Record_140deb150
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    bool flag : 1;
};
bool FUN_140deb150(const Record_140deb150* record)
{
    return record->flag;
}
}   // namespace f4m_140deb150

// @f4 0x140deb160
namespace f4m_140deb160 {
// src: reasoned name (a flag test: bit 5 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t FUN_140deb160(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x20) != 0;
}
}   // namespace f4m_140deb160

// @f4 0x140deb170
namespace f4m_140deb170 {
// src: reasoned name (a flag test: bit 3 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t FUN_140deb170(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x8) != 0;
}
}   // namespace f4m_140deb170

// @f4 0x140deb180
namespace f4m_140deb180 {
struct Record_140deb180
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    bool flag : 1;
};
bool FUN_140deb180(const Record_140deb180* record)
{
    return record->flag;
}
}   // namespace f4m_140deb180

// @f4 0x140deb190
namespace f4m_140deb190 {
struct Unk140deb190 {
    int unk00; int unk04; int unk08; int unk0c; int unk10;
    int unk14; int unk18; int unk1c; int unk20; int unk24;
    unsigned short unk28 : 7;
    unsigned short unk28_high : 1;
    bool FUN_140deb190();
};

bool Unk140deb190::FUN_140deb190()
{
    return unk28_high;
}
}   // namespace f4m_140deb190

// @f4 0x140deb1a0
namespace f4m_140deb1a0 {
struct Object_140deb1a0
{
    bool FUN_140deb1a0() const;

    uint8_t unk00[0x28];
    uint16_t unkBits : 10; // 0x28
    uint16_t flag : 1;    // bit 10
};

// Returns flag bit 10.
bool Object_140deb1a0::FUN_140deb1a0() const
{
    return flag;
}
}   // namespace f4m_140deb1a0

// @f4 0x140deb1b0
namespace f4m_140deb1b0 {
// src: reasoned name (a flag test: bit 2 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t FUN_140deb1b0(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x4) != 0;
}
}   // namespace f4m_140deb1b0

// @f4 0x140deb1c0
namespace f4m_140deb1c0 {
// src: reasoned name (a flag test: bit 1 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t FUN_140deb1c0(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x2) != 0;
}
}   // namespace f4m_140deb1c0

// @f4 0x140deb1d0
namespace f4m_140deb1d0 {
// src: reasoned name (a flag test: bit 4 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t FUN_140deb1d0(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x10) != 0;
}
}   // namespace f4m_140deb1d0

// @f4 0x140deb1e0
namespace f4m_140deb1e0 {
struct Object_140deb1e0
{
    bool FUN_140deb1e0() const;

    uint8_t unk00[0x28];
    uint16_t unkBits : 9; // 0x28
    uint16_t flag : 1;    // bit 9
};

// Returns flag bit 9.
bool Object_140deb1e0::FUN_140deb1e0() const
{
    return flag;
}
}   // namespace f4m_140deb1e0

// @f4 0x140deb1f0
namespace f4m_140deb1f0 {
struct Object;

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
};


void FUN_140deb1f0(Object* apArg1)
{
    apArg1->vf26();
}
}   // namespace f4m_140deb1f0

// @f4 0x140deb200
namespace f4m_140deb200 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_140deb200 { uint32_t key; void* value; ScatterEntry_140deb200* next; };

struct ScatterTable_140deb200 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140deb200* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_140deb200* entries;

    __forceinline ScatterEntry_140deb200* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        ScatterEntry_140deb200* result = 0;
        if (entries) {
            ScatterEntry_140deb200* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140deb200 {
    uint8_t pad0[0x8];
    ScatterTable_140deb200 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140deb200(Owner_140deb200* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_140deb200* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140deb200

// @f4 0x140deb4c0
namespace f4m_140deb4c0 {
// BSTScatterTableEntry<uint, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>*>: one slot of the hash table.
struct UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry {
    uint32_t key;
    void* value;
    UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>*: the counts of a hash table.
struct UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* GetNewEntry(UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntryKernel::GetNewEntry(UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* entries)
{
    UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140deb4c0

// @f4 0x140deb520
namespace f4m_140deb520 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140deb520

// @f4 0x140deb6b0
namespace f4m_140deb6b0 {
extern "C" int FUN_140d1d9f0(void* self);
extern "C" char FUN_140d1dac0(void* self);
extern "C" int FUN_140d1daa0(void* self);

extern "C" int FUN_140deb6b0(void* self)
{
    int a = FUN_140d1d9f0(self);
    int b = FUN_140d1dac0(self);
    int c = FUN_140d1daa0(self);
    return ((a << 4) | c) << 9 | b;
}
}   // namespace f4m_140deb6b0

// @f4 0x140deb710
namespace f4m_140deb710 {
class Actor;

bool FUN_140deb710(const Actor*)
{
    return false;
}
}   // namespace f4m_140deb710

// @f4 0x140deb720
namespace f4m_140deb720 {
// src: reasoned name (a flag test: bit 11 of the uint32_t at offset 0x8; its real name is not known yet).
uint8_t FUN_140deb720(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x8) & 0x800) != 0;
}
}   // namespace f4m_140deb720

// @f4 0x140deb730
namespace f4m_140deb730 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float FUN_140deb730(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        float value2 = *reinterpret_cast<float*>((arg1 + 0xCC));
        return value2;
    }
    float value1 = *reinterpret_cast<float*>((arg0 + 0x264));
    return value1;
}
}   // namespace f4m_140deb730

// @f4 0x140deb750
namespace f4m_140deb750 {
// FUN_140deb750: returns the 32-bit handle at +0xF4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140deb750 {
    Handle_140deb750(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140deb750 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint32_t unkF0;  // F0
    uint32_t handle;  // F4

    Handle_140deb750 FUN_140deb750();
};

Handle_140deb750 Object_140deb750::FUN_140deb750()
{
    return Handle_140deb750(handle);
}
}   // namespace f4m_140deb750

// @f4 0x140deb760
namespace f4m_140deb760 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_140deb760(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140deb760

// @f4 0x140deb770
namespace f4m_140deb770 {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned FUN_140deb770(Obj* self) { return (self->m_value >> 17) & 1; }
}   // namespace f4m_140deb770

// @f4 0x140deb780
namespace f4m_140deb780 {
void FUN_140e23070(void*, int);

void FUN_140deb780(void* apArg1)
{
    FUN_140e23070(apArg1, 0x80);
}
}   // namespace f4m_140deb780

// @f4 0x140deb790
namespace f4m_140deb790 {
// src: REASONED copies the observed fields in order.
void CopyDword78To0And7CTo4(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[30];
    dest[1] = src[31];
}
}   // namespace f4m_140deb790

// @f4 0x140deb7a0
namespace f4m_140deb7a0 {
struct Record_140deb7a0
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    bool flag : 1;
};
bool FUN_140deb7a0(const Record_140deb7a0* record)
{
    return record->flag;
}
}   // namespace f4m_140deb7a0

// @f4 0x140deb7b0
namespace f4m_140deb7b0 {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned FUN_140deb7b0(Obj* self) { return (self->m_value >> 28) & 1; }
}   // namespace f4m_140deb7b0

// @f4 0x140deb7c0
namespace f4m_140deb7c0 {
struct Obj {
    char m_pad_0x0[0x310];
    void* m_value;
};

void* FUN_140deb7c0(Obj* self) { return self->m_value; }
}   // namespace f4m_140deb7c0

// @f4 0x140deb7d0
namespace f4m_140deb7d0 {
// Reasoned: 1 when the 4-bit mode in bits 14-17 of the flags at 0x0c is 6 or 8, else 0.
struct FUN_140deb7d0_Object
{
    int32_t FUN_140deb7d0() const;

    uint8_t  unk00[0xc];
    uint32_t unkLow : 14; // 0x0c
    uint32_t mode : 4;    // bits 14-17
    uint32_t unkHigh : 14;
};

int32_t FUN_140deb7d0_Object::FUN_140deb7d0() const
{
    bool result = mode == 6 || mode == 8;
    return result;
}
}   // namespace f4m_140deb7d0

// @f4 0x140deb7f0
namespace f4m_140deb7f0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    long long unk380;
    long long unk388;
    long long unk390;
    long long unk398;
    long long unk3a0;
    long long unk3a8;
    long long unk3b0;
    long long unk3b8;
    long long unk3c0;
    long long unk3c8;
    long long unk3d0;
    long long unk3d8;
    long long unk3e0;
    long long unk3e8;
    long long unk3f0;
    long long unk3f8;
    long long unk400;
    long long unk408;
    long long unk410;
    long long unk418;
    long long unk420;
    long long unk428;
    long long unk430;
    long long unk438;
    long long unk440;
    long long unk448;
    long long unk450;
    long long unk458;
    long long unk460;
    long long unk468;
    long long unk470;
    long long unk478;
    long long unk480;
    long long unk488;
    long long unk490;
    long long unk498;
    long long unk4a0;
    long long unk4a8;
    long long unk4b0;
    long long unk4b8;
    long long unk4c0;
    long long unk4c8;
    long long unk4d0;
    long long unk4d8;
    long long unk4e0;
    long long unk4e8;
    long long unk4f0;
    long long unk4f8;
    long long unk500;
    long long unk508;
    long long unk510;
    long long unk518;
    long long unk520;
    long long unk528;
    long long unk530;
    long long unk538;
    long long unk540;
    long long unk548;
    long long unk550;
    long long unk558;
    long long unk560;
    long long unk568;
    long long unk570;
    long long unk578;
    long long unk580;
    long long unk588;
    long long unk590;
    long long unk598;
    long long unk5a0;
    long long unk5a8;
    long long unk5b0;
    long long unk5b8;
    long long unk5c0;
    long long unk5c8;
    long long unk5d0;
    long long unk5d8;
    long long unk5e0;
    long long unk5e8;
    long long unk5f0;
    long long unk5f8;
    long long unk600;
    long long unk608;
    long long unk610;
    long long unk618;
    long long unk620;
    long long unk628;
    long long unk630;
    long long unk638;
    long long unk640;
    long long unk648;
    long long unk650;
    long long unk658;
    long long unk660;
    long long unk668;
    long long unk670;
    long long unk678;
    long long unk680;
    long long unk688;
    long long unk690;
    long long unk698;
    long long unk6a0;
    long long unk6a8;
    long long unk6b0;
    long long unk6b8;
    long long unk6c0;
    long long unk6c8;
    long long unk6d0;
    long long unk6d8;
    long long unk6e0;
    long long unk6e8;
    long long unk6f0;
    long long unk6f8;
    long long unk700;
    long long unk708;
    long long unk710;
    long long unk718;
    long long unk720;
    long long unk728;
    long long unk730;
    long long unk738;
    long long unk740;
    long long unk748;
    long long unk750;
    long long unk758;
    long long unk760;
    long long unk768;
    long long unk770;
    long long unk778;
    long long unk780;
    long long unk788;
    long long unk790;
    long long unk798;
    long long unk7a0;
    long long unk7a8;
    long long unk7b0;
    long long unk7b8;
    long long unk7c0;
    long long unk7c8;
    long long unk7d0;
    long long unk7d8;
    long long unk7e0;
    long long unk7e8;
    long long unk7f0;
    long long unk7f8;
    long long unk800;
    long long unk808;
    long long unk810;
    long long unk818;
    long long unk820;
    long long unk828;
    long long unk830;
    long long unk838;
    long long unk840;
    long long unk848;
    long long unk850;
    long long unk858;
    long long unk860;
    long long unk868;
    long long unk870;
    long long unk878;
    long long unk880;
    long long unk888;
    long long unk890;
    long long unk898;
    long long unk8a0;
    long long unk8a8;
    long long unk8b0;
    long long unk8b8;
    long long unk8c0;
    long long unk8c8;
    long long unk8d0;
    long long unk8d8;
    long long unk8e0;
    long long unk8e8;
    long long unk8f0;
    long long unk8f8;
    long long unk900;
    long long unk908;
    long long unk910;
    long long unk918;
    long long unk920;
    long long unk928;
    long long unk930;
    long long unk938;
    long long unk940;
    long long unk948;
    long long unk950;
    long long unk958;
    long long unk960;
    long long unk968;
    long long unk970;
    long long unk978;
    long long unk980;
    long long unk988;
    long long unk990;
    long long unk998;
    long long unk9a0;
    long long unk9a8;
    long long unk9b0;
    long long unk9b8;
    long long unk9c0;
    long long unk9c8;
    long long unk9d0;
    long long unk9d8;
    long long unk9e0;
    long long unk9e8;
    long long unk9f0;
    long long unk9f8;
    long long unka00;
    unsigned int unka08;
};

unsigned int FUN_140deb7f0(C* self)
{
    return self->unka08;
}
}   // namespace f4m_140deb7f0

// @f4 0x140deb800
namespace f4m_140deb800 {
struct Object_140deb800
{
    uint32_t FUN_140deb800() const;

    uint8_t unk00[0x8];
    uint32_t unkBits : 28; // 0x08
    uint32_t flag : 1;    // bit 28
};

// Returns flag bit 28.
uint32_t Object_140deb800::FUN_140deb800() const
{
    return flag;
}
}   // namespace f4m_140deb800

// @f4 0x140deb810
namespace f4m_140deb810 {
// FUN_140deb810: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140deb810 {
    Handle_140deb810(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140deb810 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle_140deb810 FUN_140deb810();
};

Handle_140deb810 Object_140deb810::FUN_140deb810()
{
    return Handle_140deb810(handle);
}
}   // namespace f4m_140deb810

// @f4 0x140deb820
namespace f4m_140deb820 {
struct Member_140deb820
{
    uint8_t unk00;
};

struct Owner_140deb820
{
    uint8_t unk00[0x110];
    Member_140deb820 member; // 0x110
};

// The owner of the member (the member lives at 0x110).
Owner_140deb820* FUN_140deb820(Member_140deb820* member)
{
    return reinterpret_cast<Owner_140deb820*>(reinterpret_cast<uint8_t*>(member) - 0x110);
}
}   // namespace f4m_140deb820

// @f4 0x140deb830
namespace f4m_140deb830 {
// src: reasoned name (a flag test: bit 6 of the uint32_t at offset 0x58; its real name is not known yet).
uint8_t FUN_140deb830(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x58) & 0x40) != 0;
}
}   // namespace f4m_140deb830

// @f4 0x140deb840
namespace f4m_140deb840 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_140deb840(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_140deb840

// @f4 0x140deb850
namespace f4m_140deb850 {
struct FUN_140deb850_Entry
{
    uint8_t data[0x18];
};

// Reasoned: entry i (24-byte entries at 0x28, count at 0x38), or NULL out of range.
struct FUN_140deb850_Table
{
    FUN_140deb850_Entry* FUN_140deb850(uint16_t index);

    uint8_t              unk00[0x28];
    FUN_140deb850_Entry* entries; // 0x28
    uint64_t             unk30;
    uint32_t             count;   // 0x38
};

FUN_140deb850_Entry* FUN_140deb850_Table::FUN_140deb850(uint16_t index)
{
    if (index < count)
        return &entries[index];
    return NULL;
}
}   // namespace f4m_140deb850

// @f4 0x140deb870
namespace f4m_140deb870 {
extern uint8_t DAT_1438532f0;

uint32_t FUN_140deb870()
{
    return DAT_1438532f0;
}
}   // namespace f4m_140deb870

// @f4 0x140deb880
namespace f4m_140deb880 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

unsigned int FUN_140deb880(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_140deb880

// @f4 0x140deb890
namespace f4m_140deb890 {
class Actor;

bool FUN_140deb890(const Actor*)
{
    return false;
}
}   // namespace f4m_140deb890

// @f4 0x140deb8a0
namespace f4m_140deb8a0 {
class Actor;

bool FUN_140deb8a0(const Actor*)
{
    return false;
}
}   // namespace f4m_140deb8a0

// @f4 0x140deb8b0
namespace f4m_140deb8b0 {
// src: reasoned name (a flag test: bit 14 of the uint32_t at offset 0x58; its real name is not known yet).
uint8_t FUN_140deb8b0(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x58) & 0x4000) != 0;
}
}   // namespace f4m_140deb8b0

// @f4 0x140deb8c0
namespace f4m_140deb8c0 {
struct Record_140deb8c0
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    bool flag : 1;
};
bool FUN_140deb8c0(const Record_140deb8c0* record)
{
    return record->flag;
}
}   // namespace f4m_140deb8c0

// @f4 0x140deb8d0
namespace f4m_140deb8d0 {
class Actor;

// src: RTTI (slot 218 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140deb8d0(Actor* object)
{
}
}   // namespace f4m_140deb8d0

// @f4 0x140deb8e0
namespace f4m_140deb8e0 {
struct Object;

struct Object
{
	char pad00[0x1a0];
	unsigned int u1a0;
	char pad1a4[0x34];
	unsigned int u1d8;
};



unsigned char FUN_140deb8e0(Object* apThis)
{
	if (!((unsigned char)(apThis->u1a0 >> 7) & 1))
	{
	unsigned int v0 = apThis->u1d8 >> 2;
	if (!((unsigned char)(v0) & 1))
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_140deb8e0

// @f4 0x140deb900
namespace f4m_140deb900 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_140deb900() {}
}   // namespace f4m_140deb900

// @f4 0x140deb910
namespace f4m_140deb910 {
// FUN_140deb910: whether the pointer at +0x58 is set.
// src: reasoned (name unknown)
struct Object_140deb910 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    void*    value;  // 58

    bool FUN_140deb910();
};

bool Object_140deb910::FUN_140deb910()
{
    return value != 0;
}
}   // namespace f4m_140deb910

// @f4 0x140deb920
namespace f4m_140deb920 {
struct Object;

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
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
};


void FUN_140deb920(Object* apArg1)
{
    apArg1->vf70();
}
}   // namespace f4m_140deb920

// @f4 0x140deb930
namespace f4m_140deb930 {
extern "C" uint64_t FUN_140deb930(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140deb930

// @f4 0x140deb950
namespace f4m_140deb950 {
extern "C" uint64_t FUN_140deb950(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140deb950

// @f4 0x140deb970
namespace f4m_140deb970 {
extern "C" uint64_t FUN_140deb970(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140deb970

// @f4 0x140deb990
namespace f4m_140deb990 {
extern "C" uint64_t FUN_140deb990(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140deb990

// @f4 0x140deb9b0
namespace f4m_140deb9b0 {
extern "C" uint64_t FUN_140deb9b0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140deb9b0

// @f4 0x140deb9d0
namespace f4m_140deb9d0 {
extern "C" uint64_t FUN_140deb9d0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140deb9d0

// @f4 0x140deb9f0
namespace f4m_140deb9f0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140deb9f0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140deb9f0

// @f4 0x140deba00
namespace f4m_140deba00 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140deba00(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140deba00

// @f4 0x140deba10
namespace f4m_140deba10 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140deba10(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140deba10

// @f4 0x140deba20
namespace f4m_140deba20 {
// Reasoned: per-slot counters at 0xbe0.
struct FUN_140deba20_Object
{
    void FUN_140deba20(int32_t slot, int32_t amount);

    uint8_t unk000[0xbe0];
    int32_t counters[1]; // 0xbe0
};

void FUN_140deba20_Object::FUN_140deba20(int32_t slot, int32_t amount)
{
    counters[slot] += amount;
}
}   // namespace f4m_140deba20

// @f4 0x140deba30
namespace f4m_140deba30 {
// inc dword ptr [rcx + 0x80]. // src: reasoned name

void FUN_140deba30(void* self, void* a2)
{
    ++(*(int*)((char*)self + 0x80));
}
}   // namespace f4m_140deba30

// @f4 0x140deba40
namespace f4m_140deba40 {
struct BSTFreeListElem {
    char rawElem[24];
    BSTFreeListElem* pNext;
};

struct BSTFreeList {
    void* vtable;
    volatile long uiLock;
    BSTFreeListElem* pFree;
};

// BSTFreeList<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>::Init  // src: PDB 1.10.155
void FUN_140deba40(BSTFreeList* freeList, unsigned int auiNumElem, BSTFreeListElem* apElem)
{
    freeList->pFree = apElem;
    while (_InterlockedCompareExchange(&freeList->uiLock, 1, 0) != 0)
        ;
    _mm_mfence();
    unsigned int count = auiNumElem - 1;
    if (count != 0) {
        unsigned __int64 remaining = count;
        do {
            apElem->pNext = apElem + 1;
            ++apElem;
            --remaining;
        } while (remaining != 0);
    }
    apElem->pNext = nullptr;
    _mm_mfence();
    _InterlockedCompareExchange(&freeList->uiLock, 0, 1);
}
}   // namespace f4m_140deba40

// @f4 0x140debaa0
namespace f4m_140debaa0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ac6b70;
extern SingletonSource DAT_145ac6b80;
Singleton* FUN_140de1f80(SingletonSource* source);

// Creates the global object on first use.
void FUN_140debaa0()
{
    if (!DAT_145ac6b70)
        DAT_145ac6b70 = FUN_140de1f80(&DAT_145ac6b80);
}
}   // namespace f4m_140debaa0

// @f4 0x140debad0
namespace f4m_140debad0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ac6b70;
extern SingletonSource DAT_145ac6b80;
Singleton* FUN_140de1f80(SingletonSource* source);

// Creates the global object on first use.
void FUN_140debad0()
{
    if (!DAT_145ac6b70)
        DAT_145ac6b70 = FUN_140de1f80(&DAT_145ac6b80);
}
}   // namespace f4m_140debad0

// @f4 0x140debb00
namespace f4m_140debb00 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140debb00 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140debb00(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140debb00::FUN_140debb00(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140debb00

// @f4 0x140debb40
namespace f4m_140debb40 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140debb40 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140debb40(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140debb40::FUN_140debb40(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140debb40

// @f4 0x140debb80
namespace f4m_140debb80 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140debb80(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140debb80(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 4);
}
}   // namespace f4m_140debb80

// @f4 0x140debbc0
namespace f4m_140debbc0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140debbc0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140debbc0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_140debbc0

// @f4 0x140debc00
namespace f4m_140debc00 {
extern const void* const DAT_142c49db8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries_140debc00(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0x8) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140debc00

// @f4 0x140debe10
namespace f4m_140debe10 {
// FUN_140debe10: 20 bytes.
// Nullary predicate: reports whether the callee returns a non-null result.

void* FUN_140c6d1f0();

bool FUN_140debe10()
{
    return FUN_140c6d1f0() != 0;
}
}   // namespace f4m_140debe10

// @f4 0x140debf00
namespace f4m_140debf00 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140debf00(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*)>(arg0))[36](arg0);
    bool value3 = result2 == 7;
    return value3;
}
}   // namespace f4m_140debf00

// @f4 0x140debf50
namespace f4m_140debf50 {
extern "C" void FUN_140de44f0(void* self);
extern "C" void* DAT_142d40f10;
extern "C" void* DAT_145ac6b70;

extern "C" void FUN_140debf50()
{
    void* obj = DAT_145ac6b70;
    if (obj != nullptr) {
        DAT_145ac6b70 = nullptr;
        FUN_140de44f0(reinterpret_cast<uint8_t*>(obj) + 0x220);
        *reinterpret_cast<void**>(obj) = &DAT_142d40f10;
        DAT_145ac6b70 = nullptr;
    }
}
}   // namespace f4m_140debf50

// @f4 0x140debfa0
namespace f4m_140debfa0 {
extern "C" void FUN_140de44f0(void* self);
extern "C" void* DAT_142d40f10;
extern "C" void* DAT_145ac6b70;

extern "C" void FUN_140debfa0()
{
    void* obj = DAT_145ac6b70;
    if (obj != nullptr) {
        DAT_145ac6b70 = nullptr;
        FUN_140de44f0(reinterpret_cast<uint8_t*>(obj) + 0x220);
        *reinterpret_cast<void**>(obj) = &DAT_142d40f10;
        DAT_145ac6b70 = nullptr;
    }
}
}   // namespace f4m_140debfa0
