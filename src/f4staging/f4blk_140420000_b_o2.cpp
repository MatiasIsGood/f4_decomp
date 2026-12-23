// src/f4staging/f4blk_140420000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <stddef.h>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14042b030
namespace f4m_14042b030 {
// Returns a zero distance.
float FUN_14042b030()
{
    return 0.0f;
}
}   // namespace f4m_14042b030

// @f4 0x14042b040
namespace f4m_14042b040 {
class BipedAnim;
template <class T> class BSTSmartPointer;

class TESObjectREFR
{
public:
    const BSTSmartPointer<BipedAnim>& FUN_14042b040(bool firstPerson) const;

private:
    typedef const BSTSmartPointer<BipedAnim>& (*BipedGetter)(const TESObjectREFR*);
    const BipedGetter* virtualMethods;
};

const BSTSmartPointer<BipedAnim>& TESObjectREFR::FUN_14042b040(bool firstPerson) const
{
    // The base reference uses the same biped for either perspective.
    const size_t getBipedSlot = 0xA2;
    return virtualMethods[getBipedSlot](this);
}
}   // namespace f4m_14042b040

// @f4 0x14042b050
namespace f4m_14042b050 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14042b050 {
    uint8_t unknown0[20];
    int value;
};

// Reads the value through argument 1.
int FUN_14042b050(Owner_14042b050* p) { return p->value; }
}   // namespace f4m_14042b050

// @f4 0x14042b080
namespace f4m_14042b080 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14042b080 {
    uint8_t unknown0[64];
    int value;
};

// Reads the value through argument 1.
int FUN_14042b080(Owner_14042b080* p) { return p->value; }
}   // namespace f4m_14042b080

// @f4 0x14042b090
namespace f4m_14042b090 {
// movzx eax, byte ptr [rcx + 0xa8]. // src: reasoned name

unsigned char FUN_14042b090(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xa8);
}
}   // namespace f4m_14042b090

// @f4 0x14042b0a0
namespace f4m_14042b0a0 {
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
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
};


void FUN_14042b0a0(Object* apArg1)
{
    apArg1->vf140();
}
}   // namespace f4m_14042b0a0

// @f4 0x14042b0b0
namespace f4m_14042b0b0 {
extern int DAT_1458e2998;
void FUN_140db4ea0(void*, int);

void FUN_14042b0b0(void* apArg1)
{
    FUN_140db4ea0(apArg1, DAT_1458e2998);
}
}   // namespace f4m_14042b0b0

// @f4 0x14042b0c0
namespace f4m_14042b0c0 {
struct Obj {
    char m_pad_0x0[0xd28];
    void* m_value;
};

void* FUN_14042b0c0(Obj* self) { return self->m_value; }
}   // namespace f4m_14042b0c0

// @f4 0x14042b0d0
namespace f4m_14042b0d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_14042b0d0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_14042b0d0

// @f4 0x14042b0e0
namespace f4m_14042b0e0 {
extern int DAT_1458e2998;
void FUN_140dffd00(void*, void*, int);

void* FUN_14042b0e0(void* apArg1, void* apArg2)
{
    FUN_140dffd00(apArg1, apArg2, DAT_1458e2998);
    return apArg2;
}
}   // namespace f4m_14042b0e0

// @f4 0x14042b200
namespace f4m_14042b200 {
// One element of the searched array.  src: reasoned name
// (16-byte entries; the first qword is the handle that is compared)
struct SearchEntry {
    void* item;         // 0x00
    uint8_t pad008[8];  // 0x08
};

// The owning object: the array block sits at +0x5D8.  src: reasoned name
struct SearchOwner {
    uint8_t pad000[0x5d8];        // 0x000
    BSTArrayHeapAllocator alloc;  // 0x5D8
    BSTArrayBase base;            // 0x5E8
};

// Finds the first entry whose handle equals value, stores its index in out and
// returns out.  src: reasoned name (linear handle search; -1 when absent)
int* FUN_14042b200(SearchOwner* self, int* out, void* value)
{
    int found = -1;

    for (unsigned int i = 0; i < self->base.size && found == -1; ++i)
    {
        SearchEntry* entries = static_cast<SearchEntry*>(self->alloc.data);
        if (entries[i].item == value)
            found = static_cast<int>(i);
    }

    *out = found;
    return out;
}
}   // namespace f4m_14042b200

