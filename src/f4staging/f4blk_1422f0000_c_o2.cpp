// src/f4staging/f4blk_1422f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <new>

// @f4 0x1422fc020
namespace f4m_1422fc020 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1422fc020
template <>
void ArrayDataBase<char, AllocatorGH<char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<char, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (char*)Allocator::Realloc(Data, sizeof(char) * newCapacity);
        } else {
            Data = (char*)Allocator::Alloc(pheapAddr, sizeof(char) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422fc020

// @f4 0x1422fc0c0
namespace f4m_1422fc0c0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1422fc020(ArrData* self, void* heap, uint64_t newCap);

void target_1422fc0c0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1422fc020(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1422fc020(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422fc0c0

// @f4 0x1422fc120
namespace f4m_1422fc120 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class Stream
{
public:
    void FUN_1422fc120(int position);

    uint8_t unknown000[0x20];
    class Source* source;
    uint8_t unknown028[1];
    uint8_t flag029;
    uint8_t unknown02a[0x22];
    uint32_t field04c;
    uint32_t field050;
    uint32_t field054;
    uint8_t flag058;
};

class Source
{
public:
    virtual uint32_t unknown000();
    virtual uint32_t unknown008();
    virtual uint32_t unknown010();
    virtual uint32_t unknown018();
    virtual uint32_t unknown020();
    virtual uint32_t unknown028();
    virtual uint32_t unknown030();
    virtual uint32_t unknown038();
    virtual uint32_t unknown040();
    virtual uint32_t unknown048();
    virtual uint32_t unknown050();
    virtual uint32_t unknown058();
    virtual uint32_t unknown060();
    virtual uint32_t unknown068();
    virtual int32_t unknown070(uint32_t position, uint8_t mode);
};

void Stream::FUN_1422fc120(int position)
{
    flag029 = 0;
    uint32_t available = field054 - field050;
    if (position < (int32_t)available || position >= (int32_t)field054)
    {
        if (flag058 == 0 && field04c + available == (uint32_t)position)
            return;
        int32_t result = source->unknown070(position, 0);
        if (result >= 0)
        {
            flag058 = 0;
            field054 = position;
            field04c = 0;
            field050 = 0;
        }
        return;
    }
    field04c = field050 - field054 + position;
}
}   // namespace f4m_1422fc120

// @f4 0x1422fc1a0
namespace f4m_1422fc1a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0x8];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    unsigned char m30; // +0x30
};

void FUN_14210ec90(void*);
void FUN_142124670(void*);

int FUN_1422fc1a0(Object* apArg1)
{
    FUN_142124670(&apArg1->m30);
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20);
    }
    apArg1->m20 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return 0;
}
}   // namespace f4m_1422fc1a0

// @f4 0x1422fc1e0
namespace f4m_1422fc1e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class File
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual int unknown070(uint32_t position, uint32_t flag);
};

struct Stream
{
    uint8_t unknown000[0x20];
    File* unknown020;
    uint8_t unknown028[0x24];
    uint32_t unknown04c;
    uint32_t unknown050;
    uint32_t unknown054;
};

void FUN_1422fc1e0(Stream* object)
{
    File* file = object->unknown020;
    int result = file->unknown070(object->unknown054 - object->unknown050 + object->unknown04c, 0);
    if (result != -1)
    {
        object->unknown04c = 0;
        object->unknown050 = 0;
        object->unknown054 = result;
    }
}
}   // namespace f4m_1422fc1e0

// @f4 0x1422fc2b0
namespace f4m_1422fc2b0 {
// Scaleform::Render::ImageFileHandlerRegistry::ImageFileHandlerRegistry(unsigned int, ...)
// src: PC_PDB_2019 0x1422fc2b0 (Scaleform/Render/ImageFiles/Render_ImageFile.cpp); body as in the Scaleform SDK.

namespace Scaleform
{
    typedef size_t UPInt;

    // src: Scaleform SDK (AllocatorGH, reduced)
    template <class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    // src: Scaleform SDK (ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        UPInt GetCapacity() const { return Capacity; }

        UPInt Capacity;
    };

    // src: Scaleform SDK (ArrayDataBase, reduced)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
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

