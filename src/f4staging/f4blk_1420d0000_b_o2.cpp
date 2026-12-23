// src/f4staging/f4blk_1420d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420db0b0
namespace f4m_1420db0b0 {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Result0
{
	char pad00[0x38];
	unsigned __int64 u38;
};

Result0* FUN_1420a6290(unsigned __int64);

unsigned char FUN_1420db0b0(Object* apThis, unsigned __int64 auiArg1)
{
	Result0* r0 = FUN_1420a6290(auiArg1);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u38 == apThis->u8)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_1420db0b0

// @f4 0x1420db880
namespace f4m_1420db880 {
struct Cls_1420db880 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint32_t count18;
};

extern "C" void FUN_1420db880(Cls_1420db880* self, void* obj)
{
    uint32_t count = self->count18;
    void** vtable = *reinterpret_cast<void***>(obj);
    uint32_t local = count;
    typedef void (*Fn)(void*, uint32_t*, uint32_t);
    reinterpret_cast<Fn>(vtable[9])(obj, &local, 4);
    if (count != 0) {
        void** vtable2 = *reinterpret_cast<void***>(obj);
        reinterpret_cast<Fn>(vtable2[9])(obj, static_cast<uint32_t*>(self->ptr10), self->count18);
    }
}
}   // namespace f4m_1420db880

// @f4 0x1420db8e0
namespace f4m_1420db8e0 {
// src: reasoned name
struct Self
{
    uint8_t  m_auGap00[0x10];
    int64_t  m_nField10;   // 0x10
    void*    m_pField18;   // 0x18
};

// src: reasoned name — copies into the tail of the buffer.
int FUN_1420db8e0(Self* self, void* src, int32_t size)
{
    char* dest = (char*)self->m_pField18 + self->m_nField10 - size;
    memcpy(dest, src, size);
    return size;
}
}   // namespace f4m_1420db8e0

