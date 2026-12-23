// src/f4staging/f4blk_142430000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <windows.h>
#include <math.h>

// @f4 0x142435010
namespace f4m_142435010 {
// Does nothing (an empty override or callback).
void FUN_142435010()
{
}
}   // namespace f4m_142435010

// @f4 0x142435020
namespace f4m_142435020 {
// Returns zero.
int FUN_142435020() { return 0; }
}   // namespace f4m_142435020

// @f4 0x142435030
namespace f4m_142435030 {
// Returns zero.
int FUN_142435030() { return 0; }
}   // namespace f4m_142435030

// @f4 0x142435040
namespace f4m_142435040 {
// Stub that always reports zero.
int FUN_142435040()
{
    return 0;
}
}   // namespace f4m_142435040

// @f4 0x142435050
namespace f4m_142435050 {
struct Obj {
    char m_pad[0x2a8];
    int m_value;
};

int FUN_142435050(Obj* self) { return self->m_value; }
}   // namespace f4m_142435050

// @f4 0x142435060
namespace f4m_142435060 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_142435060(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_142435060

// @f4 0x142435070
namespace f4m_142435070 {
struct Value_142435070;

struct Object_142435070
{
    Value_142435070* FUN_142435070() const;

    uint8_t          unk000[0x288];
    Value_142435070* value; // 0x288
};

// Returns the value at 0x288.
Value_142435070* Object_142435070::FUN_142435070() const
{
    return value;
}
}   // namespace f4m_142435070

// @f4 0x142435080
namespace f4m_142435080 {
struct FUN_142435080_Slot
{
    uint8_t unk00[8];
    bool    used; // +0x08
    uint8_t unk09[0x77];
};

// Reasoned: the number of used slots.
struct FUN_142435080_Pool
{
    uint32_t FUN_142435080() const;

    uint8_t            unk00[0x80];
    uint32_t           count; // 0x80
    uint8_t            unk84[0xc];
    FUN_142435080_Slot slots[1]; // 0x90
};

uint32_t FUN_142435080_Pool::FUN_142435080() const
{
    uint32_t used = 0;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slots[i].used)
            ++used;
    }
    return used;
}
}   // namespace f4m_142435080

// @f4 0x1424350b0
namespace f4m_1424350b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1424350b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1424350b0

// @f4 0x1424350c0
namespace f4m_1424350c0 {
struct FUN_1424350c0_Context
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" uint8_t FUN_1424350c0(FUN_1424350c0_Context* self, uint32_t edx, uint32_t r8d)
{
    uint32_t val10 = self->unk10;
    uint32_t val08 = self->unk08;
    uint32_t val0c = self->unk0c;
    uint64_t base = self->unk00;

    uint32_t eax = val10 + r8d;
    eax = (eax * val08) + val0c;
    eax = eax + edx;

    return static_cast<uint8_t>(*(uint8_t*)(static_cast<uintptr_t>(base) + eax));
}
}   // namespace f4m_1424350c0

// @f4 0x1424350e0
namespace f4m_1424350e0 {
// A window onto a grid of bytes stored row after row.
struct ByteGrid {
    uint8_t FUN_1424350e0(uint32_t row, uint32_t column) const;

    uint8_t* cells;
    uint32_t rowSize;
    uint32_t firstColumn;
    uint32_t firstRow;
};

// Returns the byte at a row and column of the window.
uint8_t ByteGrid::FUN_1424350e0(uint32_t row, uint32_t column) const
{
    return cells[(row + firstRow) * rowSize + firstColumn + column];
}
}   // namespace f4m_1424350e0

// @f4 0x142435100
namespace f4m_142435100 {
struct Object_142435100
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_142435100(const Object_142435100* object)
{
    return object->value;
}
}   // namespace f4m_142435100

