// src/f4staging/f4blk_141740000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include <windows.h>

// @f4 0x14174d000
namespace f4m_14174d000 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

int64_t FUN_14174d000(int64_t argument1,uint8_t argument2)
{

  ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x10) + 0x28)))((uint64_t)(*(int64_t **)(argument1 + 0x10)), (uint64_t)(&argument2), (uint64_t)(1));
  return argument1;
}
}   // namespace f4m_14174d000

// @f4 0x14174d030
namespace f4m_14174d030 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_14174d830(void*);

void* FUN_14174d030(Object* apArg1)
{
    FUN_14174d830(apArg1->m10);
    return apArg1;
}
}   // namespace f4m_14174d030

// @f4 0x14174d060
namespace f4m_14174d060 {
extern uint8_t DAT_142c976ac;

struct WorkBuffer_14174d060 {
    uint8_t bytes[0x2730];
};

struct Owner_14174d060 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void FUN_1416547a0(void* buffer, uint32_t size, const uint8_t* data, int32_t value);
void FUN_14174d830(void* target, const void* buffer);

Owner_14174d060* FUN_14174d060(Owner_14174d060* owner, int16_t value)
{
    WorkBuffer_14174d060 buffer;
    FUN_1416547a0(&buffer, 0x2728, &DAT_142c976ac, value);
    FUN_14174d830(owner->unk10, &buffer);
    return owner;
}
}   // namespace f4m_14174d060

// @f4 0x14174d0b0
namespace f4m_14174d0b0 {
struct Self_14174d0b0 {
    uint64_t unk00;      
    uint64_t unk08;      
    void* unk10;         
};

extern uint8_t DAT_142c4bde0;

void FUN_1416547a0(void* buffer, uint32_t size, const void* data, uint16_t value);
void FUN_14174d830(void* target, const void* buffer);

Self_14174d0b0* FUN_14174d0b0(Self_14174d0b0* self, uint16_t value)
{
    uint8_t buffer[0x2728];
    FUN_1416547a0(buffer, sizeof(buffer), &DAT_142c4bde0, value);
    FUN_14174d830(self->unk10, buffer);
    return self;
}
}   // namespace f4m_14174d0b0

// @f4 0x14174d100
namespace f4m_14174d100 {
struct ParserContext_14174d100
{
    uint64_t unk00;
    uint64_t unk08;
    void* destination;
};

extern char DAT_142c976ac[];
void FUN_1416547a0(void*,unsigned int,const char*,void*);
void FUN_14174d830(void*,void*);

ParserContext_14174d100* FUN_14174d100(ParserContext_14174d100* context, uint32_t value)
{
    char buffer[0x2728];
    FUN_1416547a0((void*)buffer, sizeof(buffer), DAT_142c976ac, (void*)value);
    FUN_14174d830(context->destination, (void*)buffer);
    return context;
}
}   // namespace f4m_14174d100

// @f4 0x14174d150
namespace f4m_14174d150 {
struct ParserContext_14174d150
{
    uint64_t unk00;
    uint64_t unk08;
    void* destination;
};

extern char DAT_142c4bde0[];
void FUN_1416547a0(void*,unsigned int,const char*,void*);
void FUN_14174d830(void*,void*);

ParserContext_14174d150* FUN_14174d150(ParserContext_14174d150* context, uint32_t value)
{
    char buffer[0x2728];
    FUN_1416547a0((void*)buffer, sizeof(buffer), DAT_142c4bde0, (void*)value);
    FUN_14174d830(context->destination, (void*)buffer);
    return context;
}
}   // namespace f4m_14174d150

// @f4 0x14174d1a0
namespace f4m_14174d1a0 {
extern const char DAT_142c4c190[];
int FUN_1416547a0(char*,int,const char*,...); void FUN_14174d830(void*,void*);
void* FUN(void* self, float val);
void* FUN(void* self, float val)
{
    char buf[0x2730]; double d=val; FUN_1416547a0(buf,0x2728,DAT_142c4c190,d); FUN_14174d830(*(void**)((char*)self+0x10),buf); return self;
}
}   // namespace f4m_14174d1a0

