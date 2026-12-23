// src/f4staging/f4blk_142510000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14251c150
namespace f4m_14251c150 {
uint64_t FUN_14250edb0(uint64_t, uint64_t);
uint64_t FUN_14251c1c0(uint64_t, uint64_t);
class DispatchInterface14251c150_59 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_14251c150(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t result;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg2;
    outputValue1 = 0;
    const uint64_t callResult331 = FUN_14250edb0(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    if (!(static_cast<uint8_t>(callResult331) != 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
        const uint64_t value651 = outputValue1;
        if (!(value651 == 0)) {
            const uint32_t atomicValue751 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value651 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue751 != 0)) {
                const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value651);
                const uint64_t callResult891 = reinterpret_cast<DispatchInterface14251c150_59*>(value651)->Invoke(1);
                result = callResult891;
            } else {
                result = callResult331;
            }
        } else {
            result = callResult331;
        }
    } else {
        const uint64_t callResult601 = FUN_14251c1c0(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
        const uint64_t value651 = outputValue1;
        if (!(value651 == 0)) {
            const uint32_t atomicValue751 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value651 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue751 != 0)) {
                const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value651);
                const uint64_t callResult891 = reinterpret_cast<DispatchInterface14251c150_59*>(value651)->Invoke(1);
                result = callResult891;
            } else {
                result = callResult601;
            }
        } else {
            result = callResult601;
        }
    }
    return result;
}
}   // namespace f4m_14251c150

// @f4 0x14251c370
namespace f4m_14251c370 {
// src: reasoned name. Copies this collection into another: every item goes through the add-to-target functor
// (FUN_14251d070) until it asks to stop, then the field at +0x20 is copied over.

struct Item;
struct PointerCollection;

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct AddToCollectionFunctor
{
    ForEachResult FUN_14251d070(Item* item);

    PointerCollection* target;
};

struct PointerCollection
{
    void CopyTo(PointerCollection* target);

    Item** begin() { Item** p = 0; if (size) p = items; return p; }
    Item** end() { Item** p = 0; if (size) p = items + size; return p; }

    void* unk00;          // 00
    Item** items;         // 08
    uint32_t capacity;    // 10
    uint32_t unk14;       // 14
    uint32_t size;        // 18
    uint32_t unk1c;       // 1c
    void* unk20;          // 20
};

void PointerCollection::CopyTo(PointerCollection* target)
{
    AddToCollectionFunctor add = { target };
    for (Item** it = begin(), **last = end(); it != last; ++it) {
        if (add.FUN_14251d070(*it) != kContinue)
            break;
    }
    target->unk20 = unk20;
}
}   // namespace f4m_14251c370