// @f4 0x1420db910
namespace f4m_1420db910 {
namespace Scaleform
{
typedef size_t UPInt;
typedef uint8_t UByte;
typedef int8_t SByte;

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorGH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T*, UPInt) {}
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* heapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* heapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1)) {
                Reserve(heapAddr, newSize);
            }
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(heapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    ValueType* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayDataType>
class ArrayBase
{
public:
    typedef typename ArrayDataType::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayDataType Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};

namespace Render
{
template <class ContainerType>
class PathDataEncoder
{
public:
    PathDataEncoder(ContainerType& data) : Data(data) {}

    void WriteChar(char v);

    ContainerType& Data;
};

// src: PC_PDB_2019 0x1420db910
template <class ContainerType>
void PathDataEncoder<ContainerType>::WriteChar(char v)
{
    Data.PushBack(UByte(v));
}

template void PathDataEncoder<Array<UByte, 2, ArrayDefaultPolicy> >::WriteChar(char);

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_1420db910

// @f4 0x1420db980
namespace f4m_1420db980 {
struct FUN_1420db980_Holder {
    void* src;
};

extern void FUN_1420c1c20(void* src, bool* out);

void FUN_1420db980(FUN_1420db980_Holder* self, float value) {
    bool* bytes = reinterpret_cast<bool*>(&value);
    FUN_1420c1c20(self->src, bytes + 0);
    FUN_1420c1c20(self->src, bytes + 1);
    FUN_1420c1c20(self->src, bytes + 2);
    FUN_1420c1c20(self->src, bytes + 3);
}
}   // namespace f4m_1420db980

// @f4 0x1420db9d0
namespace f4m_1420db9d0 {
// src: reasoned names for the byte-array lookup, runtime objects, and value ownership.
struct ByteArrayClass;
struct ApplicationDomain;

struct ScriptVM
{
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64;
    ApplicationDomain* currentDomain;
};

struct MovieRuntime
{
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    ScriptVM* vm;
};

struct MovieContext
{
    uint64_t : 64, : 64, : 64;
    MovieRuntime* runtime;
};

struct ValueInterface
{
    uint64_t : 64;
    MovieContext* movie;
};

struct StringView
{
    const char* data;
    size_t length;
};

struct Namespace
{
    uint64_t : 64, : 64, : 64, : 64;
    uint32_t refCount;
};

struct ValueFlags
{
    enum
    {
        LastPlainKind = 9
    };

    uint32_t kind : 5;
    uint32_t : 4;
    uint32_t ownsStorage : 1;
    uint32_t : 22;
};

struct BoxedValue
{
    ValueFlags flags;
    uint32_t : 32;
    uint32_t* storageRefCount;
    void* data;
    void* auxiliary;
};

struct Multiname
{
    uint32_t kind;
    Namespace* nameSpace;
    BoxedValue name;
};

struct ObjectTraits
{
    uint64_t : 64, : 64, : 64, : 64, : 64;
    ByteArrayClass* objectClass;
};

struct ScriptObject
{
    struct Operations
    {
        uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
        void (*initializeTraits)(ScriptObject*);
    };

    Operations* operations;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    ObjectTraits* traits;
};

struct ByteArrayValue
{
    uint64_t : 64, : 64, : 64, : 64, : 64;
    ScriptObject* object;
};

struct ValueHeap
{
    struct Operations
    {
        uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
        uint64_t : 64, : 64, : 64, : 64;
        void (*free)(ValueHeap*, void*);
    };

    Operations* operations;
};

extern ValueHeap* DAT_146577eb0;
extern const char DAT_142eb3898[]; // src: STRING "flash.utils.ByteArray"
void FUN_1420618a0(Multiname* name, ScriptVM* vm, const StringView* text);
ByteArrayClass* FUN_1420cc820(ScriptVM* vm, const Multiname* name, ApplicationDomain* domain);
bool FUN_1420b48d0(ByteArrayClass* actual, ByteArrayClass* expected);
void FUN_1422a45f0(ByteArrayValue* value, void* buffer, size_t length);
void FUN_1420c6890(BoxedValue* value);
void FUN_1420c6790(Namespace* nameSpace, uint32_t refCount);

bool TryTransferByteArray(ValueInterface* source, ByteArrayValue* value, void* buffer, size_t length)
{
    ScriptVM* vm = source->movie->runtime->vm;
    StringView className = {DAT_142eb3898, sizeof("flash.utils.ByteArray") - 1};
    Multiname name;
    FUN_1420618a0(&name, vm, &className);

    ByteArrayClass* byteArrayClass = FUN_1420cc820(vm, &name, vm->currentDomain);
    bool transferred;
    if (byteArrayClass)
    {
        ScriptObject* object = value->object;
        if (!object->traits)
            object->operations->initializeTraits(object);
        if (FUN_1420b48d0(object->traits->objectClass, byteArrayClass))
        {
            FUN_1422a45f0(value, buffer, length);
            transferred = true;
        }
        else
        {
            transferred = false;
        }
    }
    else
    {
        transferred = false;
    }

    BoxedValue& boxedName = name.name;
    ValueFlags flags = boxedName.flags;
    if (static_cast<int>(flags.kind) > ValueFlags::LastPlainKind)
    {
        if (static_cast<unsigned char>(flags.ownsStorage) != 0)
        {
            uint32_t* refCount = boxedName.storageRefCount;
            uint32_t remaining = *refCount - 1;
            *refCount = remaining;
            if (remaining == 0)
                DAT_146577eb0->operations->free(DAT_146577eb0, refCount);
            boxedName.storageRefCount = 0;
            boxedName.data = 0;
            boxedName.auxiliary = 0;
            boxedName.flags.kind = 0;
            boxedName.flags.ownsStorage = 0;
        }
        else
        {
            FUN_1420c6890(&boxedName);
        }
    }

    Namespace* nameSpace = name.nameSpace;
    if (nameSpace && !(reinterpret_cast<uintptr_t>(nameSpace) & 1))
    {
        if (nameSpace->refCount & 0x3fffff)
        {
            uint32_t refCount = --nameSpace->refCount;
            FUN_1420c6790(nameSpace, refCount);
        }
    }
    return transferred;
}
}   // namespace f4m_1420db9d0

// @f4 0x1420dbb20
namespace f4m_1420dbb20 {
// src: PC_PDB_2019 0x1420dbb20 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseGH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* place, const T& original) { ::new (place) T(original); }

        // destroys number elements, the last one first
        static void DestructArray(T* first, unsigned __int64 number)
        {
            T* last = first + (number - 1);
            for (unsigned __int64 done = 0; done < number; ++done)
            {
                last->~T();
                --last;
            }
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorGH : AllocatorBaseGH<Id>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteUInt30)
        template <>
        class PathDataEncoder<Array<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteUInt30(unsigned int v);

            Array<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends an unsigned value as 6, 14, 22 or 30 bits after a 2-bit width code (0 to 3), packed from the low bits
        // up. Returns the number of bytes written.
        unsigned int PathDataEncoder<Array<unsigned char, 2, ArrayDefaultPolicy> >::WriteUInt30(unsigned int v)
        {
            // 6 bits: one byte
            if (v <= 63)
            {
                Data->PushBack((unsigned char)(v << 2));
                return 1;
            }
            // 14 bits: two bytes
            if (v <= 16383)
            {
                Data->PushBack((unsigned char)((v << 2) | 1));
                Data->PushBack((unsigned char)(v >> 6));
                return 2;
            }
            // 22 bits: three bytes
            if (v <= 4194303)
            {
                Data->PushBack((unsigned char)((v << 2) | 2));
                Data->PushBack((unsigned char)(v >> 6));
                Data->PushBack((unsigned char)(v >> 14));
                return 3;
            }

            // 30 bits: four bytes
            Data->PushBack((unsigned char)((v << 2) | 3));
            Data->PushBack((unsigned char)(v >> 6));
            Data->PushBack((unsigned char)(v >> 14));
            Data->PushBack((unsigned char)(v >> 22));
            return 4;
        }
    }
}
}   // namespace f4m_1420dbb20

// @f4 0x1420dbec0
namespace f4m_1420dbec0 {
// Reasoned: writes a 32-bit value through the stream's write (0x48).
class FUN_1420dbec0_Stream
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();    virtual void Write(const void* data, uint32_t size); // 0x48

    void FUN_1420dbec0(uint32_t value);
};

void FUN_1420dbec0_Stream::FUN_1420dbec0(uint32_t value)
{
    uint32_t v = value;
    Write(&v, 4);
}
}   // namespace f4m_1420dbec0
