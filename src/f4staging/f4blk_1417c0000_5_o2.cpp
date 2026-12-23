// src/f4staging/f4blk_1417c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <algorithm>

// @f4 0x1417c5180
namespace f4m_1417c5180 {
// src: PC_PDB_2019 0x1417c5180

class hkClassMember {
public:
    enum Type {
        TYPE_VOID = 0
    };

    struct TypeProperties {
        unsigned char m_type;
        char m_pad[7];
        const char* m_name;
        short m_size;
        short m_align;
    };

    static TypeProperties const& getClassMemberTypeProperties(Type type);
};

extern hkClassMember::TypeProperties DAT_143830090[];

hkClassMember::TypeProperties const& hkClassMember::getClassMemberTypeProperties(Type type) {
    return DAT_143830090[type];
}
}   // namespace f4m_1417c5180

// @f4 0x1417c51a0
namespace f4m_1417c51a0 {
// src: PC_PDB_2019 0x1417c51a0
bool FUN_1417c51a0(int type)
{
    return type == 0 || type == 1 || type == 2 || type == 3 || type == 4 ||
           type == 5 || type == 6 || type == 7 || type == 8 || type == 9 ||
           type == 10 || type == 11 || type == 12 || type == 13 || type == 14 ||
           type == 15 || type == 16 || type == 17 || type == 18 || type == 19 ||
           type == 28 || type == 29 || type == 30 || type == 32 || type == 33;
}
}   // namespace f4m_1417c51a0

// @f4 0x1417c51d0
namespace f4m_1417c51d0 {
extern void* DAT_143830090;
void FUN_14175bb70(void* buffer, void* name);
void FUN_14175c1a0(void* buffer, const char* format, void* name, int index);

void FUN_1417c51d0(int index, int kind, void* buffer)
{
    if (kind == 0)
    {
        void* name = ((void**)&DAT_143830090)[index * 3 + 1];
        return FUN_14175bb70(buffer, name);
    }

    void* name = ((void**)&DAT_143830090)[index * 3 + 1];
    return FUN_14175c1a0(buffer, "%s[%i]", name, kind);
}
}   // namespace f4m_1417c51d0

// @f4 0x1417c5220
namespace f4m_1417c5220 {
namespace hkClassMember {
enum Type : int {
    TYPE_VOID,
    TYPE_BOOL,
    TYPE_CHAR,
    TYPE_INT
};
}

// src: PC_PDB_2019 0x1417c5220
struct hkEnumByte {
    unsigned char m_storage;
};

// hkEnum<hkClassMember::Type, unsigned char>::hkEnum(hkClassMember::Type e)
hkEnumByte* FUN_1417c5220(hkEnumByte* self, hkClassMember::Type e) {
    self->m_storage = static_cast<unsigned char>(e);
    return self;
}
}   // namespace f4m_1417c5220

// @f4 0x1417c5230
namespace f4m_1417c5230 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Flags {
    uint16_t unknown000;
};

bool FUN_1417c5230(const Flags* object, uint16_t mask)
{
    return (object->unknown000 & mask) == mask;
}
}   // namespace f4m_1417c5230

// @f4 0x1417c5240
namespace f4m_1417c5240 {
// Tests a 16-bit flag word against a mask: returns the bits of aMask that are set.
uint32_t FUN_1417c5240(const uint16_t* apFlags, uint16_t aMask)
{
    return *apFlags & aMask;
}
}   // namespace f4m_1417c5240

// @f4 0x1417c5250
namespace f4m_1417c5250 {
template<class Enum, class Storage> class hkFlags { public: Storage value; };
class hkClassMember { public:
 enum FlagValues { FLAG_NONE = 0 };
 const char* m_name; const void* m_class; const void* m_enum;
 unsigned char m_type, m_subtype; short m_cArraySize;
 hkFlags<FlagValues,unsigned short> m_flags; unsigned short m_offset;
 const hkFlags<FlagValues,unsigned short>& getFlags() const;
};
// src: PC_PDB_2019 0x1417c5250
const hkFlags<hkClassMember::FlagValues,unsigned short>& hkClassMember::getFlags() const { return m_flags; }
}   // namespace f4m_1417c5250

// @f4 0x1417c5260
namespace f4m_1417c5260 {
// Havok's yes/no answer: a class so that it is returned through a buffer.
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

class hkResult
{
public:
    hkResult(hkResultEnum eResult) : m_enum(eResult) {}
    hkResult(const hkResult& arOther) : m_enum(arOther.m_enum) {}

