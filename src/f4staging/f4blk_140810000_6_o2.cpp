// src/f4staging/f4blk_140810000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <emmintrin.h>

// @f4 0x1408160a0
namespace f4m_1408160a0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140815c50(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14081aac0(Object* object);

// Retries an operation until it succeeds.
void FUN_1408160a0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140815c50(object, object->field_20, value, id, arg, extra))
        FUN_14081aac0(object);
}
}   // namespace f4m_1408160a0

// @f4 0x140816130
namespace f4m_140816130 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14081abd0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140815dc0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140816130(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140815dc0(table, table->entries, keyHash, key, value, extra)) {
        FUN_14081abd0(table);
    }
}
}   // namespace f4m_140816130

// @f4 0x1408161c0
namespace f4m_1408161c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14081ace0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140815f30(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1408161c0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140815f30(table, table->entries, keyHash, key, value, extra)) {
        FUN_14081ace0(table);
    }
}
}   // namespace f4m_1408161c0

// @f4 0x140816250
namespace f4m_140816250 {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount) throw();
void** FUN_1416269a0(void* entry) throw();
void FUN_140818150(void* target, void* entry) throw();

extern void* DAT_145b02e50;

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedThreadContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// A one-slot small array of entry pointers (inline storage while the top capacity bit is set).
struct EntrySmallArray140816250 {
    uint32_t capacity;
    union {
        void** heapData;
        void* localData[1];
    };
    BSTArrayBase count;

    void** GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct EntryQueue140816250 {
    char pad00[0x40];
    EntrySmallArray140816250 entries;
    char pad58[0xc8 - 0x58];
    BSSpinLock lock;
    char padD0[0x8];
    uint32_t currentIndex;
};

// src: reasoned name (passes the current queue entry to the target when it is of the expected type)
void ProcessCurrentEntry_140816250(EntryQueue140816250* queue, void** target)
{
    ScopedThreadContext context(0x73);
    BSAutoLock guard(&queue->lock);
    uint32_t index = queue->currentIndex;
    if (index < queue->entries.count.size) {
        void** slot = &queue->entries.GetData()[index];
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            FUN_140818150(*target, *slot);
    }
}
}   // namespace f4m_140816250

// @f4 0x140816370
namespace f4m_140816370 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140816370Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140816370Functor& functor, uint32_t count, uint32_t itemSize);

template <class Event>
class BSTEventSource;

class BSTransformDeltaEvent;

// A BSTArray<BSTEventSource<BSTransformDeltaEvent>*> on the heap allocator.  src: PC_PDB_2019 0x140816370
class Unknown140816370 {
public:
    // The copy constructor.  src: PC_PDB_2019 0x140816370
    Unknown140816370* FUN_140816370(const Unknown140816370& aCopy);