// @f4 0x14251c6e0
namespace f4m_14251c6e0 {
extern "C" bool FUN_142489830(void* self, void** out);
extern "C" uint32_t FUN_1424b7000(void* a, void* b);
extern "C" bool FUN_14251ccf0(void* a, void* b);

struct Cls_14251c6e0 {
    uint8_t unk00[8];
    void** unk08;
    uint8_t unk10[8];
    uint32_t unk18;
};

struct RefCounted_14251c6e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_14251c6e0(Cls_14251c6e0* self, void* arg)
{
    void* result = nullptr;
    bool b;
    if (FUN_142489830(arg, &result)) {
        uint32_t idx = FUN_1424b7000(result, arg);
        if (idx < self->unk18) {
            void** arr = self->unk08;
            b = FUN_14251ccf0(arr[idx], arg);
        } else {
            b = false;
        }
    } else {
        b = false;
    }
    void* ptr = result;
    if (ptr != nullptr) {
        RefCounted_14251c6e0* rc = reinterpret_cast<RefCounted_14251c6e0*>(ptr);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        if (old - 1 == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    return b;
}
}   // namespace f4m_14251c6e0

// @f4 0x14251c8c0
namespace f4m_14251c8c0 {
// One converted entry: a single pointer-sized value.
struct Entry {
    void* value;
};

// The object the entries are read from. Only the two count readers are used.
struct EntrySource {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void GetEntryCount(uint32_t* outCount);
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void GetSelectedCount(uint32_t* outCount);
};

// The resolver singleton the final value comes from.
struct EntryResolver {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void* Resolve(uint32_t count);
};

// The list the entries are collected into.
struct EntryList {
    BSTArrayBase base;
    BSTArrayHeapAllocator allocator;
    void* field18;
    void* result;
};

extern EntryResolver* DAT_145a05f90;

void FUN_14251f3f0(BSTArrayHeapAllocator* allocator, uint32_t count);
void FUN_14251ec90(EntrySource* source, Entry* entry);

void FUN_14251c8c0(EntryList* list, EntrySource* source)
{
    uint32_t count;
    source->GetEntryCount(&count);
    FUN_14251f3f0(&list->allocator, count);
    for (uint32_t i = 0; i < count; ++i)
        FUN_14251ec90(source, static_cast<Entry*>(list->allocator.data) + i);
    count = 0;
    source->GetSelectedCount(&count);
    if (count != 0)
        list->result = DAT_145a05f90->Resolve(count);
    else
        list->result = 0;
}
}   // namespace f4m_14251c8c0

// @f4 0x14251c970
namespace f4m_14251c970 {
// src: reasoned. The pathing save stream; vtable slot 4 writes a count and slot 11 writes an id.
class PathingSaveStream {
public:
    virtual ~PathingSaveStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void WriteID(uint32_t id);
};

// src: reasoned. One line-of-sight grid cell; vtable slot 2 saves it.
class PathingLOSCell {
public:
    virtual ~PathingLOSCell();
    virtual void Unk01();
    virtual void Save(PathingSaveStream& stream);
};

// src: reasoned layout. The object the grid belongs to (its id first).
struct PathingLOSOwner {
    uint32_t id;  // 00
};

// src: RTTI (.?AVBSPathingLOSGrid@@); fields from this function
class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();

    PathingLOSCell** cells;   // 08 (array storage)
    void* unk10;
    uint32_t cellCount;       // 18
    uint32_t unk1C;
    PathingLOSOwner* owner;   // 20
};

// src: RTTI (slot 2 of BSPathingLOSGrid's vtable) and a reasoned name. Writes the cell count, every cell, and the
// owner's id (0 without one).
void Save(BSPathingLOSGrid* grid, PathingSaveStream& stream)
{
    uint32_t count = grid->cellCount;
    stream.WriteCount(count);
    for (uint32_t i = 0; i < count; ++i) {
        grid->cells[i]->Save(stream);
    }
    stream.WriteID(grid->owner ? grid->owner->id : 0);
}
}   // namespace f4m_14251c970

// @f4 0x14251ca30
namespace f4m_14251ca30 {
void FUN_14251d320(const void* source, void* target);

// Copies the object into the target: the part at +0x10 with FUN_14251d320, the byte at +0x8, the pointer at +0x28 and
// the 32-bit value at +0x30.
void FUN_14251ca30(const char* object, char* target)
{
    FUN_14251d320(object + 0x10, target + 0x10);
    target[8] = object[8];
    *reinterpret_cast<void**>(target + 0x28) = *reinterpret_cast<void* const*>(object + 0x28);
    *reinterpret_cast<uint32_t*>(target + 0x30) = *reinterpret_cast<const uint32_t*>(object + 0x30);
}
}   // namespace f4m_14251ca30

// @f4 0x14251ccf0
namespace f4m_14251ccf0 {
class HeldObject {
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t refCount;
};

struct IdTable {
    uint16_t* ids;
    void* unk08;
    uint32_t count;
};

struct Source;
struct Key {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t id;
};

struct Checker {
    void* unk00;
    uint8_t done;
    int8_t* flags;
    void* unk18;
    uint32_t count;
    Source* source;
    uint32_t index;
};

bool FUN_14250edb0(Source* source, HeldObject** out);
IdTable* FUN_1424b6fb0(HeldObject* held, uint32_t index);

static void ReleaseHeld(HeldObject* held)
{
    if (held) {
        if (_InterlockedDecrement((long*)&held->refCount) == 0)
            held->Destroy(1);
    }
}

static bool Lookup(Checker* self, HeldObject* held, Key* key)
{
    IdTable* table = FUN_1424b6fb0(held, self->index);
    uint32_t n = table->count;
    if (n != self->count)
        return false;
    for (uint32_t i = 0; i < n; ++i) {
        if (table->ids[i] == key->id)
            return self->flags[i] > 0;
    }
    return false;
}

bool FUN_14251ccf0(Checker* self, Key* key)
{
    if (self->done)
        return true;
    HeldObject* held = 0;
    bool result;
    if (!FUN_14250edb0(self->source, &held))
        result = false;
    else
        result = Lookup(self, held, key);
    ReleaseHeld(held);
    return result;
}
}   // namespace f4m_14251ccf0

// @f4 0x14251cee0
namespace f4m_14251cee0 {
class BSNavmeshInfo;

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& value);
    virtual bool ReadDouble(double& value);
    virtual bool ReadInt64(__int64& value);
    virtual void ReadUInt(unsigned int& value);
    virtual bool ReadInt(int& value);
    virtual bool ReadUShort(unsigned short& value);
    virtual bool ReadShort(short& value);
    virtual bool ReadByte(unsigned char& value);
    virtual bool ReadChar(char& value);
    virtual bool ReadBool(bool& value);
    virtual bool DoReadNumericID(unsigned int& value, bool& resolved);
    virtual bool ReadNumericID(unsigned int& value);
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int formID);
    virtual BSNavmeshInfo* GetNavMeshInfo(unsigned int formID);
};