    hkResultEnum m_enum;             // 0x00
};

// One named value of an enum class.
struct Item
{
    int m_value;                     // 0x00
    int m_pad;                       // 0x04
    const char* m_name;              // 0x08
};

// src: PC_PDB_2019 0x1417c5260 (Havok/Base/Reflection/hkClassEnum.cpp)
class hkClassEnum
{
public:
    hkResult getNameOfValue(int val, const char** name) const;

    const char* m_name;              // 0x00
    const Item* m_items;             // 0x08
    int m_numItems;                  // 0x10
    void* m_pAttributes;             // 0x18
    uint32_t m_uiFlags;              // 0x20
};

// Looks the value up and hands back its name.
hkResult hkClassEnum::getNameOfValue(int val, const char** name) const
{
    for (int i = 0; i < m_numItems; ++i)
    {
        if (m_items[i].m_value == val)
        {
            *name = m_items[i].m_name;
            return HK_SUCCESS;
        }
    }

    return HK_FAILURE;
}
}   // namespace f4m_1417c5260

// @f4 0x1417c52d0
namespace f4m_1417c52d0 {
// hkClassEnum::getValueOfName
// src: PC_PDB_2019 0x1417c52d0

class hkClassEnum {
public:
    class Item {
    public:
        const char* getName() const { return m_name; }
        int getValue() const { return m_value; }

    private:
        int m_value;         // 00
        const char* m_name;  // 08
    };

