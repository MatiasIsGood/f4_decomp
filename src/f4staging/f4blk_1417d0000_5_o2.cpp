// src/f4staging/f4blk_1417d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1417d5070
namespace f4m_1417d5070 {
// hkSerializeMultiMap<hkDataClassDict*,hkDataObjectDict*,hkPointerMap<...> >::insert  // src: PDB 1.10.155

typedef uint64_t hkUint64;
typedef uint32_t hkResult;

class hkDataClassDict;
class hkDataObjectDict;

class hkMemoryAllocator
{
};

struct hkContainerHeapAllocator
{
};

extern hkMemoryAllocator DAT_14382a4d0;

template <typename KEY>
struct hkMapOperations
{
};

template <typename KEY, typename VALUE, typename OPS>
class hkMapBase
{
public:
	VALUE getWithDefault(KEY key, VALUE defaultValue) const;
	hkResult insert(hkMemoryAllocator& allocator, KEY key, VALUE value);
};

template <typename KEY, typename VALUE, typename ALLOCATOR>
class hkPointerMap : public hkMapBase<hkUint64, hkUint64, hkMapOperations<hkUint64> >
{
public:
	typedef hkMapBase<hkUint64, hkUint64, hkMapOperations<hkUint64> > Base;

	hkUint64 getWithDefault(KEY key, VALUE defaultValue) const
	{
		return Base::getWithDefault((hkUint64)key, (hkUint64)defaultValue);
	}

	hkResult insert(hkMemoryAllocator& allocator, KEY key, VALUE value)
	{
		return Base::insert(allocator, (hkUint64)key, (hkUint64)value);
	}
};

template <typename T>
class hkArray
{
public:
	T& operator[](int index)
	{
		return m_data[index];
	}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <typename KEY, typename VALUE, typename MAP>
class hkSerializeMultiMap
{
public:
	struct Pair
	{
		VALUE m_value;
		int m_next;
	};

	hkResult FUN_1417d5070(KEY key, VALUE& value);

protected:
	int getFreeIndex();

	hkArray<Pair> m_pairs;
	MAP m_map;
};

template <typename KEY, typename VALUE, typename MAP>
hkResult hkSerializeMultiMap<KEY, VALUE, MAP>::FUN_1417d5070(KEY key, VALUE& value)
{
	hkUint64 next = m_map.getWithDefault(key, -1);
	int nextIndex = (int)next;
	int index = getFreeIndex();
	Pair& pair = m_pairs[index];
	pair.m_value = value;
	pair.m_next = nextIndex;
	hkResult result = m_map.insert(DAT_14382a4d0, key, index);
	return result;
}

typedef hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> hkDataClassDictMap;
typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkDataClassDictMap> hkDataClassMultiMap;

template hkResult hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkDataClassDictMap>::FUN_1417d5070(hkDataClassDict*, hkDataObjectDict*&);
}   // namespace f4m_1417d5070

// @f4 0x1417d5120
namespace f4m_1417d5120 {
struct Object;
struct Type1_10;
struct Type2_20;
struct Type3_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

struct Type1_10
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x10];
	Type3_10* p10;
};

struct Type3_10
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void FUN_1417d5150(unsigned __int64);

unsigned __int64 FUN_1417d5120(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1417d5150(apThis->p10->p20->p10->u10);
	return auiArg1;
}
}   // namespace f4m_1417d5120

// @f4 0x1417d5150
namespace f4m_1417d5150 {
struct InternedString
{
    const char* text;
};

struct StringTable
{
    void* entries;
};

struct StringPool
{
    uint8_t poolState[0x78];
    StringTable strings;

