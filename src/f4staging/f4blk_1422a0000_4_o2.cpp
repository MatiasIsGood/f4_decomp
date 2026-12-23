// src/f4staging/f4blk_1422a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1422a4090
namespace f4m_1422a4090 {
// src: PC_PDB_2019 0x1422a4090

namespace Scaleform { namespace GFx { namespace AS3 {
struct Value;
namespace InstanceTraits {
struct Traits;
namespace fl_utils { struct ByteArray { void MakeObject(Value*, Traits*); }; }
}
}}}

extern "C" {
    void* FUN_142080150(void* t);
    void* FUN_1420a3b70(void* t);
    void FUN_142166f40(void* obj, void* t);
    void FUN_1420be0d0(void* result, void* obj);
}
extern "C" const unsigned char DAT_142ee1ef0[];

void Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray::MakeObject(Value* result, Traits* t) {
    void* obj = FUN_142080150(t);
    if (obj) {
        FUN_142166f40(obj, t);
        *(void**)obj = (void*)DAT_142ee1ef0;
        void* ctor = FUN_1420a3b70(t);
        uint32_t* p = (uint32_t*)((uint8_t*)obj + 0x40);
        uint32_t v = (*(uint32_t*)((uint8_t*)ctor + 0x50) & 7) | (*p & 0xffffffe0);
        *(uint64_t*)(p + 1) = 0;
        *p = v;
        *(uint64_t*)((uint8_t*)obj + 0x50) = 0;
        *(uint64_t*)((uint8_t*)obj + 0x58) = 0;
        *(uint64_t*)((uint8_t*)obj + 0x60) = 0;
    } else {
        obj = nullptr;
    }
    FUN_1420be0d0(result, obj);
}
}   // namespace f4m_1422a4090

// @f4 0x1422a4120
namespace f4m_1422a4120 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

extern unsigned char DAT_142ee2220[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void FUN_142166f40(Object*, void*);

void FUN_1422a4120(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value4;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m40 = 0;
        result->m0 = DAT_142ee2220;
        result->m48 = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    FUN_1420be0d0(apArg2, value4);
}
}   // namespace f4m_1422a4120

// @f4 0x1422a4190
namespace f4m_1422a4190 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    __int64 m40; // +0x40
    __int64 m48; // +0x48
    __int64 m50; // +0x50
    __int64 m58; // +0x58
    __int64 m60; // +0x60
};

extern unsigned char DAT_142ee25f0[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void FUN_142166f40(Object*, void*);

void FUN_1422a4190(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value3;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m40 = -1;
        result->m0 = DAT_142ee25f0;
        result->m48 = -1;
        result->m50 = -1;
        result->m58 = -1;
        result->m60 = -1;
        value3 = result;
    }
    else
    {
        value3 = 0;
    }
    FUN_1420be0d0(apArg2, value3);
}
}   // namespace f4m_1422a4190

// @f4 0x1422a4210
namespace f4m_1422a4210 {
extern void* DAT_142ee2840;

void* FUN_142080150(void* arg);
void FUN_142216e20(void* object, void* arg);
void FUN_1420be0d0(void* target, void* object);

void FUN_1422a4210(void* target, void* arg, void* arg3)
{
    void* object = FUN_142080150(arg3);
    if (object != 0)
    {
        FUN_142216e20(object, arg3);
        *(void**)object = &DAT_142ee2840;
        *(void**)((char*)object + 0x58) = 0;
        *(void**)((char*)object + 0x60) = 0;
        *(void**)((char*)object + 0x68) = 0;
    }
    else
    {
        object = 0;
    }
    FUN_1420be0d0(arg, object);
}
}   // namespace f4m_1422a4210

// @f4 0x1422a4280
namespace f4m_1422a4280 {
// src: PC_PDB_2019 0x1422a4280
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl_utils
				{
					class ByteArray : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>;
		}
	}
}
}   // namespace f4m_1422a4280

// @f4 0x1422a42e0
namespace f4m_1422a42e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct CheckResult
{
    bool Result;
};

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
    CheckResult Read(void* dest, unsigned long buff_size);

private:
    char pad00[0x44];
    uint32_t Position;
    uint32_t Length;
    char pad4C[4];
    uint8_t* Data;
    uint64_t DataSize;
};

}
}
}
}
}

extern "C" void FUN_1422a4ba0(void* self);
extern "C" void FUN_142936d44(void* dest, const void* src, size_t count);