extern "C" BSNavmeshInfoMap* DAT_145a05f90;

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t count);
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

class BSPathingLOSGridCell {
public:
    virtual void Read(BSPathingStreamRead& stream);

private:
    bool allTrianglesSeen;
    BSTArray<char> seenTriangles;
    BSNavmeshInfo* navmesh;
    unsigned int cellID;
};

// src: PC_PDB_2019 0x14251cee0
void BSPathingLOSGridCell::Read(BSPathingStreamRead& stream)
{
    stream.ReadBool(allTrianglesSeen);
    {
        unsigned int count;
        stream.ReadUInt(count);
        seenTriangles.SetSize(count);
        for (unsigned int index = 0; index < count; ++index)
            stream.ReadChar(seenTriangles[index]);
    }

    {
        unsigned int formID = 0;
        stream.ReadNumericID(formID);
        if (formID)
            navmesh = DAT_145a05f90->GetNavMeshInfo(formID);
        else
            navmesh = 0;
    }
    stream.ReadUInt(cellID);
}
}   // namespace f4m_14251cee0

// @f4 0x14251cfb0
namespace f4m_14251cfb0 {
struct Writer_14251cfb0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t value);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48(uint8_t value);
    virtual void unk50(uint8_t value);
    virtual void unk58(uint32_t value);
};

struct Source_14251cfb0
{
    uint64_t unk00;
    uint8_t flag08;              
    uint8_t unk09[0x7];
    uint8_t* data10;             
    uint64_t unk18;
    uint32_t count20;            
    uint32_t unk24;
    uint32_t* ptr28;             
    uint32_t value30;            
};

void FUN_14251cfb0(Source_14251cfb0* source, Writer_14251cfb0* writer)
{
    writer->unk50(source->flag08);

    uint32_t count = source->count20;
    writer->unk20(count);

    for (uint32_t i = 0; i < count; ++i)
        writer->unk48(source->data10[i]);

    uint32_t extra = 0;
    if (source->ptr28 != 0)
        extra = *source->ptr28;
    writer->unk58(extra);

    writer->unk20(source->value30);
}
}   // namespace f4m_14251cfb0
