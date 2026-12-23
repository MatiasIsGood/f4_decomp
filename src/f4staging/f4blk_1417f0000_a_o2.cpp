// src/f4staging/f4blk_1417f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>
#include <intrin.h>

// @f4 0x1417fa070
namespace f4m_1417fa070 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1417fa070(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1417fa070

// @f4 0x1417fa0a0
namespace f4m_1417fa0a0 {
struct Object;

struct Object
{
    int m0; // +0x0
};

extern int DAT_143830bfc;

Object* FUN_1417fa0a0(Object* apArg1)
{
    apArg1->m0 = DAT_143830bfc;
    return apArg1;
}
}   // namespace f4m_1417fa0a0

// @f4 0x1417fa0c0
namespace f4m_1417fa0c0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* FUN_1417fa0c0(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1417fa0c0

// @f4 0x1417fa0d0
namespace f4m_1417fa0d0 {
// src: PC_PDB_2019 0x1417fa0d0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_1416dc770(uint8_t*, uint64_t);
void FUN_1417fa4b0(uint8_t*, uint8_t*, uint8_t*, uint32_t);

void FUN_1417fa0d0(uint8_t* self, uint8_t* a1, uint8_t* a2, uint32_t a3)
{
    uint8_t* r0;
    r0 = FUN_1416dc770(a2, (uint64_t)a1);
    if (((int32_t)r0 > (int32_t)*(uint32_t*)(a2 + 0xc))) {
        FUN_1417fa4b0(a1, self, a2, a3);
    }
}
}   // namespace f4m_1417fa0d0

// @f4 0x1417fa330
namespace f4m_1417fa330 {
// src: Havok SDK (hkClass.h)
class hkClass {
public:
    int getNumMembers() const;
    const hkClassMember& getMember(int memberIndex) const;
};

const hkClass& FUN_1417c4cb0(const hkClassMember& member);   // hkClassMember::getStructClass

// The alignment a member needs in a layout whose pointers are bytesInPointer bytes wide.
// src: PC_PDB_2019 0x1417fa330
int getLayoutAlignment(const hkClassMember& member, hkClassMember::Type memType, int bytesInPointer)
{
    int align = -1;
    switch (memType) {
    case hkClassMember::TYPE_VOID:
    case hkClassMember::TYPE_BOOL:
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16:
    case hkClassMember::TYPE_INT32:
    case hkClassMember::TYPE_UINT32:
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
    case hkClassMember::TYPE_REAL:
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM:
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_FLAGS:
    case hkClassMember::TYPE_HALF:
    case hkClassMember::TYPE_RELARRAY:
        align = member.getAlignment();
        break;
    case hkClassMember::TYPE_POINTER:
    case hkClassMember::TYPE_FUNCTIONPOINTER:
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_SIMPLEARRAY:
    case hkClassMember::TYPE_HOMOGENEOUSARRAY:
    case hkClassMember::TYPE_VARIANT:
    case hkClassMember::TYPE_CSTRING:
    case hkClassMember::TYPE_ULONG:
    case hkClassMember::TYPE_STRINGPTR:
        align = bytesInPointer;
        break;
    case hkClassMember::TYPE_ZERO:
        align = getLayoutAlignment(member, member.getSubType(), bytesInPointer);
        break;
    case hkClassMember::TYPE_STRUCT: {
        align = 1;
        const hkClass& k = FUN_1417c4cb0(member);
        for (int i = 0; i < k.getNumMembers(); ++i) {
            const hkClassMember& m = k.getMember(i);
            int a = getLayoutAlignment(m, m.getType(), bytesInPointer);
            if (a > align)
                align = a;
        }
        break;
    }
    case hkClassMember::TYPE_INPLACEARRAY:
    default:
        break;
    }

    int forced = member.getFlags().get(hkClassMember::ALIGN_8 | hkClassMember::ALIGN_16 | hkClassMember::ALIGN_32);
    if (forced) {
        int a = forced == hkClassMember::ALIGN_32 ? 32 : (forced == hkClassMember::ALIGN_16 ? 16 : 8);
        if (a > align)
            align = a;
    }
    return align;
}
}   // namespace f4m_1417fa330

// @f4 0x1417fa4a0
namespace f4m_1417fa4a0 {
struct Obj_1417fa4a0
{
    char pad[30];
    short f;
};

void FUN_1417fa4a0(Obj_1417fa4a0* p, short v)
{
    p->f = v;
}
}   // namespace f4m_1417fa4a0

// @f4 0x1417fa8b0
namespace f4m_1417fa8b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417fa8b0)

struct hkMemoryAllocator_1417fa8b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417fa8b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417fa8b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417fa8b0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417fa8b0<Elem_1417fa8b0>;
}   // namespace f4m_1417fa8b0

