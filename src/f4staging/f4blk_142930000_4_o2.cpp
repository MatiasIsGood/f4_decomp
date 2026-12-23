// src/f4staging/f4blk_142930000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <vector>
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdlib.h>

// @f4 0x142934130
namespace f4m_142934130 {
// FUN_142934130: appends a byte to a vector of chars, growing it by one when full. Handles a value
// that lives inside the vector itself by re-reading it from its index after growing.

struct CharVector
{
    void FUN_142934130(const char& a_value);
    void FUN_14066afa0(size_t a_count);

    char* first;
    char* last;
    char* end;
};

void CharVector::FUN_142934130(const char& a_value)
{
    if (&a_value < last && first <= &a_value) {
        size_t index = &a_value - first;
        if (last == end) {
            FUN_14066afa0(1);
        }
        if (last) {
            *last = first[index];
        }
        ++last;
    } else {
        if (last == end) {
            FUN_14066afa0(1);
        }
        if (last) {
            *last = a_value;
        }
        ++last;
    }
}
}   // namespace f4m_142934130

// @f4 0x1429341c0
namespace f4m_1429341c0 {
// src: PC_PDB_2019 0x1429341c0
// Resizes a byte vector, shrinking or zero-filling new elements as needed.

struct ByteVector;
extern void FUN_142933380(ByteVector* vec, size_t count);

struct ByteVector
{
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;

    struct Iter
    {
        uint8_t* ptr;
        Iter(uint8_t* p) : ptr(p) {}
        Iter operator+(size_t n) const { return Iter(ptr + n); }
        bool operator==(const Iter& other) const { return ptr == other.ptr; }
        bool operator!=(const Iter& other) const { return ptr != other.ptr; }
    };

    Iter Begin() { return Iter(first); }
    Iter End() { return Iter(last); }

    size_t Size() const
    {
        return static_cast<size_t>(last - first);
    }

    size_t Capacity() const
    {
        return static_cast<size_t>(end - first);
    }

    size_t GrowTo(size_t count) const
    {
        size_t cap = Capacity();
        cap = (static_cast<size_t>(-1) - (cap >> 1) < cap) ? 0 : (cap + (cap >> 1));
        if (cap < count)
            cap = count;
        return cap;
    }

    void ReserveExtra(size_t count)
    {
        if (static_cast<size_t>(end - last) < count)
        {
            if (static_cast<size_t>(-1) - Size() < count)
                std::_Xlength_error("vector<T> too long");
            FUN_142933380(this, GrowTo(Size() + count));
        }
    }

    void FUN_1429341c0(size_t newSize);
};

void ByteVector::FUN_1429341c0(size_t newSize)
{
    if (newSize < Size())
    {
        Iter pos = Begin() + newSize;
        Iter finish = End();
        if (pos == Begin() && finish == End())
        {
            last = first;
        }
        else if (pos != finish)
        {
            last = std::move(finish.ptr, last, pos.ptr);
        }
    }
    else if (Size() < newSize)
    {
        ReserveExtra(newSize - Size());
        memset(last, 0, newSize - Size());
        last += newSize - Size();
    }
}
}   // namespace f4m_1429341c0

