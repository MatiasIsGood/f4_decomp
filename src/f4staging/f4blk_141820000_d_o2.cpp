// src/f4staging/f4blk_141820000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14182d050
namespace f4m_14182d050 {
void FUN_1416dcbc0(void*, void*);

void* FUN_14182d050(void* apArg1, void* apArg2)
{
    FUN_1416dcbc0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14182d050

// @f4 0x14182d140
namespace f4m_14182d140 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_14182d140 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_14182d140 {
    uint8_t unk00[1];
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

// src: PC_PDB_2019 0x14182d140
template <>
hkResult hkArray<Elem_14182d140, Alloc_14182d140>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14182d140::get(), this, newCap, static_cast<int>(sizeof(Elem_14182d140)));
    }
    return hkResult(0);
}
}   // namespace f4m_14182d140

// @f4 0x14182d1a0
namespace f4m_14182d1a0 {
struct HashSlot_141826190;
struct HashTable_141826190;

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

extern void* DAT_14382a4c8;
void FUN_1414d7140(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot* FUN_14182d1a0(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141826190*)slot, &DAT_14382a4c8, (HashTable_141826190*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14182d1a0

// @f4 0x14182d200
namespace f4m_14182d200 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_14182d200 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_14182d200 {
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d200
template <>
hkResult hkArray<Elem_14182d200, Alloc_14182d200>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14182d200::get(), this, newCap, static_cast<int>(sizeof(Elem_14182d200)));
    }
    return hkResult(0);
}
}   // namespace f4m_14182d200

// @f4 0x14182d260
namespace f4m_14182d260 {
struct HashSlot_141826190;
struct HashTable_141826190;
struct HashSlot_1414b1e40;
struct HashTable_1414b1e40;

struct HashSlot_14182d260
{
    uint32_t value;
};

struct HashTable_14182d260
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint8_t DAT_14382a4d0[];
void FUN_1414d7140(HashSlot_141826190*, void*, HashTable_141826190*, int, int);

HashSlot_14182d260* FUN_14182d260(HashTable_14182d260* table, HashSlot_14182d260* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(reinterpret_cast<HashSlot_141826190*>((HashSlot_1414b1e40*)slot), reinterpret_cast<char*>(DAT_14382a4d0), reinterpret_cast<HashTable_141826190*>((HashTable_1414b1e40*)table), capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14182d260

// @f4 0x14182d2c0
namespace f4m_14182d2c0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_14182d2c0 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_14182d2c0 {
    uint8_t unk00[32];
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

// src: PC_PDB_2019 0x14182d2c0
template <>
hkResult hkArray<Elem_14182d2c0, Alloc_14182d2c0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14182d2c0::get(), this, newCap, static_cast<int>(sizeof(Elem_14182d2c0)));
    }
    return hkResult(0);
}
}   // namespace f4m_14182d2c0

// @f4 0x14182d320
namespace f4m_14182d320 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_14182d320 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_14182d320 {
    uint8_t unk00[16];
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

// src: PC_PDB_2019 0x14182d320
template <>
hkResult hkArray<Elem_14182d320, Alloc_14182d320>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14182d320::get(), this, newCap, static_cast<int>(sizeof(Elem_14182d320)));
    }
    return hkResult(0);
}
}   // namespace f4m_14182d320

// @f4 0x14182d3b0
namespace f4m_14182d3b0 {
struct HashSlot_141826190;
struct HashTable_141826190;

extern uint8_t DAT_14382a4d0[];

struct SourceObject_14182d3b0 {
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    int length;      
};
void FUN_1414d7140(HashSlot_141826190*, void*, HashTable_141826190*, int, int);

int* FUN_14182d3b0(SourceObject_14182d3b0* source, int* out, int limit)
{
    int length = source->length & 0x3fffffff;
    if (length < limit) {
        FUN_1414d7140(reinterpret_cast<HashSlot_141826190*>(out), reinterpret_cast<int*>(DAT_14382a4d0), reinterpret_cast<HashTable_141826190*>(source), limit, 0x18);
        return out;
    }
    *out = 0;
    return out;
}
}   // namespace f4m_14182d3b0

// @f4 0x14182d400
namespace f4m_14182d400 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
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
    hkResult reserveExactly(int size);
};

class hkgpConvexHullImpl { public: struct SortedTriangle; };
// src: PC_PDB_2019 0x14182d400
template <>
hkResult hkArray<hkgpConvexHullImpl::SortedTriangle, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(DAT_14382a4d0, this, size, 16);
    return HK_SUCCESS;
}
}   // namespace f4m_14182d400

// @f4 0x14182d450
namespace f4m_14182d450 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int FUN_14182d450();
};

struct Object2
{
    uint8_t pad0[0x1008];
    Object3* m1008; // +0x1008
    void* m1010; // +0x1010
};

struct Object3
{
    int8_t pad0[0x1010];
    void* m1010; // +0x1010
};

struct Object4
{
    uint8_t pad0[0x1008];
    void* m1008; // +0x1008
    Object5* m1010; // +0x1010
};

