// src/f4staging/f4blk_1422a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1422a6050
namespace f4m_1422a6050 {
namespace Scaleform
{
template <typename T>
struct ArrayDefaultPolicy
{
};

template <typename T, int SID = 2, typename Alloc = ArrayDefaultPolicy<T> >
struct ArrayLH_POD
{
    T* Data;
    size_t Size;
    size_t Capacity;

    size_t GetSize() const
    {
        return Size;
    }
};

namespace GFx
{
namespace AS3
{
struct CheckResult
{
    bool Result;

    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    virtual ~Object() {}

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
} // namespace fl

namespace fl_utils
{
class ByteArray : public fl::Object
{
public:
    enum EncodingType
    {
        encAMF0 = 0,
        encAMF3 = 3
    };

    enum EndianType
    {
        endianBig = 0,
        endianLittle = 1
    };

    void readUnsignedShort(unsigned long& result);

protected:
    void ThrowEOFError();

    CheckResult Read(void* dest, unsigned long buffSize)
    {
        if (Position + buffSize > Data.GetSize())
        {
            ThrowEOFError();
            return false;
        }
        memcpy(dest, Data.Data + Position, buffSize);
        Position += buffSize;
        return true;
    }

    unsigned short ReadU16()
    {
        unsigned short v;
        if (Read(&v, sizeof(v)))
        {
            if (Endian != endianLittle)
                v = static_cast<unsigned short>((v << 8) | (v >> 8));
        }
        return v;
    }

private:
    unsigned long Encoding : 3;
    unsigned long Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy<unsigned char> > Data;
};
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422a6050
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUnsignedShort(unsigned long& result)
{
    result = ReadU16();
}
}   // namespace f4m_1422a6050

// @f4 0x1422a60b0
namespace f4m_1422a60b0 {
struct Record_1422a60b0
{
    unsigned char unknown[0x58];
    unsigned value;
};

void FUN_1422a60b0(const Record_1422a60b0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a60b0

// @f4 0x1422a60c0
namespace f4m_1422a60c0 {
struct Record_1422a60c0
{
    unsigned char unknown[0x58];
    unsigned value;
};

void FUN_1422a60c0(Record_1422a60c0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_1422a60c0

// @f4 0x1422a60d0
namespace f4m_1422a60d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
    uint8_t pad30[0x2c];
    int m5c; // +0x5c
    uint8_t pad60[0x8];
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual int vf8();
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0x2d0];
    Object5* m2d0; // +0x2d0
};

struct Object5
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1420fe9e0(void*, int);
void FUN_14210ec90(void*);

int FUN_1422a60d0(Object* apArg1)
{
    if (apArg1->m68 != 0)
    {
        unsigned char result = apArg1->m68->vf3();
        if (result != 0)
        {
            void* value2 = apArg1->m28->m80->m2d0->m10;
            int result2 = apArg1->m68->vf8();
            FUN_1420fe9e0(value2, result2);
        }
    }
    if (apArg1->m68 != 0)
    {
        FUN_14210ec90(apArg1->m68);
    }
    apArg1->m68 = 0;
    apArg1->m5c = 0;
    return 0;
}
}   // namespace f4m_1422a60d0

// @f4 0x1422a6140
namespace f4m_1422a6140 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x68];
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};


void FUN_1422a6140(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m68 != 0)
    {
        if (apArg1->m68->vf3(apArg2) != 0)
        {
            apArg2->m0 = 1;
            return;
        }
    }
    apArg2->m0 = 0;
}
}   // namespace f4m_1422a6140

// @f4 0x1422a6320
namespace f4m_1422a6320 {
struct TypeE_1422a6320
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void* unk50(uint32_t arg1, uint32_t arg2) = 0;
};

struct TypeC_1422a6320
{
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
};

struct TypeB_1422a6320
{
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void* unk20;                      
    void* unk28;                      
    TypeE_1422a6320* unk30;           
    void* unk38;                      
    void* unk40;                      
    void* unk48;                      
    void* unk50;                      
    void* unk58;                      
    void* unk60;                      
    void* unk68;                      
    void* unk70;                      
    void* unk78;                      
    void* unk80;                      
    void* unk88;                      
    void* unk90;                      
    void* unk98;                      
    void* unka0;                      
    void* unka8;                      
    void* unkb0;                      
    void* unkb8;                      
    void* unkc0;                      
    void* unkc8;                      
    void* unkd0;                      
    void* unkd8;                      
    void* unke0;                      
    void* unke8;                      
    void* unkf0;                      
    void* unkf8;                      
    void* unk100;                     
    void* unk108;                     
    void* unk110;                     
    void* unk118;                     
    void* unk120;                     
    void* unk128;                     
    void* unk130;                     
    void* unk138;                     
    void* unk140;                     
    void* unk148;                     
    void* unk150;                     
    void* unk158;                     
    void* unk160;                     
    void* unk168;                     
    void* unk170;                     
    void* unk178;                     
    void* unk180;                     
    void* unk188;                     
    void* unk190;                     
    void* unk198;                     
    void* unk1a0;                     
    void* unk1a8;                     
    void* unk1b0;                     
    void* unk1b8;                     
    void* unk1c0;                     
    void* unk1c8;                     
    void* unk1d0;                     
    void* unk1d8;                     
    void* unk1e0;                     
    void* unk1e8;                     
    void* unk1f0;                     
    void* unk1f8;                     
    void* unk200;                     
    void* unk208;                     
    void* unk210;                     
    void* unk218;                     
    void* unk220;                     
    void* unk228;                     
    void* unk230;                     
    void* unk238;                     
    void* unk240;                     
    void* unk248;                     
    void* unk250;                     
    void* unk258;                     
    void* unk260;                     
    void* unk268;                     
    void* unk270;                     
    void* unk278;                     
    void* unk280;                     
    void* unk288;                     
    void* unk290;                     
    void* unk298;                     
    void* unk2a0;                     
    void* unk2a8;                     
    void* unk2b0;                     
    void* unk2b8;                     
    void* unk2c0;                     
    void* unk2c8;                     
    TypeC_1422a6320* unk2d0;          
};

struct TypeA_1422a6320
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
    void* unk58;                      
    void* unk60;                      
    void* unk68;                      
    void* unk70;                      
    void* unk78;                      
    TypeB_1422a6320* unk80;           
};