// @f4 0x142435110
namespace f4m_142435110 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142435110(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142435110

// @f4 0x142435120
namespace f4m_142435120 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142435120(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142435120

// @f4 0x142435130
namespace f4m_142435130 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142435130(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142435130

// @f4 0x142435140
namespace f4m_142435140 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142435140(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142435140

// @f4 0x142435150
namespace f4m_142435150 {
struct PointerChain {
    PointerChain* next;
};

PointerChain* FUN_142435150(PointerChain* chain)
{
    if (chain->next == 0)
        return chain->next;
    return chain->next->next;
}
}   // namespace f4m_142435150

// @f4 0x142435160
namespace f4m_142435160 {
struct Record_142435160
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
int FUN_142435160(const Record_142435160* record)
{
    return record->unk28;
}
}   // namespace f4m_142435160

// @f4 0x142435170
namespace f4m_142435170 {
extern "C" float DAT_142c57a74;
extern "C" float DAT_142c48d60;

struct Obj_142435170 {
    uint8_t unk00[0xc];
    uint8_t flags;
};

extern "C" float FUN_142435170(Obj_142435170* self)
{
    if (self->flags & 0x4) {
        return DAT_142c57a74;
    }
    return DAT_142c48d60;
}
}   // namespace f4m_142435170

// @f4 0x142435190
namespace f4m_142435190 {
struct FUN_142435190_Entry
{
    uint8_t data[0x28];
};

void FUN_1420721b0(void* target, FUN_142435190_Entry* entry);

// Reasoned: hands entry i (1-based; 40-byte entries at 0x48) to the target.
struct FUN_142435190_Table
{
    void FUN_142435190(uint32_t number, void* target);

    uint8_t              unk00[0x48];
    FUN_142435190_Entry* entries; // 0x48
};

void FUN_142435190_Table::FUN_142435190(uint32_t number, void* target)
{
    FUN_1420721b0(target, &entries[number - 1]);
}
}   // namespace f4m_142435190

// @f4 0x1424351b0
namespace f4m_1424351b0 {
struct Record_1424351b0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
};
int FUN_1424351b0(const Record_1424351b0* record)
{
    return record->unk50;
}
}   // namespace f4m_1424351b0

// @f4 0x1424351c0
namespace f4m_1424351c0 {
// An object with a 16-bit word at +0x40 whose top bit is a flag.
struct FlaggedWord_1424351c0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	unsigned short m_word;  // 40
};

// An object holding a pointer to such an object at +0x18.
struct FlaggedWordRef_1424351c0
{
	void* unk00;
	void* unk08;
	void* unk10;
	FlaggedWord_1424351c0* m_target;  // 18
};

// Returns the target's word without its top bit; the first argument is not read.
unsigned int FUN_1424351c0(void* a_unused, const FlaggedWordRef_1424351c0& a_ref)
{
	return a_ref.m_target->m_word & ~0x8000;
}
}   // namespace f4m_1424351c0

// @f4 0x1424351d0
namespace f4m_1424351d0 {
// Does nothing (an empty override or callback).
void FUN_1424351d0()
{
}
}   // namespace f4m_1424351d0

// @f4 0x1424351e0
namespace f4m_1424351e0 {
struct Obj {
    char m_pad_0x0[0x108];
    int m_value;
};

int FUN_1424351e0(Obj* self) { return self->m_value; }
}   // namespace f4m_1424351e0

// @f4 0x1424351f0
namespace f4m_1424351f0 {
struct Counter_1424351f0
{
    char pad00[0x22];
    short count;                // 0x22

    int FUN_1424351f0();
};

void FUN_1424686a0(Counter_1424351f0* self);

int Counter_1424351f0::FUN_1424351f0()
{
    if (count == 0)
        FUN_1424686a0(this);
    short value = count;
    if (value <= 0)
        return 0;
    return value;
}
}   // namespace f4m_1424351f0

// @f4 0x142435250
namespace f4m_142435250 {
// Reports that no special handling is requested.
int FUN_142435250()
{
    return 0;
}
}   // namespace f4m_142435250

// @f4 0x142435260
namespace f4m_142435260 {
int FUN_142435260()
{
    return 0;
}
}   // namespace f4m_142435260

// @f4 0x142435270
namespace f4m_142435270 {
struct Record_142435270
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int FUN_142435270(const Record_142435270* record)
{
    return record->unk14;
}
}   // namespace f4m_142435270

// @f4 0x142435280
namespace f4m_142435280 {
struct Object_142435280
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t FUN_142435280(const Object_142435280* object)
{
    return object->value;
}
}   // namespace f4m_142435280

// @f4 0x142435290
namespace f4m_142435290 {
struct Obj_FUN_142435290
{
    char pad0[0x3c];
    float scale;        // 0x3c
    char pad40[0x84 - 0x40];
    uint32_t count;     // 0x84

    bool FUN_142435290(uint32_t value);
};

bool Obj_FUN_142435290::FUN_142435290(uint32_t value)
{
    return (float)value < (float)count * scale;
}
}   // namespace f4m_142435290

// @f4 0x1424352c0
namespace f4m_1424352c0 {
struct Object_1424352c0
{
    uint32_t FUN_1424352c0() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 5; // 0x1C
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object_1424352c0::FUN_1424352c0() const
{
    return flag;
}
}   // namespace f4m_1424352c0

// @f4 0x1424352d0
namespace f4m_1424352d0 {
class DispatchInterface1424352d0_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_142439a60(uint64_t);

uint64_t FUN_1424352d0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = arg3;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1424352d0_17*>(arg2)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    return FUN_142439a60(arg1);
}
}   // namespace f4m_1424352d0

// @f4 0x142435350
namespace f4m_142435350 {
struct FUN_142435350_Buffer
{
    uint64_t unk00;
    uint64_t size; // 0x08
};

// Reasoned: whether there is no buffer (0x10) or it holds no more than the position (0x28).
struct FUN_142435350_Reader
{
    bool FUN_142435350() const;

    uint8_t               unk00[0x10];
    FUN_142435350_Buffer* buffer; // 0x10
    uint8_t               unk18[0x10];
    uint32_t              position; // 0x28
};

bool FUN_142435350_Reader::FUN_142435350() const
{
    if (!buffer || buffer->size <= position)
        return true;
    return false;
}
}   // namespace f4m_142435350

// @f4 0x142435370
namespace f4m_142435370 {
struct Object_142435370
{
    bool FUN_142435370() const;

    uint8_t unk00[0x68];
    void* value; // 0x68
};

// Compares the field with zero.
bool Object_142435370::FUN_142435370() const
{
    return value == NULL;
}
}   // namespace f4m_142435370

// @f4 0x142435380
namespace f4m_142435380 {
// Head of a doubly linked list of meshes.
struct ListLink
{
    ListLink* prev;
    ListLink* next;
};

// The meshes belonging to one glyph key set.
struct MeshKeySet
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    ListLink meshes;
};

// True when no mesh is attached to the list.
bool FUN_142435380(MeshKeySet* keySet)
{
    ListLink* root = &keySet->meshes;
    return root->next == root;
}
}   // namespace f4m_142435380

// @f4 0x142435390
namespace f4m_142435390 {
// Scaleform intrusive list root: empty when it points at itself.
struct ListRoot_142435390
{
    bool IsEmpty() const { return pNext == (const void*)this; }

    void* pPrev;    // 0x00
    void* pNext;    // 0x08
};

struct Data_142435390
{
    char pad00[0x28];
    ListRoot_142435390 items;       // 0x28
};

class Owner_142435390
{
public:
    bool FUN_142435390() const;

    void* vtable;                   // 0x00
    Data_142435390* volatile data;  // 0x08: replaced by other threads
};

// True when there is no data or its item list is empty.
bool Owner_142435390::FUN_142435390() const
{
    return !data || data->items.IsEmpty();
}
}   // namespace f4m_142435390

// @f4 0x1424353b0
namespace f4m_1424353b0 {
struct FUN_1424353b0_Link
{
    FUN_1424353b0_Link* prev; // 0x00
    FUN_1424353b0_Link* next; // 0x08
    bool IsEmpty() const { return next == this; }
};

struct FUN_1424353b0_Data
{
    uint8_t            unk00[0x28];
    FUN_1424353b0_Link list; // 0x28
};

// Reasoned: whether there is no data (0x20) or its list is empty.
struct FUN_1424353b0_Object
{
    bool FUN_1424353b0() const;

    uint8_t             unk00[0x20];
    FUN_1424353b0_Data* volatile data; // 0x20
};

bool FUN_1424353b0_Object::FUN_1424353b0() const
{
    return !data || data->list.IsEmpty();
}
}   // namespace f4m_1424353b0

// @f4 0x1424353d0
namespace f4m_1424353d0 {
bool FUN_1424353d0(const uint64_t* self)
{
    return *self == 0xffffffffffffffffULL;
}
}   // namespace f4m_1424353d0

// @f4 0x1424353e0
namespace f4m_1424353e0 {
extern "C" {
    int32_t FUN_14246c7b0(void* param_rcx);
}

bool FUN_1424353e0(void* param_rcx)
{
    int32_t result = FUN_14246c7b0(param_rcx);

    return (result >= 4);
}
}   // namespace f4m_1424353e0

// @f4 0x142435480
namespace f4m_142435480 {
// A log message header: its level and flags.
struct Header_142435480
{
    uint32_t flags;
};

struct Log_142435480
{
    virtual void unk00();
    virtual void Write(const Header_142435480* header, const char* format, va_list args); // slot 1
};

struct Object_142435480
{
    void FUN_142435480(const char* format, ...);

    uint8_t     unk0000[0x1280];
    Log_142435480* log; // 0x1280
};

void Object_142435480::FUN_142435480(const char* format, ...)
{
    if (log)
    {
        va_list args;
        va_start(args, format);
        Header_142435480 header;
        header.flags = 0x33000;
        log->Write(&header, format, args);
    }
}
}   // namespace f4m_142435480

// @f4 0x1424354c0
namespace f4m_1424354c0 {
// A log message header: its level and flags.
struct Header_1424354c0
{
    uint32_t flags;
};

struct Log_1424354c0
{
    virtual void unk00();
    virtual void Write(const Header_1424354c0* header, const char* format, va_list args); // slot 1
};

struct Object_1424354c0
{
    void FUN_1424354c0(const char* format, ...);

    uint8_t     unk0000[0x1280];
    Log_1424354c0* log; // 0x1280
};

void Object_1424354c0::FUN_1424354c0(const char* format, ...)
{
    if (log)
    {
        va_list args;
        va_start(args, format);
        Header_1424354c0 header;
        header.flags = 0x23000;
        log->Write(&header, format, args);
    }
}
}   // namespace f4m_1424354c0

// @f4 0x142435500
namespace f4m_142435500 {
struct Cls_142435500 {
    uint8_t unk00[0x4];
    uint32_t state;
    uint8_t unk08[0x18];
    void* ptr20;
    uint8_t unk28[0x8];
    void* result30;
    uint8_t unk38[0x28];
    void* obj60;
    void* obj68;
    uint8_t unk70[0x8];
    uint8_t flag78;
};

extern "C" void* FUN_142435500(Cls_142435500* self)
{
    uint32_t state = self->state;
    if (state != 0) {
        if (state == 2) {
            if (self->flag78 == 0) {
                void* obj = self->obj60;
                void** vtable = *reinterpret_cast<void***>(obj);
                typedef bool (*Fn)(void*, void*, uint32_t, uint32_t);
                bool ok = reinterpret_cast<Fn>(vtable[0x88 / 8])(obj, &self->ptr20, 0, 0);
                if (!ok) {
                    return nullptr;
                }
                self->flag78 = 1;
            }
            return self->result30;
        }
        return nullptr;
    }
    if (self->flag78 == 0) {
        void* obj = self->obj68;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef bool (*Fn)(void*, void*, uint32_t, uint32_t);
        bool ok = reinterpret_cast<Fn>(vtable[0x88 / 8])(obj, &self->ptr20, 0, 1);
        if (!ok) {
            return nullptr;
        }
        self->flag78 = 1;
    }
    return self->result30;
}
}   // namespace f4m_142435500

// @f4 0x142435560
namespace f4m_142435560 {
struct Object;

struct Object
{
    uint8_t pad0[0x1098];
    unsigned char m1098; // +0x1098
};

void FUN_1424746a0(void*);

void FUN_142435560(Object* apArg1)
{
    FUN_1424746a0(&apArg1->m1098);
}
}   // namespace f4m_142435560

// @f4 0x142435570
namespace f4m_142435570 {
namespace Scaleform
{
// Scaleform's smart pointer: tests through the "safe bool" member-pointer conversion.
template <class C>
class Ptr
{
public:
    typedef C* (Ptr<C>::*bool_type)() const;

    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator bool_type() const { return pObject ? &Ptr<C>::GetPtr : 0; }

protected:
    C* pObject;
};

namespace Render
{
class HAL
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual bool IsInitialized() const;   // reasoned name: the cache is set up only once the renderer is ready
};

class FontCacheHandleManager
{
public:
    void ProcessKillList();
};

// src: PC_PDB_2019 (pRenderer at +0x60, pFontHandleManager at +0x1270)
class GlyphCache
{
public:
    void OnBeginFrame();

private:
    void initialize();

    // reasoned name: sets the cache up once the renderer is ready; true when it is set up
    bool EnsureInitialized()
    {
        if (!GetFontHandleManager())
        {
            HAL* pRenderer = GetRenderer();
            if (!pRenderer || !pRenderer->IsInitialized())
                return false;
            initialize();
        }
        return GetFontHandleManager() ? true : false;
    }
    HAL* GetRenderer() const { return *(HAL* const*)((const char*)this + 0x60); }
    const Ptr<FontCacheHandleManager>& GetFontHandleManager() const
    {
        return *(const Ptr<FontCacheHandleManager>*)((const char*)this + 0x1270);
    }
};

// src: PC_PDB_2019 0x142435570
void GlyphCache::OnBeginFrame()
{
    if (EnsureInitialized())
        GetFontHandleManager()->ProcessKillList();
}
}
}
}   // namespace f4m_142435570