        T* Data;             // 00
        UPInt Size;          // 08
        SizePolicy Policy;   // 10
    };

    // src: Scaleform SDK (ArrayData, reduced)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef T ValueType;

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: Scaleform SDK (ArrayBase, reduced)
    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        void PushBack(const ValueType& val) { Data.PushBack(val); }

        ArrayData Data;
    };

    // src: Scaleform SDK (Array<T, SID, SizePolicy>)
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
    {
    };

    namespace Render
    {
        class ImageFileHandler;
        class Image;
        class File;
        struct ImageCreateArgs;

        // src: reasoned name (the class's vtable, not bound in the symbol map)
        extern const void* const DAT_142ee9150[];

        // src: PC_PDB_2019 (Scaleform::Render::ImageFileHandlerRegistry; polymorphic, its vtable set by hand)
        class ImageFileHandlerRegistry
        {
        public:
            ImageFileHandlerRegistry(unsigned int handlerCount, ...);

            void AddHandler(ImageFileHandler* handler) { Handlers.PushBack(handler); }

            const void* const* vftable;                                // 00
            Array<ImageFileHandler*, 2, ArrayDefaultPolicy> Handlers;   // 08
        };

        // src: PC_PDB_2019 0x1422fc2b0
        ImageFileHandlerRegistry::ImageFileHandlerRegistry(unsigned int handlerCount, ...)
            : vftable(DAT_142ee9150)
        {
            va_list args;
            va_start(args, handlerCount);
            for (unsigned int i = 0; i < handlerCount; ++i)
            {
                ImageFileHandler* handler = va_arg(args, ImageFileHandler*);
                if (handler)
                    AddHandler(handler);
            }
            va_end(args);
        }
    }
}
}   // namespace f4m_1422fc2b0

// @f4 0x1422fc460
namespace f4m_1422fc460 {
extern const void* const DAT_142ee9150[];

struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};

extern ScaleformMemoryHeap* DAT_146577eb0;

void FUN_140003110(void* pointer);

namespace Scaleform {
namespace Render {

class ImageFileHandlerRegistry
{
public:
    void* Handlers[2];

    virtual void* scalar_deleting_destructor(unsigned int flags);
};

}
}

// src: PC_PDB_2019 0x1422fc460
void* Scaleform::Render::ImageFileHandlerRegistry::scalar_deleting_destructor(unsigned int flags)
{
    *(const void* const**)((uint8_t*)this + 0) = DAT_142ee9150;
    if (Handlers[0]) {
        DAT_146577eb0->vtbl->Free(DAT_146577eb0, Handlers[0]);
    }
    if (flags & 1) {
        FUN_140003110(this);
    }
    return this;
}
}   // namespace f4m_1422fc460

// @f4 0x1422fc4b0
namespace f4m_1422fc4b0 {
// src: PC_PDB_2019 0x1422fc4b0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.Capacity >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
class ArrayData : public ArrayDataBase<T, Allocator, SizePolicy> {
public:
    typedef T ValueType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const ValueType& val) {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        ::new ((void*)(this->Data + this->Size - 1)) ValueType(val);
    }
};

template <class ArrayDataType>
class ArrayBase {
public:
    typedef typename ArrayDataType::ValueType ValueType;
    ArrayDataType Data;

    UPInt GetSize() const { return Data.Size; }
    ValueType& operator[](UPInt index) { return Data.Data[index]; }
    const ValueType& operator[](UPInt index) const { return Data.Data[index]; }

    void PushBack(const ValueType& val) {
        Data.PushBack(val);
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > {
};

namespace Render {

class ImageFileHandler {
public:
    virtual ~ImageFileHandler() {}
    virtual UInt32 GetFormat() const = 0;
};

class ImageFileHandlerRegistry {
public:
    virtual ~ImageFileHandlerRegistry() {}
    Array<ImageFileHandler*, 2, ArrayDefaultPolicy> Handlers;

    void AddHandler(ImageFileHandler* handler);
};

void ImageFileHandlerRegistry::AddHandler(ImageFileHandler* handler)
{
    if (!handler)
        return;

    for (UInt32 i = 0; i < Handlers.GetSize(); ++i)
    {
        if (Handlers[i]->GetFormat() == handler->GetFormat())
            return;
    }

    Handlers.PushBack(handler);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422fc4b0

// @f4 0x1422fc5b0
namespace f4m_1422fc5b0 {
struct Item_1422fc5b0 {
    virtual void unk00() = 0;
    virtual uint32_t unk08() = 0;
    virtual bool unk10() = 0;
    virtual void unk18() = 0;
    virtual bool unk20(void* a, void* b, void* c) = 0;
};

struct Container_1422fc5b0 {
    uint64_t unk00;                  
    Item_1422fc5b0** items;          
    uint64_t count;                  
};

uint32_t FUN_1422fc5b0(Container_1422fc5b0* container, Item_1422fc5b0** result, void* a, void* b, void* c)
{
    Item_1422fc5b0* item;
    Item_1422fc5b0* localResult;
    Item_1422fc5b0** out = result ? result : &localResult;

    for (uint64_t index = 0; index < container->count; ++index) {
        if (container->items[index]->unk10()) {
            item = container->items[index];
            if (item->unk20(a, b, c)) {
                *out = item;
                return item->unk08();
            }
        }
    }

    *out = 0;
    return 1;
}
}   // namespace f4m_1422fc5b0

// @f4 0x1422fc670
namespace f4m_1422fc670 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

class ImageFileReader;

enum ImageFileFormat : uint32_t
{
};

class ImageFileHandlerRegistry
{
public:
    ImageFileReader* FUN_1422fc670(ImageFileFormat format);

    uint8_t unknown000[8];
    ImageFileReader** readers;
    uint64_t count;
};

class ImageFileReader
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008();
    virtual bool unknown010();
};

ImageFileReader* ImageFileHandlerRegistry::FUN_1422fc670(ImageFileFormat format)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        if (!readers[index]->unknown010())
            continue;
        if (readers[index]->unknown008() == format)
            return readers[index];
    }
    return nullptr;
}

} }
}   // namespace f4m_1422fc670