    hkResult getValueOfName(const char* name, int* val) const;

private:
    const char* m_name;         // 00
    const class Item* m_items;  // 08
    int m_numItems;             // 10
};

hkResult hkClassEnum::getValueOfName(const char* name, int* val) const
{
    for (int i = 0; i < m_numItems; ++i) {
        if (hkString::strCasecmp(name, m_items[i].getName()) == 0) {
            *val = m_items[i].getValue();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
}   // namespace f4m_1417c52d0

// @f4 0x1417c5370
namespace f4m_1417c5370 {
// src: PC_PDB_2019 0x1417c5370
// Havok/Common/Base/Reflection/hkClassEnum.cpp

enum hkResultEnum
{
    HK_RESULT_SUCCESS = 0,
    HK_RESULT_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
    hkResult(hkResultEnum e) : m_enum(e) {}
    operator hkResultEnum() const { return m_enum; }
};

struct hkContainerHeapAllocator {};
class hkMemoryAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

extern "C" hkMemoryAllocator DAT_14382a4d0;

template <typename T, typename Alloc>
class hkArray
{
public:
    T*            m_data;
    int           m_size;
    unsigned int  m_capacityAndFlags;

    void clear() { m_size = 0; }

    void pushBack(const T& value)
    {
        if (m_size == (int)(m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
        m_data[m_size++] = value;
    }
};

class hkCustomAttributes;

class hkClassEnum
{
public:
    struct Item
    {
        int         m_value;
        const char* m_name;
    };

    hkResult decomposeFlags(int flagValue, hkArray<const char*, hkContainerHeapAllocator>& bitsOut, int& bitsOver) const;

private:
    const char*           m_name;
    const Item*           m_items;
    int                   m_numItems;
    hkCustomAttributes*   m_attributes;
    unsigned int          m_flags;
};

hkResult hkClassEnum::decomposeFlags(int flagValue, hkArray<const char*, hkContainerHeapAllocator>& bitsOut, int& bitsOver) const
{
    bitsOut.clear();

    for (int i = m_numItems - 1; i >= 0; --i)
    {
        if (flagValue == 0)
            break;

        const Item& item = m_items[i];
        int iValue = item.m_value;

        if ((iValue & flagValue) == iValue)
        {
            const char* pName = item.m_name;
            bitsOut.pushBack(pName);
            flagValue &= ~iValue;
        }
    }

    bitsOver = flagValue;
    return hkResult(flagValue == 0 ? HK_RESULT_SUCCESS : HK_RESULT_FAILURE);
}
}   // namespace f4m_1417c5370

// @f4 0x1417c5450
namespace f4m_1417c5450 {
struct CrcWriter_1417c5450
{
    void* unk00;                      
    uint32_t unk08;                   
    uint32_t unk0c;                   
    uint32_t crc;                     
};

extern void* DAT_142dbc708[];

void FUN_1417c5490(void* data, CrcWriter_1417c5450* writer);

uint32_t FUN_1417c5450(void* data)
{
    CrcWriter_1417c5450 writer;
    writer.unk08 = 0xffff0001;
    writer.unk00 = DAT_142dbc708;
    writer.crc = 0xffffffff;
    FUN_1417c5490(data, &writer);
    return ~writer.crc;
}
}   // namespace f4m_1417c5450

// @f4 0x1417c5490
namespace f4m_1417c5490 {
extern uint64_t FUN_1416549e0(uint64_t);
extern void FUN_1417c5600(uint64_t, uint64_t, uint64_t);
extern void FUN_1417c58a0(uint64_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5ea0(uint64_t, uint64_t, uint32_t);

void FUN_1417c5490(uint64_t *argument1,uint64_t argument2)
{
  int value1;
  uint64_t value2;
  int64_t value3;
  uint32_t value4;
  int64_t value5;
  int64_t value6;
  uint8_t buffer38 [32];

  FUN_1417c5600((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0));
  value2 = *argument1;
  value4 = (uint32_t)FUN_1416549e0((uint64_t)(value2));
  FUN_1417c5ea0((uint64_t)(buffer38), (uint64_t)(value2), (uint32_t)(value4));
  value1 = *(int *)(argument1 + 2);
  value6 = (int64_t)value1;
  if (0 < value1) {
    value5 = 0;
    do {
      value3 = argument1[1];
      value2 = *(uint64_t *)(value3 + 8 + value5);
      value4 = (uint32_t)FUN_1416549e0((uint64_t)(value2));
      FUN_1417c5ea0((uint64_t)(buffer38), (uint64_t)(value2), (uint32_t)(value4));
      FUN_1417c59e0((uint64_t)(buffer38), (uint32_t)(*(uint32_t *)(value3 + value5)));
      value5 = value5 + 0x10;
      value6 = value6 + -1;
    } while (value6 != 0);
  }
  FUN_1417c59e0((uint64_t)(buffer38), (uint32_t)(value1));
  FUN_1417c58a0((uint64_t)(buffer38));
  return;
}
}   // namespace f4m_1417c5490

// @f4 0x1417c55a0
namespace f4m_1417c55a0 {
// FUN_1417c55a0: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_1417c55a0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417c55a0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417c55a0(const uint64_t& t);
}   // namespace f4m_1417c55a0

// @f4 0x1417c5600
namespace f4m_1417c5600 {
class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(hkStreamWriter* sw, hkBool bs);

private:
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

// src: PC_PDB_2019 0x1417c5600
hkOArchive::hkOArchive(hkStreamWriter* sw, hkBool bs) : m_writer(sw), m_byteSwap(bs)
{
}
}   // namespace f4m_1417c5600

// @f4 0x1417c57e0
namespace f4m_1417c57e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};


extern int DAT_145b02960;
extern unsigned char DAT_142dc75a8[];
void* FUN_14174d900(void*, void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int, void*, unsigned char);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* FUN_1417c57e0(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dc75a8;
    (&apArg1->m10)[0] = 0;
    apArg1->m18 = apArg3;
    Object2* result = (Object2*)(TlsGetValue(DAT_145b02960, apArg2, apArg3));
    void* result2 = result->m58->vf1(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = FUN_14174d900(result2, apArg2, 0 + 1);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && (void*)apArg1->m10 != (void*)value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace f4m_1417c57e0

// @f4 0x1417c5920
namespace f4m_1417c5920 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};
class hkStreamWriter : public hkReferencedObject {
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int write(const void* buf, int nbytes);
};
template <class T> class hkRefPtr { public: T* operator->() const { return m_pntr; } T* m_pntr; };
class hkOArchive : public hkReferencedObject {
public:
    void write8u(uint8_t u);
    hkRefPtr<hkStreamWriter> m_writer;   // 10
    bool m_byteSwap;                     // 18
};

// src: PC_PDB_2019 0x1417c5920
void hkOArchive::write8u(uint8_t u) {
    m_writer->write(&u, 1);
}
}   // namespace f4m_1417c5920

// @f4 0x1417c5950
namespace f4m_1417c5950 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void FUN_1417c5950(int64_t argument1,uint8_t argument2)
{

  ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x10) + 0x28)))((uint64_t)(*(int64_t **)(argument1 + 0x10)), (uint64_t)(&argument2), (uint64_t)(1));
  return;
}
}   // namespace f4m_1417c5950

// @f4 0x1417c5980
namespace f4m_1417c5980 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const *, int, int);
};

void FUN_1417c5980(hkOArchive* archive, uint16_t value)
{
    archive->writeArrayGeneric(&value, 2, 1);
}
}   // namespace f4m_1417c5980

