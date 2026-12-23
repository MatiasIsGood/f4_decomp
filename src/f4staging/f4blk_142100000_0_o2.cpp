// src/f4staging/f4blk_142100000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x142100000
namespace f4m_142100000 {
// Definition record behind an entry. Its flags say what the entry may be used for,
// and the second vtable slot returns the name the entry is looked up under.
struct EntryDefinition
{
    virtual void* slot0();
    virtual const char* getName();
    char pad_08[0x14];
    uint32_t flags;
};

// Record an entry hands back to the caller; the definition it searches is behind +0x18.
struct EntryRecord
{
    char pad_00[0x18];
    EntryDefinition* definition;
};

// One slot of the table's array: the value handed to the caller's out pointer, and
// the record returned when the slot matches.
struct Entry
{
    void* handle;
    EntryRecord* record;
};

// Owner of the searched array.
struct EntryTable
{
    char pad_0000[0x2f98];
    Entry* entries;
    uint64_t count;
};

// Case-insensitive comparison of two names.
int FUN_1421246d0(const char* left, const char* right);

// Walks the table's entries and returns the record of the first one whose definition
// both passes the mode filter and answers to the given name. The handle of that entry
// is written through out.
EntryRecord* FUN_142100000(EntryTable* table, const char* name, uint32_t mode, void** out)
{
    uint64_t count = table->count;

    for (uint64_t i = 0; i < count; ++i)
    {
        EntryDefinition* definition = table->entries[i].record->definition;
        if ((definition->flags & (((mode & 0x300) ? 0x300 : 0) | (mode & 0x10) | 3)) == (mode & 0x313) &&
            FUN_1421246d0(definition->getName(), name) == 0)
        {
            *out = table->entries[i].handle;
            return table->entries[i].record;
        }
    }

    return 0;
}
}   // namespace f4m_142100000

// @f4 0x1421000e0
namespace f4m_1421000e0 {
// FUN_1421000e0: calls virtual function 9 of the object held at +0x18.
// src: reasoned (name unknown)
class Inner_1421000e0 {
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
    virtual void Unk09();  // 48
};

struct Object_1421000e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner_1421000e0* inner;  // 18

    void FUN_1421000e0();
};

void Object_1421000e0::FUN_1421000e0()
{
    inner->Unk09();
}
}   // namespace f4m_1421000e0

// @f4 0x1421000f0
namespace f4m_1421000f0 {
struct Object;

struct Member2fe0_Object
{
	char data[0x110];
};

struct Object
{
	char pad00[0x2fe0];
	Member2fe0_Object k2fe0;
	unsigned char u30f0;
};

unsigned __int64 FUN_14213f670(void*);

void FUN_1421000f0(Object* apThis)
{
	unsigned __int64 r0 = FUN_14213f670(&apThis->k2fe0);
	unsigned __int64 v0 = r0;
	++apThis->u30f0;
}
}   // namespace f4m_1421000f0

// @f4 0x142100140
namespace f4m_142100140 {
extern "C" {
    void FUN_14210ec90(void* param);
}

void FUN_142100140(void* param) {
    void* sub_ptr = *(void**)((uint8_t*)param + 0x10);
    if (sub_ptr != nullptr) {
        FUN_14210ec90(sub_ptr);
    }
    *(uint64_t*)param = 0xFFFFFFFFFFFFFFFE;
}
}   // namespace f4m_142100140

// @f4 0x142100170
namespace f4m_142100170 {
extern "C" {
    void FUN_14210ec90(void* param);
}

void FUN_142100170(void* param) {
    void* sub_ptr = *(void**)((uint8_t*)param + 0x10);
    if (sub_ptr != nullptr) {
        FUN_14210ec90(sub_ptr);
    }
    *(uint64_t*)param = 0xFFFFFFFFFFFFFFFE;
}
}   // namespace f4m_142100170