// @f4 0x14174d200
namespace f4m_14174d200 {
extern char DAT_142c4c190[];
extern int FUN_1416547a0(char* buffer, int count, const char* format, ...);
extern void FUN_14174d830(void* writer, char* text);

class hkSimdFloat32 {
public:
    float value;
};

class hkReferencedObject {
public:
    uint64_t pad00[2];
};

class hkOstream : public hkReferencedObject {
public:
    void* m_writer;
    hkOstream& operator<<(hkSimdFloat32 const& f);
};

// src: PC_PDB_2019 0x14174d200
hkOstream& hkOstream::operator<<(hkSimdFloat32 const& f)
{
    char buf[0x2728];
    FUN_1416547a0(buf, 0x2728, DAT_142c4c190, (double)f.value);
    FUN_14174d830(m_writer, buf);
    return *this;
}
}   // namespace f4m_14174d200

// @f4 0x14174d260
namespace f4m_14174d260 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern char DAT_142dc3e50[];

class hkOstream
{
public:
    void printf(char const *, ...);
};

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

hkOstream& FUN_14174d260(hkOstream* object, const hkVector4f& vector)
{
    object->printf(DAT_142dc3e50, (double)vector.x, (double)vector.y, (double)vector.z, (double)vector.w);
    return *object;
}
}   // namespace f4m_14174d260

// @f4 0x14174d2c0
namespace f4m_14174d2c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern char DAT_142dc3e60[];

class hkOstream
{
public:
    void printf(char const *, ...);
};

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

hkOstream& FUN_14174d2c0(hkOstream* object, const hkVector4f& vector)
{
    object->printf(DAT_142dc3e60, (double)vector.x, (double)vector.y, (double)vector.z, (double)vector.w);
    return *object;
}
}   // namespace f4m_14174d2c0

// @f4 0x14174d320
namespace f4m_14174d320 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern char DAT_142dc3e70[];

class hkMatrix3f
{
public:
    float m[3][3];
};

class hkOstream
{
public:
    void printf(char const *,...);
};

hkOstream& FUN_14174d320(hkOstream* object, const hkMatrix3f& matrix)
{
    const float* element = &matrix.m[0][0] + 4;
    for (uint32_t row = 0; row < 3; ++row)
    {
        double a = element[0];
        double b = element[-4];
        double c = element[4];
        object->printf(DAT_142dc3e70, b, a, c);
        element = &element[1];
    }
    return *object;
}
}   // namespace f4m_14174d320

// @f4 0x14174d3a0
namespace f4m_14174d3a0 {
// src: PC_PDB_2019 0x14174d3a0
// hkOstream::operator<<(hkTransformf const&)
// Writes the rotation and then the translation of the transform.

class hkVector4f
{
public:
	float m_x;
	float m_y;
	float m_z;
	float m_w;
};

class hkMatrix3f
{
public:
	hkVector4f m_rows[3];   // 0x0
};

struct hkTransformf
{
	hkMatrix3f m_rotation;     // 0x0
	hkVector4f m_translation;  // 0x30
};

class hkOstream
{
public:
	hkOstream& operator<<(hkTransformf const& t);
	hkOstream& operator<<(hkMatrix3f const& m);
	hkOstream& operator<<(hkVector4f const& v);
};

hkOstream& hkOstream::operator<<(hkTransformf const& t)
{
	return *this << t.m_rotation << t.m_translation;
}
}   // namespace f4m_14174d3a0

// @f4 0x14174d3d0
namespace f4m_14174d3d0 {
struct hkSimdDouble64
{
    __m128d value;
};

struct hkRefPtr_hkStreamWriter
{
    uint64_t pad00[2];
};

class hkOstream
{
public:
    uint64_t pad00[2];
    hkRefPtr_hkStreamWriter m_writer;

    hkOstream& operator<<(hkSimdDouble64 const& f);
};

extern char DAT_142c4c190[];

extern "C" int __cdecl FUN_1416547a0(char* buffer, int size, const char* format, ...);
extern void FUN_14174d830(void* writer, const char* text);

// src: PC_PDB_2019 0x14174d3d0
hkOstream& hkOstream::operator<<(hkSimdDouble64 const& f)
{
    char buf[0x2728];
    __m128d v = f.value;
    FUN_1416547a0(buf, 0x2728, DAT_142c4c190, _mm_cvtsd_f64(v));
    FUN_14174d830(reinterpret_cast<void*>(m_writer.pad00[0]), buf);
    return *this;
}
}   // namespace f4m_14174d3d0

// @f4 0x14174d420
namespace f4m_14174d420 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4d
{
public:
    double x;
    double y;
    double z;
    double w;
};

class hkOstream
{
public:
    void printf(char const *, ...);
};

hkOstream& FUN_14174d420(hkOstream* object, hkVector4d const& vector)
{
    object->printf("[%g,%g,%g,%g]", vector.x, vector.y, vector.z, vector.w);
    return *object;
}
}   // namespace f4m_14174d420