// @f4 0x14042b270
namespace f4m_14042b270 {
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
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
};


void FUN_14042b270(Object* apArg1)
{
    apArg1->vf129();
}
}   // namespace f4m_14042b270

// @f4 0x14042b280
namespace f4m_14042b280 {
class TESObjectREFR;

int FUN_14042b280(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14042b280

// @f4 0x14042b290
namespace f4m_14042b290 {
// src: REASONED tests whether any selected bits of the field are set.
bool DwordAt20CHasMaskBits(const uint32_t* fields, uint32_t mask) {
    return (fields[131] & mask) != 0;
}
}   // namespace f4m_14042b290

// @f4 0x14042b2a0
namespace f4m_14042b2a0 {
enum class ENUM_FORM_ID : int32_t { kREFR = 0x40 };
namespace {
class TESObjectREFRFactory;
}

// src: RTTI and the modding community form factory interface.
ENUM_FORM_ID GetFormID(const TESObjectREFRFactory*)
{
    return ENUM_FORM_ID::kREFR;
}
}   // namespace f4m_14042b2a0

// @f4 0x14042b2b0
namespace f4m_14042b2b0 {
// The display name of the reference factory's product.
const char* FUN_14042b2b0()
{
    return "Reference";
}
}   // namespace f4m_14042b2b0

// @f4 0x14042b2c0
namespace f4m_14042b2c0 {
// Returns the object itself.
void* FUN_14042b2c0(void* self) { return self; }
}   // namespace f4m_14042b2c0

// @f4 0x14042b2d0
namespace f4m_14042b2d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

unsigned int FUN_14042b2d0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14042b2d0

// @f4 0x14042b2e0
namespace f4m_14042b2e0 {
struct TargetStruct
{
    uint8_t unk00[0x58];
    uintptr_t arrayBase;
    uint8_t unk58[0x8];
    uint32_t size;
};

extern "C" uintptr_t FUN_14042b2e0(TargetStruct* self, uint32_t index)
{
    if (index < self->size)
    {
        return self->arrayBase + ((uintptr_t)index << 4);
    }

    return 0;
}
}   // namespace f4m_14042b2e0

// @f4 0x14042b300
namespace f4m_14042b300 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14042b300 {
    uint8_t unknown0[68];
    int value;
};

// Reads the value through argument 1.
int FUN_14042b300(Owner_14042b300* p) { return p->value; }
}   // namespace f4m_14042b300

// @f4 0x14042b310
namespace f4m_14042b310 {
// Object whose stored float this getter returns; fields named at their offsets.
struct Unk42B310 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float unk48;
    float unk4c;
    float unk50;
};

static_assert(offsetof(Unk42B310, unk50) == 0x50, "field offset");

// Returns the float stored at offset 0x50.
float FUN_14042b310(const Unk42B310* obj)
{
    return obj->unk50;
}
}   // namespace f4m_14042b310

// @f4 0x14042b320
namespace f4m_14042b320 {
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
    unsigned char pad50;
    unsigned char pad51;
    unsigned char pad52;
    unsigned char pad53;
    float unk54;
};

float FUN_14042b320(C* self)
{
    return self->unk54;
}
}   // namespace f4m_14042b320

// @f4 0x14042b330
namespace f4m_14042b330 {
struct Object;

struct Object
{
	char pad00[0x44];
	float f44;
	float f48;
	float f4c;
};



float FUN_14042b330(Object* apThis)
{

	return (apThis->f4c - apThis->f48) / apThis->f44;
}
}   // namespace f4m_14042b330