// src: PC_PDB_2019 0x1422a42e0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Read(void* dest, unsigned long buff_size)
{
    CheckResult result;
    uint32_t position = Position;
    uint32_t end = position + buff_size;
    if (end > DataSize)
    {
        FUN_1422a4ba0(this);
        result.Result = false;
        return result;
    }
    FUN_142936d44(dest, Data + position, buff_size);
    Position += buff_size;
    result.Result = true;
    return result;
}
}   // namespace f4m_1422a42e0

// @f4 0x1422a4360
namespace f4m_1422a4360 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {
class ByteArray {
public:
    enum EndianType { endianBig = 0, endianLittle = 1 };
    static uint16_t SwapBytes(uint16_t v) { return static_cast<uint16_t>((v << 8) | (v >> 8)); }
protected:
    bool ReadBytes(void* dst, unsigned size) {
        const unsigned newPos = Position + size;
        if (newPos > Length) {
            ThrowEOFError();
            return false;
        }
        memcpy(dst, Data + Position, size);
        Position = newPos;
        return true;
    }
    int16_t ReadS16();
    void ThrowEOFError();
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
    unsigned Position;       // 44
    uint64_t unk48;
    const char* Data;        // 50
    size_t Length;           // 58
};
}}}}}

using namespace Scaleform::GFx::AS3::Instances::fl_utils;

// src: PC_PDB_2019 0x1422a4360
int16_t ByteArray::ReadS16() {
    uint16_t v;
    if (!ReadBytes(&v, sizeof(v)))
        return static_cast<int16_t>(v);
    if (Endian != endianLittle)
        v = SwapBytes(v);
    return static_cast<int16_t>(v);
}
}   // namespace f4m_1422a4360

// @f4 0x1422a43b0
namespace f4m_1422a43b0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;
    typedef unsigned short UInt16;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v)
                {
                    const UInt32 newPos = Position + 1;
                    if (newPos >= Data.GetSize())
                        Resize(newPos);
                    else if (newPos >= Length)
                        Length = newPos;
                    Data[Position++] = v;
                }

                void Write(bool v);

                template<typename T>
                void AdjustByteOrder(T& v) const
                {
                    if (Endian != endianLittle)
                        v = Alg::ByteUtil::SwapOrder(v);
                }

                void ThrowEOFError();

                UInt16 ReadU16();

            public:
                void Get(void* dst, UPInt size);

            protected:
                bool Read(void* dst, UInt32 size)
                {
                    if (Position + size > Data.GetSize())
                    {
                        ThrowEOFError();
                        return false;
                    }
                    memcpy(dst, Data.GetDataPtr() + Position, size);
                    Position += size;
                    return true;
                }

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a43b0
            UInt16 ByteArray::ReadU16()
            {
                UInt16 v;
                if (Read(&v, sizeof(v)))
                    AdjustByteOrder(v);
                return v;
            }
        }
    } } }
}
}   // namespace f4m_1422a43b0

// @f4 0x1422a4540
namespace f4m_1422a4540 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size);
                void Write(SInt8 v);

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // Grows the buffer with zero bytes if needed; the position stays inside the new length.
            // src: PC_PDB_2019 0x1422a4540
            void ByteArray::Resize(UInt32 size)
            {
                const UPInt oldSize = Data.GetSize();
                if (size > oldSize)
                {
                    Data.Resize(size);
                    memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                }
                Length = size;
                if (Position > Length)
                    Position = Length;
            }
        }
    } } }
}
}   // namespace f4m_1422a4540

// @f4 0x1422a45b0
namespace f4m_1422a45b0 {
struct ByteArray_1422a45b0 {
    uint8_t unk00[0x48];   
    uint32_t capacity;     
    uint32_t pad4c;        
    uint8_t* data;         
};

void FUN_1422a4540(ByteArray_1422a45b0* array, uint32_t newCount);

void FUN_1422a45b0(ByteArray_1422a45b0* array, uint32_t index, uint8_t value)
{
    if (index >= array->capacity)
        FUN_1422a4540(array, index + 1);

    array->data[index] = value;
}
}   // namespace f4m_1422a45b0

// @f4 0x1422a45f0
namespace f4m_1422a45f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x44];
    int m44; // +0x44
};

void FUN_1422a4e90(Object*);

void FUN_1422a45f0(Object* apArg1)
{
    apArg1->m44 = 0;
    FUN_1422a4e90(apArg1);
    apArg1->m44 = 0;
}
}   // namespace f4m_1422a45f0

// @f4 0x1422a4650
namespace f4m_1422a4650 {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) throw() : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Multiname;
class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