struct Child_1422a6320
{
    virtual void unk00() = 0;
    virtual void unk08(void* arg) = 0;
    virtual void unk10() = 0;
    virtual bool unk18() = 0;

    void* field08;                    
    void* field10;                    
    void* field18;                    
    void* field20;                    
    void* field28;                    
    void* field30;                    
    void* field38;                    
    void* field40;                    
    void* field48;                    
    uint32_t unk50;                   
};

struct Object_1422a6320
{
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void* unk20;                      
    TypeA_1422a6320* unk28;           
    void* unk30;                      
    void* unk38;                      
    void* unk40;                      
    void* unk48;                      
    void* unk50;                      
    uint32_t unk58;                   
    uint32_t unk5c;                   
    double unk60;                     
    Child_1422a6320* unk68;           
};

void FUN_14210ec90(Child_1422a6320* child);
Child_1422a6320* FUN_1420603c0(void* allocated, Object_1422a6320* object, int64_t converted, uint32_t flags, uint32_t extra);
void FUN_1420fbad0(void* first, void* second);

void FUN_1422a6320(Object_1422a6320* object)
{
    void* captured = object->unk28->unk80->unk2d0->unk10;

    if (object->unk68 != 0) {
        if (object->unk68->unk18())
            return;
        object->unk5c = object->unk68->unk50;
        if (object->unk68 != 0)
            FUN_14210ec90(object->unk68);
        object->unk68 = 0;
    }

    void* allocated = object->unk28->unk80->unk30->unk50(0x70, 0);

    Child_1422a6320* replacement = 0;
    if (allocated != 0) {
        uint32_t extra = object->unk58;
        int64_t converted = (int64_t)object->unk60;
        uint32_t flags = object->unk5c;
        replacement = FUN_1420603c0(allocated, object, converted, flags, extra);
    }

    if (object->unk68 != 0)
        FUN_14210ec90(object->unk68);
    object->unk68 = replacement;
    FUN_1420fbad0(captured, replacement);
    object->unk68->unk08(captured);
}
}   // namespace f4m_1422a6320