    BSTEventSource<BSTransformDeltaEvent>* const* begin() const
    {
        BSTEventSource<BSTransformDeltaEvent>* const* first = nullptr;
        if (base.size) {
            first = static_cast<BSTEventSource<BSTransformDeltaEvent>* const*>(allocator.data);
        }
        return first;
    }
    BSTEventSource<BSTransformDeltaEvent>* const* end() const
    {
        BSTEventSource<BSTransformDeltaEvent>* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BSTEventSource<BSTransformDeltaEvent>* const*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140816370Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(BSTEventSource<BSTransformDeltaEvent>*));
    }

    void Add(BSTEventSource<BSTransformDeltaEvent>* const& item)
    {
        Unknown140816370Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSTEventSource<BSTransformDeltaEvent>*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSTEventSource<BSTransformDeltaEvent>**>(allocator.data) + index) BSTEventSource<BSTransformDeltaEvent>*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown140816370* Unknown140816370::FUN_140816370(const Unknown140816370& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    BSTEventSource<BSTransformDeltaEvent>* const* item = aCopy.begin();
    BSTEventSource<BSTransformDeltaEvent>* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_140816370

// @f4 0x140816460
namespace f4m_140816460 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140816460(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140816460

// @f4 0x140816480
namespace f4m_140816480 {
extern void FUN_141b10d00(BSTArrayBase*);
extern const void* const DAT_142c6b140[];
extern void FUN_141b114f0(void*);
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedArrayFor150ByteEntries(uint8_t* fields, uint32_t count) {
    FUN_141b114f0(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c6b140, fields};
    FUN_141b10d50(entries, callback, count, 0x150);
    return fields;
}
}   // namespace f4m_140816480

// @f4 0x1408164e0
namespace f4m_1408164e0 {
void FUN_141b10d00(void*);

void* FUN_1408164e0(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1408164e0

// @f4 0x140816510
namespace f4m_140816510 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140816510(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140816510

// @f4 0x1408166d0
namespace f4m_1408166d0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1408166d0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1408166d0

// @f4 0x140816730
namespace f4m_140816730 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140816730(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140816730

// @f4 0x140816770
namespace f4m_140816770 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140816770(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140816770

// @f4 0x1408168c0
namespace f4m_1408168c0 {
// src: reasoned name. A BSFixedString followed by a pointer-sized value.
struct NamedValuePair {
    void* name;   // 00  BSFixedString handle
    void* value;  // 08
};

void FUN_141b41d70(NamedValuePair* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name (one instance of a pair constructor, written out as a free function). Makes the name from
// the text, stores the value and returns the pair.
NamedValuePair* FUN_1408168c0(NamedValuePair* pair, const char* text, void* value)
{
    FUN_141b41d70(pair, text);
    pair->value = value;
    return pair;
}
}   // namespace f4m_1408168c0

// @f4 0x140816930
namespace f4m_140816930 {
// src: reasoned name. A name and two pointer-sized values.
struct NamedPair930 {
    void* name;    // 00
    void* first;   // 08
    void* second;  // 10
};

void FUN_141b41d70(void* name, const void* source);  // builds the name

// src: reasoned name (a constructor, written out). Builds the name from the source and keeps the two values;
// returns the object.
NamedPair930* FUN_140816930(NamedPair930* object, void* second, const void* source, void* first)
{
    FUN_141b41d70(&object->name, source);
    object->first = first;
    object->second = second;
    return object;
}
}   // namespace f4m_140816930

// @f4 0x140816ae0
namespace f4m_140816ae0 {
void FUN_141b10d00(void*);

void* FUN_140816ae0(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140816ae0

// @f4 0x140816b40
namespace f4m_140816b40 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString&);
    void* data;
};

// Four aligned rows. The last component is forced to 1, then the source row overwrites it.
// src: reasoned from the movaps copy and the 1.0f store.
struct __declspec(align(16)) Rows {
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
    Rows(const Rows& other);
};

Rows::Rows(const Rows& other) {
    _mm_store_ps(&row0.m128_f32[0], _mm_load_ps(&other.row0.m128_f32[0]));
    _mm_store_ps(&row1.m128_f32[0], _mm_load_ps(&other.row1.m128_f32[0]));
    _mm_store_ps(&row2.m128_f32[0], _mm_load_ps(&other.row2.m128_f32[0]));
    row3.m128_f32[3] = 1.0f;
    _mm_store_ps(&row3.m128_f32[0], _mm_load_ps(&other.row3.m128_f32[0]));
}

// Copies a keyed transform and its name. src: reasoned from the movaps copy and the string constructor.
struct __declspec(align(16)) KeyedTransform {
    uint64_t key;
    Rows rows;
    float extra;
    BSFixedString name;
    KeyedTransform(const KeyedTransform& other);
};

KeyedTransform::KeyedTransform(const KeyedTransform& other)
    : key(other.key), rows(other.rows), extra(other.extra), name(other.name) {}
}   // namespace f4m_140816b40

// @f4 0x140816ba0
namespace f4m_140816ba0 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString&);
    ~BSFixedString();

private:
    const char* data;
};

class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(rows[0].m128_f32, _mm_load_ps(other.rows[0].m128_f32));
        _mm_store_ps(rows[1].m128_f32, _mm_load_ps(other.rows[1].m128_f32));
        _mm_store_ps(rows[2].m128_f32, _mm_load_ps(other.rows[2].m128_f32));
    }

    __m128 rows[3];
};

class NiTransform
{
public:
    NiTransform(const NiTransform& other) : rotation(other.rotation), scale(1.0f)
    {
        // Translation and scale share the last SIMD lane group.
        _mm_store_ps(&translation.x, _mm_load_ps(&other.translation.x));
    }

    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        SceneEventData(const SceneEventData& other)
            : transform(other.transform), eventFlags(other.eventFlags), eventName(other.eventName)
        {}

        NiTransform transform;
        unsigned int eventFlags;
        BSFixedString eventName;
    };
};

struct SubgraphIdentifier
{
    unsigned __int64 value;
};

template <class First, class Second>
struct BSTTuple
{
    BSTTuple(const First&, const Second&);

    First first;
    Second second;
};

// src: PDB 1.10.155
template <>
BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>::BSTTuple(
    const SubgraphIdentifier& key, const BGSSynchronizedAnimationManager::SceneEventData& value)
    : first(key), second(value)
{}
}   // namespace f4m_140816ba0

// @f4 0x140816c00
namespace f4m_140816c00 {
struct Object_140816c00 {
    uint64_t unk00;                          
};

struct Transform_140816c00 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    __m128 row0;                             
    __m128 row1;                             
    __m128 row2;                             
    __m128 row3;                             
    uint32_t unk50;                          
    uint32_t unk54;                          
    Object_140816c00 name;            
};

void FUN_141b41e40(Transform_140816c00* destination, const Transform_140816c00* source);
extern "C" void FUN_141b41d70(Object_140816c00* destination, const Object_140816c00* source);

Transform_140816c00* FUN_140816c00(Transform_140816c00* destination, const Transform_140816c00* source)
{
    FUN_141b41e40(destination, source);
    _mm_store_ps(destination->row0.m128_f32, _mm_load_ps(source->row0.m128_f32));
    _mm_store_ps(destination->row1.m128_f32, _mm_load_ps(source->row1.m128_f32));
    _mm_store_ps(destination->row2.m128_f32, _mm_load_ps(source->row2.m128_f32));
    destination->row3.m128_f32[3] = 1.0f;
    _mm_store_ps(destination->row3.m128_f32, _mm_load_ps(source->row3.m128_f32));
    destination->unk50 = source->unk50;
    FUN_141b41d70(&destination->name, &source->name);
    return destination;
}
}   // namespace f4m_140816c00