// @f4 0x142100350
namespace f4m_142100350 {
class DispatchInterface142100350_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_142100350(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142100350_11*>(arg1)->Invoke(10);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_142100350

// @f4 0x1421003a0
namespace f4m_1421003a0 {
extern const float DAT_142c75d78;

struct MovieImpl  // src: PDB 1.10.155
{
    char pad[0x21cb];
    unsigned char alpha;  // BackgroundColor.Channels.Alpha
};

// src: PDB 1.10.155 Scaleform::GFx::MovieImpl::GetBackgroundAlpha
float FUN_1421003a0(MovieImpl* thisPtr)
{
    return (float)thisPtr->alpha / DAT_142c75d78;
}
}   // namespace f4m_1421003a0

// @f4 0x1421003c0
namespace f4m_1421003c0 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_1421003c0(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_1421003c0

// @f4 0x1421003d0
namespace f4m_1421003d0 {
// Answers the block's secondary link.
void* FUN_1421003d0(void** block)
{
    return block[1];
}
}   // namespace f4m_1421003d0

// @f4 0x1421003e0
namespace f4m_1421003e0 {
// Answers the block's secondary link.
void* FUN_1421003e0(void** block)
{
    return block[1];
}
}   // namespace f4m_1421003e0

// @f4 0x1421003f0
namespace f4m_1421003f0 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_1421003f0(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_1421003f0

// @f4 0x142100400
namespace f4m_142100400 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_142100400(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_142100400

// @f4 0x142100410
namespace f4m_142100410 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_142100410(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_142100410

// @f4 0x142100420
namespace f4m_142100420 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_142100420(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_142100420

// @f4 0x142100430
namespace f4m_142100430 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_142100430(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_142100430

// @f4 0x142100440
namespace f4m_142100440 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_142100440(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_142100440

// @f4 0x142100450
namespace f4m_142100450 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_142100450(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_142100450

// @f4 0x142100460
namespace f4m_142100460 {
struct Object_142100460
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_142100460(const Object_142100460* object)
{
    return object->value;
}
}   // namespace f4m_142100460

// @f4 0x142100470
namespace f4m_142100470 {
struct Obj {
    char m_pad[0x2224];
    int m_value;
};

int FUN_142100470(Obj* self) { return self->m_value; }
}   // namespace f4m_142100470

// @f4 0x142100480
namespace f4m_142100480 {
// Reasoned: byte i of the 16-byte table at 0x2f54 (0 out of range).
struct FUN_142100480_Object
{
    uint32_t FUN_142100480(uint32_t index) const;

    uint8_t unk0000[0x2f54];
    uint8_t table[16]; // 0x2f54
};

uint32_t FUN_142100480_Object::FUN_142100480(uint32_t index) const
{
    if (index >= 16)
        return 0;
    return table[index];
}
}   // namespace f4m_142100480

// @f4 0x1421004a0
namespace f4m_1421004a0 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    char pad0000[0x2f54];
    unsigned char FocusGroupIndexes[16];    // 0x2f54

    unsigned long GetControllerMaskByFocusGroup(unsigned int focusGroupIndex);
};

// src: PC_PDB_2019 0x1421004a0
unsigned long MovieImpl::GetControllerMaskByFocusGroup(unsigned int focusGroupIndex)
{
    unsigned long mask = 0;
    unsigned long bit = 1;
    for (unsigned int i = 0; i < 16; ++i)
    {
        if (FocusGroupIndexes[i] == focusGroupIndex)
            mask |= bit;
        bit <<= 1;
    }
    return mask;
}

} }
}   // namespace f4m_1421004a0

// @f4 0x142100500
namespace f4m_142100500 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown70();
    virtual void Unknown71();
    virtual void Unknown72();
    virtual void Unknown73();
    virtual void Unknown74();
    virtual void Unknown75();
    virtual void Unknown76();
    virtual void Unknown77();
    virtual void Unknown78();
    virtual void Unknown79();
    virtual void Unknown80();
    virtual void Unknown81();
    virtual void Unknown82();
    virtual void Unknown83();
    virtual void Unknown84();
    virtual void Unknown85();
    virtual void Unknown86();
    virtual void Unknown87();
    virtual void Unknown88();
    virtual void Unknown89();
    virtual void Unknown90();
    virtual void Unknown91();
    virtual void Unknown92();
    virtual void Unknown93();
    virtual void Unknown94();
    virtual void Unknown95();
    virtual void Unknown96();
    virtual void Unknown97();
    virtual void Unknown98();
    virtual void Unknown99();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void* Get() = 0;  // vtable +0x358
};

// An object with an optional part at +0x50.  src: reasoned name
struct Owner {
    char unknown000[0x50];
    Part* part;

    void* FUN_142100500();
};

// The part's value, or null when there is no part.
void* Owner::FUN_142100500()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_142100500

// @f4 0x142100520
namespace f4m_142100520 {
struct Object_142100520
{
    uint8_t unk00[0x44];
    uint32_t value; // 0x44
};

// Returns the 32-bit field at offset 0x44.
uint32_t FUN_142100520(const Object_142100520* object)
{
    return object->value;
}
}   // namespace f4m_142100520

// @f4 0x142100530
namespace f4m_142100530 {
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* FUN_142100530(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}
}   // namespace f4m_142100530

// @f4 0x142100540
namespace f4m_142100540 {
struct Object_142100540
{
    uint8_t unk00[0x2C];
    uint32_t value; // 0x2C
};

// Returns the 32-bit field at offset 0x2C.
uint32_t FUN_142100540(const Object_142100540* object)
{
    return object->value;
}
}   // namespace f4m_142100540

// @f4 0x142100550
namespace f4m_142100550 {
// Reports the dirty flag and optionally clears it.
// src: PC_PDB_2019 0x142100550

struct DirtyFlagImpl {
    char reserved[0x2f80];        // 0x0000
    unsigned int Flags;           // 0x2f80
    char reserved2[0x5c];         // 0x2f84
    unsigned int RenderContext;   // 0x2fe0
};

extern "C" bool FUN_14213fb20(void* context);

bool FUN_142100550(DirtyFlagImpl* self, bool doReset)
{
    bool dirtyBit = (self->Flags >> 10) & 1u;
    bool dirty = dirtyBit || FUN_14213fb20(&self->RenderContext);
    if (doReset)
        self->Flags &= ~0x400u;
    return dirty;
}
}   // namespace f4m_142100550

// @f4 0x1421005a0
namespace f4m_1421005a0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1421005a0(Obj* self) { return (Obj*)((char*)self + 0x90); }
}   // namespace f4m_1421005a0

// @f4 0x1421005b0
namespace f4m_1421005b0 {
namespace Scaleform {
namespace Render {

template <class T>
class Point
{
public:
	Point& operator=(const Point& pt)
	{
		SetPoint(pt.x, pt.y);
		return *this;
	}

	void SetPoint(T _x, T _y)
	{
		x = _x;
		y = _y;
	}

	T x;
	T y;
};

}

namespace GFx {

class InteractiveObject;

class MovieImpl
{
public:
	class DragState
	{
	public:
		InteractiveObject* pCharacter;
		InteractiveObject* pTopmostEntity;
		bool LockCenter;
		bool Bound;
		Render::Point<float> BoundLT;
		Render::Point<float> BoundRB;
		Render::Point<float> CenterDelta;
		unsigned MouseIndex;
	};

	void GetDragState(unsigned mouseIndex, DragState* st);

	char Pad0[0x28c8];
	DragState CurrentDragStates[6];
};

// src: PC_PDB_2019 0x1421005b0
void MovieImpl::GetDragState(unsigned mouseIndex, DragState* st)
{
	*st = CurrentDragStates[mouseIndex];
}

}
}
}   // namespace f4m_1421005b0

// @f4 0x142100650
namespace f4m_142100650 {
struct Entry_141d13990 {
    void* value;     // 00
    void* unk08[5];
};

struct Table_141d13990 {
    char unk000[0x28c8];
    Entry_141d13990 entries[1];  // 28c8
};

// src: reasoned; the first pointer of 48-byte entry i. Name unknown.
void* FUN_142100650(const Table_141d13990* table, unsigned int i)
{
    return table->entries[i].value;
}
}   // namespace f4m_142100650

// @f4 0x142100670
namespace f4m_142100670 {
struct Allocator_142100670 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* Allocate(uint32_t size, uint32_t align);
};

extern Allocator_142100670* DAT_146577eb0;

struct Owner_142100670 {
    uint8_t unk00[0x2fe0];
    uint8_t unk2fe0[0x118];
    void* unk30f8;
    void* unk3100;
};

void* FUN_1422d5bc0(void* block, void* source, void* arg, void* out);
void FUN_14210ec90(void* ptr);

void* FUN_142100670(Owner_142100670* owner)
{
    void* cached = owner->unk30f8;
    if (cached != 0)
        return cached;

    Allocator_142100670* allocator = DAT_146577eb0;
    void* block = allocator->Allocate(0x1c0, 0);
    if (block != 0)
    {
        void* out[4] = { 0, 0, 0, 0 };
        cached = FUN_1422d5bc0(block, &owner->unk2fe0, owner->unk3100, out);
    }
    else
    {
        cached = 0;
    }

    if (owner->unk30f8 != 0)
        FUN_14210ec90(owner->unk30f8);

    owner->unk30f8 = cached;
    return cached;
}
}   // namespace f4m_142100670

// @f4 0x142100700
namespace f4m_142100700 {
struct EntryMetadata
{
    uint64_t ownerId;
    uint16_t kind;
    uint16_t flags;
};

struct MetadataTable
{
    uint8_t header[0x28];
    EntryMetadata* const* Entries() const
    {
        return reinterpret_cast<EntryMetadata* const*>(header + sizeof(header));
    }
};

struct Page
{
    uint8_t header[0x20];
    MetadataTable* metadata;
};

struct PagedObject
{
    uint8_t state[0x88];
    const uint8_t* entry;
};

uint32_t FUN_142100700(const PagedObject* object)
{
    const size_t pageSize = 4096;
    const ptrdiff_t firstEntryOffset = 0x38;
    const ptrdiff_t entrySize = 0x38;
    const uintptr_t entryAddress = reinterpret_cast<uintptr_t>(object->entry);
    const uintptr_t pageAddress = entryAddress & ~(pageSize - 1);
    const Page* page = reinterpret_cast<const Page*>(pageAddress);
    const ptrdiff_t entryOffset = entryAddress - pageAddress - firstEntryOffset;
    const uint32_t index = static_cast<uint32_t>(entryOffset / entrySize);
    return page->metadata->Entries()[index]->flags & 0xc;
}
}   // namespace f4m_142100700

// @f4 0x142100750
namespace f4m_142100750 {
struct Obj {
    char m_pad_0x0[0x108];
    void* m_value;
};

void* FUN_142100750(Obj* self) { return self->m_value; }
}   // namespace f4m_142100750

// @f4 0x142100760
namespace f4m_142100760 {
// Answers the block's secondary link.
void* FUN_142100760(void** block)
{
    return block[1];
}
}   // namespace f4m_142100760

// @f4 0x142100770
namespace f4m_142100770 {
struct FUN_142100770_Context
{
    uint8_t unk00[0x2f54];
    uint8_t unk2f54;
};

extern "C" uint64_t FUN_142100770(FUN_142100770_Context* self, uint32_t edx)
{
    uintptr_t base = reinterpret_cast<uintptr_t>(self);
    uint8_t b = *(uint8_t*)(base + edx + 0x2f54);

    uint64_t rdx = static_cast<uint64_t>(b);
    uint64_t rax = (rdx + rdx * 2) << 5;
    rax = rax + 0x2950;
    rax = rax + reinterpret_cast<uintptr_t>(self);

    return rax;
}
}   // namespace f4m_142100770

// @f4 0x142100790
namespace f4m_142100790 {
// mov rax, qword ptr [rcx + 0x18]. // src: reasoned name

void* FUN_142100790(void* self, void* a2)
{
    return *(void**)((char*)self + 0x18);
}
}   // namespace f4m_142100790

// @f4 0x1421007a0
namespace f4m_1421007a0 {
struct Object_1421007a0
{
    uint8_t unk00[0x1C];
    uint32_t value; // 0x1C
};

// Returns the 32-bit field at offset 0x1C.
uint32_t FUN_1421007a0(const Object_1421007a0* object)
{
    return object->value;
}
}   // namespace f4m_1421007a0

// @f4 0x1421007b0
namespace f4m_1421007b0 {
// FUN_1421007b0: returns the pointer held at offset 0xE8 of the object.

struct Object_1421007b0
{
    void* unk00; // 0x00
    void* unk08; // 0x08
    void* unk10; // 0x10
    void* unk18; // 0x18
    void* unk20; // 0x20
    void* unk28; // 0x28
    void* unk30; // 0x30
    void* unk38; // 0x38
    void* unk40; // 0x40
    void* unk48; // 0x48
    void* unk50; // 0x50
    void* unk58; // 0x58
    void* unk60; // 0x60
    void* unk68; // 0x68
    void* unk70; // 0x70
    void* unk78; // 0x78
    void* unk80; // 0x80
    void* unk88; // 0x88
    void* unk90; // 0x90
    void* unk98; // 0x98
    void* unkA0; // 0xA0
    void* unkA8; // 0xA8
    void* unkB0; // 0xB0
    void* unkB8; // 0xB8
    void* unkC0; // 0xC0
    void* unkC8; // 0xC8
    void* unkD0; // 0xD0
    void* unkD8; // 0xD8
    void* unkE0; // 0xE0
    void* fieldE8; // 0xE8
};

void* FUN_1421007b0(Object_1421007b0* object)
{
    return object->fieldE8;
}
}   // namespace f4m_1421007b0

// @f4 0x1421007c0
namespace f4m_1421007c0 {
// FUN_1421007c0: returns the address of the part at +0x60 of the object held at +0x40.
// src: reasoned (name unknown)
struct Part_1421007c0 {
    uint64_t unk00;  // 00
};

struct Inner_1421007c0 {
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
    Part_1421007c0 part;  // 60
};

struct Object_1421007c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    Inner_1421007c0* inner;  // 40

    Part_1421007c0* FUN_1421007c0();
};

Part_1421007c0* Object_1421007c0::FUN_1421007c0()
{
    return &inner->part;
}
}   // namespace f4m_1421007c0

// @f4 0x1421007d0
namespace f4m_1421007d0 {
uint64_t FUN_1421007d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x40);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x60);
    *reinterpret_cast<uint32_t*>(arg2) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value3 + 0x64);
    *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(value3 + 0x68);
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(value3 + 0x6c);
    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = value10;
    return arg2;
}
}   // namespace f4m_1421007d0