class Object
{
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
public:
    char pad08[0x38];
};
}
namespace fl_utils {

class ByteArray : public fl::Object
{
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);

protected:
    void Resize(unsigned long newSize);

public:
    uint32_t Encoding;          // 0x40
    uint32_t Position;          // 0x44
    uint32_t Length;            // 0x48
    char pad4c[4];
    unsigned char* Data;        // 0x50
};

// src: PC_PDB_2019 0x1422a4650
CheckResult ByteArray::SetProperty(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind))
    {
        unsigned long v;
        if (!value.Convert2UInt32(v))
            return false;
        unsigned char b = (unsigned char)v;
        unsigned long i = ind;
        if (i >= Length)
            Resize(i + 1);
        Data[i] = b;
        return true;
    }
    return Object::SetProperty(prop_name, value);
}

}}}}}
}   // namespace f4m_1422a4650

// @f4 0x1422a4700
namespace f4m_1422a4700 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, int);
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    unsigned char m0; // +0x0
};


void* FUN_1422a4700(Object* apArg1, Object3* apArg2, Object2* apArg3, void* apArg4)
{
    apArg1->vf14(&apArg3->m10, apArg4, 0);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1422a4700

// @f4 0x1422a4b10
namespace f4m_1422a4b10 {
namespace Scaleform {
namespace Alg {
namespace ByteUtil {

// src: PC_PDB_2019 0x1422a4b10
unsigned __int64 SwapOrder(unsigned __int64 v)
{
    return ((v & 0x00000000000000FFull) << 56) |
           ((v & 0x000000000000FF00ull) << 40) |
           ((v & 0x0000000000FF0000ull) << 24) |
           ((v & 0x00000000FF000000ull) << 8) |
           ((v & 0x000000FF00000000ull) >> 8) |
           ((v & 0x0000FF0000000000ull) >> 24) |
           ((v & 0x00FF000000000000ull) >> 40) |
           ((v & 0xFF00000000000000ull) >> 56);
}

} // namespace ByteUtil
} // namespace Alg
} // namespace Scaleform
}   // namespace f4m_1422a4b10

// @f4 0x1422a4ba0
namespace f4m_1422a4ba0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

// src: Scaleform SDK (Value::ReleaseInternal)
void FUN_1420c6890(Value* value) throw();

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9, then the payload)
class Value
{
public:
    Value() : flags(0), pWeakProxy(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    bool IsWeakRef() const { return weakRef != 0; }
    bool IsUndefined() const { return kind == 0; }
    bool IsNull() const { return (kind - 12 <= 3 || kind == 10) && pObject == 0; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    void Assign(const Value& other) throw();

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned int flags;     // 00
        struct
        {
            unsigned int kind : 5;
            unsigned int unknown : 4;
            unsigned int weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    void* pObject;          // 10
    void* pExtra;           // 18
};

class VMAppDomain;
namespace Instances { namespace fl_utils { class ByteArray; } }

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced to the members used here)
class VM
{
public:
    bool IsException() const { return HandleException; }
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
    void Throw(const Value& v) { HandleException = true; ExceptionObj.Assign(v); }

private:
    friend class Instances::fl_utils::ByteArray;
    bool Construct(const char* gname, VMAppDomain& domain, Value& result, unsigned int argc, const Value* argv, bool extCall) throw();

public:

    char unk000[0xa8];
    bool HandleException;           // a8
    Value ExceptionObj;             // b0
    char unk0d0[0x1a0 - 0xd0];
    VMAppDomain* CurrentDomain;     // 1a0
};

// src: Scaleform SDK (Traits: the VM it belongs to)
class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk000[0x80];
    VM* pVM;                // 80
};

namespace Instances {

namespace fl {
// src: Scaleform SDK (Instances::fl::Object, reduced to its traits pointer)
class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char unk000[0x28];
    Traits* pTraits;        // 28
};
}

namespace fl_utils {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_utils::ByteArray)
class ByteArray : public fl::Object
{
protected:
    void ThrowEOFError();
};

// src: PC_PDB_2019 0x1422a4ba0
void ByteArray::ThrowEOFError()
{
    Value v;
    VM& vm = GetVM();

    vm.Construct("flash.errors.EOFError", vm.GetCurrentAppDomain(), v, 0, 0, true);
    if (!vm.IsException() && !v.IsNullOrUndefined())
        GetVM().Throw(v);
}

}}   // Instances::fl_utils

}}}   // Scaleform::GFx::AS3
}   // namespace f4m_1422a4ba0