// @f4 0x14174d470
namespace f4m_14174d470 {
class hkQuaterniond {
public:
    double m_x, m_y, m_z, m_w;
};

class hkOstream {
public:
    hkOstream& operator<<(const hkQuaterniond& q);
    void printf(const char* format, ...);

    void* m_pad[2];
    void* m_writer;
};

// src: PC_PDB_2019 0x14174d470
hkOstream& hkOstream::operator<<(const hkQuaterniond& q)
{
    printf("[%f,%f,%f,(%f)]", q.m_x, q.m_y, q.m_z, q.m_w);
    return *this;
}
}   // namespace f4m_14174d470

// @f4 0x14174d550
namespace f4m_14174d550 {
// src: PC_PDB_2019 0x14174d550
// hkOstream::operator<<(hkTransformd const&)
// Writes the rotation and then the translation of the transform.

class hkVector4d
{
public:
	double m_x;
	double m_y;
	double m_z;
	double m_w;
};

class hkMatrix3d
{
public:
	hkVector4d m_rows[3];   // 0x0
};

struct hkTransformd
{
	hkMatrix3d m_rotation;     // 0x0
	hkVector4d m_translation;  // 0x30
};

class hkOstream
{
public:
	hkOstream& operator<<(hkTransformd const& t);
	hkOstream& operator<<(hkMatrix3d const& m);
	hkOstream& operator<<(hkVector4d const& v);
};

hkOstream& hkOstream::operator<<(hkTransformd const& t)
{
	return *this << t.m_rotation << t.m_translation;
}
}   // namespace f4m_14174d550

// @f4 0x14174d580
namespace f4m_14174d580 {
extern const char DAT_142dc3e40[];

struct Context_14174d580
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void FUN_1416547a0(void* buffer, unsigned int size, const char* format, void* arg);
void FUN_14174d830(void* owner, void* buffer);

Context_14174d580* FUN_14174d580(Context_14174d580* context, void* arg)
{
    char buffer[0x2750 - 0x28];

    FUN_1416547a0(buffer, sizeof(buffer), DAT_142dc3e40, arg);
    FUN_14174d830(context->unk10, buffer);

    return context;
}
}   // namespace f4m_14174d580

// @f4 0x14174d5d0
namespace f4m_14174d5d0 {
extern const char DAT_142dc3e48[];

struct Context_14174d5d0
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void FUN_1416547a0(void* buffer, unsigned int size, const char* format, void* arg);
void FUN_14174d830(void* owner, void* buffer);

Context_14174d5d0* FUN_14174d5d0(Context_14174d5d0* context, void* arg)
{
    char buffer[0x2750 - 0x28];

    FUN_1416547a0(buffer, sizeof(buffer), DAT_142dc3e48, arg);
    FUN_14174d830(context->unk10, buffer);

    return context;
}
}   // namespace f4m_14174d5d0

// @f4 0x14174d6a0
namespace f4m_14174d6a0 {
struct PrintTarget_14174d6a0
{
    uint64_t unk00;
    uint64_t unk08;
    void* printer;
};

struct Printer_14174d6a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(const char* text, uint32_t length);
};

struct PrintArgs_14174d6a0
{
    const char* text;
    uint32_t length;
};

struct Wrapper_14174d6a0
{
    uint64_t unk00;
    uint64_t unk08;
    PrintTarget_14174d6a0* target;
};

static inline void printNull_14174d6a0(Printer_14174d6a0* printer)
{
    printer->unk28("(null)", 6);
}

Wrapper_14174d6a0* FUN_14174d6a0(Wrapper_14174d6a0* wrapper, PrintArgs_14174d6a0* args)
{
    Printer_14174d6a0* printer = (Printer_14174d6a0*)*(void**)((char*)wrapper + 0x10);
    const char* text = args->text;

    if (text != 0)
    {
        printer->unk28(text, args->length - 1);
    }
    else
    {
        printNull_14174d6a0(printer);
    }

    return wrapper;
}
}   // namespace f4m_14174d6a0