// @f4 0x140816c60
namespace f4m_140816c60 {
struct Object_140816c00 {
    uint64_t unk00;                          
};

struct Transform_140816c00 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    __m128 row0;                             
    __m128 row1;                             
    __m128 row2;                             
    __m128 row3;                             
    uint32_t unk50;                          
    uint32_t unk54;                          
    Object_140816c00 name;            
};

void FUN_141b41d70(Transform_140816c00* destination, const Transform_140816c00* source);
extern "C" void FUN_141b41d70(Object_140816c00* destination, const Object_140816c00* source);

Transform_140816c00* FUN_140816c00(Transform_140816c00* destination, const Transform_140816c00* source)
{
    FUN_141b41d70(destination, source);
    _mm_store_ps(destination->row0.m128_f32, _mm_load_ps(source->row0.m128_f32));
    _mm_store_ps(destination->row1.m128_f32, _mm_load_ps(source->row1.m128_f32));
    _mm_store_ps(destination->row2.m128_f32, _mm_load_ps(source->row2.m128_f32));
    destination->row3.m128_f32[3] = 1.0f;
    _mm_store_ps(destination->row3.m128_f32, _mm_load_ps(source->row3.m128_f32));
    destination->unk50 = source->unk50;
    FUN_141b41d70(&destination->name, &source->name);
    return destination;
}
}   // namespace f4m_140816c60