// @f4 0x1422a6400
namespace f4m_1422a6400 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
class MovieImpl;

namespace AS3 {
class Value;

class IntervalTimer
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual int vf8();
};

struct Object4
{
    uint8_t pad0[0x2d0];
    struct Object5
    {
        uint8_t pad0[0x10];
        MovieImpl* m10;
    }* m2d0;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* pObject4;
};

namespace Instances {
namespace fl_utils {
class Timer
{
public:
    void stop(const Value& result);
    uint8_t pad0[0x28];
    Object3* m28;
    uint8_t pad30[0x38];
    IntervalTimer* pCoreTimer; // Ptr<IntervalTimer>
};
}
}
}
}
}

void FUN_1420fe9e0(Scaleform::GFx::MovieImpl*, int);
void FUN_14210ec90(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {
// src: PC_PDB_2019 0x1422a6400
void Timer::stop(const Value& result)
{
    if (pCoreTimer != 0)
    {
        if (pCoreTimer->vf3() != 0)
        {
            MovieImpl* movie = m28->pObject4->m2d0->m10;
            FUN_1420fe9e0(movie, pCoreTimer->vf8());
        }
    }
    if (pCoreTimer != 0)
    {
        FUN_14210ec90(pCoreTimer);
    }
    pCoreTimer = 0;
}
}
}
}
}
}
}   // namespace f4m_1422a6400

// @f4 0x1422a6540
namespace f4m_1422a6540 {
struct internal_state;

// src: zlib stream interface
struct z_stream_s
{
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" int FUN_141b58820(z_stream_s* stream, const char* version, int streamSize);
extern "C" int inflate(z_stream_s* stream, int flush);
extern "C" int inflateEnd(z_stream_s* stream);

namespace Scaleform
{
struct AllocInfo;

// src: MemoryHeapPT and MemoryHeapMH symbols, with inferred virtual slots
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void AssignToCurrentThread();
    virtual void UnknownHeapOperation7();
    virtual void UnknownHeapOperation8();
    virtual void UnknownHeapOperation9();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void Free(void* memory);
    virtual void* Realloc(void* memory, size_t size);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
};

extern MemoryHeap* DAT_146577eb0;

// src: PC_PDB_2019 container type and inferred array layout
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int Stat, class Policy>
struct ArrayLH_POD
{
    T* pData;
    size_t Size;
    Policy SizePolicy;
};

namespace GFx
{
// src: ASStringNode::ReleaseNode symbol and inferred reference count layout
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;

    void ReleaseNode() throw();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

namespace AS3
{
class Value;

// src: VM::Error constructor symbol and inferred message ownership
class VM
{
public:
    enum ErrorID
    {
        kCompressedDataError = 1509
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() throw() { Message->Release(); }

    private:
        ErrorID Id;
        ASStringNode* Message;
    };

    void FUN_1420d83f0(const Error& error) throw();
};

// src: Traits and Object symbols, with inferred offsets for VM and traits
class Traits
{
public:
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    VM* pVM;
};

class Object
{
protected:
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    Traits* pTraits;
    uintptr_t unknown30;
    uintptr_t unknown38;
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}

namespace fl_utils
{
// src: PC_PDB_2019 ByteArray layout and Write symbol
class ByteArray : public fl::Object
{
public:
    void uncompress(Value& result, unsigned int argc, const Value* const argv);

protected:
    void Write(const void* data, unsigned long size);

private:
    enum EncodingType { EncodingNone };
    enum EndianType { BigEndian, LittleEndian };

    EncodingType Encoding : 3;
    EndianType Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
};
}
}
}
}
}