// @f4 0x14174d6f0
namespace f4m_14174d6f0 {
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


void FUN_14174d6f0(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace f4m_14174d6f0

// @f4 0x14174d710
namespace f4m_14174d710 {
namespace hkString
{
    int vsnprintf(char* buf, int len, const char* fmt, void* args);
}

class hkStreamWriter;
void FUN_14174d830(hkStreamWriter* writer, const char* str);

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;      // 0x08
};

class hkOstream : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x14174d710
    void printf(const char* fmt, ...);

    hkStreamWriter* m_writer;           // 0x10
};

void hkOstream::printf(const char* fmt, ...)
{
    char buf[10024];
    va_list args;
    va_start(args, fmt);
    hkString::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    FUN_14174d830(m_writer, buf);
}
}   // namespace f4m_14174d710

// @f4 0x14174d790
namespace f4m_14174d790 {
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

class hkOstream : public hkReferencedObject
{
public:
    void setStreamWriter(hkStreamWriter* newWriter);


    hkRefPtr<hkStreamWriter> m_writer;
};

// src: PC_PDB_2019 0x14174d790
void hkOstream::setStreamWriter(hkStreamWriter* newWriter)
{
    m_writer = newWriter;
}
}   // namespace f4m_14174d790

// @f4 0x14174d820
namespace f4m_14174d820 {
extern unsigned char DAT_145b06b10[];

void* FUN_14174d820()
{
    return DAT_145b06b10;
}
}   // namespace f4m_14174d820

// @f4 0x14174d830
namespace f4m_14174d830 {
int FUN_1416549e0(const char* text);

struct hkOStream_14174d830
{
    uint8_t pad00[0x28];
    void (*write)(void* stream, const char* text, int length);
};

struct hkOStreamVtable_14174d830
{
    hkOStream_14174d830* vtable;
};

// src: PC_PDB_2019 0x14174d830
void writeString(hkOStreamVtable_14174d830* sb, const char* s)
{
    if (s != 0)
    {
        hkOStream_14174d830* stream = sb->vtable;
        int length = FUN_1416549e0(s);
        stream->write(sb, s, length);
    }
    else
    {
        sb->vtable->write(sb, "(null)", 6);
    }
}
}   // namespace f4m_14174d830

// @f4 0x14174d900
namespace f4m_14174d900 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

enum hkResult
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkArrayBaseChar
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
};

template <class T, class A>
class hkArray : public hkArrayBaseChar
{
};

class hkStreamWriter
{
public:
    void** m_vtable;
    int m_flags;
    int m_pad0c;
};

class hkArrayStreamWriter : public hkStreamWriter
{
public:
    enum ArrayOwnership
    {
        ARRAY_OWNERSHIP_NONE,
        ARRAY_OWNERSHIP_OWNS
    };

    hkArrayStreamWriter(hkArray<char, hkContainerHeapAllocator>* arr, ArrayOwnership o);

    hkArrayBaseChar* m_arr;
    hkMemoryAllocator* m_allocator;
    int m_offset;
    ArrayOwnership m_ownerShip;
};

extern hkMemoryAllocator DAT_14382a4d0;
extern void* DAT_142dc3dc8[];
extern "C" void FUN_1414d7140(hkResult* result, hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

// src: PC_PDB_2019 0x14174d900
hkArrayStreamWriter::hkArrayStreamWriter(hkArray<char, hkContainerHeapAllocator>* arr, ArrayOwnership o)
{
    m_flags = 0xffff0001;
    m_arr = arr;
    m_vtable = (void**)DAT_142dc3dc8;
    m_allocator = &DAT_14382a4d0;
    int size = arr->m_size;
    m_ownerShip = o;
    m_offset = size;
    int wanted = arr->m_size;
    int capacity = arr->m_capacityAndFlags;
    wanted++;
    capacity &= 0x3fffffff;
    if (capacity < wanted) {
        int doubled = capacity + capacity;
        if (wanted < doubled)
            wanted = doubled;
        hkResult result;
        FUN_1414d7140(&result, DAT_14382a4d0, arr, wanted, 1);
    }
    hkArrayBaseChar* array = m_arr;
    array->m_data[array->m_size] = 0;
}
}   // namespace f4m_14174d900

// @f4 0x14174d9a0
namespace f4m_14174d9a0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_14174d9a0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14174d9a0();
};

hkRefPtr_14174d9a0::~hkRefPtr_14174d9a0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_14174d9a0