// @f4 0x1424355c0
namespace f4m_1424355c0 {
// Does nothing (an empty override or callback).
void FUN_1424355c0()
{
}
}   // namespace f4m_1424355c0

// @f4 0x1424355d0
namespace f4m_1424355d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1098];
    unsigned char m1098; // +0x1098
};

void FUN_142474880(void*);

void FUN_1424355d0(Object* apArg1)
{
    FUN_142474880(&apArg1->m1098);
}
}   // namespace f4m_1424355d0

// @f4 0x1424355e0
namespace f4m_1424355e0 {
struct RecordEntry_1424355e0 {
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    uint32_t unk0c;  
    uint32_t unk10;  
    uint32_t unk14;  
    uint32_t unk18;  
};

struct RecordBlock_1424355e0 {
    RecordEntry_1424355e0 entries[64];  
};

struct RecordBuffer_1424355e0 {
    uint64_t unk00;                      
    uint64_t count;                      
    uint64_t blockCapacity;              
    uint64_t unk18;                      
    RecordBlock_1424355e0** blocks;      
};

extern "C" void FUN_142437ee0(RecordBuffer_1424355e0* buffer, uint64_t blockIndex);

void FUN_1424355e0(RecordBuffer_1424355e0* buffer, const RecordEntry_1424355e0* value)
{
    uint64_t blockIndex = buffer->count >> 6;
    if (blockIndex >= buffer->blockCapacity)
        FUN_142437ee0(buffer, blockIndex);

    RecordBlock_1424355e0* block = buffer->blocks[blockIndex];
    RecordEntry_1424355e0* slot = &block->entries[buffer->count & 0x3f];
    *slot = *value;
    buffer->count++;
}
}   // namespace f4m_1424355e0