// @f4 0x14042b340
namespace f4m_14042b340 {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* FUN_14042b340(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14042b340

// @f4 0x14042b350
namespace f4m_14042b350 {
struct Obj {
    char m_pad_0x0[0x128];
    void* m_value;
};

void* FUN_14042b350(Obj* self) { return self->m_value; }
}   // namespace f4m_14042b350

// @f4 0x14042b360
namespace f4m_14042b360 {
// An object with packed flags at +0x10.  src: reasoned name
struct Flags {
    char unknown000[0x10];
    uint16_t bits;

    uint32_t FUN_14042b360() const;
};

// The 1-bit field at bit 5.
uint32_t Flags::FUN_14042b360() const
{
    return (bits >> 5) & 1;
}
}   // namespace f4m_14042b360

// @f4 0x14042b370
namespace f4m_14042b370 {
// Always returns zero.
float FUN_14042b370()
{
    return 0.0f;
}
}   // namespace f4m_14042b370

// @f4 0x14042b380
namespace f4m_14042b380 {
struct Record_14042b380
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_14042b380(const Record_14042b380* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 15);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14042b380

// @f4 0x14042b390
namespace f4m_14042b390 {
// FUN_14042b390: calls virtual function 37 of the object held at +0xE0.
// src: reasoned (name unknown)
class Inner_14042b390 {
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
    virtual void Unk25();  // 128
};

struct Object_14042b390 {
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
    Inner_14042b390* inner;  // E0

    void FUN_14042b390();
};

void Object_14042b390::FUN_14042b390()
{
    inner->Unk25();
}
}   // namespace f4m_14042b390

// @f4 0x14042b3b0
namespace f4m_14042b3b0 {
struct HashEntry_14042b3b0
{
    uint64_t value;     // 00
    HashEntry_14042b3b0* next;    // 08
};

struct HashTable_14042b3b0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_14042b3b0* FUN_14042b3b0(HashTable_14042b3b0* table, HashEntry_14042b3b0* entries)
{
    HashEntry_14042b3b0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_14042b3b0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14042b3b0

// @f4 0x14042b400
namespace f4m_14042b400 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* FUN_14042b400(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel::FUN_14042b400(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerRefrAudioUtils_RefrLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_14042b400

// @f4 0x14042b4d0
namespace f4m_14042b4d0 {
class ActorValueOwner;
class ActorValueInfo;

// src: RTTI and CommonLibF4, ActorValueOwner::GetPermanentActorValue, slot 2.
extern "C" float FUN_14042b4d0(const ActorValueOwner*, const ActorValueInfo&)
{
    return 0.0f;
}
}   // namespace f4m_14042b4d0

// @f4 0x14042b4e0
namespace f4m_14042b4e0 {
class BGSMovableStatic {
public:
    const void* virtualTable;
    void* sourceFiles;
    uint32_t formFlags;
};

uint8_t FUN_14042b4e0(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace f4m_14042b4e0

// @f4 0x14042b4f0
namespace f4m_14042b4f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14042b4f0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14042b4f0(Owner_14042b4f0* p) { return p->value; }
}   // namespace f4m_14042b4f0

// @f4 0x14042b500
namespace f4m_14042b500 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_14042b500(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_14042b500

// @f4 0x14042b510
namespace f4m_14042b510 {
struct Flags
{
	char pad00[0x18];
	unsigned char ucLow : 6;
	unsigned char ucField : 1;
};

bool FUN_14042b510(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_14042b510

// @f4 0x14042b520
namespace f4m_14042b520 {
// Only the field this accessor reads is declared: the object's flag word sits at +0x18.
struct FlagOwner
{
    unsigned char reserved[0x18];
    unsigned short flags;
};

// Bit 7 of the flag word, widened to 0 or 1.
unsigned char FUN_14042b520(const FlagOwner* owner)
{
    return ((owner->flags >> 7) & 1) != 0;
}
}   // namespace f4m_14042b520

// @f4 0x14042b530
namespace f4m_14042b530 {
struct FUN_14042b530_Data
{
    uint8_t  unk00[0x20];
    uint16_t unkLow : 14; // 0x20
    uint16_t bit14 : 1;
    uint16_t unkHigh : 1;
    bool IsBit14() const { return bit14 ? true : false; }
};

// Reasoned: bit 14 of the data at 0xf0 (false without data).
struct FUN_14042b530_Owner
{
    bool FUN_14042b530() const;

    uint8_t             unk00[0xf0];
    FUN_14042b530_Data* data; // 0xf0
};

bool FUN_14042b530_Owner::FUN_14042b530() const
{
    if (data)
        return data->IsBit14();
    return false;
}
}   // namespace f4m_14042b530

// @f4 0x14042b550
namespace f4m_14042b550 {
struct Record_14042b550
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_14042b550(const Record_14042b550* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 13);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14042b550

// @f4 0x14042b560
namespace f4m_14042b560 {
struct Record_14042b560
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char FUN_14042b560(const Record_14042b560* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 3);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14042b560

// @f4 0x14042b570
namespace f4m_14042b570 {
// Reasoned: bit 1 of the signed flag byte at 0x149.
struct FUN_14042b570_Object
{
    bool FUN_14042b570() const;

    uint8_t unk000[0x149];
    char    flags; // 0x149
};

bool FUN_14042b570_Object::FUN_14042b570() const
{
    return (((uint32_t)flags >> 1) & 1) ? true : false;
}
}   // namespace f4m_14042b570

// @f4 0x14042b580
namespace f4m_14042b580 {
struct Flags
{
	char pad00[0x20];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool FUN_14042b580(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_14042b580

// @f4 0x14042b590
namespace f4m_14042b590 {
struct Record_14042b590
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned int flags;
};
unsigned char FUN_14042b590(const Record_14042b590* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14042b590

// @f4 0x14042b5a0
namespace f4m_14042b5a0 {
// Anonymous-namespace hash map lookup: opens with a bucket scan.
// src: string in the executable (staging neighbours) + verified twin 0x1400dabf0

struct HashEntry_14042b5a0
{
    unsigned long long key;
    unsigned long long value;
    HashEntry_14042b5a0* next;
};

struct HashMap_14042b5a0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry_14042b5a0* eolPtr;
    unsigned long long unk20;
    HashEntry_14042b5a0* entries;

    HashEntry_14042b5a0* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry_14042b5a0* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry_14042b5a0* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry_14042b5a0* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap_14042b5a0 DAT_1437177c0;

unsigned long long FUN_14042b5a0(unsigned long long key)
{
    unsigned long long value = 0;
    DAT_1437177c0.GetAt(key, value);
    return value;
}
}   // namespace f4m_14042b5a0

// @f4 0x14042b600
namespace f4m_14042b600 {
struct Entry
{
    void* unknown000;
    uint8_t unknown008[0x50];
};

struct List
{
    uint8_t unknown000[0x10];
    Entry unknown010[1];
};

struct Table
{
    List* unknown000;
};

struct Holder
{
    uint8_t unknown000[8];
    Table* unknown008;
};

struct Object
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
    uint8_t unknown01b[0x2b4];
    int8_t index;
};

extern int32_t DAT_1436e5538[1];

bool FUN_14042b600(Holder* holder, Object* object)
{
    if (object->unknown01a == 0x2b)
    {
        Table* table = holder->unknown008;
        List* list = table->unknown000;
        if (list != NULL)
        {
            int8_t index = object->index;
            Entry* entry = &list->unknown010[DAT_1436e5538[index]];
            if ((entry != NULL && entry->unknown000 != NULL) || index == 8)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_14042b600

// @f4 0x14042b650
namespace f4m_14042b650 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14042b650 {
    uint8_t unknown0[12];
    int value;
};

// Reads the value through argument 1.
int FUN_14042b650(Owner_14042b650* p) { return p->value; }
}   // namespace f4m_14042b650

// @f4 0x14042b660
namespace f4m_14042b660 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* FUN_14042b660(Obj* self) { return self->m_value; }
}   // namespace f4m_14042b660

// @f4 0x14042b670
namespace f4m_14042b670 {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* FUN_14042b670(Obj* self) { return self->m_value; }
}   // namespace f4m_14042b670

// @f4 0x14042b680
namespace f4m_14042b680 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14042b680(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14042b680

// @f4 0x14042b690
namespace f4m_14042b690 {
struct TargetStruct
{
    uint8_t unk00[0x8];
    void* unk08;
};

struct SubStruct
{
    uint8_t unk00[0x5];
    uint8_t flag;
};

extern "C" uint8_t FUN_14042b690(TargetStruct* self)
{
    if (self->unk08 != nullptr)
    {
        if ((static_cast<SubStruct*>(self->unk08)->flag & 1) > 0)
        {
            return 1;
        }
    }

    return 0;
}
}   // namespace f4m_14042b690

// @f4 0x14042b6b0
namespace f4m_14042b6b0 {
class TESObjectREFR;
class TESActorBase;

// src: RTTI and CommonLibF4, TESObjectREFR::GetTemplateActorBase, slot 0x7F.
extern "C" TESActorBase* FUN_14042b6b0(TESObjectREFR*)
{
    return nullptr;
}
}   // namespace f4m_14042b6b0

// @f4 0x14042b6c0
namespace f4m_14042b6c0 {
// Returns the object itself.
void* FUN_14042b6c0(void* self) { return self; }
}   // namespace f4m_14042b6c0

// @f4 0x14042b6d0
namespace f4m_14042b6d0 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool ByteAt44EqualsWith1(const uint8_t* fields) {
    return fields[68] == 0x1;
}
}   // namespace f4m_14042b6d0

// @f4 0x14042b6e0
namespace f4m_14042b6e0 {
struct Object_14042b6e0
{
    uint32_t FUN_14042b6e0() const;

    uint8_t unk00[0x10];
    uint8_t unkBits : 3; // 0x10
    uint8_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object_14042b6e0::FUN_14042b6e0() const
{
    return flag;
}
}   // namespace f4m_14042b6e0

// @f4 0x14042b6f0
namespace f4m_14042b6f0 {
struct Record_14042b6f0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_14042b6f0(const Record_14042b6f0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 26);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14042b6f0

// @f4 0x14042b700
namespace f4m_14042b700 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

unsigned int FUN_14042b700(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_14042b700

// @f4 0x14042b710
namespace f4m_14042b710 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_14042b710(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_14042b710

// @f4 0x14042b720
namespace f4m_14042b720 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_14042b720(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_14042b720

// @f4 0x14042b730
namespace f4m_14042b730 {
struct BGSZoneTargetListener;
struct Object2;
struct Object3;

struct BGSZoneTargetListener
{
    uint8_t pad0[0x8];
    void* pZones;
};

struct Object2
{
    int m0;
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x4];
    int m1c;
};

void* FUN_14042b730(BGSZoneTargetListener* apThis, Object2* ahZone)
{
    if (apThis->pZones != 0)
    {
        int value = ahZone->m0;
        Object3* cur = (Object3*)apThis->pZones;
        while (cur != 0 && cur->m1c != value)
        {
            cur = (Object3*)cur->m10;
        }
        return cur;
    }
    return 0;
}
}   // namespace f4m_14042b730

// @f4 0x14042b760
namespace f4m_14042b760 {
struct TargetHandle_14042b760
{
    uint32_t handle;
};

struct TargetEntry_14042b760
{
    uint64_t unk00, unk08;
    TargetEntry_14042b760* next;
    uint32_t unk18;
    uint32_t handle;
};

TargetEntry_14042b760* FUN_14042b760(TargetEntry_14042b760* entry, TargetHandle_14042b760* ahTarget)
{
    TargetHandle_14042b760 target = *ahTarget;
    TargetEntry_14042b760* result = entry;
    while (result != 0 && result->handle != target.handle)
        result = result->next;
    return result;
}
}   // namespace f4m_14042b760

// @f4 0x14042b780
namespace f4m_14042b780 {
struct Obj {
    char m_pad_0x0[0x100];
    void* m_value;
};

bool FUN_14042b780(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_14042b780

// @f4 0x14042b790
namespace f4m_14042b790 {
uint64_t FUN_141b107a0(uint64_t, uint32_t, uint32_t);

uint32_t FUN_14042b790(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2);
    FUN_141b107a0(reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(value1), 0);
    const uint32_t value3 = outputValue1;
    return value3;
}
}   // namespace f4m_14042b790

// @f4 0x14042b880
namespace f4m_14042b880 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14042b880 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14042b880(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14042b880::FUN_14042b880(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14042b880

// @f4 0x14042b8c0
namespace f4m_14042b8c0 {
struct DispatchView14042b8c0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView14042b8c0* view, uint32_t index, uint32_t width);

void FUN_14042b8c0(void* self, uint32_t index)
{
    DispatchView14042b8c0 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_14042b8c0

// @f4 0x14042b900
namespace f4m_14042b900 {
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

    void FUN_14042b900(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14042b900(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 40);
}
}   // namespace f4m_14042b900

// @f4 0x14042b940
namespace f4m_14042b940 {
struct DispatchView14042b940 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView14042b940* view, uint32_t index, uint32_t width);

void FUN_14042b940(void* self, uint32_t index)
{
    DispatchView14042b940 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_14042b940

// @f4 0x14042b9c0
namespace f4m_14042b9c0 {
class TESObjectREFR;

bool FUN_14042b9c0(const TESObjectREFR*)
{
    return true;
}
}   // namespace f4m_14042b9c0

// @f4 0x14042b9d0
namespace f4m_14042b9d0 {
// Stand-in object: the flags word lives at offset 0x20c.
struct FlagOwner {
    char unk00[0x20c];
    uint32_t flags;
};

// Returns bit 5 of the flags word.  // src: reasoned name (flag test getter)
uint32_t FUN_14042b9d0(FlagOwner* self) {
    return (self->flags >> 5) & 1;
}
}   // namespace f4m_14042b9d0

// @f4 0x14042b9e0
namespace f4m_14042b9e0 {
// Always false (a trivial override).
bool FUN_14042b9e0()
{
    return false;
}
}   // namespace f4m_14042b9e0

// @f4 0x14042b9f0
namespace f4m_14042b9f0 {
bool FUN_14042b9f0(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return (*reinterpret_cast<const uint32_t *>(bytes + 0x130) & 0x1e0000) ==
         0x20000;
}
}   // namespace f4m_14042b9f0

// @f4 0x14042ba10
namespace f4m_14042ba10 {
class TESObjectREFR;

int FUN_14042ba10(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14042ba10

// @f4 0x14042ba20
namespace f4m_14042ba20 {
class TESObjectREFR;

int FUN_14042ba20(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14042ba20

// @f4 0x14042ba30
namespace f4m_14042ba30 {
// src: REASONED compares fields from the two input objects.
bool CompareDwordsAt0And0E(const void*, const uint32_t* left, const uint32_t* right) {
    return left[0] == right[0];
}
}   // namespace f4m_14042ba30

// @f4 0x14042bb20
namespace f4m_14042bb20 {
class TESObjectREFR;

int FUN_14042bb20(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14042bb20

// @f4 0x14042bb30
namespace f4m_14042bb30 {
class TESObjectREFR;

int FUN_14042bb30(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14042bb30

// @f4 0x14042bb40
namespace f4m_14042bb40 {
class TESObjectREFR;

TESObjectREFR* FUN_14042bb40(TESObjectREFR* self)
{
    return self;
}
}   // namespace f4m_14042bb40

// @f4 0x14042bb50
namespace f4m_14042bb50 {
class TESObjectREFR;

TESObjectREFR* FUN_14042bb50(TESObjectREFR* self)
{
    return self;
}
}   // namespace f4m_14042bb50

// @f4 0x14042bb60
namespace f4m_14042bb60 {
// Always false (a trivial override).
bool FUN_14042bb60()
{
    return false;
}
}   // namespace f4m_14042bb60

// @f4 0x14042bb70
namespace f4m_14042bb70 {
bool FUN_14042bb70(void *const *block)
{
    return block[0] != 0;
}
}   // namespace f4m_14042bb70

// @f4 0x14042bb80
namespace f4m_14042bb80 {
struct TargetStruct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" bool FUN_14042bb80(void* unused, TargetStruct** ptr_to_ptr)
{
    TargetStruct* target = (TargetStruct*)*ptr_to_ptr;
    if (target != nullptr)
    {
        if (target->unk1a == 0x2c)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_14042bb80

// @f4 0x14042bba0
namespace f4m_14042bba0 {
// src: RTTI (GetBestArmorFunctor, BGSBipedObjectForm); name from the reconstructed 1.10.984 PDB (modding community), paired by vtable slot
class BGSBipedObjectForm
{
public:
    virtual ~BGSBipedObjectForm();
    virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6();
    virtual bool HasSlot(uint32_t slot);
};

struct TESForm
{
    unsigned char unknown000[0x1a];
    uint8_t formType;                       // 1a
    unsigned char unknown01b[0x1c5];
    BGSBipedObjectForm bipedObject;         // 1e0
};

class GetBestArmorFunctor
{
public:
    virtual ~GetBestArmorFunctor();
    virtual bool ItemQualifies(TESForm** item);

    unsigned char unknown008[0x20];
    uint32_t slot;                          // 28
};

bool GetBestArmorFunctor::ItemQualifies(TESForm** item)
{
    TESForm* form = *item;
    if (form && form->formType == 0x1d)
    {
        if (slot == 0xFFFFFFFF || form->bipedObject.HasSlot(slot))
            return true;
    }
    return false;
}
}   // namespace f4m_14042bba0

// @f4 0x14042bbe0
namespace f4m_14042bbe0 {
struct TargetStruct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" bool FUN_14042bbe0(void* unused, void** ptr_to_ptr)
{
    void* target = ptr_to_ptr[0];
    if (target != nullptr)
    {
        TargetStruct* struct_ptr = (TargetStruct*)target;
        if (struct_ptr->unk1a == 0x22)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_14042bbe0

// @f4 0x14042be30
namespace f4m_14042be30 {
// Reasoned: the bucket of a 32-bit key (key modulo the bucket count at 0x08).
struct FUN_14042be30_Table
{
    uint32_t FUN_14042be30(const uint32_t& key) const;

    uint64_t unk00;
    uint32_t bucketCount; // 0x08
};

uint32_t FUN_14042be30_Table::FUN_14042be30(const uint32_t& key) const
{
    return (uint32_t)((uint64_t)key % (uint64_t)bucketCount);
}
}   // namespace f4m_14042be30

// @f4 0x14042be40
namespace f4m_14042be40 {
void FUN_140d06e20(void*, void*, void*, int);

void FUN_14042be40(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d06e20(apArg1, apArg2, apArg3, 4);
}
}   // namespace f4m_14042be40

// @f4 0x14042be50
namespace f4m_14042be50 {
// Does nothing (an empty override or callback).
void FUN_14042be50()
{
}
}   // namespace f4m_14042be50

// @f4 0x14042be60
namespace f4m_14042be60 {
// Does nothing (an empty override or callback).
void FUN_14042be60()
{
}
}   // namespace f4m_14042be60

// @f4 0x14042be70
namespace f4m_14042be70 {
struct Object_14042be70
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void Call(uint32_t flags); // slot 3

    void FUN_14042be70();
};

// Calls virtual function 3 with 0.
void Object_14042be70::FUN_14042be70()
{
    Call(0);
}
}   // namespace f4m_14042be70

// @f4 0x14042be80
namespace f4m_14042be80 {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActorValueEvents_ActorValueChangedEvent*));
}
}   // namespace f4m_14042be80

// @f4 0x14042beb0
namespace f4m_14042beb0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSAnimationGraphEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSAnimationGraphEvent*));
}
}   // namespace f4m_14042beb0

// @f4 0x14042bee0
namespace f4m_14042bee0 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkInventoryInterface_CountChangedEvent*));
}
}   // namespace f4m_14042bee0

// @f4 0x14042bf10
namespace f4m_14042bf10 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActivation_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActivation_Event*));
}
}   // namespace f4m_14042bf10

// @f4 0x14042bf40
namespace f4m_14042bf40 {
struct EmptyPairStorage
{
    void* context;
    void* value;
};

extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void FUN_141b0f450(void* allocator, unsigned int* state);
extern void* FUN_141b0efd0(void* allocator, size_t size, unsigned int alignment, bool enabled);

// src: reasoned name; allocates a two-pointer record and initializes its value to null.
EmptyPairStorage* AllocateEmptyPairStorage()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    EmptyPairStorage* object = static_cast<EmptyPairStorage*>(
        FUN_141b0efd0(&DAT_1438cc980, 16, 0, false));
    if (object) {
        object->value = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_14042bf40

// @f4 0x14042bf90
namespace f4m_14042bf90 {
// Does nothing (an empty override or callback).
void FUN_14042bf90()
{
}
}   // namespace f4m_14042bf90

// @f4 0x14042bfa0
namespace f4m_14042bfa0 {
// Does nothing (an empty override or callback).
void FUN_14042bfa0()
{
}
}   // namespace f4m_14042bfa0

// @f4 0x14042bfb0
namespace f4m_14042bfb0 {
// Returns -1 (all bits set).
int FUN_14042bfb0() { return -1; }
}   // namespace f4m_14042bfb0

// @f4 0x14042bfc0
namespace f4m_14042bfc0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14042bfc0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14042bfc0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14042bfc0;
class Unknown14042bfc0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14042bfc0 {
public:
    virtual ~UnknownSink14042bfc0();
    virtual int ProcessEvent(const UnknownEvent14042bfc0* event, Unknown14042bfc0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14042bfc0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14042bfc0*> sinks;
    BSTArray<UnknownSink14042bfc0*> pendingRegisters;
    BSTArray<UnknownSink14042bfc0*> pendingUnregisters;
    int8_t notifying;

    void FUN_14042bfc0(const UnknownEvent14042bfc0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14042bfc0::FUN_14042bfc0(const UnknownEvent14042bfc0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14042bfc0