// @f4 0x140816cc0
namespace f4m_140816cc0 {
extern "C" void FUN_141b41d70(void* dst, void* src);

struct Cls_140816cc0 {
    uint8_t unk00[0x10];
    uint8_t m10[0x10];
    uint8_t m20[0x10];
    uint8_t m30[0x10];
    uint8_t m40[0x10];
    float f50;
    uint8_t unk54[4];
    uint8_t m58[0x48];
};

extern "C" Cls_140816cc0* FUN_140816cc0(Cls_140816cc0* self, void* a2, uint8_t* src)
{
    FUN_141b41d70(self, a2);
    __m128 x0 = _mm_load_ps(reinterpret_cast<const float*>(src));
    _mm_store_ps(reinterpret_cast<float*>(self->m10), x0);
    __m128 x1 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(self->m20), x1);
    __m128 x2 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(self->m30), x2);
    *reinterpret_cast<uint32_t*>(self->unk00 + 0x4c) = 0x3f800000U;
    __m128 x3 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(self->m40), x3);
    self->f50 = *reinterpret_cast<float*>(src + 0x40);
    FUN_141b41d70(self->m58, src + 0x48);
    return self;
}
}   // namespace f4m_140816cc0

// @f4 0x140816d50
namespace f4m_140816d50 {
// src: PC_PDB_2019 0x140816d50
// CharacterData::CharacterData(CharacterData const&) - Shared/Animation/BGSSynchronizedAnimationManager.cpp

class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);
    const char* m_data;
};

class BSTransformDeltaEvent;
template <class T> class BSTEventSource;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray(const BSTArray& rhs);
    void* m_data;
    uint32_t m_capacity;
    uint32_t m_padA;
    uint32_t m_size;
    uint32_t m_padB;
};

struct NiTransform {
    __m128 m_row0;
    __m128 m_row1;
    __m128 m_row2;
    float m_x;
    float m_y;
    float m_z;
    float m_fScale;

    NiTransform(const NiTransform& o) {
        _mm_store_ps(reinterpret_cast<float*>(&m_row0), _mm_load_ps(reinterpret_cast<const float*>(&o.m_row0)));
        _mm_store_ps(reinterpret_cast<float*>(&m_row1), _mm_load_ps(reinterpret_cast<const float*>(&o.m_row1)));
        _mm_store_ps(reinterpret_cast<float*>(&m_row2), _mm_load_ps(reinterpret_cast<const float*>(&o.m_row2)));
        m_fScale = 1.0f;
        _mm_store_ps(&m_x, _mm_load_ps(&o.m_x));
    }
    NiTransform() {}
};

struct CharacterData {
    NiTransform InitialMarkMS;
    NiTransform CurrentOffsetMS;
    NiTransform CurrentTransWS;
    NiTransform UpdateDelta;
    BSFixedString sEventName;
    uint32_t hRefr;
    uint32_t m_pad0;
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator> DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation;
    float LastFrameZDelta;
    uint32_t uiStoredCollisionGroup;
    int CharacterStateType;
    bool bMarkComputed;
    bool bLead;
    bool bAddedToScene;
    bool bRemovedEarly;
    bool bFlaggedForEarlyRemoval;
    bool bForcedTo3rdPerson;

    CharacterData(const CharacterData& that);
};

CharacterData::CharacterData(const CharacterData& that)
  : InitialMarkMS(that.InitialMarkMS),
    CurrentOffsetMS(that.CurrentOffsetMS),
    CurrentTransWS(that.CurrentTransWS),
    UpdateDelta(that.UpdateDelta),
    sEventName(that.sEventName),
    hRefr(that.hRefr),
    DeltaTransformSourceA(that.DeltaTransformSourceA),
    AnimationName(that.AnimationName),
    LastFrameZTranslation(that.LastFrameZTranslation),
    LastFrameZDelta(that.LastFrameZDelta),
    uiStoredCollisionGroup(that.uiStoredCollisionGroup),
    CharacterStateType(that.CharacterStateType),
    bMarkComputed(that.bMarkComputed),
    bLead(that.bLead),
    bAddedToScene(that.bAddedToScene),
    bRemovedEarly(that.bRemovedEarly),
    bFlaggedForEarlyRemoval(that.bFlaggedForEarlyRemoval),
    bForcedTo3rdPerson(that.bForcedTo3rdPerson)
{
}
}   // namespace f4m_140816d50