// @f4 0x1424356a0
namespace f4m_1424356a0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424356a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    void Resize(UPInt newSize);
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<class T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedLH_POD :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafeLH_POD :
    public ArrayUnsafeBase<T, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
    };
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T> class ArrayUnsafe
{
public:
    UPInt GetSize() const
    {
        return Size;
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class TextureManager;
class HAL;
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
};
class Palette
{
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
public:
    struct UpdateDesc
    {
    };
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
class RawImage : public Image
{
};
class TextureImage : public Image
{
};
}}
namespace Scaleform { namespace Render {
class FontCacheHandle;
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
    enum FlagsType
    {
        OptRead    = 0x0001,
        AutoFit    = 0x0002,
        Stretch    = 0x0004,
        FauxBold   = 0x0008,
        FauxItalic = 0x0010,
        KnockOut   = 0x0020,
        HideObject = 0x0040,
        FineBlur   = 0x0080,
        BitmapFont = 0x0100,
        UseRaster  = 0x0200,
        ForceVector = 0x0400,
        OutlineMask= 0xF000
    };
    float    GetFontSize()     const { return float(FontSize) / 16.0f; }
    bool     IsAutoFit()       const { return (Flags & AutoFit) != 0; }
    float    GetStretch()      const { return (Flags & Stretch) ? 2.5f : 1.0f; }
};
struct TextFieldParam
{
    GlyphParam  TextParam;
    GlyphParam  ShadowParam;
    UInt32      ShadowColor;
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform { namespace Render {
class PrimitiveFillManager;
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
private:
    struct PageType
    {
    };
    struct NodeType
    {
    };
private:
    PageType*   FirstPage;
    PageType*   LastPage;
    unsigned    NumElementsInPage;
    NodeType*   FirstEmptySlot;
    void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD :
    public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform { namespace Render {
class Fence
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
public:
    virtual ~CacheBase() ;
};
class RQCacheInterface
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
    friend class FontCacheHandleManager;
public:
    inline UInt16 GetLowerCaseTop(GlyphCache* log)
    {
        if (LowerCaseTop == 0)
            calcLowerUpperTop(log);
        return (LowerCaseTop <= 0) ? 0 : LowerCaseTop;
    }
    inline UInt16 GetUpperCaseTop(GlyphCache* log)
    {
        if (UpperCaseTop == 0)
            calcLowerUpperTop(log);
        return (UpperCaseTop <= 0) ? 0 : UpperCaseTop;
    }
protected:
    void   calcLowerUpperTop(GlyphCache* log);
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
    SInt16   LowerCaseTop, UpperCaseTop;
};
}}
namespace Scaleform { namespace Render {
struct VertexBasic
{
};
struct PathBasic
{
};
class TessBase
{
public:
    virtual ~TessBase() ;
};
class VertexPath : public TessBase
{
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphNode;
struct VectorGlyphShape : public MeshProvider_KeySupport, public ListNode<VectorGlyphShape>
{
    struct PtrHashFunctor
    {
    };
};
struct GlyphRunData
{
    TextFieldParam      Param;
    RectF               Bounds;
    Font*               pFont;
    FontCacheHandle*    pFontHandle;
    float               FontSize;
    unsigned            VectorSize;
    unsigned            RasterSize;
    float               NomWidth;
    float               NomHeight;
    float               TexHeight;
    UInt32              mColor;
    float               NewLineX;
    float               NewLineY;
    RectF               GlyphBounds;
    Matrix2F            DirMtx;
    Matrix2F            InvMtx;
    float               HeightRatio;
    unsigned            HintedNomHeight;
    const ShapeDataInterface* pShape;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphRect
{
    UInt16 x,y,w,h;
};
struct GlyphBand;
class GlyphEvictNotifier
{
public:
    virtual ~GlyphEvictNotifier() ;
};
struct TextNotifier : public ListNode<TextNotifier>
{
};
struct GlyphSlot : ListNode<GlyphSlot>
{
    GlyphNode*          pRoot;
    GlyphSlot*          pPrevInBand;
    GlyphSlot*          pNextInBand;
    GlyphSlot*          pPrevActive;
    GlyphSlot*          pNextActive;
    GlyphBand*          pBand;
    UInt16              TextureId;
    UInt16              x,w;
    unsigned            PinCount;
    List<TextNotifier>  TextFields;
    Ptr<Fence>          SlotFence;
};
struct GlyphSlot_Active
{
};
struct GlyphNode
{
    GlyphParam     Param;
    GlyphSlot*     pSlot;
    GlyphNode*     pNext;
    GlyphNode*     pNex2;
    GlyphRect      mRect;
    Point<SInt16>  Origin;
    float          Scale;
};
struct GlyphParamHash
{
};
class GlyphQueue
{
public:
    enum { SID = StatRender_Font_Mem };
private:
    typedef HashLH<GlyphParamHash, GlyphNode*, GlyphParamHash, SID> CachedGlyphsType;
    typedef List2<GlyphSlot, GlyphSlot_Active>                      ActiveSlotsType;
    unsigned                                    MinSlotSpace;
    unsigned                                    FirstTexture;
    unsigned                                    NumTextures;
    unsigned                                    TextureWidth;
    unsigned                                    TextureHeight;
    unsigned                                    MaxSlotHeight;
    unsigned                                    NumBandsInTexture;
    ListAllocLH_POD<GlyphSlot, 127, SID>        Slots;
    List<GlyphSlot>                             SlotQueue;
    unsigned                                    SlotQueueSize;
    ActiveSlotsType                             ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, SID>        Glyphs;
    ArrayUnsafeLH_POD<GlyphBand, SID>           Bands;
    CachedGlyphsType                            GlyphHTable;
    unsigned                                    NumUsedBands;
    ListAllocLH_POD<TextNotifier, 127, SID>     Notifiers;
    GlyphEvictNotifier*                         pEvictNotifier;
};
}}
namespace Scaleform { namespace Render {
struct GlyphCacheParams
{
    unsigned TextureWidth;
    unsigned TextureHeight;
    unsigned NumTextures;
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    unsigned TexUpdWidth;
    unsigned TexUpdHeight;
    float    MaxRasterScale;
    unsigned MaxVectorCacheSize;
    float    FauxItalicAngle;
    float    FauxBoldRatio;
    float    OutlineRatio;
    float    ShadowQuality;
    bool     UseAutoFit;
};
class GlyphCacheConfig
{
public:
    virtual ~GlyphCacheConfig() ;
};
}}
namespace Scaleform { namespace Render {
    class GlyphFitter : public TessBase
{
    enum DirType
    {
        DirCW  = 1,
        DirCCW = 2
    };
public:
    struct VertexType
    {
    };
    struct ContourType
    {
    };
private:
    int                             NominalFontHeight;
    LinearHeap                      LHeap;
    ArrayPaged<ContourType, 2, 4>   Contours;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayUnsafe<UByte>              Events;
    ArrayPaged<VertexType, 4, 16>   LerpPairs;
    ArrayUnsafe<SInt16>             LerpRampX;
    ArrayUnsafe<SInt16>             LerpRampY;
    SInt16                          MinX;
    SInt16                          MinY;
    SInt16                          MaxX;
    DirType                         Direction;
    int                             UnitsPerPixelX;
    int                             UnitsPerPixelY;
    int                             SnappedHeight;
    float                           StartX;
    float                           LastXf;
    float                           LastYf;
};
}}
namespace Scaleform { namespace Render {
class Rasterizer : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd
    };
    void            SetGamma1(float g);
    float           GetGamma1() const            { return Gamma1; }
    virtual void        Clear();
    int         GetMinX() const { return MinX; }
    int         GetMinY() const { return MinY; }
    int         GetMaxX() const { return MaxX; }
    int         GetMaxY() const { return MaxY; }
    UPInt       GetNumScanlines() const { return SortedYs.GetSize(); }
    bool SortCells();
    void SweepScanline(unsigned scanline, unsigned char* raster,
                       unsigned numChannels = 1, int gammaIdx = 0) const;
private:
    struct Cell
    {
        int x, y, Cover, Area;
    };
    struct SortedY
    {
    };
    LinearHeap                  LHeap;
    FillRuleType                FillRule;
    float                       Gamma1;
    float                       Gamma2;
    UByte                       GammaLut[2][256];
    ArrayPaged<Cell, 4, 16>     Cells;
    ArrayUnsafe<Cell*>          SortedCells;
    ArrayUnsafe<SortedY>        SortedYs;
    Cell                        CurrCell;
    int                         MinX;
    int                         MinY;
    int                         MaxX;
    int                         MaxY;
    int                         StartX;
    int                         StartY;
    int                         LastX;
    float                       LastXf;
    float                       LastYf;
};
}}
namespace Scaleform { namespace Render {
struct StrokeVertex
{
};
class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
private:
    ContainerType Path;
};
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
class Stroker : public StrokerTypes, public TessBase
{
private:
    LinearHeap*     pHeap;
    StrokePath      Path;
    CoordType       Width;
    LineJoinType    LineJoin;
    LineCapType     StartLineCap;
    LineCapType     EndLineCap;
    CoordType       MiterLimit;
    CoordType       CurveTolerance;
    CoordType       IntersectionEpsilon;
};
}}
namespace Scaleform { namespace Render {
class GlyphTextureImage : public TextureImage
{
};
class GlyphTextureMapper
{
private:
    unsigned                Method;
    TextureManager*         pTexMan;
    GlyphCache*             pCache;
    unsigned                TextureId;
    ImageData               Data;
    Ptr<RawImage>           pRawImg;
    Ptr<GlyphTextureImage>  pTexImg;
    Ptr<PrimitiveFill>      pFill;
    bool                    Mapped;
};
class GlyphScanlineFilter
{
private:
    UByte Primary[256];
    UByte Secondary[256];
    UByte Tertiary[256];
};
class TextureUpdatePacker
{
private:
    unsigned Width, Height, LastX, LastY, LastMaxHeight;
};
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
    enum
    {
        SID = Stat_Default_Mem
    };
    enum
    {
        TexturePoolSize = 32
    };
    class EvictNotifier : public GlyphEvictNotifier
    {
    public:
        GlyphCache* pCache;
    };
public:
    enum RasResult
    {
        Res_Success,
        Res_ShapeIsEmpty,
        Res_ShapeNotFound,
        Res_ShapeIsTooBig,
        Res_NoRasterCache,
        Res_CacheFull
    };
    GlyphNode*  RasterizeGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp);
private:
    struct UpdateRect
    {
    };
    typedef Texture::UpdateDesc UpdateDesc;
    GlyphNode* allocateGlyph(TextMeshProvider* tm, const GlyphParam& gp, unsigned w, unsigned h);
    GlyphNode* getPrerasterizedGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp);
    void addShapeToRasterizer(const ShapeDataInterface* shape, float scaleX, float scaleY);
    void addShapeAutoFit(const ShapeDataInterface* shape, unsigned nomHeight,
                         int lowerCaseTop, int upperCaseTop,
                         float screenSize, float stretch);
    void filterScanline(UByte* sl, unsigned w) const;
    void cacheFullWarning();
    bool updateTextureGlyph(const GlyphNode* node);
private:
    typedef HashSetLH<Ptr<VectorGlyphShape>, VectorGlyphShape::PtrHashFunctor> VectorGlyphHashSet;
    GlyphCacheParams        Param;
    MemoryHeap*             pHeap;
    HAL*                    pRenderer;
    PrimitiveFillManager*   pFillMan;
    TextureManager*         pTexMan;
    unsigned                TextureWidth;
    unsigned                TextureHeight;
    unsigned                MaxNumTextures;
    unsigned                MaxSlotHeight;
    unsigned                SlotPadding;
    float                   ScaleU;
    float                   ScaleV;
    GlyphTextureMapper      Textures[TexturePoolSize];
    GlyphQueue              Queue;
    TextureUpdatePacker     UpdatePacker;
    Ptr<RawImage>           UpdateBuffer;
    ArrayPagedLH_POD<UpdateRect, 6, 16, SID>    GlyphsToUpdate;
    ArrayUnsafeLH_POD<UpdateDesc, SID>          RectsToUpdate;
    List<TextMeshProvider>                      TextInUse;
    List<TextMeshProvider>                      TextInPin;
    EvictNotifier                               Notifier;
    Ptr<FontCacheHandleManager>                 pFontHandleManager;
    RQCacheInterface*                           pRQCaches;
    Log*                                        pLog;
    List<VectorGlyphShape>  VectorGlyphShapeList;
    VectorGlyphHashSet      VectorGlyphCache;
    Ptr<PrimitiveFill>      pSolidFill;
    Ptr<PrimitiveFill>      pMaskFill;
    UByte                   FontSizeMap[256];
    RasResult               Result;
    GlyphFitter             Fitter;
    Rasterizer              Ras;
    GlyphScanlineFilter     ScanlineFilter;
    ArrayLH_POD<UByte, SID> RasterData;
    ArrayLH_POD<UByte, SID> RasterDataSrc;
    ArrayLH_POD<UByte, SID> KnockOutCopy;
    unsigned                RasterPitch;
    ArrayLH_POD<UByte, SID> BlurStack;
    ArrayLH_POD<float, SID> BlurSum;
    LinearHeap              LHeap1;
    LinearHeap              LHeap2;
    Stroker                 mStroker;
    VertexPath              TmpPath1;
    VertexPath              TmpPath2;
    unsigned                RasterizationCount;
};
}}
namespace Scaleform { namespace Render {
class FontCacheHandle : public ListNode<FontCacheHandle>, public NewOverrideBase<StatRender_Font_Mem>
{
public:
    FontCacheHandleManager*  pManager;
    Font*                    pFont;
};
}}
namespace Scaleform { namespace Render {
GlyphNode* GlyphCache::RasterizeGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp)
{
    if (MaxNumTextures == 0)
    {
        Result = Res_NoRasterCache;
        return 0;
    }
    if (data.RasterSize)
    {
        return getPrerasterizedGlyph(data, tm, gp);
    }
    if (data.pShape == 0)
    {
        Result = Res_ShapeNotFound;
        return 0;
    }
    int   lowerCaseTop = 0;
    int   upperCaseTop = 0;
    bool  autoFit = Param.UseAutoFit && gp.IsAutoFit();
    float stretch = gp.GetStretch();
    if (autoFit)
    {
        lowerCaseTop = gp.pFont->pFont->GetLowerCaseTop(this);
        upperCaseTop = gp.pFont->pFont->GetUpperCaseTop(this);
        if (lowerCaseTop == 0 || upperCaseTop == 0)
            autoFit = false;
    }
    float nomHeight = data.NomHeight;
    if (data.HintedNomHeight)
    {
        nomHeight = (float)data.HintedNomHeight;
        autoFit = false;
    }
    float scale = gp.GetFontSize() / nomHeight;
    float y1 = floor(data.GlyphBounds.y1 * scale);
    float y2 =  ceil(data.GlyphBounds.y2 * scale);
    if (y1 >= y2)
        y1 = y2 = 0;
    unsigned h = unsigned(y2 - y1) + 2*SlotPadding;
    if (h >= MaxSlotHeight)
    {
        Result = Res_ShapeIsTooBig;
        return 0;
    }
    GlyphNode* node = 0;
    Ras.Clear();
    if (autoFit)
        addShapeAutoFit(data.pShape, (unsigned)data.NomHeight, lowerCaseTop, upperCaseTop, gp.GetFontSize(), stretch);
    else
        addShapeToRasterizer(data.pShape, scale*stretch, scale);
    int padX = SlotPadding;
    int padY = SlotPadding;
    int imgX1 = 0;
    int imgX2 = 0;
    int imgY1 = 0;
    int imgY2 = 0;
    if (Ras.SortCells())
    {
        imgX1 = Ras.GetMinX() - padX;
        imgX2 = Ras.GetMaxX() + padX;
        imgY1 = Ras.GetMinY() - padY;
        imgY2 = Ras.GetMaxY() + padY;
    }
    unsigned imgW  = imgX2 - imgX1 + 1;
    unsigned imgH  = imgY2 - imgY1 + 1;
    if (imgH > MaxSlotHeight)
        imgH = MaxSlotHeight;
    node = allocateGlyph(tm, gp, imgW, imgH);
    if (node == 0)
    {
        Result = Res_CacheFull;
        cacheFullWarning();
        return 0;
    }
    node->Origin.x = SInt16(imgX1 * 16);
    node->Origin.y = SInt16(imgY1 * 16);
    node->Scale = 1;
    RasterData.Resize(imgW * imgH);
    RasterPitch = imgW;
    memset(&RasterData[0], 0, imgW * imgH);
    if (Ras.GetGamma1() != 1.0f)
        Ras.SetGamma1(1.0f);
    bool filter = imgW >= 5 && stretch > 1;
    unsigned i;
    unsigned numSl = 0;
    for(i = 0; i < Ras.GetNumScanlines() && (padY+i) < imgH; ++i)
    {
        UByte* sl = &RasterData[(padY+i)*RasterPitch];
        Ras.SweepScanline(i, sl+padX, 1, 0);
        if (filter)
            filterScanline(sl, imgW);
        ++numSl;
    }
    updateTextureGlyph(node);
    ++RasterizationCount;
    Ras.Clear();
    return node;
}
}}
}   // namespace f4m_1424356a0