    InternedString* FUN_1417d5150(InternedString* result, const char* text);
};

const char* FUN_1417c8e30(StringTable* strings, const char* key, const char* fallback);
char* FUN_141654fb0(const char* text);
void FUN_1417c8ee0(StringTable* strings, const char* key, const char* value);

InternedString* StringPool::FUN_1417d5150(InternedString* result, const char* text)
{
    if (text)
    {
        const char* interned = FUN_1417c8e30(&strings, text, 0);
        if (!interned)
        {
            interned = FUN_141654fb0(text);
            FUN_1417c8ee0(&strings, interned, interned);
        }
        result->text = interned;
    }
    else
    {
        result->text = 0;
    }
    return result;
}
}   // namespace f4m_1417d5150

// @f4 0x1417d51e0
namespace f4m_1417d51e0 {
struct Object;
struct Type1_20;
struct Type2_10;

struct Object
{
	char pad00[0x20];
	Type1_20* p20;
};

struct Type1_20
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Type2_10
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void FUN_1417d5150(unsigned __int64);

unsigned __int64 FUN_1417d51e0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1417d5150(apThis->p20->p10->u10);
	return auiArg1;
}
}   // namespace f4m_1417d51e0

// @f4 0x1417d5210
namespace f4m_1417d5210 {
struct Inner_1417d5210 {
    void* unk00;   // 00
    void* unk08;   // 08
    void* data;    // 10
};

struct View_1417d5210 {
    void* unk00;             // 00
    void* unk08;             // 08
    Inner_1417d5210* inner;  // 10
};

void FUN_1417d5150(void* data, void* result);

// src: reasoned; FUN_1417d5150 on the inner object +0x10 data into *result; returns result. Name unknown.
void* FUN_1417d5210(const View_1417d5210* view, void* result)
{
    FUN_1417d5150(view->inner->data, result);
    return result;
}
}   // namespace f4m_1417d5210

// @f4 0x1417d5230
namespace f4m_1417d5230 {
struct Object;
struct Type1_10;
struct Type2_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

struct Type1_10
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Type2_10
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void FUN_1417d5150(unsigned __int64);

unsigned __int64 FUN_1417d5230(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1417d5150(apThis->p10->p10->u10);
	return auiArg1;
}
}   // namespace f4m_1417d5230