// src: PC_PDB_2019 0x1422a6540
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::uncompress(
    Value&, unsigned int, const Value* const)
{
    if (Length == 0)
        return;

    const size_t compressedSize = Length;
    unsigned char* compressed = static_cast<unsigned char*>(
        DAT_146577eb0->AllocAutoHeap(this, compressedSize, 0));
    memcpy(compressed, Data.pData, compressedSize);

    Length = 0;
    if (Position > Length)
        Position = Length;

    z_stream_s zstream;
    memset(&zstream, 0, sizeof(zstream));
    FUN_141b58820(&zstream, "1.2.7", sizeof(zstream));
    zstream.next_in = compressed;
    zstream.avail_in = static_cast<unsigned int>(compressedSize);

    const unsigned long bufferSize = 8192;
    unsigned char* buffer = static_cast<unsigned char*>(
        DAT_146577eb0->AllocAutoHeap(this, bufferSize, 0));
    int status;
    do
    {
        zstream.next_out = buffer;
        zstream.avail_out = bufferSize;
        status = inflate(&zstream, 0);
        Write(buffer, bufferSize - zstream.avail_out);
    } while (status == 0);

    DAT_146577eb0->Free(buffer);
    DAT_146577eb0->Free(compressed);
    Position = 0;
    if (status != 1)
    {
        VM& vm = *pTraits->pVM;
        vm.FUN_1420d83f0(VM::Error(VM::kCompressedDataError, vm));
    }
    inflateEnd(&zstream);
}
}   // namespace f4m_1422a6540

// @f4 0x1422a66c0
#pragma push_macro("F4_BYTE_ARRAY_DECL")
namespace f4m_1422a66c0 {
#ifndef F4_BYTE_ARRAY_DECL
#define F4_BYTE_ARRAY_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {
class ByteArray
{
protected:
    void Write(bool);
    void Write(char);
public:
    void WriteValue(bool value) { Write(value); }
    void WriteValue(char value) { Write(value); }
};
}}}}}
#endif

void FUN_1422a66c0(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray* self, void*, bool value)
{
    self->WriteValue(value);
}
}   // namespace f4m_1422a66c0
#pragma pop_macro("F4_BYTE_ARRAY_DECL")

// @f4 0x1422a66d0
#pragma push_macro("F4_BYTE_ARRAY_DECL")
namespace f4m_1422a66d0 {
#ifndef F4_BYTE_ARRAY_DECL
#define F4_BYTE_ARRAY_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {
class ByteArray
{
protected:
    void Write(bool);
    void Write(char);
public:
    void WriteValue(bool value) { Write(value); }
    void WriteValue(char value) { Write(value); }
};
}}}}}
#endif

void FUN_1422a66d0(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray* self, void*, char value)
{
    self->WriteValue(value);
}
}   // namespace f4m_1422a66d0
#pragma pop_macro("F4_BYTE_ARRAY_DECL")

// @f4 0x1422a6770
namespace f4m_1422a6770 {
struct Object_1422a6770
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint32_t unk40;                      
};

double FUN_1422a4a70(double value);
void FUN_1422a4e90(Object_1422a6770* obj, double* value, uint32_t size);

void FUN_1422a6770(Object_1422a6770* obj, int kind, double value)
{
    if ((obj->unk40 & 0x18) != 8)
        value = FUN_1422a4a70(value);
    FUN_1422a4e90(obj, &value, 8);
}
}   // namespace f4m_1422a6770