// @f4 0x1417fa930
namespace f4m_1417fa930 {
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

void FUN_1417fa930(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_1417fa930

// @f4 0x1417fa990
namespace f4m_1417fa990 {
// src: PC_PDB_2019 0x1417fa990
// hkArrayBase<hkClass*>::_insertAt
// Inserts one element at the given index by forwarding to the counted overload.

class hkMemoryAllocator
{
};

class hkClass;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const& t);
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const& t)
{
	_insertAt(alloc, i, &t, 1);
}

template void hkArrayBase<hkClass*>::_insertAt(hkMemoryAllocator& alloc, int i, hkClass* const& t);
}   // namespace f4m_1417fa990

// @f4 0x1417fa9b0
namespace f4m_1417fa9b0 {
// src: PC_PDB_2019 0x1417fa9b0
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

class hkMemoryAllocator;
class hkClass;

// The engine's dynamic array base: the storage, its size and its capacity with
// flags.
struct hkArrayBase
{
    hkClass** m_data;       // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// The engine's splice routine, called by its original address.
extern void FUN_1417faa20(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, int j,
                          hkClass* const* t, int count);

// Inserts a run of elements at an index: the run is spliced in at the front.
void FUN_1417fa9b0(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, hkClass* const* t, int count)
{
    FUN_1417faa20(pArray, alloc, i, 0, t, count);
}
}   // namespace f4m_1417fa9b0

// @f4 0x1417fa9d0
namespace f4m_1417fa9d0 {
struct HashSlot_1417f2490;
struct HashTable_1417f2490;

struct HashSlot_1417fa9d0
{
    uint32_t value;
};

struct HashTable_1417fa9d0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1417f2490*,void*,HashTable_1417f2490*,int,int);

HashSlot_1417fa9d0* FUN_1417fa9d0(HashTable_1417fa9d0* table, HashSlot_1417fa9d0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1417f2490*)slot, key, (HashTable_1417f2490*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417fa9d0

// @f4 0x1417faa20
namespace f4m_1417faa20 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x1417faa20
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkClass;

template void hkArrayBase<hkClass*>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkClass* const* p, int numtoinsert);
}   // namespace f4m_1417faa20

// @f4 0x1417fab00
namespace f4m_1417fab00 {
class hkClass;

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator DAT_14382a4c8;  // container temp allocator

struct hkContainerTempAllocator
{
	static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear() { m_size = 0; }
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	void clearAndDeallocate();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417fab00
template <>
void hkArray<hkClass*, hkContainerTempAllocator>::clearAndDeallocate()
{
	clear();
	releaseMemory();
}
}   // namespace f4m_1417fab00

// @f4 0x1417faba0
namespace f4m_1417faba0 {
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

void* FUN_1417faba0(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (FUN_1416dc770(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_1417faba0

// @f4 0x1417fac10
namespace f4m_1417fac10 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int size);
    hkResult reserveImpl(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkClass;

// src: PC_PDB_2019 0x1417fac10
template <>
hkResult hkArray<hkClass*, hkContainerTempAllocator>::reserve(int size) {
    return reserveImpl(size);
}
}   // namespace f4m_1417fac10

// @f4 0x1417fac80
namespace f4m_1417fac80 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x6];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

extern void* DAT_145b07080;

Object* FUN_1417fac80(Object* apArg1, unsigned short apArg2, void* apArg3, void* apArg4)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    apArg1->m10 = apArg4;
    apArg1->m18 = DAT_145b07080;
    DAT_145b07080 = apArg1;
    return apArg1;
}
}   // namespace f4m_1417fac80

// @f4 0x1417facb0
namespace f4m_1417facb0 {
extern uint64_t DAT_145b07080;

short * FUN_1417facb0(short argument1)
{
  short *value1;

  value1 = (short *)DAT_145b07080;
  while( true ) {
    if (value1 == (short *)0x0) {
      return (short *)0x0;
    }
    if (*value1 == argument1) break;
    value1 = *(short **)(value1 + 0xc);
  }
  return value1;
}
}   // namespace f4m_1417facb0

// @f4 0x1417face0
namespace f4m_1417face0 {
struct Object;

struct Object
{
    uint16_t m0; // +0x0
    char pad2[0x16];
    void* m18; // +0x18
};

extern void* volatile DAT_145b07080;
void* FUN_1417facb0(uint64_t) throw();

void FUN_1417face0(void* apArg1)
{
    if (0 != apArg1)
    {
        void* head = DAT_145b07080;
        Object* cur = (Object*)apArg1;
        void* next;
        do
        {
            next = cur->m18;
            if (0 == FUN_1417facb0((&cur->m0)[0]))
            {
                (&cur->m18)[0] = head;
                head = DAT_145b07080;
                DAT_145b07080 = head;
            }
            cur = (Object*)next;
        } while (next);
    }
}
}   // namespace f4m_1417face0

// @f4 0x1417fad50
namespace f4m_1417fad50 {
// src: PC_PDB_2019 (hkSerializeDeprecated), 16 bytes
class hkSerializeDeprecated {
public:
    virtual bool isEnabled() const;
};

// Deprecated serialization is off.
// src: PC_PDB_2019 0x1417fad50
bool hkSerializeDeprecated::isEnabled() const
{
    return false;
}
}   // namespace f4m_1417fad50

// @f4 0x1417fad60
namespace f4m_1417fad60 {
extern uint8_t DAT_142dca660;

void FUN_1414b01e0(void* context, uint8_t* data);

struct State_1417fad60
{
    uint32_t status;      
    uint32_t unk04;       
};

uint32_t* FUN_1417fad60(void* unused1, uint32_t* result, void* unused3,
                        void* unused4, void* unused5, void* unused6,
                        void* unused7, State_1417fad60* state)
{
    if (state != 0 && state->status == 0)
    {
        state->status = 7;
        FUN_1414b01e0(state + 1, &DAT_142dca660);
        *result = 1;
        return result;
    }
    *result = 1;
    return result;
}
}   // namespace f4m_1417fad60

// @f4 0x1417fadc0
namespace f4m_1417fadc0 {
namespace hkSerializeUtil {
struct FormatDetails {
    uint8_t m_data[40];
};
}

// src: PC_PDB_2019 (hkSerializeDeprecated), 16 bytes
class hkSerializeDeprecated {
public:
    virtual unsigned int isLoadable(const hkSerializeUtil::FormatDetails& details);
};

// Nothing in the deprecated format is loadable.
// src: PC_PDB_2019 0x1417fadc0
unsigned int hkSerializeDeprecated::isLoadable(const hkSerializeUtil::FormatDetails& details)
{
    return 0;
}
}   // namespace f4m_1417fadc0

// @f4 0x1417fadd0
namespace f4m_1417fadd0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

extern unsigned char DAT_142dca380[];
void FUN_1414b01e0(void*, void*, void*, Object*);

int FUN_1417fadd0(void* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    if (apArg4 != 0)
    {
        if (apArg4->m0 == 0)
        {
            apArg4->m0 = 7;
            FUN_1414b01e0(&apArg4->m8, DAT_142dca380, apArg3, apArg4);
        }
    }
    return 0;
}
}   // namespace f4m_1417fadd0