// @f4 0x1422a4c70
namespace f4m_1422a4c70 {
void FUN_1420c6890(void* value) throw();

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
    void Assign(const Value& other) throw();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return Flags & 0x1f; }
    bool IsUndefined() const { return GetKind() == 0; }
    bool IsObjectKind() const { return (unsigned)(GetKind() - 12) <= 3 || GetKind() == 10; }
    bool IsNullObject() const { return IsObjectKind() && pObject == 0; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t Bonus;     // 0x08
    void* pObject;      // 0x10
    uint64_t pad18;

private:
    void ReleaseWeakRef() throw();
};

class VMAppDomain;

namespace Instances { namespace fl_utils { class ByteArray; } }

class VM
{
    friend class Instances::fl_utils::ByteArray;
    bool Construct(const char* className, VMAppDomain& appDomain, Value& result, unsigned argc, const Value* argv, bool extCall) throw();
public:

    char pad00[0xa8];
    bool HandleException;           // 0xa8
    Value ExceptionObj;             // 0xb0
    char pad_d0[0x1a0 - 0xd0];
    VMAppDomain* pCurrentAppDomain; // 0x1a0
};

class TracedObject
{
public:
    char pad00[0x28];
    struct Traits { char pad[0x80]; VM* pVM; }* pTraits;
};

namespace Instances { namespace fl_utils {

class ByteArray : public TracedObject
{
public:
    void ThrowMemoryError();
};

// src: PC_PDB_2019 0x1422a4c70
void ByteArray::ThrowMemoryError()
{
    Value v;
    VM& vm = *pTraits->pVM;
    vm.Construct("flash.errors.MemoryError", *vm.pCurrentAppDomain, v, 0, 0, true);
    if (!vm.HandleException && !v.IsUndefined() && !v.IsNullObject())
    {
        VM& vm2 = *pTraits->pVM;
        vm2.HandleException = true;
        vm2.ExceptionObj.Assign(v);
    }
}

}}

}}}
}   // namespace f4m_1422a4c70

// @f4 0x1422a4d40
namespace f4m_1422a4d40 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                // Grows the buffer with zero bytes if needed; the position stays inside the new length.
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(SInt8 v);

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a4d40
            void ByteArray::Write(SInt8 v)
            {
                const UInt32 newPos = Position + 1;
                if (newPos >= Data.GetSize())
                    Resize(newPos);
                else if (newPos >= Length)
                    Length = newPos;
                Data[Position++] = v;
            }
        }
    } } }
}
}   // namespace f4m_1422a4d40

// @f4 0x1422a4dd0
namespace f4m_1422a4dd0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                // Grows the buffer with zero bytes if needed; the position stays inside the new length.
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v);

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a4dd0
            void ByteArray::Write(UInt8 v)
            {
                const UInt32 newPos = Position + 1;
                if (newPos >= Data.GetSize())
                    Resize(newPos);
                else if (newPos >= Length)
                    Length = newPos;
                Data[Position++] = v;
            }
        }
    } } }
}
}   // namespace f4m_1422a4dd0

// @f4 0x1422a4e60
namespace f4m_1422a4e60 {
namespace Scaleform
{
    typedef uint16_t UInt16;
    typedef unsigned long UInt32;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T>
    struct ArrayPODStandIn
    {
        T*     Data;
        size_t Size;
        size_t Capacity;
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType
                {
                    encDefault
                };

                enum EndianType
                {
                    endianBig = 0,
                    endianLittle = 1
                };

            protected:
                void Write(const void* src, UInt32 size);
                void Write(UInt16 v);

                EncodingType            Encoding : 3;
                EndianType              Endian : 2;
                UInt32                  Position;
                UInt32                  Length;
                ArrayPODStandIn<uint8_t> Data;
            };

            // src: PC_PDB_2019 0x1422a4e60
            void ByteArray::Write(UInt16 v)
            {
                if (Endian != endianLittle)
                    v = Alg::ByteUtil::SwapOrder(v);
                Write(&v, sizeof(v));
            }
        }
    } } }
}
}   // namespace f4m_1422a4e60

// @f4 0x1422a4e90
namespace f4m_1422a4e90 {
namespace Scaleform {

typedef unsigned char UInt8;
typedef unsigned long UInt32;
typedef size_t        UPInt;

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorLH_POD
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    typedef T ValueType;

    T*         Data;
    UPInt      Size;
    SizePolicy Policy;

    void Resize(UPInt newSize);
};

template <class ArrayDataType>
class ArrayBase
{
public:
    typedef typename ArrayDataType::ValueType ValueType;

    UPInt       GetSize() const          { return Data.Size; }
    void        Resize(UPInt newSize)    { Data.Resize(newSize); }
    ValueType*  GetDataPtr()             { return Data.Data; }
    ValueType&  operator[](UPInt index)  { return Data.Data[index]; }