// @f4 0x1422a68f0
namespace f4m_1422a68f0 {
// src: PC_PDB_2019 0x1422a68f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    namespace Alg
    {
        namespace ByteUtil
        {
            // the four bytes of an unsigned 32-bit value reversed
            inline unsigned long SwapOrder(unsigned long v)
            {
                return (v >> 24) | ((v & 0x00FF0000) >> 8) | ((v & 0x0000FF00) << 8) | (v << 24);
            }

            // a float, reversed through its 32-bit pattern
            inline float SwapOrder(float p)
            {
                union
                {
                    float p;
                    unsigned long v;
                } u;
                u.p = p;
                u.v = SwapOrder(u.v);
                return u.p;
            }
        }
    }

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (struct template)
    template <class T, int Tag>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy)
    template <class T, class Alloc, class PolicyType>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    // src: PDB 1.10.155 (struct template, base, Resize)
    template <class T, class Alloc, class PolicyType>
    struct ArrayData : ArrayDataBase<T, Alloc, PolicyType>
    {
        void Resize(unsigned __int64 newSize);
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, Resize, the element access)
    template <class ArrayDataType>
    class ArrayBase
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class T, int Tag, class PolicyType>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Tag>, PolicyType> >
    {
    public:
        unsigned char* GetDataPtr() { return this->Data.Data; }
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            // src: PDB 1.10.155 (class, the object part of an instance; the members after the vtable are one gap)
            class Object
            {
            public:
                virtual ~Object();

                unsigned char unknown008[0x38];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_utils
                {
                    // src: PDB 1.10.155 (class, base, members Encoding, Endian, Position, Length and Data, the
                    // enumerations, Resize, Write, AdjustByteOrder helpers, writeFloat)
                    class ByteArray : public fl::Object
                    {
                    public:
                        enum EncodingType { encAMF0 = 0, encAMF3 = 3 };
                        enum EndianType { endianBig = 0, endianLittle = 1 };

                        void writeFloat(const Value& result, double value);

                    protected:
                        void Resize(unsigned long size);
                        void Write(const void* src, unsigned long buff_size);

                        static EndianType GetNativeEndian() { return endianLittle; }
                        EndianType GetEndian() const { return Endian; }

                        EncodingType Encoding : 3;
                        EndianType Endian : 2;
                        unsigned long Position;
                        unsigned long Length;
                        ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
                    };

                    // Growing the data zero-fills the new bytes; the length follows and the position never passes it
                    inline void ByteArray::Resize(unsigned long size)
                    {
                        const unsigned __int64 oldSize = Data.GetSize();

                        if (size > oldSize)
                        {
                            Data.Resize(size);
                            memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                        }

                        Length = size;

                        if (Position > Length)
                            Position = Length;
                    }

                    inline void ByteArray::Write(const void* src, unsigned long buff_size)
                    {
                        const unsigned long size = Position + buff_size;
                        if (size >= Data.GetSize())
                            Resize(Position + buff_size);
                        else if (size >= Length)
                            Length = size;

                        memcpy(Data.GetDataPtr() + Position, src, buff_size);
                        Position += buff_size;
                    }

                    // src: PC_PDB_2019 0x1422a68f0 (function name, parameter names)
                    // written after the Scaleform GFx 4.3 source
                    void ByteArray::writeFloat(const Value& result, double value)
                    {
                        float v = static_cast<float>(value);
                        if (GetEndian() != GetNativeEndian())
                            v = Alg::ByteUtil::SwapOrder(v);
                        Write(&v, sizeof(v));
                    }
                }
            }
        }
    }

    // the array data's out-of-line Resize (its own kept copy is a separate function)
    template <>
    void ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Resize(unsigned __int64 newSize);
}
}   // namespace f4m_1422a68f0

// @f4 0x1422a69d0
namespace f4m_1422a69d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl { class Object { public: virtual ~Object(); char pad[0x38]; }; } }

namespace Instances { namespace fl_utils {

class ByteArray : public fl::Object
{
public:
    void writeInt(const Value& result, long value);

protected:
    void Write(const void* data, unsigned long size);

public:
    unsigned Encoding : 3;
    unsigned Endian : 2;
    unsigned long Position;
    unsigned long Length;
};

// src: PC_PDB_2019 0x1422a69d0
void ByteArray::writeInt(const Value& result, long value)
{
    if (Endian != 1)
        value = (long)((((value & 0xFF0000) | ((unsigned long)value >> 16)) >> 8) | (((value & 0xFF00) | ((unsigned long)value << 16)) << 8));
    Write(&value, 4);
}

} }
} } }
}   // namespace f4m_1422a69d0