// @f4 0x142435ad0
namespace f4m_142435ad0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::RasterizeShadow (with knockOut inlined)
// src: PC_PDB_2019 0x142435ad0

extern "C" float ceilf(float);

namespace Scaleform { namespace Render {

typedef unsigned char  UByte;
typedef unsigned char  UInt8;
typedef short          SInt16;
typedef unsigned short UInt16;
typedef size_t         UPInt;

template<class T> struct ArrayLH_POD
{
    T*    Data;
    UPInt Size;
    UPInt Policy;
    void FUN_1421d9b20(UPInt newSize);
    ArrayLH_POD& FUN_142432d60(const ArrayLH_POD& a);
    inline UPInt GetSize() const { return Size; }
    inline T& operator[](UPInt i) { return Data[i]; }
    inline const T& operator[](UPInt i) const { return Data[i]; }
    inline void Resize(UPInt newSize) { FUN_1421d9b20(newSize); }
    inline void operator=(const ArrayLH_POD& a) { FUN_142432d60(a); }
};

struct ShapeDataInterface;
struct TextMeshProvider;
struct GlyphRaster;

struct GlyphParam
{
    void*  pFont;
    UInt16 GlyphIndex;
    UInt16 FontSize;
    UInt16 Flags;
    UInt16 BlurX;
    UInt16 BlurY;
    UInt16 BlurStrength;
    enum { KnockOut = 0x20 };
    inline float GetFontSize() const { return float(FontSize) / 16.0f; }
    inline bool  IsKnockOut() const { return (Flags & KnockOut) != 0; }
    inline float GetBlurX() const { return float(BlurX) / 16.0f; }
    inline float GetBlurY() const { return float(BlurY) / 16.0f; }
    inline float GetBlurStrength() const { return float(BlurStrength) / 16.0f; }
};

struct GlyphNode
{
    char   pad0[0x38];
    SInt16 OriginX, OriginY;
    float  Scale;
};

struct GlyphRunData
{
    char  pad0[0x70];
    float NomHeight;
    char  pad1[0x90 - 0x74];
    float GlyphBoundsX1, GlyphBoundsY1, GlyphBoundsX2, GlyphBoundsY2;
    char  pad2[0xe0 - 0xa0];
    float    HeightRatio;
    unsigned HintedNomHeight;
    const ShapeDataInterface* pShape;
};

class Rasterizer
{
public:
    virtual ~Rasterizer();
    virtual void Clear();
    char  pad0[0x38 - 8];
    float Gamma2;
    char  pad1[0x288 - 0x3c];
    UPInt NumScanlines;
    char  pad2[0x2a8 - 0x290];
    int   MinX, MinY, MaxX, MaxY;
    bool FUN_142452680(float g);
    void FUN_142452680_unused();
    inline float GetGamma2() const { return Gamma2; }
    int  GetMinX() const { return MinX; }
    int  GetMinY() const { return MinY; }
    int  GetMaxX() const { return MaxX; }
    int  GetMaxY() const { return MaxY; }
    UPInt GetNumScanlines() const { return NumScanlines; }
    bool FUN_1424526b0();
    void FUN_1424528e0(unsigned scanline, unsigned char* raster, unsigned numChannels, int gammaIdx) const;
    inline void SetGamma2(float g) { FUN_142452680(g); }
    inline bool SortCells() { return FUN_1424526b0(); }
    inline void SweepScanline(unsigned scanline, unsigned char* raster, unsigned numChannels = 1, int gammaIdx = 0) const
    { FUN_1424528e0(scanline, raster, numChannels, gammaIdx); }
};

class GlyphCache
{
public:
    char     pad0[0x80];
    unsigned MaxNumTextures;
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    float    ScaleU, ScaleV;
    float    ShadowQuality;
    char     pad1[0x13b0 - 0x98];
    int      Result;
    char     pad2[0x14d8 - 0x13b4];
    Rasterizer Ras;
    char     pad3[0x1aa8 - 0x14d8 - sizeof(Rasterizer)];
    ArrayLH_POD<UByte> RasterData;
    ArrayLH_POD<UByte> RasterDataSrc;
    ArrayLH_POD<UByte> KnockOutCopy;
    unsigned RasterPitch;
    char     pad4[0x1c90 - 0x1af4];
    unsigned RasterizationCount;
    bool     RasterCacheWarning;