// @f4 0x1417fae10
namespace f4m_1417fae10 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

extern unsigned char DAT_142dca380[];
void FUN_1414b01e0(void*, void*, void*, Object*);

int FUN_1417fae10(void* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    if (apArg4 != 0)
    {
        if (apArg4->m0 == 0)
        {
            apArg4->m0 = 7;
            FUN_1414b01e0(&apArg4->m8, DAT_142dca380, apArg3, apArg4);
        }
    }
    return 0;
}
}   // namespace f4m_1417fae10

// @f4 0x1417faf80
namespace f4m_1417faf80 {
// src: PC_PDB_2019 0x1417faf80

// The deprecated-serializer singleton is not part of the shared headers, so the pieces this
// accessor needs are declared here.

// The serializer interface. Its use counter and the flag that says the counter is maintained
// atomically share one word at 0x08: the count in the low half, the flag in the high half.
class hkSerializeDeprecated
{
public:
    hkSerializeDeprecated()
        : m_refCountAndFlags(0xffff0001)
    {
    }

    virtual ~hkSerializeDeprecated();
    virtual void unused();

    union
    {
        long m_refCountAndFlags;              // 0x08
        struct
        {
            unsigned short m_refCount;
            unsigned short m_flags;
        };
    };
};

// The singleton object, the guard that says it has been constructed, and its destructor.
extern hkSerializeDeprecated DAT_145b07090;
extern unsigned int DAT_145b070a0;
void FUN_142bfcaa0();

// Hands out the one serializer object, constructing it on first use and counting the use.
hkSerializeDeprecated* createInstance()
{
    if (!(DAT_145b070a0 & 1))
    {
        DAT_145b070a0 |= 1;
        new (&DAT_145b07090) hkSerializeDeprecated;
        atexit(FUN_142bfcaa0);
    }
    if (DAT_145b07090.m_flags)
    {
        long old;
        do
        {
            old = DAT_145b07090.m_refCountAndFlags;
        } while (_InterlockedCompareExchange(&DAT_145b07090.m_refCountAndFlags,
                                              (((old + 1) ^ old) & 0xffff) ^ old, old) != old);
    }
    return &DAT_145b07090;
}
}   // namespace f4m_1417faf80