// @f4 0x1429342c0
namespace f4m_1429342c0 {
struct ShortVec : std::vector<short, std::allocator<short> >
{
    void FUN_1429342c0(size_t _Newsize);
};

void ShortVec::FUN_1429342c0(size_t _Newsize)
{
    if (_Newsize < size())
        erase(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        _Reserve(_Newsize - size());
        std::_Uninitialized_default_fill_n(this->_Mylast, _Newsize - size(), _Alval);
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_1429342c0

// @f4 0x142934400
namespace f4m_142934400 {
template <class T>
struct FR2MatrixVTC
{
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;

    FR2MatrixVTC();
    ~FR2MatrixVTC();
};

struct FanFgResidualS
{
    float resOffset;
    float resScale;
    FR2MatrixVTC<float> resMode[4];
};

struct ResidualVec : std::vector<FanFgResidualS, std::allocator<FanFgResidualS> >
{
    void FUN_142934400(size_t _Newsize);
};

void ResidualVec::FUN_142934400(size_t _Newsize)
{
    if (_Newsize < size())
        erase(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        _Reserve(_Newsize - size());
        size_t _Count = _Newsize - size();
        FanFgResidualS* _First = this->_Mylast;
        for (; 0 < _Count; --_Count, ++_First)
            _Alval.construct(_First);
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_142934400

// @f4 0x1429347a0
namespace f4m_1429347a0 {
struct Entry_1429347a0 {
    char data[0x38];
};
struct Array_1429347a0 {
    Entry_1429347a0* data;  // 00
    char pad08[8];
    uint32_t count;         // 10
};

// Entry index (relative to null when the array is empty).
Entry_1429347a0* FUN_1429347a0(Array_1429347a0* array, void* unused, uint32_t index)
{
    Entry_1429347a0* data = array->count ? array->data : 0;
    return &data[index];
}
}   // namespace f4m_1429347a0

// @f4 0x1429347d0
namespace f4m_1429347d0 {
struct Entry_1429347d0 {
    char pad00[0x10];
    void* value;   // 10
    char pad18[8];
    int32_t used;  // 20
    char pad24[0x14];
};
struct Object_1429347d0 {
    Entry_1429347d0* entries;  // 00
    char pad08[8];
    uint32_t count;            // 10
};

// The value of entry index, or null when the entry is unused.
void* FUN_1429347d0(Object_1429347d0* object, void* unused, uint32_t index)
{
    Entry_1429347d0* entries = object->count ? object->entries : 0;
    Entry_1429347d0* entry = entries + index;
    if (entry && entry->used) {
        return entry->value;
    }
    return 0;
}
}   // namespace f4m_1429347d0

// @f4 0x142934800
namespace f4m_142934800 {
struct Entry_142934800 {
    char pad00[0x10];
    uint16_t* data;   // 10
    char pad18[8];
    int32_t used;     // 20
    char pad24[8];
    uint32_t index;   // 2C
    char pad30[8];
};
struct Object_142934800 {
    Entry_142934800* entries;  // 00
    char pad08[8];
    uint32_t count;            // 10
};

// The 3-element group index of entry index's data, or null when the entry is unused or empty.
uint16_t* FUN_142934800(Object_142934800* object, void* unused, uint32_t index)
{
    Entry_142934800* entries = object->count ? object->entries : 0;
    Entry_142934800* entry = entries + index;
    if (entry && entry->used && entry->data) {
        return entry->data + entry->index * 3;
    }
    return 0;
}
}   // namespace f4m_142934800

// @f4 0x142934840
namespace f4m_142934840 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct CompactingStore
{
    struct Accessor
    {
        uint8_t unknown000[0x10];
        Accessor();
        ~Accessor();
    };
};

struct VertexRecord
{
    uint8_t unknown000[0x2c];
    uint32_t vertexCount;
    uint8_t unknown030[0x8];
};

struct FffTriFileDataS
{
    const VertexRecord* base;
    uint8_t unknown008[0x8];
    uint32_t count;
};

unsigned int FUN_142934840(const FffTriFileDataS* object, unsigned int index)
{
    CompactingStore::Accessor accessor;
    unsigned int result = 0;
    const VertexRecord* records = object->count != 0 ? object->base : 0;
    uint64_t vertexIndex = index;
    const VertexRecord* record = records + vertexIndex;
    if (record != 0)
        result = record->vertexCount;
    return result;
}
}   // namespace f4m_142934840

// @f4 0x1429348a0
namespace f4m_1429348a0 {
extern "C" void FUN_141b16c20(void* self);
extern "C" void FUN_141b16ce0(void* self);

struct Accessor {
    Accessor() { FUN_141b16c20(this); }
    ~Accessor() { FUN_141b16ce0(this); }
    uint8_t pad[0x10];
};
struct Item { uint8_t pad[0x34]; uint32_t runCount; };
struct CSArray { Item* data; uint8_t pad[8]; uint32_t count; };
struct Store { CSArray diffMorphList; uint8_t rest[0x30]; };

// src: PC_PDB_2019 0x1429348a0
uint32_t FUN_1429348a0(Store* self, uint32_t index)
{
    Accessor acc;
    uint32_t result = 0;
    Item* data = self->diffMorphList.count ? self->diffMorphList.data : 0;
    Item* p = (Item*)((uint8_t*)data + (uint64_t)index * 0x38);
    if (p)
        result = p->runCount;
    return result;
}
}   // namespace f4m_1429348a0

// @f4 0x142934900
namespace f4m_142934900 {
// src: reasoned (a scoped lock on the shared table)
struct TableLock_142934900
{
    uint8_t data[0x10];
};

void FUN_141b16c20(TableLock_142934900* lock) throw(); // locks
void FUN_141b16ce0(TableLock_142934900* lock) throw(); // unlocks

// src: reasoned (a 56-byte entry with a value at 0x30)
struct Entry_142934900
{
    uint8_t  unk00[0x30];
    uint32_t value; // 0x30
    uint32_t unk34;
};

// src: reasoned
struct Table_142934900
{
    uint32_t FUN_142934900(uint32_t index);

    Entry_142934900* data; // 0x00
    uint64_t         unk08;
    uint32_t         size; // 0x10
};

// The value of the entry at the index, read under the lock (0 when there is no entry).
uint32_t Table_142934900::FUN_142934900(uint32_t index)
{
    TableLock_142934900 lock;
    FUN_141b16c20(&lock);
    uint32_t value = 0;
    Entry_142934900* entry = (size ? data : NULL) + index;
    if (entry)
        value = entry->value;
    FUN_141b16ce0(&lock);
    return value;
}
}   // namespace f4m_142934900

// @f4 0x142934960
namespace f4m_142934960 {
struct ScaledEntry_142934960
{
    uint8_t unk00[0x28];
    float value;
    uint8_t unk2c[0x0c];
};

struct ScaledHolder_142934960
{
    ScaledEntry_142934960* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct ScaleGuard_142934960
{
    uint8_t unk00[16];
};

void FUN_141b16c20(ScaleGuard_142934960* guard);
void FUN_141b16ce0(ScaleGuard_142934960* guard);

float FUN_142934960(ScaledHolder_142934960* holder, uint32_t index)
{
    ScaleGuard_142934960 guard;
    FUN_141b16c20(&guard);

    ScaledEntry_142934960* base = holder->count != 0 ? holder->data : 0;
    ScaledEntry_142934960* entry = base + index;

    float result;
    if (entry != 0)
        result = entry->value;
    else
        result = 0.0f;

    FUN_141b16ce0(&guard);
    return result;
}
}   // namespace f4m_142934960

// @f4 0x1429349d0
namespace f4m_1429349d0 {
class BSFixedString;

void FUN_141b41d40(BSFixedString* str, const char* text);
void FUN_142936bcc(void* arg);

extern const char DAT_142c4bb83[];
extern uint8_t DAT_142b57d10;
extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

class BSFixedString
{
public:
    BSFixedString(const char* apText);
    ~BSFixedString();

    void* pData;
};

inline BSFixedString const& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

namespace CompactingStore
{
    struct Accessor
    {
        void* pStoreBlock;
        void* pAddress;
        Accessor();
        ~Accessor();
    };
}

struct FffTriDiffMorphS
{
    BSFixedString name;
    uint8_t pad08[0x30];
};

struct CSArrayFffTriDiffMorphS
{
    FffTriDiffMorphS* data;
    uint8_t pad08[8];
    uint32_t count;
};

class FffTriFileDataS
{
public:
    BSFixedString const& GetDMName(unsigned int auiIndex) const;

    CSArrayFffTriDiffMorphS diffMorphList;
};

// src: PC_PDB_2019 0x1429349d0
BSFixedString const& FffTriFileDataS::GetDMName(unsigned int auiIndex) const
{
    CompactingStore::Accessor mAccess;

    FffTriDiffMorphS* diffMorph = diffMorphList.count ? diffMorphList.data : nullptr;
    BSFixedString* result = &diffMorph[auiIndex].name;

    if (!result) {
        result = const_cast<BSFixedString*>(&BSShaderDataEmptyPath());
    }

    return *result;
}
}   // namespace f4m_1429349d0

// @f4 0x142934a70
namespace f4m_142934a70 {
struct Entry_142934a70 {
    char data[0x30];
};
struct Array_142934a70 {
    char pad00[0x18];
    Entry_142934a70* data;  // 18
    char pad20[8];
    uint32_t count;         // 28
};

// Entry index (relative to null when the array is empty).
Entry_142934a70* FUN_142934a70(Array_142934a70* array, void* unused, uint32_t index)
{
    Entry_142934a70* data = array->count ? array->data : 0;
    return &data[index];
}
}   // namespace f4m_142934a70

// @f4 0x142934aa0
namespace f4m_142934aa0 {
struct Entry_142934aa0 {
    char pad00[0x18];
    void* value;   // 18
    char pad20[8];
    int32_t used;  // 28
    char pad2c[4];
};
struct Object_142934aa0 {
    char pad00[0x18];
    Entry_142934aa0* entries;  // 18
    char pad20[8];
    uint32_t count;            // 28
};

// The value of entry index, or null when the entry is unused.
void* FUN_142934aa0(Object_142934aa0* object, void* unused, uint32_t index)
{
    Entry_142934aa0* entries = object->count ? object->entries : 0;
    Entry_142934aa0* entry = entries + index;
    if (entry && entry->used) {
        return entry->value;
    }
    return 0;
}
}   // namespace f4m_142934aa0

// @f4 0x142934ae0
namespace f4m_142934ae0 {
// src: reasoned name unknown; kept as the placeholder.
// Reads one 32-bit field of an indexed entry while holding a scoped lock.

struct Lock142934ae0
{
    void* unk00;
    void* unk08;
};

void FUN_141b16c20(Lock142934ae0* lock);
void FUN_141b16ce0(Lock142934ae0* lock);

struct ScopedLock142934ae0
{
    Lock142934ae0 lock;

    ScopedLock142934ae0() { FUN_141b16c20(&lock); }
    ~ScopedLock142934ae0() { FUN_141b16ce0(&lock); }
};

struct Entry142934ae0
{
    uint8_t unk00[0x28];
    uint32_t value;
    uint32_t unk2c;
};

struct Owner142934ae0
{
    uint8_t unk00[0x18];
    Entry142934ae0* entries;
    void* unk20;
    uint32_t count;

    uint32_t FUN_142934ae0(uint32_t index);
};

uint32_t Owner142934ae0::FUN_142934ae0(uint32_t index)
{
    ScopedLock142934ae0 guard;
    uint32_t value = 0;
    Entry142934ae0* entry = &(count ? entries : 0)[index];
    if (entry)
        value = entry->value;
    return value;
}
}   // namespace f4m_142934ae0

// @f4 0x142934b40
namespace f4m_142934b40 {
// CompactingStore::Accessor ctor/dtor are out of line in the original unit.
extern "C" void FUN_141b16c20(void* accessor);
extern "C" void FUN_141b16ce0(void* accessor);

// Array of stat morph records.  src: PDB 1.10.155 (FffTriFileDataS::statMorphList)
struct MorphArray : BSTArrayHeapAllocator, BSTArrayBase {
};

//  src: PDB 1.10.155 (FffTriFileDataS)
struct FffTriFileDataS {
    MorphArray diffMorphList;
    MorphArray statMorphList;
    MorphArray additionalVertA;
};

//  src: PDB 1.10.155 (FffTriFileDataS::GetSMFirstVertex)
extern "C" __int64 FUN_142934b40(FffTriFileDataS* self, unsigned int index)
{
    void* access[2];
    FUN_141b16c20(access);

    unsigned int result = 0;
    char* pBuffer;
    if (self->statMorphList.size != 0)
        pBuffer = static_cast<char*>(self->statMorphList.data);
    else
        pBuffer = nullptr;

    char* entry = pBuffer + 48 * (unsigned __int64)index;
    if (entry != nullptr)
        result = *reinterpret_cast<unsigned int*>(entry + 0x10);

    FUN_141b16ce0(access);
    return result;
}
}   // namespace f4m_142934b40

// @f4 0x142934ba0
namespace f4m_142934ba0 {
// src: PC_PDB_2019 0x142934ba0
namespace CompactingStore
{
    class Accessor
    {
    public:
        Accessor();
        ~Accessor();

    private:
        // src: reasoned from the lifetime and size of the store access record
        void* store;
        Accessor* previous;
        Accessor* next;
    };
}

template <class T>
struct CSArray
{
    T* pData;
    void* allocation;
    unsigned int uiCount;
};

struct FffTriDiffMorphS;
template <class T> struct FR2Vect3TC;

// src: reasoned from the name at the start of each static morph and its record size
struct FffTriStatMorphS
{
    BSFixedString name;
    CSArray<FR2Vect3TC<float> > vertices;
    void* vertexData;
    unsigned int vertexCount;
};

struct FffTriFileDataS
{
    CSArray<FffTriDiffMorphS> diffMorphList;
    CSArray<FffTriStatMorphS> statMorphList;
    CSArray<FR2Vect3TC<float> > AdditionalVertA;

    const BSFixedString& GetSMName(unsigned int auiIndex) const;
};

static_assert(sizeof(FffTriFileDataS) == 72, "three store arrays");
static_assert(offsetof(FffTriFileDataS, statMorphList) == 24, "static morph array");
static_assert(sizeof(FffTriStatMorphS) == 48, "morph record stride");
static_assert(offsetof(FffTriStatMorphS, name) == 0, "name at start of record");
static_assert(sizeof(CompactingStore::Accessor) == 24, "access scope");

// src: PC_PDB_2019 0x1458d4170
extern BSFixedString DAT_1458d4170;
extern "C" void DAT_142b57d10();
extern BSFixedString* FUN_141b41d40(BSFixedString*, const char*);

// Construct the empty path in its own storage and register its shutdown routine.
// A failed construction must leave initialization available for the next request.
struct EmptyPathRegistration
{
    EmptyPathRegistration()
    {
        FUN_141b41d40(&DAT_1458d4170, "");
        atexit(DAT_142b57d10);
    }
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static EmptyPathRegistration registration;
    return DAT_1458d4170;
}

// src: PC_PDB_2019 0x142934ba0
const BSFixedString& FffTriFileDataS::GetSMName(unsigned int auiIndex) const
{
    CompactingStore::Accessor mAccess;
    const FffTriStatMorphS* base = statMorphList.uiCount ? statMorphList.pData : 0;
    // The caller supplies a valid index or asks for slot zero of an empty list.
    const FffTriStatMorphS* entry = base + auiIndex;
    return entry ? entry->name : BSShaderDataEmptyPath();
}
}   // namespace f4m_142934ba0