    enum { Res_NoRasterCache = 4, Res_ShapeNotFound = 2, Res_CacheFull = 5 };

    void LogWarning(const char* fmt, ...);
    GlyphNode* FUN_142438e90(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras);
    void FUN_142437c00(const ShapeDataInterface* shape, float scaleX, float scaleY);
    GlyphNode* FUN_142437e70(TextMeshProvider* tm, const GlyphParam& gp, unsigned w, unsigned h);
    void FUN_14243a4f0(UByte* raster, unsigned pitch, unsigned x, unsigned y, unsigned w, unsigned h, float bx, float by);
    void FUN_14243a790(UByte* raster, unsigned pitch, unsigned x, unsigned y, unsigned w, unsigned h, float s, int bias);
    bool FUN_14243a950(const GlyphNode* node);
    void FUN_1424354c0(const char* fmt);

    inline void cacheFullWarning()
    {
        if (RasterCacheWarning)
        {
            FUN_1424354c0("Warning: Increase raster glyph cache capacity - see GlyphCacheParams");
            RasterCacheWarning = false;
        }
    }
    inline void knockOut(UByte* raster)
    {
        const UInt8* src = &KnockOutCopy[0];
              UInt8* dst = raster;
        for (UPInt i = 0; i < KnockOutCopy.GetSize(); ++i)
        {
            unsigned s = 255 - *src++;
            unsigned d = *dst;
            *dst++ = UInt8((s * d + 255) >> 8);
        }
    }