// @f4 0x1422a6a30
namespace f4m_1422a6a30 {
extern const char* const DAT_14386f258[];
extern const char* const DAT_14386f280[];

namespace Scaleform {
class WStringBuffer {
public:
    WStringBuffer() : pData(0), Size(0), BufferSize(0), Flags(0) {}
    ~WStringBuffer() throw();
    void SetString(const char* pstr, size_t length) throw();
    wchar_t* pData;
    size_t Size;
    size_t BufferSize;
    size_t Flags;
};

namespace GFx {

class ASStringNode {
public:
    const char* pData;
    char pad[0x10];
    unsigned long RefCount;
    char pad2[4];
    unsigned long Size;
    void ReleaseNode() throw();
    void Release() throw() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString {
public:
    ASStringNode* pNode;
};
class ASString : public ASConstString {
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
};

class VM {
public:
    enum ErrorID { eNotInitializedError = 0x5e4 };
    class Error {
    public:
        int ID;
        ASStringNode* Msg;
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { Msg->Release(); }
    };
    void ThrowUninitializedError(const Error& e) throw();
};

namespace Instances {
namespace fl {
class Object {
public:
    char pad[0x40];
};
}
namespace fl_utils {

class ByteArray : public fl::Object {
public:
    void writeMultiByte(const Value& result, const ASString& value, const ASString& charSet) throw();
protected:
    void Write(const void* pData, unsigned long size) throw();
public:
    char pad2[0x68 - 0x40];
};

}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422a6a30
void Instances::fl_utils::ByteArray::writeMultiByte(const Value& result, const ASString& value, const ASString& charSet) throw()
{
    for (unsigned int i = 0; DAT_14386f258[i]; ++i) {
        if (strcmp(charSet.pNode->pData, DAT_14386f258[i]) == 0) {
            ASStringNode* n = value.pNode;
            Write(n->pData, n->Size);
            return;
        }
    }
    for (unsigned int i = 0; DAT_14386f280[i]; ++i) {
        if (strcmp(charSet.pNode->pData, DAT_14386f280[i]) == 0) {
            WStringBuffer wbuff;
            ASStringNode* n = value.pNode;
            wbuff.SetString(n->pData, n->Size);
            if (wbuff.Size <= 0xffffffffUL)
                Write(wbuff.pData, (unsigned long)wbuff.Size);
            return;
        }
    }
    VM* vm = *(VM**)(*(char**)((char*)this + 0x28) + 0x80);
    vm->ThrowUninitializedError(VM::Error(VM::eNotInitializedError, *vm));
}
}   // namespace f4m_1422a6a30

// @f4 0x1422a6c10
namespace f4m_1422a6c10 {
// src: PC_PDB_2019 0x1422a6c10 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    namespace Alg
    {
        namespace ByteUtil
        {
            // the two bytes of a signed 16-bit value exchanged
            inline short SwapOrder(short v)
            {
                return static_cast<short>((static_cast<unsigned short>(v) >> 8) | (v << 8));
            }
        }
    }

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (struct template)
    template <class T, int Tag>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy)
    template <class T, class Alloc, class PolicyType>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    // src: PDB 1.10.155 (struct template, base, Resize)
    template <class T, class Alloc, class PolicyType>
    struct ArrayData : ArrayDataBase<T, Alloc, PolicyType>
    {
        void Resize(unsigned __int64 newSize);
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, Resize, the element access)
    template <class ArrayDataType>
    class ArrayBase
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class T, int Tag, class PolicyType>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Tag>, PolicyType> >
    {
    public:
        unsigned char* GetDataPtr() { return this->Data.Data; }
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            // src: PDB 1.10.155 (class, the object part of an instance; the members after the vtable are one gap)
            class Object
            {
            public:
                virtual ~Object();

                unsigned char unknown008[0x38];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_utils
                {
                    // src: PDB 1.10.155 (class, base, members Encoding, Endian, Position, Length and Data, the
                    // enumerations, Resize, Write, AdjustByteOrder helpers, writeShort)
                    class ByteArray : public fl::Object
                    {
                    public:
                        enum EncodingType { encAMF0 = 0, encAMF3 = 3 };
                        enum EndianType { endianBig = 0, endianLittle = 1 };

                        void writeShort(const Value& result, long value);

                    protected:
                        void Resize(unsigned long size);
                        void Write(const void* src, unsigned long buff_size);

                        static EndianType GetNativeEndian() { return endianLittle; }
                        EndianType GetEndian() const { return Endian; }

                        EncodingType Encoding : 3;
                        EndianType Endian : 2;
                        unsigned long Position;
                        unsigned long Length;
                        ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
                    };

                    // Growing the data zero-fills the new bytes; the length follows and the position never passes it
                    inline void ByteArray::Resize(unsigned long size)
                    {
                        const unsigned __int64 oldSize = Data.GetSize();

                        if (size > oldSize)
                        {
                            Data.Resize(size);
                            memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                        }

                        Length = size;

                        if (Position > Length)
                            Position = Length;
                    }

                    inline void ByteArray::Write(const void* src, unsigned long buff_size)
                    {
                        const unsigned long size = Position + buff_size;
                        if (size >= Data.GetSize())
                            Resize(Position + buff_size);
                        else if (size >= Length)
                            Length = size;

                        memcpy(Data.GetDataPtr() + Position, src, buff_size);
                        Position += buff_size;
                    }

                    // src: PC_PDB_2019 0x1422a6c10 (function name, parameter names)
                    // written after the Scaleform GFx 4.3 source
                    void ByteArray::writeShort(const Value& result, long value)
                    {
                        short v = static_cast<short>(value);
                        if (GetEndian() != GetNativeEndian())
                            v = Alg::ByteUtil::SwapOrder(v);
                        Write(&v, sizeof(v));
                    }
                }
            }
        }
    }