// @f4 0x14174da00
namespace f4m_14174da00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc];
    int m24; // +0x24
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dc3dc8[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_14174da00(Object* apArg1)
{
    apArg1->m0 = DAT_142dc3dc8;
    if (apArg1->m24 == 0)
    {
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m10;
            TlsGetValue(DAT_145b02960)->m58->vf2(value, 0x10);
            apArg1->m0 = DAT_142c4a7c0;
            return DAT_142c4a7c0;
        }
        apArg1->m0 = DAT_142c4a7c0;
        return DAT_142c4a7c0;
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14174da00

// @f4 0x14174da80
namespace f4m_14174da80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dc3d58[];
void FUN_1418e2ac0(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_14174da80(Object* apArg1)
{
    apArg1->m0 = DAT_142dc3d58;
    if (apArg1->m18 == 0)
    {
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m10;
            FUN_1418e2ac0(apArg1->m10);
            TlsGetValue(DAT_145b02960)->m58->vf2(value, 0x20);
            apArg1->m0 = DAT_142c4a7c0;
            return DAT_142c4a7c0;
        }
        apArg1->m0 = DAT_142c4a7c0;
        return DAT_142c4a7c0;
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14174da80

// @f4 0x14174db10
namespace f4m_14174db10 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_14174db10(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14174db10

// @f4 0x14174db40
namespace f4m_14174db40 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_14174db40(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14174db40

// @f4 0x14174db70
namespace f4m_14174db70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_14174db70(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_14174db70

// @f4 0x14174dbb0
namespace f4m_14174dbb0 {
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

void FUN_14174dbb0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14174dbb0

// @f4 0x14174dc00
namespace f4m_14174dc00 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_14174dc00(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_14174dc00

// @f4 0x14174dc40
namespace f4m_14174dc40 {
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

void FUN_14174dc40(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14174dc40

// @f4 0x14174dc90
namespace f4m_14174dc90 {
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

void FUN_14174dc90(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14174dc90

// @f4 0x14174dce0
namespace f4m_14174dce0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_14174dce0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14174dce0
template <>
void hkRefPtr<Obj_14174dce0>::operator=(Obj_14174dce0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14174dce0

// @f4 0x14174dd70
namespace f4m_14174dd70 {
// src: reasoned 0x14174dd70
class hkRefObj {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void deleteThisInternal();
    long m_refDword;
    void removeReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThisInternal();
        }
    }
};
struct hkRefNew_x { hkRefObj* m_pntr; };
struct hkRefPtr_x { hkRefObj* m_pntr; };
void FUN_14174dd70(hkRefPtr_x* self, hkRefNew_x e)
{
    hkRefObj* old = self->m_pntr;
    if (old) {
        old->removeReference();
    }
    self->m_pntr = e.m_pntr;
}
}   // namespace f4m_14174dd70

// @f4 0x14174de40
namespace f4m_14174de40 {
struct ThreadData_14174de40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* allocator;
};

struct Object_14174de40 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t flags);
};

extern uint32_t DAT_145b02960;

void* FUN_14174de40(void* ptr, uint8_t flags)
{
    if ((flags & 1) != 0 && ptr != 0) {
        ThreadData_14174de40* threadData = (ThreadData_14174de40*)TlsGetValue(DAT_145b02960);
        Object_14174de40* allocator = (Object_14174de40*)threadData->allocator;
        allocator->unk10(ptr, 0x10);
    }
    return ptr;
}
}   // namespace f4m_14174de40

// @f4 0x14174de80
namespace f4m_14174de80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14174da00(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14174de80(hkObj* self, uint32_t flags) {
    FUN_14174da00(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14174de80

// @f4 0x14174dee0
namespace f4m_14174dee0 {
extern uint32_t DAT_145b02960;

void FUN_1418e2ac0(void* object);

struct TlsContext_14174dee0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_14174dee0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    TlsContext_14174dee0* context;
};

void* FUN_14174dee0(void* object, uint32_t flags)
{
    FUN_1418e2ac0(object);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsBlock_14174dee0* tls = (TlsBlock_14174dee0*)TlsGetValue(DAT_145b02960);
        tls->context->unk10(object, 0x20);
    }

    return object;
}
}   // namespace f4m_14174dee0

// @f4 0x14174df30
namespace f4m_14174df30 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void FUN_14174da80(hkReferencedObject* self);

void* FUN_14174df30(hkReferencedObject* self, unsigned int flags)
{
    FUN_14174da80(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_14174df30

// @f4 0x14174df90
namespace f4m_14174df90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14174ceb0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14174df90(hkObj* self, uint32_t flags) {
    FUN_14174ceb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14174df90

// @f4 0x14174dff0
namespace f4m_14174dff0 {
extern unsigned char DAT_145b07b60[];

void* FUN_14174dff0()
{
    return DAT_145b07b60;
}
}   // namespace f4m_14174dff0