    GlyphNode* RasterizeShadow(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras);
};

// src: PC_PDB_2019 0x142435ad0
GlyphNode* GlyphCache::RasterizeShadow(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras)
{
    if (MaxNumTextures == 0)
    {
        Result = Res_NoRasterCache;
        return 0;
    }

    GlyphNode* node = 0;
    if (ras)
    {
        node = FUN_142438e90(data, tm, gp, screenSize, ras);
        if (node)
            return node;
    }

    if (data.pShape == 0)
    {
        Result = Res_ShapeNotFound;
        return 0;
    }

    float k = gp.GetFontSize() / screenSize;
    float blurX = gp.GetBlurX() * k * data.HeightRatio;
    float blurY = gp.GetBlurY() * k * data.HeightRatio;

    float maxH = float(MaxSlotHeight) * ShadowQuality - float(2*SlotPadding);
    float rasterScale = 1;
    float vectorScale = gp.GetFontSize() / (data.HintedNomHeight ? (float)data.HintedNomHeight : data.NomHeight);

    float y1 = data.GlyphBoundsY1;
    float y2 = data.GlyphBoundsY2;

    if (y1 >= y2)
        y1 = y2 = 0;

    y1 = y1 * vectorScale - blurY;
    y2 = y2 * vectorScale + blurY;
    float h = y2 - y1;

    if (h >= maxH)
    {
        k = maxH / h;
        vectorScale *= k;
        blurX *= k;
        blurY *= k;
        rasterScale = 1/k;
    }

    int intBlurX = int(ceilf(blurX));
    int intBlurY = int(ceilf(blurY));

    Ras.Clear();
    FUN_142437c00(data.pShape, vectorScale, vectorScale);

    int padX = SlotPadding + intBlurX;
    int padY = SlotPadding + intBlurY;

    int imgX1 = 0;
    int imgX2 = 0;
    int imgY1 = 0;
    int imgY2 = 0;

    if (Ras.SortCells())
    {
        imgX1 = Ras.GetMinX() - padX;
        imgX2 = Ras.GetMaxX() + padX;
        imgY1 = Ras.GetMinY() - padY;
        imgY2 = Ras.GetMaxY() + padY;
    }

    unsigned imgW  = imgX2 - imgX1 + 1;
    unsigned imgH  = imgY2 - imgY1 + 1;

    if (imgH > MaxSlotHeight)
        imgH = MaxSlotHeight;

    node = FUN_142437e70(tm, gp, imgW, imgH);
    if (node == 0)
    {
        Result = Res_CacheFull;
        cacheFullWarning();
        return 0;
    }

    node->OriginX = SInt16(imgX1 * 16);
    node->OriginY = SInt16(imgY1 * 16);
    node->Scale = rasterScale;

    RasterData.Resize(imgW * imgH);
    RasterPitch = imgW;

    memset(&RasterData[0], 0, imgW * imgH);
    if (imgW > 1 && imgH > 1)
    {
        float gamma = 1.0f;
        if (gp.BlurX || gp.BlurY)
        {
            gamma = 0.4f;
        }
        if (gamma != Ras.GetGamma2())
            Ras.SetGamma2(gamma);

        unsigned i;
        for(i = 0; i < Ras.GetNumScanlines() && (padY+i) < imgH; ++i)
        {
            UByte* sl = &RasterData[(padY+i)*RasterPitch];
            Ras.SweepScanline(i, sl+padX, 1, 1);
        }

        int bias = 0;
        int imgX = 0;
        int imgY = 0;
        if (gp.IsKnockOut())
            KnockOutCopy = RasterData;

        if (blurX > 0 || blurY > 0)
        {
            FUN_14243a4f0(&RasterData[0], RasterPitch, imgX, imgY, imgW, imgH, blurX, blurY);
            bias = 8;
        }

        FUN_14243a790(&RasterData[0], RasterPitch, imgX, imgY, imgW, imgH,
                      gp.GetBlurStrength(), (gp.GetBlurStrength() <= 1) ? 0 : bias);

        if (gp.IsKnockOut())
            knockOut(&RasterData[0]);
    }

    FUN_14243a950(node);
    ++RasterizationCount;
    Ras.Clear();
    return node;
}

}}
}   // namespace f4m_142435ad0