// @f4 0x1422fc700
namespace f4m_1422fc700 {
// src: PC_PDB_2019 0x1422fc700

enum ImageFileFormat : int {
    IFF_UNKNOWN = 0
};

class ImageFileWriter;

class ImageFileHandler {
public:
    virtual ~ImageFileHandler() {}
    virtual ImageFileFormat GetFormat() const { return IFF_UNKNOWN; }
    virtual ImageFileWriter* CreateWriter() const { return 0; }
    virtual bool IsWriter() const { return false; }
};

class ImageFileWriter : public ImageFileHandler {};

struct ImageFileHandlerArray {
    ImageFileHandler** data;
    size_t count;
    size_t capacity;
};

class ImageFileHandlerRegistry {
public:
    ImageFileWriter* FUN_1422fc700(ImageFileFormat format);
    void* vfptr;
    ImageFileHandlerArray Handlers;
};

ImageFileWriter* ImageFileHandlerRegistry::FUN_1422fc700(ImageFileFormat format) {
    for (size_t i = 0; i < Handlers.count; ++i) {
        if (Handlers.data[i]->IsWriter() && Handlers.data[i]->GetFormat() == format)
            return static_cast<ImageFileWriter*>(Handlers.data[i]);
    }
    return 0;
}
}   // namespace f4m_1422fc700

// @f4 0x1422fc7a0
namespace f4m_1422fc7a0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { class ImageFileHandler; }

    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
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

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422fc7a0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<Render::ImageFileHandler*, AllocatorGH<Render::ImageFileHandler*, 2>, ArrayDefaultPolicy>::PushBack(Render::ImageFileHandler* const& val);
}
}   // namespace f4m_1422fc7a0

// @f4 0x1422fc820
namespace f4m_1422fc820 {
namespace Scaleform {

class File;

// Stand-in for Scaleform::Ptr<C>, the intrusive smart pointer (one pointer member); layout only.
template <class C>
class Ptr_1422fc820
{
public:
    C* pObject;
};

namespace Render {

class Image;
struct ImageCreateArgs;

struct ImageFileInfo_1422fc820
{
    unsigned int Format;
    void* Ptr0;
    void* Ptr1;
    void* Ptr2;
    unsigned int Flags;
};

class ImageSourceReader_1422fc820
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void Release();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual Image* ReadImage(const ImageCreateArgs& args);
};

class ImageFileHandler_1422fc820
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual ImageSourceReader_1422fc820* MakeReader(File* file, ImageFileInfo_1422fc820* info) const;
};

class ImageFileReader : public ImageFileHandler_1422fc820
{
public:
    virtual Image* Read(File* file, const ImageCreateArgs& args) const;
};

// src: PC_PDB_2019 0x1422fc820
Image* ImageFileReader::Read(File* file, const ImageCreateArgs& args) const
{
    Image* result = 0;
    ImageFileInfo_1422fc820 info;
    info.Format = 0;
    info.Ptr0 = 0;
    info.Ptr1 = 0;
    info.Ptr2 = 0;
    info.Flags = 0;
    Ptr_1422fc820<ImageSourceReader_1422fc820> reader = { MakeReader(file, &info) };
    if (reader.pObject)
    {
        result = reader.pObject->ReadImage(args);
        reader.pObject->Release();
    }
    return result;
}

} }
}   // namespace f4m_1422fc820