// @f4 0x142100800
namespace f4m_142100800 {
// lea rax, [rcx + 8]. // src: reasoned name

void* FUN_142100800(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_142100800

// @f4 0x142100810
namespace f4m_142100810 {
// lea rax, [rcx + 8]. // src: reasoned name

void* FUN_142100810(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_142100810

// @f4 0x142100820
namespace f4m_142100820 {
class DispatchInterface142100820_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_142100820(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142100820_11*>(arg1)->Invoke(11);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_142100820

// @f4 0x142100850
namespace f4m_142100850 {
// mov rax, qword ptr [rcx + 0x40]. // src: reasoned name

void* FUN_142100850(void* self, void* a2)
{
    return *(void**)((char*)self + 0x40);
}
}   // namespace f4m_142100850

// @f4 0x142100860
namespace f4m_142100860 {
struct ShadowSettings {
    ShadowSettings() : flags(0) {}

    uint32_t values[10];
    uint16_t flags;
    uint16_t unk2a;
};

struct ShadowState {
    void FUN_142100860(ShadowSettings* out);

    uint8_t unk0000[0x2f88];
    ShadowSettings* settings;
};

// Copies the active shadow settings (or the defaults).
void ShadowState::FUN_142100860(ShadowSettings* out) {
    if (!settings) {
        *out = ShadowSettings();
    } else {
        *out = *settings;
    }
}
}   // namespace f4m_142100860

// @f4 0x142100920
namespace f4m_142100920 {
class DispatchInterface142100920_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_142100920(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142100920_11*>(arg1)->Invoke(0x1b);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_142100920

// @f4 0x142100940
namespace f4m_142100940 {
class DispatchInterface142100940_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_142100940(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142100940_11*>(arg1)->Invoke(15);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_142100940

// @f4 0x142100c70
namespace f4m_142100c70 {
// src: PC_PDB_2019 0x142100c70 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // Tx / Ty / Tz, GetInverse)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            Matrix3x4() { SetIdentity(); }
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }
            Matrix3x4(Element v1, Element v2, Element v3, Element v4, Element v5, Element v6, Element v7, Element v8,
                      Element v9, Element v10, Element v11, Element v12)
            {
                this->M[0][0] = v1;
                this->M[0][1] = v2;
                this->M[0][2] = v3;
                this->M[0][3] = v4;
                this->M[1][0] = v5;
                this->M[1][1] = v6;
                this->M[1][2] = v7;
                this->M[1][3] = v8;
                this->M[2][0] = v9;
                this->M[2][1] = v10;
                this->M[2][2] = v11;
                this->M[2][3] = v12;
            }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
            }

            Element& Tx() { return this->M[0][3]; }
            Element& Ty() { return this->M[1][3]; }
            Element& Tz() { return this->M[2][3]; }
            const Element& Tx() const { return this->M[0][3]; }
            const Element& Ty() const { return this->M[1][3]; }
            const Element& Tz() const { return this->M[2][3]; }

            Matrix3x4 GetInverse() const;
        };

        // The inverse by cofactors of the 3 x 4 matrix taken as a 4 x 4 one whose last row is 0 0 0 1: the 2x2
        // determinants of the lower rows give the first column's cofactors and the determinant; those of other row
        // pairs give the rest. A matrix that cannot be inverted gives the identity with the translation negated.
        template <>
        Matrix3x4<float> Matrix3x4<float>::GetInverse() const
        {
            float a00 = M[0][0], a01 = M[0][1], a02 = M[0][2], a03 = M[0][3];
            float a10 = M[1][0], a11 = M[1][1], a12 = M[1][2], a13 = M[1][3];
            float a20 = M[2][0], a21 = M[2][1], a22 = M[2][2], a23 = M[2][3];
            float a30 = 0, a31 = 0, a32 = 0, a33 = 1;

            float pair0 = a20 * a31 - a21 * a30;
            float pair1 = a20 * a32 - a22 * a30;
            float pair2 = a20 * a33 - a23 * a30;
            float pair3 = a21 * a32 - a22 * a31;
            float pair4 = a21 * a33 - a23 * a31;
            float pair5 = a22 * a33 - a23 * a32;

            float c00 = +(pair5 * a11 - pair4 * a12 + pair3 * a13);
            float c10 = -(pair5 * a10 - pair2 * a12 + pair1 * a13);
            float c20 = +(pair4 * a10 - pair2 * a11 + pair0 * a13);
            float c30 = -(pair3 * a10 - pair1 * a11 + pair0 * a12);

            float determinant = (c00 * a00 + c10 * a01 + c20 * a02 + c30 * a03);
            if (determinant == 0)
            {
                Matrix3x4<float> tmp;
                tmp.Tx() = -Tx();
                tmp.Ty() = -Ty();
                tmp.Tz() = -Tz();
                return tmp;
            }
            float scale = 1 / determinant;

            float r00 = c00 * scale;
            float r10 = c10 * scale;
            float r20 = c20 * scale;

            float r01 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            float r11 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            float r21 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;

            pair0 = a10 * a31 - a11 * a30;
            pair1 = a10 * a32 - a12 * a30;
            pair2 = a10 * a33 - a13 * a30;
            pair3 = a11 * a32 - a12 * a31;
            pair4 = a11 * a33 - a13 * a31;
            pair5 = a12 * a33 - a13 * a32;

            float r02 = +(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            float r12 = -(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            float r22 = +(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;

            pair0 = a21 * a10 - a20 * a11;
            pair1 = a22 * a10 - a20 * a12;
            pair2 = a23 * a10 - a20 * a13;
            pair3 = a22 * a11 - a21 * a12;
            pair4 = a23 * a11 - a21 * a13;
            pair5 = a23 * a12 - a22 * a13;

            float r03 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            float r13 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            float r23 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;

            return Matrix3x4<float>(r00, r01, r02, r03, r10, r11, r12, r13, r20, r21, r22, r23);
        }
    }
}
}   // namespace f4m_142100c70