struct Object5
{
    bool pad0[0x1008];
    void* m1008; // +0x1008
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern unsigned char DAT_14382a4d0[];

unsigned int Object::FUN_14182d450()
{
    if ((&this->m0)[0] != 0)
    {
        do
        {
            Object4* value6;
            if (this->m0->m1008)
            {
                void* value = this->m0;
                this->m0->m1008->m1010 = this->m0->m1010;
                value6 = (Object4*)value;
            }
            else
            {
                void* value3 = this->m0;
                value6 = (Object4*)value3;
                this->m0 = (Object2*)this->m0->m1010;
            }
            if (value6->m1010 != 0)
            {
                value6->m1010->m1008 = value6->m1008;
            }
            ((Object6*)DAT_14382a4d0)->vf2(value6, 4128);
        } while (this->m0);
        this->m8 = 0;
        this->m10 = 0;
        return 0;
    }
    this->m8 = 0;
    this->m10 = 0;
    return 0;
}
}   // namespace f4m_14182d450

// @f4 0x14182d4e0
namespace f4m_14182d4e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0;
    void* m8;
    int m10;
    int FUN_14182d4e0();
};

struct Object2
{
    uint8_t pad0[0xa08];
    Object3* ma08;
    void* ma10;
};

struct Object3
{
    uint8_t pad0[0xa10];
    void* ma10;
};

struct Object4
{
    uint8_t pad0[0xa08];
    void* ma08;
    Object5* ma10;
};

struct Object5
{
    uint8_t pad0[0xa08];
    void* ma08;
};

struct Object6
{
    virtual void vf0() throw();
    virtual void vf1();
    virtual void vf2(void*, int32_t);
};

extern unsigned char DAT_14382a4d0[];

int Object::FUN_14182d4e0()
{
    if (this->m0)
    {
        do
        {
            Object4* value6;
            if (this->m0->ma08 != 0) {
                void* value = this->m0;
                value6 = (Object4*)value;
                this->m0->ma08->ma10 = this->m0->ma10;
            } else {
                void* value3 = this->m0;
                this->m0 = (Object2*)this->m0->ma10;
                value6 = (Object4*)value3;
            }
            if (0 != value6->ma10)
            {
                value6->ma10->ma08 = value6->ma08;
            }
            Object6* t1 = (Object6*)DAT_14382a4d0;
            t1->vf2(value6, 0xa20);
        } while ((&this->m0)[0]);
        (&this->m8)[0] = 0;
        this->m10 = 0;
        return 0;
    }
    this->m8 = 0;
    this->m10 = 0;
    return 0;
}
}   // namespace f4m_14182d4e0

// @f4 0x14182d570
namespace f4m_14182d570 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void FUN_14182d450(void*);
void FUN_14182d4e0(void*);

void FUN_14182d570(Object* apArg1)
{
    FUN_14182d4e0(&apArg1->m10);
    FUN_14182d450(&apArg1->m28);
}
}   // namespace f4m_14182d570

// @f4 0x14182df20
namespace f4m_14182df20 {
// src: PC_PDB_2019 0x14182df20

void FUN_14182df20( hkMatrix4f* self, const hkMatrix4f& a, const hkMatrix4f& b )
{
	hkVector4f col0, col1, col2, col3;

	col0.setMul( b.getColumn<0>().getComponent<0>(), a.getColumn<0>() );
	col1.setMul( b.getColumn<1>().getComponent<0>(), a.getColumn<0>() );
	col2.setMul( b.getColumn<2>().getComponent<0>(), a.getColumn<0>() );
	col3.setMul( b.getColumn<3>().getComponent<0>(), a.getColumn<0>() );

	col0.addMul( b.getColumn<0>().getComponent<1>(), a.getColumn<1>() );
	col1.addMul( b.getColumn<1>().getComponent<1>(), a.getColumn<1>() );
	col2.addMul( b.getColumn<2>().getComponent<1>(), a.getColumn<1>() );
	col3.addMul( b.getColumn<3>().getComponent<1>(), a.getColumn<1>() );

	col0.addMul( b.getColumn<0>().getComponent<2>(), a.getColumn<2>() );
	col1.addMul( b.getColumn<1>().getComponent<2>(), a.getColumn<2>() );
	col2.addMul( b.getColumn<2>().getComponent<2>(), a.getColumn<2>() );
	col3.addMul( b.getColumn<3>().getComponent<2>(), a.getColumn<2>() );

	col0.addMul( b.getColumn<0>().getComponent<3>(), a.getColumn<3>() );
	col1.addMul( b.getColumn<1>().getComponent<3>(), a.getColumn<3>() );
	col2.addMul( b.getColumn<2>().getComponent<3>(), a.getColumn<3>() );
	col3.addMul( b.getColumn<3>().getComponent<3>(), a.getColumn<3>() );

	self->setColumn<0>( col0 );
	self->setColumn<1>( col1 );
	self->setColumn<2>( col2 );
	self->setColumn<3>( col3 );
}
}   // namespace f4m_14182df20
