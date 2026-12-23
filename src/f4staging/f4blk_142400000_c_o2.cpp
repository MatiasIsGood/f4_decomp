// src/f4staging/f4blk_142400000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14240c1f0
namespace f4m_14240c1f0 {
// FUN_14240c1f0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c1f0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_14240c1f0 a_pred);

void FUN_14240c1f0(void* a_first, void* a_last, Less_14240c1f0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c1f0

// @f4 0x14240c200
namespace f4m_14240c200 {
// FUN_14240c200: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c200 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_14240c200 a_pred);

void FUN_14240c200(void* a_first, void* a_last, Less_14240c200 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c200

// @f4 0x14240c210
namespace f4m_14240c210 {
// FUN_14240c210: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c210 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_14240c210 a_pred);

void FUN_14240c210(void* a_first, void* a_last, Less_14240c210 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c210

// @f4 0x14240c220
namespace f4m_14240c220 {
// FUN_14240c220: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c220 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_14240c220 a_pred);

void FUN_14240c220(void* a_first, void* a_last, Less_14240c220 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c220

// @f4 0x14240c230
namespace f4m_14240c230 {
// FUN_14240c230: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c230 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_14240c230 a_pred);

void FUN_14240c230(void* a_first, void* a_last, Less_14240c230 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c230

// @f4 0x14240c240
namespace f4m_14240c240 {
// FUN_14240c240: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c240 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_14240c240 a_pred);

void FUN_14240c240(void* a_first, void* a_last, Less_14240c240 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c240

// @f4 0x14240c250
namespace f4m_14240c250 {
// FUN_14240c250: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c250 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_14240c250 a_pred);

void FUN_14240c250(void* a_first, void* a_last, Less_14240c250 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c250

// @f4 0x14240c260
namespace f4m_14240c260 {
// FUN_14240c260: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c260 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_14240c260 a_pred);

void FUN_14240c260(void* a_first, void* a_last, Less_14240c260 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c260

// @f4 0x14240c270
namespace f4m_14240c270 {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void FUN_1420852c0(void* a, void* descriptor, Result* out, uint64_t key);
extern void FUN_1420c6b30(Result* r);
extern void FUN_1420c6890(Result* r);
extern char DAT_142ed8740;

void FUN_14240c270(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    FUN_1420852c0(a, &DAT_142ed8740, &result, e + ((uint64_t)b << 5));

    *c = result.field_10;

    uint32_t flags = result.flags;
    int kind = flags & 0x1f;
    if (kind > 9) {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
}
}   // namespace f4m_14240c270

// @f4 0x14240c2e0
namespace f4m_14240c2e0 {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void FUN_1420852c0(void* a, void* descriptor, Result* out, uint64_t key);
extern void FUN_1420c6b30(Result* r);
extern void FUN_1420c6890(Result* r);
extern char DAT_142f15c50;

void FUN_14240c2e0(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    FUN_1420852c0(a, &DAT_142f15c50, &result, e + ((uint64_t)b << 5));

    *c = result.field_10;

    uint32_t flags = result.flags;
    int kind = flags & 0x1f;
    if (kind > 9) {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
}
}   // namespace f4m_14240c2e0

// @f4 0x14240c350
namespace f4m_14240c350 {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void FUN_1420852c0(void* a, void* descriptor, Result* out, uint64_t key);
extern void FUN_1420c6b30(Result* r);
extern void FUN_1420c6890(Result* r);
extern char DAT_142f031b0;

void FUN_14240c350(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    FUN_1420852c0(a, &DAT_142f031b0, &result, e + ((uint64_t)b << 5));

    *c = result.field_10;

    uint32_t flags = result.flags;
    int kind = flags & 0x1f;
    if (kind > 9) {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
}
}   // namespace f4m_14240c350

// @f4 0x14240c3c0
namespace f4m_14240c3c0 {
struct StringData
{
    size_t sizeAndFlags;
    int32_t references;
    char text[1];

    size_t Size() const
    {
        return sizeAndFlags & (static_cast<size_t>(-1) >> 1);
    }
};

struct StringKey
{
    uintptr_t dataAndFlags;

    const StringData* Data() const
    {
        return reinterpret_cast<const StringData*>(dataAndFlags & ~uintptr_t(3));
    }
};

struct HashTableData
{
    size_t entryCount;
    size_t indexMask;
};

struct StringHashTable
{
    HashTableData* table;

    ptrdiff_t FUN_14240c3c0(const StringKey& key) const;
};

size_t FUN_142124630(const char* text, size_t length, size_t seed);
ptrdiff_t FUN_14240c430(const StringHashTable* table, const StringKey& key, size_t bucket);

ptrdiff_t StringHashTable::FUN_14240c3c0(const StringKey& key) const
{
    if (!table)
        return -1;

    const StringData* data = key.Data();
    const size_t hash = FUN_142124630(data->text, data->Size(), 5381);
    return FUN_14240c430(this, key, table->indexMask & hash);
}
}   // namespace f4m_14240c3c0

// @f4 0x14240c430
namespace f4m_14240c430 {
namespace Scaleform
{

// A string holds a tagged pointer to its data block; characters start 0xc bytes in.
class String
{
public:
    const char* GetBuffer() const
    {
        return reinterpret_cast<const char*>((m_data & ~uintptr_t(3)) + 0xc);
    }

    bool operator==(const String& other) const { return strcmp(GetBuffer(), other.GetBuffer()) == 0; }

private:
    uintptr_t m_data;
};

class StringLH : public String
{
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash>
struct StringLH_HashNode
{
    struct NodeHashF
    {
        size_t operator()(const StringLH_HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    StringLH First;
    Node Second;
};

struct NoCaseHashFunctor
{
    size_t operator()(const String& key) const { return 0; }
};

template <class T, int N>
struct AllocatorLH
{
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef StringLH_HashNode<void*, NoCaseHashFunctor> ImageDescNode;
typedef HashsetCachedNodeEntry<ImageDescNode, ImageDescNode::NodeHashF> ImageDescEntry;
typedef HashSetBase<ImageDescNode, ImageDescNode::NodeHashF, ImageDescNode::NodeAltHashF,
                    AllocatorLH<void*, 2>, ImageDescEntry> ImageDescHashSet;

// src: PC_PDB_2019 0x14240c430
template <>
template <>
intptr_t ImageDescHashSet::findIndexCore<String>(const String& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const ImageDescEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != ImageDescEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == ImageDescEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return ImageDescEntry::EndOfChain;
}
} // namespace Scaleform
}   // namespace f4m_14240c430

// @f4 0x14240c550
namespace f4m_14240c550 {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant_14240c550;
void FUN_1420c6b30(Variant_14240c550* v) throw();
void FUN_1420c6890(Variant_14240c550* v) throw();

struct Variant_14240c550
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant_14240c550() : type(0), data(0) {}
    ~Variant_14240c550()
    {
        const unsigned int flags = type;
        if ((int)(flags & 0x1F) > 9)
        {
            if ((char)(flags >> 9) & 1)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }
};

extern const char DAT_142ed8740[];
void FUN_1420852c0(void* source, const char* name, Variant_14240c550* out) throw();

void* FUN_14240c550(void* self, void* source, unsigned __int64* out)
{
    Variant_14240c550 value;
    FUN_1420852c0(source, DAT_142ed8740, &value);
    *out = value.aux;
    return self;
}
}   // namespace f4m_14240c550

// @f4 0x14240c5d0
namespace f4m_14240c5d0 {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant_14240c5d0;
void FUN_1420c6b30(Variant_14240c5d0* v) throw();
void FUN_1420c6890(Variant_14240c5d0* v) throw();

struct Variant_14240c5d0
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant_14240c5d0() : type(0), data(0) {}
    ~Variant_14240c5d0()
    {
        const unsigned int flags = type;
        if ((int)(flags & 0x1F) > 9)
        {
            if ((char)(flags >> 9) & 1)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }
};

extern const char DAT_142f15c50[];
void FUN_1420852c0(void* source, const char* name, Variant_14240c5d0* out) throw();

void* FUN_14240c5d0(void* self, void* source, unsigned __int64* out)
{
    Variant_14240c5d0 value;
    FUN_1420852c0(source, DAT_142f15c50, &value);
    *out = value.aux;
    return self;
}
}   // namespace f4m_14240c5d0

// @f4 0x14240c650
namespace f4m_14240c650 {
extern const unsigned char DAT_142f031b0[];

struct WeakProxy;
struct TextField;
struct As3Value;
struct CoerceTextField;

extern "C" void FUN_1420852c0(void* vm, const unsigned char* typeInfo, As3Value* result, const As3Value* from);
extern "C" void FUN_1420c6890(As3Value* value);
extern "C" void FUN_1420c6b30(As3Value* value);

struct As3Value
{
    int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        struct
        {
            void* VStr;
            void* VObj;
        } VS;
        double VNumber;
    } value;
};

// Scaleform::GFx::AS3::Impl::Coerce<Value, TextField*>::Coerce  // src: PDB 1.10.155
CoerceTextField* FUN_14240c650(CoerceTextField* self, void* vm, TextField** to, const As3Value* from)
{
    As3Value r;
    r.Flags = 0;
    r.pWeakProxy = nullptr;
    FUN_1420852c0(vm, DAT_142f031b0, &r, from);
    *to = (TextField*)r.value.VS.VStr;
    int flags = r.Flags;
    if ((flags & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)flags >> 9)) & 1)
            FUN_1420c6b30(&r);
        else
            FUN_1420c6890(&r);
    }
    return self;
}
}   // namespace f4m_14240c650

// @f4 0x14240c6d0
namespace f4m_14240c6d0 {
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<SPtr<Instances::fl_gfx::IMECandidateListStyle>, Value>:
// moves the object held by a smart pointer into an AS3 Value and drops the caller's reference.
// src: PDB 1.10.155

extern "C" void FUN_142081560(void* to, void* pObject); // Scaleform::GFx::AS3::Value::AssignUnsafe
extern "C" void FUN_1420c6790(struct AS3RefCountBaseGC* object); // Scaleform::GFx::AS3::RefCountBaseGC<328>::ReleaseInternal

// Scaleform::GFx::AS3::RefCountBaseGC<328>  // src: PDB 1.10.155
struct AS3RefCountBaseGC
{
    void* vftable;
    unsigned char pad08[0x18];
    unsigned int refCount;
};

// SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle>  // src: PDB 1.10.155
struct IMECandidateListStyleSPtr
{
    AS3RefCountBaseGC* pObject;
};

void* FUN_14240c6d0(void* self, void* to, IMECandidateListStyleSPtr& from)
{
    FUN_142081560(to, from.pObject);

    AS3RefCountBaseGC* object = from.pObject;
    if (object != nullptr)
    {
        if ((reinterpret_cast<uintptr_t>(object) & 1) != 0)
        {
            from.pObject = reinterpret_cast<AS3RefCountBaseGC*>(reinterpret_cast<uintptr_t>(object) - 1);
            return self;
        }

        unsigned int refCount = object->refCount;
        if ((refCount & 0x3FFFFF) != 0)
        {
            object->refCount = refCount - 1;
            FUN_1420c6790(object);
        }
    }
    return self;
}
}   // namespace f4m_14240c6d0

// @f4 0x14240c880
namespace f4m_14240c880 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    enum KindType { kUndefined = 0, kNamespace = 9 };
    KindType GetKind() const { return (KindType)(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;

public:
    uint32_t Flags;
    void* Bonus;
    struct V { void* p0; void* p1; } value;
};

namespace Instances { namespace fl_text { class TextField; } }

template <class T0, class T1> struct DefArgs2
{
    DefArgs2(T0 a0, T1 a1);
    T0 _0;
    Value _1;
};

// src: PC_PDB_2019 0x14240c880
template <class T0, class T1> DefArgs2<T0, T1>::DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1)
{
}

template DefArgs2<Instances::fl_text::TextField*, const Value&>::DefArgs2(Instances::fl_text::TextField*, const Value&);

}}}
}   // namespace f4m_14240c880

// @f4 0x14240cb30
namespace f4m_14240cb30 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char DAT_142f15c50;
void FUN_1420852c0(uint64_t first, void* table, Result* result, uint64_t extra);
void FUN_1420c6890(Result* result);
void FUN_1420c6b30(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* FUN_14240cb30(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        FUN_1420852c0(first, &DAT_142f15c50, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                FUN_1420c6b30(&result);
            } else {
                FUN_1420c6890(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_14240cb30

// @f4 0x14240cbc0
namespace f4m_14240cbc0 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char DAT_142f031b0;
void FUN_1420852c0(uint64_t first, void* table, Result* result, uint64_t extra);
void FUN_1420c6890(Result* result);
void FUN_1420c6b30(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* FUN_14240cbc0(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        FUN_1420852c0(first, &DAT_142f031b0, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                FUN_1420c6b30(&result);
            } else {
                FUN_1420c6890(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_14240cbc0

// @f4 0x14240cc50
namespace f4m_14240cc50 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142088350(unsigned long& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.FUN_142088350(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(0) {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV1<unsigned long, unsigned long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14240cc50

// @f4 0x14240cca0
namespace f4m_14240cca0 {
// Record written by the lookup call: a flags word and a value pointer.
struct LookupRecord {
    uint32_t flags;
    uint8_t gap_04[4];
    uint64_t field_08;
    void* value;
};

// Stand-in for the object being initialised: three pointer-sized fields and a flags word.
struct Holder {
    void* field_00;
    void* field_08;
    uint32_t field_10;
    uint8_t gap_14[4];
    void* field_18;
};

extern char DAT_142ed8680;
void FUN_1420852c0(void* key, void* table, LookupRecord* record, void* context);
void FUN_1420c6890(LookupRecord* record);
void FUN_1420c6b30(LookupRecord* record);

// Stores the two pointers, loads the source value, and when enabled runs the lookup and its follow-up.
Holder* FUN_14240cca0(Holder* object, void* key, void* other, int enabled, void* context, void** source) {
    object->field_00 = key;
    object->field_08 = other;
    object->field_10 = 0;
    object->field_18 = *source;
    if (enabled != 0) {
        LookupRecord record;
        record.flags = 0;
        record.field_08 = 0;
        FUN_1420852c0(key, &DAT_142ed8680, &record, context);
        object->field_18 = record.value;
        if (static_cast<int32_t>(record.flags & 0x1f) > 9) {
            if ((static_cast<uint8_t>(record.flags >> 9) & 1) != 0) {
                FUN_1420c6b30(&record);
                return object;
            }
            FUN_1420c6890(&record);
        }
    }
    return object;
}
}   // namespace f4m_14240cca0

// @f4 0x14240cd30
namespace f4m_14240cd30 {
// Record written by the lookup call: a flags word and a value pointer.
struct LookupRecord {
    uint32_t flags;
    uint8_t gap_04[4];
    uint64_t field_08;
    void* value;
};

// Stand-in for the object being initialised: three pointer-sized fields and a flags word.
struct Holder {
    void* field_00;
    void* field_08;
    uint32_t field_10;
    uint8_t gap_14[4];
    void* field_18;
};

extern char DAT_142ed5d90;
void FUN_1420852c0(void* key, void* table, LookupRecord* record, void* context);
void FUN_1420c6890(LookupRecord* record);
void FUN_1420c6b30(LookupRecord* record);

// Stores the two pointers, loads the source value, and when enabled runs the lookup and its follow-up.
Holder* FUN_14240cd30(Holder* object, void* key, void* other, int enabled, void* context, void** source) {
    object->field_00 = key;
    object->field_08 = other;
    object->field_10 = 0;
    object->field_18 = *source;
    if (enabled != 0) {
        LookupRecord record;
        record.flags = 0;
        record.field_08 = 0;
        FUN_1420852c0(key, &DAT_142ed5d90, &record, context);
        object->field_18 = record.value;
        if (static_cast<int32_t>(record.flags & 0x1f) > 9) {
            if ((static_cast<uint8_t>(record.flags >> 9) & 1) != 0) {
                FUN_1420c6b30(&record);
                return object;
            }
            FUN_1420c6890(&record);
        }
    }
    return object;
}
}   // namespace f4m_14240cd30

// @f4 0x14240cdc0
namespace f4m_14240cdc0 {
// Record written by the lookup call: a flags word and a value pointer.
struct LookupRecord {
    uint32_t flags;
    uint8_t gap_04[4];
    uint64_t field_08;
    void* value;
};

// Stand-in for the object being initialised: three pointer-sized fields and a flags word.
struct Holder {
    void* field_00;
    void* field_08;
    uint32_t field_10;
    uint8_t gap_14[4];
    void* field_18;
};

extern char DAT_142f031b0;
void FUN_1420852c0(void* key, void* table, LookupRecord* record, void* context);
void FUN_1420c6890(LookupRecord* record);
void FUN_1420c6b30(LookupRecord* record);

// Stores the two pointers, loads the source value, and when enabled runs the lookup and its follow-up.
Holder* FUN_14240cdc0(Holder* object, void* key, void* other, int enabled, void* context, void** source) {
    object->field_00 = key;
    object->field_08 = other;
    object->field_10 = 0;
    object->field_18 = *source;
    if (enabled != 0) {
        LookupRecord record;
        record.flags = 0;
        record.field_08 = 0;
        FUN_1420852c0(key, &DAT_142f031b0, &record, context);
        object->field_18 = record.value;
        if (static_cast<int32_t>(record.flags & 0x1f) > 9) {
            if ((static_cast<uint8_t>(record.flags >> 9) & 1) != 0) {
                FUN_1420c6b30(&record);
                return object;
            }
            FUN_1420c6890(&record);
        }
    }
    return object;
}
}   // namespace f4m_14240cdc0

// @f4 0x14240cf00
namespace f4m_14240cf00 {
struct Obj_14240cf00 {
    void* first;        // 0x00
    void* second;       // 0x08
    void* third;        // 0x10
    int64_t value;      // 0x18
};

extern void FUN_1420872e0(void* ctx, uint32_t* count, int64_t* value);

Obj_14240cf00* FUN_14240cf00(Obj_14240cf00* self, void* first, void* second, uint32_t count, void* ctx, const int64_t* value) {
    self->second = second;
    self->first = first;
    self->third = 0;
    self->value = *value;
    if (count != 0) {
        uint32_t result;    // out-param, unused here
        FUN_1420872e0(ctx, &result, &self->value);
    }
    return self;
}
}   // namespace f4m_14240cf00

// @f4 0x14240cf50
namespace f4m_14240cf50 {
extern "C" uint8_t FUN_142086f10(void* self);

struct Cls_14240cf50 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18;
};

extern "C" Cls_14240cf50* FUN_14240cf50(Cls_14240cf50* self, void* a, void* b, uint32_t flag, void* p50, uint8_t* p58)
{
    self->unk00 = a;
    self->unk08 = b;
    self->unk10 = nullptr;
    self->unk18 = *p58;
    if (flag != 0) {
        self->unk18 = FUN_142086f10(p50);
    }
    return self;
}
}   // namespace f4m_14240cf50

// @f4 0x14240cf90
namespace f4m_14240cf90 {
// src: reasoned name (attach/replace the referenced object of a data holder).

struct RefObject
{
    void* m_pVtable;       // 0x00
    void* m_pData;         // 0x08
    uint64_t m_uPad10;     // 0x10
    long m_lRefCount;      // 0x18
};

struct Entry
{
    uint32_t m_uType;   // 0x00
    uint32_t m_uPad04;  // 0x04
    uint64_t m_uPad08;  // 0x08
    void* m_pExtra;     // 0x10
};

struct Holder
{
    void* m_pA;          // 0x00
    void* m_pB;          // 0x08
    void* m_pC;          // 0x10
    RefObject* m_pObj;   // 0x18
};

extern "C" void FUN_1421aca00(RefObject* obj);
extern "C" void FUN_142087920(Entry* entry, bool* result, RefObject** slot);

Holder* FUN_14240cf90(Holder* self, void* a, void* b, int32_t flag, Entry* entry,
                      RefObject** objPtr)
{
    self->m_pA = a;
    self->m_pB = b;
    self->m_pC = 0;

    RefObject*& slot = self->m_pObj;
    RefObject* obj = *objPtr;
    slot = obj;
    obj->m_lRefCount++;

    if (flag)
    {
        uint32_t type = entry->m_uType & 0x1f;
        if (((type - 0xc) <= 3 || type == 0xa) && entry->m_pExtra == 0)
        {
            RefObject* next = (RefObject*)((char*)slot->m_pData + 0x68);
            next->m_lRefCount++;

            RefObject* cur = slot;
            if (--cur->m_lRefCount == 0)
                FUN_1421aca00(cur);
            slot = next;
        }
        else
        {
            bool result;
            FUN_142087920(entry, &result, &self->m_pObj);
        }
    }
    return self;
}
}   // namespace f4m_14240cf90
