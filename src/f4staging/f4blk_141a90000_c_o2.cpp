// src/f4staging/f4blk_141a90000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141a9c9e0
namespace f4m_141a9c9e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

extern Object* DAT_145b02b90;
void* FUN_1414ff3b0(void*);
void* FUN_1417b9d30();

void FUN_141a9c9e0(Object2* apArg1)
{
    void* result = DAT_145b02b90->vf4();
    Object3* value2 = apArg1->m0;
    void* result2 = FUN_1417b9d30();
    void* result3 = FUN_1414ff3b0(result2);
    ((void (*)(void*, void*, void*))value2->m38)(apArg1, result3, result);
}
}   // namespace f4m_141a9c9e0

// @f4 0x141a9ca80
namespace f4m_141a9ca80 {
// src: PC_PDB_2019 0x141a9ca80

typedef unsigned char hkBool;

// A serialized-object layout rule set, stored as one packed 32-bit word. Only the default
// constructor is needed here; it is defined in its own translation unit.
class hkStructureLayout
{
public:
	hkStructureLayout();

	unsigned int m_rules;
};

struct hkContainerHeapAllocator
{
};

// A growable array. The capacity sits in the low bits of m_capacityAndFlags; the high bit
// marks an array whose storage is not owned by the array itself.
template <typename T, typename Allocator>
class hkArray
{
public:
	enum { DONT_DEALLOCATE = 0x80000000 };

	hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE) {}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

namespace hkPackfileWriter
{

struct Options
{
	Options();

	unsigned int m_userTag;
	hkStructureLayout m_layout;
	hkBool m_writeMetaInfo;
	hkBool m_writeSerializedFalse;
	const char* m_contentsVersion;
	hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
};

Options::Options()
	: m_userTag(0)
	, m_layout()
	, m_writeMetaInfo(false)
	, m_writeSerializedFalse(false)
	, m_contentsVersion(0)
	, m_truePredicates()
{
}

}
}   // namespace f4m_141a9ca80

// @f4 0x141a9cac0
namespace f4m_141a9cac0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a9cac0)

struct hkMemoryAllocator_141a9cac0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a9cac0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141a9cac0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a9cac0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a9cac0<Elem_141a9cac0>;
}   // namespace f4m_141a9cac0

// @f4 0x141a9cb60
namespace f4m_141a9cb60 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141a9cb60(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a9cb60

// @f4 0x141a9cbc0
namespace f4m_141a9cbc0 {
// src: PC_PDB_2019 0x141a9cbc0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkObjectSerialize
{
	struct GlobalFixup
	{
		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141a9cbc0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkObjectSerialize::GlobalFixup>;
}   // namespace f4m_141a9cbc0

// @f4 0x141a9cc10
namespace f4m_141a9cc10 {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* FUN_141a9cc10(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a9cc10

// @f4 0x141a9cc60
namespace f4m_141a9cc60 {
struct HashSlot;
struct HashTable;

struct HashSlot_141a9cc60
{
    uint32_t value;
};

struct HashTable_141a9cc60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot*,void*,HashTable*,int,int);

HashSlot_141a9cc60* FUN_141a9cc60(HashTable_141a9cc60* table, HashSlot_141a9cc60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a9cc60

// @f4 0x141a9ccb0
namespace f4m_141a9ccb0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141a9ccb0 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a9ccb0
template <>
void hkArrayBase<Elem_141a9ccb0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141a9ccb0)));
    }
    m_size = n;
}
}   // namespace f4m_141a9ccb0

// @f4 0x141a9cd10
namespace f4m_141a9cd10 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141a9cd10 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a9cd10
template <>
void hkArrayBase<Elem_141a9cd10>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141a9cd10)));
    }
    m_size = n;
}
}   // namespace f4m_141a9cd10

// @f4 0x141a9cd80
namespace f4m_141a9cd80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a9cd80)

struct hkMemoryAllocator_141a9cd80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a9cd80 {
    uint64_t f;
};

template <typename T>
struct hkArray_141a9cd80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a9cd80*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a9cd80<Elem_141a9cd80>;
}   // namespace f4m_141a9cd80

// @f4 0x141a9cde0
namespace f4m_141a9cde0 {
class hkObjectSerialize
{
public:
    struct GlobalFixup
    {
        int fromOffset;
        unsigned __int64 toID;
        unsigned __int64 toClassID;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141a9cde0
template <>
hkObjectSerialize::GlobalFixup& hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkObjectSerialize::GlobalFixup));
    return m_data[m_size++];
}
}   // namespace f4m_141a9cde0

// @f4 0x141a9ce50
namespace f4m_141a9ce50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int FUN_1416dc770(void*, void*, void*);

void* FUN_141a9ce50(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (FUN_1416dc770(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_141a9ce50

// @f4 0x141a9ce80
namespace f4m_141a9ce80 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141a9ce80 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141a9ce80 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141a9ce80
template <>
hkResult hkArray<Elem_141a9ce80, Alloc_141a9ce80>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141a9ce80::get(), this, newCap, static_cast<int>(sizeof(Elem_141a9ce80)));
    }
    return hkResult(0);
}
}   // namespace f4m_141a9ce80

// @f4 0x141a9cee0
namespace f4m_141a9cee0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141a9cee0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141a9cee0 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141a9cee0
template <>
void hkArray<Elem_141a9cee0, Alloc_141a9cee0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141a9cee0::get(), this, newCap, static_cast<int>(sizeof(Elem_141a9cee0)));
    }
    m_size = n;
}
}   // namespace f4m_141a9cee0

// @f4 0x141a9cf40
namespace f4m_141a9cf40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141a9cf40 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141a9cf40 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141a9cf40
template <>
void hkArray<Elem_141a9cf40, Alloc_141a9cf40>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141a9cf40::get(), this, newCap, static_cast<int>(sizeof(Elem_141a9cf40)));
    }
    m_size = n;
}
}   // namespace f4m_141a9cf40