// @f4 0x1417d5260
namespace f4m_1417d5260 {
// src: PC_PDB_2019 0x1417d5260

extern "C" void FUN_1417cd600(void* sret);
extern "C" uint64_t FUN_1417c8e30(void* map, uint64_t key, uint64_t def);
extern "C" void FUN_1417c8ee0(void* map, uint64_t key, uint64_t value);
extern "C" char* FUN_141654fb0(char const* str);
extern "C" void* DAT_142dc7e18[];

struct RefCounted_1417d5260 {
    void* vtable;
    union {
        uint32_t both;
        struct { uint16_t refCount; uint16_t memSize; } parts;
    } count;
    uint8_t pad[4];
    char* string;
};
struct Handle_1417d5260 {
    void* object;
    uint64_t pad;
    Handle_1417d5260() { FUN_1417cd600(this); }
};
struct Tracker_1417d5260 {
    uint8_t pad00[0x78];
    uint8_t m_interns[0x18];
    uint8_t m_internedClassNames[0x18];
    uint8_t m_arraysFromClass[0x10];
    Handle_1417d5260 internClassNameHandle(char const* sin);
};

static inline void addref(RefCounted_1417d5260* o) {
    if (o->count.parts.memSize != 0) {
        long* word = (long*)&o->count.both;
        long oldv, newv;
        do {
            oldv = *word;
            newv = (oldv & 0xffff0000) | ((oldv + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newv, oldv) != oldv);
    }
}
static inline void releaseref(RefCounted_1417d5260* o) {
    if (o->count.parts.memSize != 0) {
        long* word = (long*)&o->count.both;
        long oldv, newv;
        do {
            oldv = *word;
            newv = (oldv & 0xffff0000) | ((oldv - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newv, oldv) != oldv);
        if ((newv & 0xffff) == 0) {
            void** vt = (void**)o->vtable;
            void (__fastcall* destroy)(void*) = (void (__fastcall*)(void*))vt[3];
            destroy(o);
        }
    }
}

Handle_1417d5260 Tracker_1417d5260::internClassNameHandle(char const* sin)
{
    Handle_1417d5260 result;
    if (sin == 0) return result;
    void* names = &m_internedClassNames;
    RefCounted_1417d5260* obj = (RefCounted_1417d5260*)FUN_1417c8e30(names, (uint64_t)sin, 0);
    if (obj == 0) {
        hkMemoryRouter* router = hkMemoryRouter::getInstancePtr();
        RefCounted_1417d5260* allocd = (RefCounted_1417d5260*)router->heap().blockAlloc(0x18);
        obj = allocd;
        if (obj != 0) {
            void* interns = &m_interns;
            char* s = (char*)FUN_1417c8e30(interns, (uint64_t)sin, 0);
            if (s == 0) {
                s = FUN_141654fb0(sin);
                FUN_1417c8ee0(interns, (uint64_t)s, (uint64_t)s);
            }
            obj->count.both = 0xffff0001u;
            obj->vtable = DAT_142dc7e18;
            obj->string = s;
        } else {
            obj = 0;
        }
        FUN_1417c8ee0(names, (uint64_t)obj->string, (uint64_t)obj);
    }
    addref(obj);
    if (result.object != 0) releaseref((RefCounted_1417d5260*)result.object);
    result.object = obj;
    return result;
}
}   // namespace f4m_1417d5260

// @f4 0x1417d53b0
namespace f4m_1417d53b0 {
struct Inner_1417d53b0 {
    void* unk00;   // 00
    void* unk08;   // 08
    void* data;    // 10
};

struct View_1417d53b0 {
    void* unk00;             // 00
    void* unk08;             // 08
    Inner_1417d53b0* inner;  // 10
};

void FUN_1417d5260(void* data, void* result);

// src: reasoned; FUN_1417d5260 on the inner object +0x10 data into *result; returns result. Name unknown.
void* FUN_1417d53b0(const View_1417d53b0* view, void* result)
{
    FUN_1417d5260(view->inner->data, result);
    return result;
}
}   // namespace f4m_1417d53b0

// @f4 0x1417d5450
namespace f4m_1417d5450 {
// A 16-byte slot in the array of struct objects; only the first pointer is
// inspected by the lookup.
struct StructArrayEntry {
    void* key;
    void* value;
};

// The array header reached from the object: data pointer then element count.
struct StructArrayHeader {
    void* allocator;
    void* reserved;
    StructArrayEntry* data;
    int32_t count;
};

// StructArrayImplementation::Object, virtual slot 26: linear search for a key.
struct StructArrayObject {
    void* reserved0;
    void* reserved1;
    StructArrayHeader* array;
};

int FUN_1417d5450(StructArrayObject* thisPtr, void** keyPtr)
{
    StructArrayHeader* header = thisPtr->array;
    int64_t index = 0;
    int64_t count = header->count;
    if (count <= 0)
        return false;

    void* key = *keyPtr;
    StructArrayEntry* entry = header->data;
    do {
        if (key == entry->key)
            return true;
        ++index;
        ++entry;
    } while (index < count);
    return false;
}
}   // namespace f4m_1417d5450

// @f4 0x1417d5480
namespace f4m_1417d5480 {
struct _hkDataObject_MemberHandle
{
    void* field00;
    uint64_t field08;
    int64_t field10;
    void* field18;
};

struct hkDataObjectDictMemberData1407d5480
{
    void* field00;
    uint64_t field08;
};

struct hkDataObjectDict1407d5480
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    hkDataObjectDictMemberData1407d5480* field18;
    int field20;
    uint32_t field24;
    uint32_t field28;
};

class hkDataObjectDict
{
public:
    // src: PC_PDB_2019 0x1417d5480
    virtual unsigned int isSet(_hkDataObject_MemberHandle const* handle);
};

unsigned int hkDataObjectDict::isSet(_hkDataObject_MemberHandle const* handle)
{
    _hkDataObject_MemberHandle const* memberHandle = handle;
    hkDataObjectDict1407d5480* obj = reinterpret_cast<hkDataObjectDict1407d5480*>(this);
    if (memberHandle->field18)
        return 1;

    uint64_t index = 0;
    int64_t count = static_cast<int32_t>((obj->field20));
    if (count > 0)
    {
        void* key = memberHandle->field00;
        hkDataObjectDictMemberData1407d5480* members;
        members = obj->field18;
        do
        {
            if (members->field00 == key)
                return 1;
            ++index;
            members = reinterpret_cast<hkDataObjectDictMemberData1407d5480*>(reinterpret_cast<int8_t*>(members) + 0x10);
        } while (static_cast<int64_t>(index) < count);
    }
    return 0;
}
}   // namespace f4m_1417d5480

// @f4 0x1417d55b0
namespace f4m_1417d55b0 {
void FUN_1417c90b0(void*, void*);

void* FUN_1417d55b0(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417d55b0

// @f4 0x1417d55d0
namespace f4m_1417d55d0 {
void FUN_1417c90b0(void*, void*);

void* FUN_1417d55d0(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417d55d0

// @f4 0x1417d55f0
namespace f4m_1417d55f0 {
void FUN_1417c90b0(void*, void*);

void* FUN_1417d55f0(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417d55f0

// @f4 0x1417d5610
namespace f4m_1417d5610 {
struct Inner_1417d5610 {
    char unk00[0x18];
    int count;  // 18
};

struct View_1417d5610 {
    void* unk00;             // 00
    void* unk08;             // 08
    Inner_1417d5610* inner;  // 10
};

// src: reasoned; 1 when the index is below the inner count. Name unknown.
int FUN_1417d5610(const View_1417d5610* view, int index)
{
    return index < view->inner->count;
}
}   // namespace f4m_1417d5610

// @f4 0x1417d5620
namespace f4m_1417d5620 {
class hkDataClassDict;

// Ref-counted object base: vtable, memory size and reference count.
class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl();

    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData;

    virtual unsigned int isValid(int it) const;

    const hkDataClassDict* m_class;
    hkArrayBase<MemberData> m_memberData;
    unsigned int m_createdDuringPatching;
};

// src: PC_PDB_2019 0x1417d5620
// A member iterator is valid while it indexes one of the stored members.
unsigned int hkDataObjectDict::isValid(int it) const
{
    return it < m_memberData.m_size;
}
}   // namespace f4m_1417d5620

// @f4 0x1417d5630
namespace f4m_1417d5630 {
// src: reasoned; writes whether the first 32-bit value is 1 to *result and returns result. Name unknown.
bool* FUN_1417d5630(const int* value, bool* result)
{
    *result = *value == 1;
    return result;
}
}   // namespace f4m_1417d5630

// @f4 0x1417d5640
namespace f4m_1417d5640 {
// FUN_1417d5640: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1417d5640(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417d5640(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417d5640(const uint64_t& t);
}   // namespace f4m_1417d5640

// @f4 0x1417d56a0
namespace f4m_1417d56a0 {
// FUN_1417d56a0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1417d56a0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417d56a0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417d56a0(const uint64_t& t);
}   // namespace f4m_1417d56a0

// @f4 0x1417d5700
namespace f4m_1417d5700 {
// FUN_1417d5700: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4c8;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4c8;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1417d5700(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417d5700(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417d5700(const uint64_t& t);
}   // namespace f4m_1417d5700

// @f4 0x1417d57a0
namespace f4m_1417d57a0 {
void FUN_1416dcbc0(void*, void*);

void* FUN_1417d57a0(void* apArg1, void* apArg2)
{
    FUN_1416dcbc0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417d57a0

// @f4 0x1417d57d0
namespace f4m_1417d57d0 {
void FUN_1417c9130(void*, void*);

void* FUN_1417d57d0(void* apArg1, void* apArg2)
{
    FUN_1417c9130(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417d57d0

// @f4 0x1417d57f0
namespace f4m_1417d57f0 {
void FUN_1417c9130(void*, void*);

void* FUN_1417d57f0(void* apArg1, void* apArg2)
{
    FUN_1417c9130(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417d57f0

// @f4 0x1417d5900
namespace f4m_1417d5900 {
typedef unsigned __int64 hkUlong;

class Dummy;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    typedef Dummy* Iterator;

    struct Pair
    {
        KEY key;
        VAL val;
    };

    Iterator findKey(KEY key) const;

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    void setValue(Iterator it, VAL val) { m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val = val; }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

struct hkContainerHeapAllocator;

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    typedef Dummy* Iterator;

    Iterator findKey(K key) const { return m_map.findKey(hkUlong(key)); }

    V getValue(Iterator it) const { return V(m_map.getValue(it)); }

    void setValue(Iterator it, V val) { m_map.setValue(it, hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Unlinks the value at index from the chain of key, recycling a slot. Returns the index that now
    // holds the element which followed it, or -1 when it was the last one.
    // src: PC_PDB_2019 0x1417d5900
    int removeByIndex(K key, int index)
    {
        int next = m_valueChain[index].next;
        int freed = next;
        if (next != -1)
        {
            // pull the following element into this slot and recycle its slot instead
            m_valueChain[index] = m_valueChain[next];
            next = index;
        }
        else
        {
            typename M::Iterator it = m_indexMap.findKey(key);
            int head = m_indexMap.getValue(it);
            if (head == index)
            {
                m_indexMap.setValue(it, -1);
                freed = index;
            }
            else if (m_valueChain[head].next == index)
            {
                m_valueChain[head].next = -1;
                freed = index;
            }
            else
            {
                // the chain has three or more links: move the head's value here and drop the head
                m_indexMap.setValue(it, m_valueChain[head].next);
                m_valueChain[index].value = m_valueChain[head].value;
                freed = head;
            }
        }
        m_valueChain[freed].next = m_freeChainStart;
        m_freeChainStart = freed;
        return next;
    }

    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

class hkDataClassDict;

template int hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> >::removeByIndex(hkDataClassDict* key, int index);
}   // namespace f4m_1417d5900

// @f4 0x1417d59e0
namespace f4m_1417d59e0 {
struct Bucket_1417d59e0 { uint64_t key; int64_t value; };
struct Node_1417d59e0 { uint64_t data; int next; int pad; };

struct BucketMap_1417d59e0 { Bucket_1417d59e0* data; };

int FUN_1416dc770(BucketMap_1417d59e0* map, void* key);

class Table_1417d59e0
{
public:
    Node_1417d59e0* nodes;      // 0x00
    uint64_t pad08;
    BucketMap_1417d59e0 map;    // 0x10
    uint64_t pad18;
    int freeHead;               // 0x20

    int FUN_1417d59e0(void* key, int index);
};

int Table_1417d59e0::FUN_1417d59e0(void* key, int index)
{
    Node_1417d59e0* node = &nodes[index];
    int result = node->next;
    int slot = result;
    if (result != -1) {
        *node = nodes[result];
        result = index;
    } else {
        int b = FUN_1416dc770(&map, key);
        Bucket_1417d59e0* bucket = &map.data[b];
        slot = (int)bucket->value;
        if (slot == index) {
            bucket->value = -1;
            slot = index;
        } else {
            Node_1417d59e0* prev = &nodes[slot];
            int prevNext = prev->next;
            if (prevNext == index) {
                prev->next = -1;
                slot = index;
            } else {
                bucket->value = prevNext;
                nodes[index].data = nodes[slot].data;
            }
        }
    }
    nodes[slot].next = freeHead;
    freeHead = slot;
    return result;
}
}   // namespace f4m_1417d59e0

// @f4 0x1417d5ac0
namespace f4m_1417d5ac0 {
struct TableEntry
{
    void* key;
    int32_t next;
    int32_t unk0C;
};

struct TableOwner
{
    TableEntry* entries;
};

struct KeyRecord
{
    void* key;
};

int32_t FUN_1417d4140(TableOwner* owner, void* key);
void FUN_1417d5900(TableOwner* owner, void* argument, int32_t index);

// Looks up the chain head for the argument, walks the chain for the record's key and applies that entry.
void FUN_1417d5ac0(TableOwner* owner, void* argument, KeyRecord* record)
{
    int32_t index = FUN_1417d4140(owner, argument);
    if (index != -1)
    {
        void* key = record->key;
        TableEntry* entries = owner->entries;
        do
        {
            if (entries[index].key == key)
            {
                FUN_1417d5900(owner, argument, index);
                return;
            }
            index = entries[index].next;
        } while (index != -1);
    }
}
}   // namespace f4m_1417d5ac0

// @f4 0x1417d5b40
namespace f4m_1417d5b40 {
// src: RTTI for the data dictionary, stream and allocator types.
// src: Reasoned names for the dictionary member layouts and operations.
class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual hkDataClassImpl* getParent() const;
    virtual const char* getName() const;
};

class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    virtual const void* getHandle() const;
    virtual hkDataClassImpl* getClass() const;

    int getExternalReferenceCount() const
    {
        return externalReferenceCount;
    }

    unsigned int externalReferenceCount : 16;
    int referenceCount;
};

struct ClassNameMap {
    void* entries;
    int size;
    int hashMask;
    void* stringStorage;
};

template <class T>
struct DictionaryMultiMap {
    struct Entry {
        T* value;
        int next;
    };

    Entry* entries;
    int size;
    int capacityAndFlags;
    void* keyEntries;
    int keyCount;
    int keyMask;
    int firstFree;
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* memory, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void bufFree(void* memory, int bytes) = 0;
};

struct ObjectArray {
    hkDataObjectImpl** data;
    int size;
    int capacityAndFlags;

    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE = (-2147483647 - 1)
    };
};

struct LocalObjectArray : ObjectArray {
    hkDataObjectImpl** localMemory;
    int initialCapacity;
};

struct hkLifoAllocator {
    void* vtable;
    void* slabAllocator;
    int slabSize;
    char* cursor;
    char* end;
    char* firstNonLifoEnd;
};

struct hkOstream {
    void* vtable;
    int referenceState;
    void* writer;
    void* writerStorage;
};

extern unsigned long DAT_145b02960;
class hkContainerHeapAllocator;
extern hkContainerHeapAllocator DAT_14382a4d0;
extern const char DAT_142dc95a0[];
extern const char DAT_142dc9610[];

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern const char* FUN_1417c8e30(const ClassNameMap* names, const char* name, const char* fallback);
extern int FUN_1417d4140(const DictionaryMultiMap<hkDataClassImpl>* classes, hkDataClassImpl* parent);
extern int FUN_1417d4150(const DictionaryMultiMap<hkDataObjectImpl>* objects, const char* name);
extern void FUN_1417d5f70(DictionaryMultiMap<hkDataObjectImpl>* objects, const char* name);
extern void FUN_1417d6ad0(hkDataObjectImpl* object);
extern char* FUN_141506f20(hkLifoAllocator* allocator, int bytes);
extern void FUN_141507190(hkLifoAllocator* allocator, char* memory, int bytes);
extern void FUN_1414d7200(hkMemoryAllocator& allocator, ObjectArray* array, int elementSize);
extern void FUN_1416de070(hkOstream* stream, char* buffer, int capacity);
extern void FUN_1416de130(hkOstream* stream);
extern hkOstream& FUN_14174d030(hkOstream& stream, const char* text);
extern hkOstream& FUN_14174d100(hkOstream& stream, int value);
extern void FUN_1416ddfb0(int id, const char* message, const char* file, int line);

class hkDataWorldDict {
public:
    virtual ~hkDataWorldDict();
    void removeClass(hkDataClassImpl* dataClass);

private:
    ClassNameMap classNames;
    DictionaryMultiMap<hkDataClassImpl> subclasses;
    hkDataObjectImpl* worldObject;
    DictionaryMultiMap<hkDataObjectImpl> classObjects;
};

// src: Reasoned name from recursively removing a class's subclasses and instances.
void hkDataWorldDict::removeClass(hkDataClassImpl* dataClass)
{
    const char* name = dataClass->getName();
    const char* classKey = name ? FUN_1417c8e30(&classNames, name, 0) : 0;

    for (int index = FUN_1417d4140(&subclasses, dataClass); index != -1;
         index = subclasses.entries[index].next) {
        removeClass(subclasses.entries[index].value);
    }

    DictionaryMultiMap<hkDataObjectImpl>& objects = classObjects;
    int index = FUN_1417d4150(&objects, classKey);
    if (index == -1) {
        return;
    }

    LocalObjectArray instances;
    instances.data = 0;
    instances.size = 0;
    instances.capacityAndFlags = ObjectArray::DONT_DEALLOCATE;
    const int initialCapacity = 512;
    instances.initialCapacity = initialCapacity;
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    char* memory = stack->cursor;
    char* next = memory + initialCapacity * sizeof(hkDataObjectImpl*);
    if (stack->slabSize >= initialCapacity * static_cast<int>(sizeof(hkDataObjectImpl*)) &&
        next <= stack->end) {
        stack->cursor = next;
    } else {
        memory = FUN_141506f20(stack, initialCapacity * sizeof(hkDataObjectImpl*));
    }

    instances.data = reinterpret_cast<hkDataObjectImpl**>(memory);
    instances.localMemory = instances.data;
    instances.capacityAndFlags = initialCapacity | ObjectArray::DONT_DEALLOCATE;
    do {
        hkDataObjectImpl* instance = objects.entries[index].value;
        if (instances.size == (instances.capacityAndFlags & ObjectArray::CAPACITY_MASK)) {
            FUN_1414d7200(reinterpret_cast<hkMemoryAllocator&>(DAT_14382a4d0), &instances, sizeof(instance));
        }
        instances.data[instances.size] = instance;
        ++instances.size;
        index = objects.entries[index].next;
    } while (index != -1);

    for (int i = 0; i < instances.size; ++i) {
        if (worldObject == instances.data[i]) {
            worldObject = 0;
        }
        const int externalReferences = instances.data[i]->getExternalReferenceCount();
        if (externalReferences > 0) {
            char message[512];
            hkOstream stream;
            FUN_1416de070(&stream, message, sizeof(message));
            hkDataClassImpl* instanceClass = instances.data[i]->getClass();
            int references = instances.data[i]->getExternalReferenceCount();
            const char* instanceName = instanceClass->getName();
            FUN_14174d030(
                FUN_14174d100(
                    FUN_14174d030(
                        FUN_14174d030(FUN_14174d030(stream, "The object of class "), instanceName),
                        DAT_142dc95a0),
                    references),
                DAT_142dc9610);
            FUN_1416ddfb0(0x760d3794, message, "Data\\Dict\\hkDataObjectDict.cpp", 3028);
            FUN_1416de130(&stream);
        }
        FUN_1417d6ad0(instances.data[i]);
    }

    for (int i = 0; i < instances.size; ++i) {
        hkDataObjectImpl* instance = instances.data[i];
        if (--instance->referenceCount == 0) {
            delete instance;
        }
    }

    FUN_1417d5f70(&objects, classKey);

    memory = reinterpret_cast<char*>(instances.localMemory);
    instances.size = instances.localMemory == instances.data ? 0 : instances.size;
    unsigned long stackTlsIndex = DAT_145b02960;
    int allocationSize = (instances.initialCapacity * static_cast<int>(sizeof(hkDataObjectImpl*)) + 127) & -128;
    stack = static_cast<hkLifoAllocator*>(TlsGetValue(stackTlsIndex));
    int alignedSize = (allocationSize + 15) & -16;
    if (allocationSize <= stack->slabSize && memory + alignedSize == stack->cursor &&
        stack->firstNonLifoEnd != memory) {
        stack->cursor = memory;
    } else {
        FUN_141507190(stack, memory, alignedSize);
    }

    instances.size = 0;
    if (instances.capacityAndFlags >= 0) {
        reinterpret_cast<hkMemoryAllocator&>(DAT_14382a4d0).bufFree(instances.data,
                              (instances.capacityAndFlags & ObjectArray::CAPACITY_MASK) *
                                  sizeof(hkDataObjectImpl*));
    }
}
}   // namespace f4m_1417d5b40

// @f4 0x1417d5ee0
namespace f4m_1417d5ee0 {
// FUN_1417d5ee0
// hkSerializeMultiMap<hkDataClassDict * __ptr64,hkDataClassDict * __ptr64,
//   hkPointerMap<hkDataClassDict * __ptr64,int,hkContainerHeapAllocator> >::removeKey
// src: PDB 1.10.155

class Dummy;

template<class T>
struct hkMapOperations {};

template<class K, class V, class Ops>
struct hkMapBase;

struct Entry {
    unsigned __int64 key;
    int value;
    int pad;
};

template<>
struct hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > {
    Entry* m_data;
    int m_size;
    int m_capacity;
    Dummy* findKey(unsigned __int64 key) const;
    void remove(Dummy* index);
};

struct ValueMap {
    Entry* m_data;
    int m_size;
    int m_capacity;
};

struct MultiMap {
    ValueMap m_values;
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_keys;
    int m_firstFree;
};

void FUN_1417d5ee0(MultiMap* self, unsigned __int64 key)
{
    Dummy* found = self->m_keys.findKey(key);
    int index = (int)found;
    int valueIndex = (int)self->m_keys.m_data[index].value;
    self->m_keys.remove(found);
    if (valueIndex == -1)
        return;

    Entry* values = self->m_values.m_data;
    int last = valueIndex;
    if (values[last].value != -1) {
        do {
            last = values[last].value;
        } while (values[last].value != -1);
    }
    values[last].value = self->m_firstFree;
    self->m_firstFree = valueIndex;
}
}   // namespace f4m_1417d5ee0

// @f4 0x1417d5f70
namespace f4m_1417d5f70 {
typedef unsigned __int64 hkUlong;

class Dummy;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    typedef Dummy* Iterator;

    struct Pair
    {
        KEY key;
        VAL val;
    };

    Iterator findKey(KEY key) const;

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    void remove(Iterator it);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

struct hkContainerHeapAllocator;

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    typedef Dummy* Iterator;

    Iterator findKey(K key) const { return m_map.findKey(hkUlong(key)); }

    V getValue(Iterator it) const { return V(m_map.getValue(it)); }

    void remove(Iterator it) { m_map.remove(it); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Removes key and every value chained to it; the chain goes onto the free list.
    // src: PC_PDB_2019 0x1417d5f70
    void removeKey(K key)
    {
        typename M::Iterator it = m_indexMap.findKey(key);
        int index = m_indexMap.getValue(it);
        m_indexMap.remove(it);
        if (index != -1)
        {
            int last = index;
            while (m_valueChain[last].next != -1)
            {
                last = m_valueChain[last].next;
            }
            m_valueChain[last].next = m_freeChainStart;
            m_freeChainStart = index;
        }
    }

    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

class hkDataClassDict;

class hkDataObjectDict;

template void hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> >::removeKey(hkDataClassDict* key);
}   // namespace f4m_1417d5f70