// @f4 0x1422fc8a0
namespace f4m_1422fc8a0 {
namespace Scaleform {

class File;

namespace Render {

class Image;
struct ImageCreateArgs;

class ImageFileHandler
{
public:
    virtual ~ImageFileHandler() {}
    virtual int GetFormat() const { return 0; }
    virtual bool IsReader() const { return false; }
    virtual int GetUnused3() const { return 0; }
    virtual bool ReadHeader(File* file, void* header, void* extra) const { return false; }
    virtual int GetUnused5() const { return 0; }
    virtual Image* ReadImage(File* file, const ImageCreateArgs& args) const { return 0; }
};

class ImageFileHandlerRegistry
{
public:
    virtual ~ImageFileHandlerRegistry() {}
    virtual Image* ReadImage(File* file, const ImageCreateArgs& args) const;

    ImageFileHandler** Data;        // 0x08
    unsigned __int64 Size;          // 0x10
    unsigned __int64 Capacity;      // 0x18
};

// src: PC_PDB_2019 0x1422fc8a0
Image* ImageFileHandlerRegistry::ReadImage(File* file, const ImageCreateArgs& args) const
{
    for (unsigned __int64 i = 0; i < Size; ++i)
    {
        if (Data[i]->IsReader())
        {
            ImageFileHandler* handler = Data[i];
            if (handler->ReadHeader(file, 0, 0))
                return handler->ReadImage(file, args);
        }
    }
    return 0;
}

} }
}   // namespace f4m_1422fc8a0

// @f4 0x1422fc940
namespace f4m_1422fc940 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { class ImageFileHandler; }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1422fc940
	template <>
	void ArrayDataBase<Render::ImageFileHandler*, AllocatorGH<Render::ImageFileHandler*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<Render::ImageFileHandler*, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::ImageFileHandler**)AllocatorGH<Render::ImageFileHandler*, 2>::Realloc(Data, sizeof(Render::ImageFileHandler*) * newCapacity);
			else
				Data = (Render::ImageFileHandler**)AllocatorGH<Render::ImageFileHandler*, 2>::Alloc(pheapAddr, sizeof(Render::ImageFileHandler*) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_1422fc940

// @f4 0x1422fc9e0
namespace f4m_1422fc9e0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1422fc940(ArrData* self, void* heap, uint64_t newCap);

void target_1422fc9e0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1422fc940(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1422fc940(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422fc9e0

// @f4 0x1422fcdb4
namespace f4m_1422fcdb4 {
namespace Scaleform {
namespace GFx {

struct ImageFileHandlerRegistryPrimaryBase_1422fcdb4 {
    virtual ~ImageFileHandlerRegistryPrimaryBase_1422fcdb4();
    char pad[0x10];
};

struct ImageFileHandlerRegistrySecondaryBase_1422fcdb4 {
    virtual ~ImageFileHandlerRegistrySecondaryBase_1422fcdb4();
};

class ImageFileHandlerRegistry : public ImageFileHandlerRegistryPrimaryBase_1422fcdb4, public ImageFileHandlerRegistrySecondaryBase_1422fcdb4 {
public:
    // src: RTTI 0x1422fcdb4
    virtual ~ImageFileHandlerRegistry();
};

} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1422fcdb4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1422fcdb4<Scaleform::GFx::ImageFileHandlerRegistry>();
}   // namespace f4m_1422fcdb4

// @f4 0x1422fcdc0
namespace f4m_1422fcdc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*, int);

void* FUN_1422fcdc0(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18, apArg2);
    }
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422fcdc0

// @f4 0x1422fce20
namespace f4m_1422fce20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* FUN_1422fce20(int apArg2);
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf3();
    virtual void vf2();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6() throw();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object2* __restrict DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
extern unsigned char DAT_142ee9150[];
void* FUN_14210ead0(void*);

void* Object::FUN_1422fce20(int apArg2)
{
    this->m18 = DAT_142ee9150;
    if ((&this->m20)[0] != 0)
    {
        DAT_146577eb0->vf12((this->m20));
    }
    this->m0 = DAT_142eb8ff8;
    FUN_14210ead0(this);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(this);
    }
    return this;
}
}   // namespace f4m_1422fce20

// @f4 0x1422fcea0
namespace f4m_1422fcea0 {
struct SourceData_1422fcea0
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Holder_1422fcea0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct Param_1422fcea0
{
    uint32_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct Target_1422fcea0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(Param_1422fcea0* param);
};

void FUN_1422fcea0(Holder_1422fcea0* holder, SourceData_1422fcea0* source, Target_1422fcea0* target)
{
    Param_1422fcea0 param;
    param.unk08 = source->unk08;
    param.unk00 = source->unk10;
    param.unk18 = 0;
    param.unk10 = holder->unk18;
    param.unk20 = (source->unk14 == 3) ? 9 : 0;
    target->unk60(&param);
}
}   // namespace f4m_1422fcea0