// @f4 0x1417c59b0
namespace f4m_1417c59b0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const *, int, int);
};

void FUN_1417c59b0(hkOArchive* archive, uint16_t value)
{
    archive->writeArrayGeneric(&value, 2, 1);
}
}   // namespace f4m_1417c59b0

// @f4 0x1417c59e0
namespace f4m_1417c59e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const * data, int count, int size);
};

void FUN_1417c59e0(hkOArchive * object, int value)
{
    object->writeArrayGeneric(&value, 4, 1);
}
}   // namespace f4m_1417c59e0

// @f4 0x1417c5a10
namespace f4m_1417c5a10 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const * data, int count, int size);
};

void FUN_1417c5a10(hkOArchive * object, int value)
{
    object->writeArrayGeneric(&value, 4, 1);
}
}   // namespace f4m_1417c5a10

// @f4 0x1417c5a40
namespace f4m_1417c5a40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const* data, int count, int elementSize);
};

void FUN_1417c5a40(void* object, void const* value)
{
    ((hkOArchive*)object)->writeArrayGeneric(&value, 8, 1);
}
}   // namespace f4m_1417c5a40

// @f4 0x1417c5a70
namespace f4m_1417c5a70 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const* data, int count, int elementSize);
};

void FUN_1417c5a70(void* object, void const* value)
{
    ((hkOArchive*)object)->writeArrayGeneric(&value, 8, 1);
}
}   // namespace f4m_1417c5a70

// @f4 0x1417c5aa0
namespace f4m_1417c5aa0 {
void FUN_1417c5ca0(void*,double*,int,int);

void FUN_1417c5aa0(void* owner, float value)
{
    FUN_1417c5ca0(owner, (double*)&value, 4, 1);
}
}   // namespace f4m_1417c5aa0

// @f4 0x1417c5ad0
namespace f4m_1417c5ad0 {
void FUN_1417c5ca0(void* owner, double* value, int count, int flags);

void FUN_1417c5ad0(void* owner, double value)
{
    FUN_1417c5ca0(owner, &value, 8, 1);
}
}   // namespace f4m_1417c5ad0

// @f4 0x1417c5b60
namespace f4m_1417c5b60 {
void FUN_1417c5ca0(void*, void*, int, int);

void FUN_1417c5b60(void* apArg1, void* apArg2, int apArg3)
{
    FUN_1417c5ca0(apArg1, apArg2, 2, apArg3);
}
}   // namespace f4m_1417c5b60

// @f4 0x1417c5b80
namespace f4m_1417c5b80 {
void FUN_1417c5ca0(void*, void*, int, int);

void FUN_1417c5b80(void* apArg1, void* apArg2, int apArg3)
{
    FUN_1417c5ca0(apArg1, apArg2, 4, apArg3);
}
}   // namespace f4m_1417c5b80

// @f4 0x1417c5ba0
namespace f4m_1417c5ba0 {
void FUN_1417c5ca0(void*, void*, int, int);

void FUN_1417c5ba0(void* apArg1, void* apArg2, int apArg3)
{
    FUN_1417c5ca0(apArg1, apArg2, 4, apArg3);
}
}   // namespace f4m_1417c5ba0

// @f4 0x1417c5bc0
namespace f4m_1417c5bc0 {
void FUN_1417c5ca0(void*, void*, int, int);

void FUN_1417c5bc0(void* apArg1, void* apArg2, int apArg3)
{
    FUN_1417c5ca0(apArg1, apArg2, 8, apArg3);
}
}   // namespace f4m_1417c5bc0

// @f4 0x1417c5be0
namespace f4m_1417c5be0 {
void FUN_1417c5ca0(void*, void*, int, int);

void FUN_1417c5be0(void* apArg1, void* apArg2, int apArg3)
{
    FUN_1417c5ca0(apArg1, apArg2, 8, apArg3);
}
}   // namespace f4m_1417c5be0

// @f4 0x1417c5c00
namespace f4m_1417c5c00 {
void FUN_1417c5ca0(void*, void*, int, int);

void FUN_1417c5c00(void* apArg1, void* apArg2, int apArg3)
{
    FUN_1417c5ca0(apArg1, apArg2, 4, apArg3);
}
}   // namespace f4m_1417c5c00

// @f4 0x1417c5c20
namespace f4m_1417c5c20 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    long m_refAndSize;
};

class hkStreamWriter;