    ArrayDataType Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};

namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
    class Object
    {
    protected:
        uint8_t ObjectData[0x40];
    };
}}
namespace Instances { namespace fl_utils {
    class ByteArray : public Instances::fl::Object
    {
    public:
        enum EncodingType { encAMF0 = 0, encAMF3 = 3 };
        enum EndianType { endianBig = 0, endianLittle = 1 };

    protected:
        void Resize(UInt32 size)
        {
            const UPInt cur_size = Data.GetSize();
            if (size > cur_size)
            {
                Data.Resize(size);
                memset(Data.GetDataPtr() + cur_size, 0, size - cur_size);
            }

            Length = size;
            if (Position > Length)
                Position = Length;
        }

        void Write(const void* src, UInt32 buff_size);

    private:
        EncodingType       Encoding : 3;
        EndianType         Endian : 2;
        UInt32             Position;
        UInt32             Length;
        ArrayLH_POD<UInt8> Data;
    };

// src: PC_PDB_2019 0x1422a4e90
void ByteArray::Write(const void* src, UInt32 buff_size)
{
    if (Position + buff_size >= Data.GetSize())
        Resize(Position + buff_size);
    else if (Position + buff_size >= Length)
        Length = Position + buff_size;

    memcpy(Data.GetDataPtr() + Position, src, buff_size);
    Position += buff_size;
}

}}
}}
}
}   // namespace f4m_1422a4e90

// @f4 0x1422a4f40
namespace f4m_1422a4f40 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;
    typedef unsigned short UInt16;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v)
                {
                    const UInt32 newPos = Position + 1;
                    if (newPos >= Data.GetSize())
                        Resize(newPos);
                    else if (newPos >= Length)
                        Length = newPos;
                    Data[Position++] = v;
                }

                void Write(bool v);

                template<typename T>
                void AdjustByteOrder(T& v) const
                {
                    if (Endian != endianLittle)
                        v = Alg::ByteUtil::SwapOrder(v);
                }

                void ThrowEOFError();

                UInt16 ReadU16();

            public:
                void Get(void* dst, UPInt size);

            protected:
                bool Read(void* dst, UInt32 size)
                {
                    if (Position + size > Data.GetSize())
                    {
                        ThrowEOFError();
                        return false;
                    }
                    memcpy(dst, Data.GetDataPtr() + Position, size);
                    Position += size;
                    return true;
                }

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a4f40
            void ByteArray::Write(bool v)
            {
                const UInt32 newPos = Position + 1;
                if (newPos >= Data.GetSize())
                    Resize(newPos);
                else if (newPos >= Length)
                    Length = newPos;
                Data[Position++] = v ? 1 : 0;
            }
        }
    } } }
}
}   // namespace f4m_1422a4f40

// @f4 0x1422a4fe0
namespace f4m_1422a4fe0 {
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
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
};


void FUN_1422a4fe0(Object* apArg1)
{
    apArg1->m10->vf9();
}
}   // namespace f4m_1422a4fe0

// @f4 0x1422a4ff0
namespace f4m_1422a4ff0 {
// src: PC_PDB_2019 0x1422a4ff0

// The Scaleform AS3 byte array is not part of the shared headers, so the pieces this getter
// needs are declared here.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_utils
{

// The object every AS3 instance derives from: the virtual table and the instance state.
class Object
{
public:
    virtual void Unk_00();
    virtual void Unk_08();

    unsigned __int64 m_state[7];       // 0x08..0x40
};

// The byte buffer a byte array stores its data in: the element block, the live size and the
// capacity it was grown to.
class ByteArrayData
{
public:
    unsigned long GetSize() const
    {
        return m_size;
    }

    unsigned char* m_pData;            // 0x00
    unsigned long m_size;              // 0x08
    unsigned long m_capacity;          // 0x0c
};

// The AS3 ByteArray: the read position, the length that was written and the backing buffer,
// after the flags that say how the bytes are interpreted.
class ByteArray : public Object
{
public:
    void bytesAvailableGet(unsigned long& result);

    unsigned long m_encodingAndEndian; // 0x40, 3-bit encoding and 2-bit endian flag
    unsigned long Position;            // 0x44
    unsigned long Length;              // 0x48
    ByteArrayData Data;                // 0x50
};

// Reports how many bytes are still readable from the current position to the end of the buffer.
void ByteArray::bytesAvailableGet(unsigned long& result)
{
    result = Data.GetSize() - Position;
}

}  // namespace fl_utils
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422a4ff0