    // the array data's out-of-line Resize (its own kept copy is a separate function)
    template <>
    void ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Resize(unsigned __int64 newSize);
}
}   // namespace f4m_1422a6c10

// @f4 0x1422a6cc0
namespace f4m_1422a6cc0 {
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    const char* pData;       // 0x00
    char pad08[0x10];
    unsigned int RefCount;   // 0x18
    char pad1c[4];
    unsigned int Size;       // 0x20
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eOutOfRangeError = 0x3e9 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

class Value
{
public:
    unsigned long Flags;
};

struct Traits
{
    char pad00[0x80];
    VM* pVM;                // 0x80
};

namespace Instances {

namespace fl_utils {

class ByteArray
{
public:
    void writeUTF(const Value& result, const ASString& value);
protected:
    void Write(const void* data, unsigned long size) throw();
public:

    void* vptr;
    char pad08[0x20];
    Traits* pTraits;                // 0x28
    char pad30[0x10];
    unsigned long Encoding : 3;     // 0x40
    unsigned long Endian : 2;
};

// src: PC_PDB_2019 0x1422a6cc0
void ByteArray::writeUTF(const Value& result, const ASString& value)
{
    if (value.pNode->Size > 0xffff)
    {
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return;
    }
    unsigned short length = (unsigned short)value.pNode->Size;
    unsigned short swapped = length;
    if (Endian != 1)
        swapped = (unsigned short)((length << 8) | (length >> 8));
    Write(&swapped, 2);
    Write(value.pNode->pData, length);
}

}}
}}}
}   // namespace f4m_1422a6cc0

// @f4 0x1422a6e40
namespace f4m_1422a6e40 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl_utils {
class ByteArray {
public:
    enum EncodingType { encodingDefault };
    enum EndianType { endianBig = 0, endianLittle = 1 };
    static uint32_t SwapOrder(uint32_t v) { return (v >> 24) | ((v & 0x00ff0000) >> 8) | ((v & 0x0000ff00) << 8) | (v << 24); }
    void writeUnsignedInt(const Value& result, unsigned long value);
protected:
    void Write(const void* src, unsigned long size);
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    unsigned Encoding : 3;   // 40
    unsigned Endian : 2;
};
}}
}}}

using namespace Scaleform::GFx::AS3::Instances::fl_utils;

// src: PC_PDB_2019 0x1422a6e40
void ByteArray::writeUnsignedInt(const Scaleform::GFx::AS3::Value&, unsigned long value) {
    if (Endian != endianLittle)
        value = SwapOrder(value);
    Write(&value, 4);
}
}   // namespace f4m_1422a6e40