class hkOArchive : public hkReferencedObject
{
public:
    void FUN_1417c5aa0(float f);
    void writeArrayFloat32(const double* array, int nelem);
    hkStreamWriter* m_writer;   // 0x10
    char m_byteSwap;            // 0x18
};

// src: PC_PDB_2019 0x1417c5c20
void hkOArchive::writeArrayFloat32(const double* array, int nelem)
{
    for (int i = 0; i < nelem; i++)
        FUN_1417c5aa0((float)array[i]);
}
}   // namespace f4m_1417c5c20

// @f4 0x1417c5ca0
namespace f4m_1417c5ca0 {
class hkOArchive : public hkReferencedObject
{
public:
    void writeArrayGeneric(const void* ptr, int elemSize, int arraySize);
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

// Byte copy with an int count; the game calls it at this address, which the symbol map does not tie to hkString::memCpy.
void FUN_1416550a0(void* dst, const void* src, int nbytes);

// src: PC_PDB_2019 0x1417c5ca0
void hkOArchive::writeArrayGeneric(const void* ptr, int elemSize, int arraySize)
{
    if (!m_byteSwap)
    {
        m_writer->write(ptr, elemSize * arraySize);
    }
    else
    {
        hkUint8 buf[512]; // Scratch buffer for byte-swapped output.
        const hkUint8* source = static_cast<const hkUint8*>(ptr);
        int remaining = elemSize * arraySize;
        const int capacity = sizeof(buf);
        int bytes = capacity;
        int elements = bytes / elemSize;
        const int tail = remaining % capacity;
        const int tailElements = tail / elemSize;

        while (remaining > 0)
        {
            if (remaining < capacity)
            {
                bytes = tail;
                elements = tailElements;
            }

            FUN_1416550a0(buf, source, bytes);
            switch (elemSize)
            {
            case 2:
            {
                hkUint8* element = buf;
                for (int i = 0; i < elements; ++i)
                {
                    std::swap(element[0], element[1]);
                    element += 2;
                }
                break;
            }
            case 4:
            {
                hkUint8* element = buf;
                for (int i = 0; i < elements; ++i)
                {
                    std::swap(element[0], element[3]);
                    std::swap(element[1], element[2]);
                    element += 4;
                }
                break;
            }
            case 8:
            {
                hkUint8* element = buf;
                for (int i = 0; i < elements; ++i)
                {
                    std::swap(element[0], element[7]);
                    std::swap(element[1], element[6]);
                    std::swap(element[2], element[5]);
                    std::swap(element[3], element[4]);
                    element += 8;
                }
                break;
            }
            }
            m_writer->write(buf, bytes);
            source += bytes;
            remaining -= bytes;
        }
    }
}
}   // namespace f4m_1417c5ca0

// @f4 0x1417c5ea0
namespace f4m_1417c5ea0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void FUN_1417c5ea0(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace f4m_1417c5ea0

// @f4 0x1417c5ec0
namespace f4m_1417c5ec0 {
// src: PC_PDB_2019 0x1417c5ec0  hkOArchive::setByteSwap
struct hkOArchive
{
    uint8_t pad0[0x18];       // 0x00
    uint8_t byteSwap;         // 0x18
    void setByteSwap(int on);
};

void hkOArchive::setByteSwap(int on)
{
    byteSwap = (uint8_t)on;
}
}   // namespace f4m_1417c5ec0

// @f4 0x1417c5ed0
namespace f4m_1417c5ed0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_1417c5ed0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m18;
    return apArg2;
}
}   // namespace f4m_1417c5ed0

// @f4 0x1417c5ee0
namespace f4m_1417c5ee0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* FUN_1417c5ee0(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf4(apArg2);
    return apArg2;
}
}   // namespace f4m_1417c5ee0

// @f4 0x1417c5f10
namespace f4m_1417c5f10 {
// FUN_1417c5f10: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1417c5f10(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1417c5f10

// @f4 0x1417c5f20
namespace f4m_1417c5f20 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkStreamWriter : public hkReferencedObject
{
};

class hkOArchive : public hkReferencedObject
{
public:
    void setStreamWriter(hkStreamWriter* newWriter);


    hkRefPtr<hkStreamWriter> m_writer;
};

// src: PC_PDB_2019 0x1417c5f20
void hkOArchive::setStreamWriter(hkStreamWriter* newWriter)
{
    m_writer = newWriter;
}
}   // namespace f4m_1417c5f20

// @f4 0x1417c5fc0
namespace f4m_1417c5fc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1417c5fc0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417c5fc0
