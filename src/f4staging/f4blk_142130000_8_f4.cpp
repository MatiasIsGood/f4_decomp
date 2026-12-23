// src/f4staging/f4blk_142130000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x1421380b0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421380b0 {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::TextureManager vftables (unnamed in the symbol map)
extern const void* const DAT_142ebb350[];
extern const void* const DAT_142ebb418[];
// Scaleform::Render::ImageUpdateSync vftable (unnamed in the symbol map)
extern const void* const DAT_142ebb308[];
// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void FUN_14210ead0(void* pthis);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void VirtualSlot13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info);
    };

    // Memory::pGlobalHeap
    extern MemoryHeap* DAT_146577eb0;

    template <class T, int SID>
    struct AllocatorLH
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
        }
        static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
        static void Free(void* p) { DAT_146577eb0->Free(p); }
        static void Construct(T* p, const T& src) { ::new (p) T(src); }
        static bool IsMovable() { return true; }
        static void Destruct(T* p) { p->~T(); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    struct ArrayDefaultPolicy
    {
        enum { Granularity = 4 };

        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }
        bool NeverShrinking() const { return false; }

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;

        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;
            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocator::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = SizePolicy::Granularity;
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Allocator::IsMovable())
                    {
                        Data = static_cast<T*>(Allocator::Realloc(Data, sizeof(T) * newCapacity));
                    }
                    else
                    {
                        T* newData = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                        UPInt i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Allocator::Construct(&newData[i], Data[i]);
                            Allocator::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Allocator::Destruct(&Data[i]);
                        Allocator::Free(Data);
                        Data = newData;
                    }
                }
                else
                    Data = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(this, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(this, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        ~ArrayDataBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(UPInt newSize) { this->ResizeNoConstruct(newSize); }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        __forceinline void Clear() { Data.Resize(0); }

        void RemoveAt(UPInt index)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                ArrayData::AllocatorType::Destruct(Data.Data + index);
                memmove(Data.Data + index, Data.Data + index + 1, (Data.Size - 1 - index) * sizeof(ValueType));
                --Data.Size;
            }
        }

        ArrayData Data;
    };
}

namespace Scaleform
{
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    template <class T, class B = T>
    class List
    {
    public:
        B* pPrev;
        B* pNext;
    };

    namespace Render
    {
        class ThreadCommandQueue;
        class Texture;
        class DepthStencilSurface;

        class TextureFormat
        {
        public:
            virtual ~TextureFormat();
        };

        class TextureCache : public RefCountVImpl
        {
        };

        class TextureManagerLocks : public RefCountVImpl
        {
        };

        class Image : public RefCountVImpl
        {
        };

        // stand-in: only the release (slot 2) is reached here
        class ImageUpdate
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void Release();
        };

        class ImageUpdateQueue
        {
        public:
            ~ImageUpdateQueue()
            {
                for (unsigned i = 0; i < Queue.GetSize(); i++)
                {
                    UPInt v = Queue[i];
                    if (v & 1)
                        ((ImageUpdate*)(v & ~(UPInt)1))->Release();
                    else
                        ((Image*)v)->Release();
                }
            }

            ArrayLH<UPInt> Queue;
        };

        // stand-in for RefCountBase<TextureManager,72>: its core destructor is out of line and unnamed
        class SF_NOVTABLE TextureManagerBase
        {
        public:
            virtual ~TextureManagerBase() { FUN_14210ead0(this); }

            int RefCount;
        };

        // stand-in: its vftable is unnamed, so it is stored here by hand
        class SF_NOVTABLE ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync() { *reinterpret_cast<const void* const**>(this) = DAT_142ebb308; }
        };

        class SF_NOVTABLE TextureManager : public TextureManagerBase, public ImageUpdateSync
        {
        public:
            // stand-in for the ThreadCommand-derived service command (RefCountBase core only)
            class SF_NOVTABLE ServiceCommand
            {
            public:
                virtual ~ServiceCommand() { FUN_14210ead0(this); }

                int RefCount;
                TextureManager* pManager;
            };

            virtual ~TextureManager();

            ServiceCommand ServiceCommandInstance;
            void* RenderThreadId;
            ThreadCommandQueue* pRTCommandQueue;
            Ptr<TextureCache> pTextureCache;
            Ptr<TextureManagerLocks> pLocks;
            ImageUpdateQueue ImageUpdates;
            ArrayLH<TextureFormat*> TextureFormats;
            List<Texture> Textures;
            List<Texture> TextureInitQueue;
            List<DepthStencilSurface> DepthStencilInitQueue;
        };

        // src: PC_PDB_2019 0x1421380b0
        TextureManager::~TextureManager()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ebb350;
            *reinterpret_cast<const void* const**>(static_cast<ImageUpdateSync*>(this)) = DAT_142ebb418;
            for (unsigned i = 0; i < TextureFormats.GetSize(); i++)
                delete TextureFormats[i];
            TextureFormats.Clear();
        }
    }
}
}   // namespace f4m_1421380b0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142138b10
namespace f4m_142138b10 {
class Heap_142138b10
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Free(void* memory);   // 0x60
};

extern Heap_142138b10* DAT_146577eb0;

namespace Scaleform {

class RefCountVImpl_FUN_14210ead0
{
public:
    virtual ~RefCountVImpl_FUN_14210ead0();

    void FUN_14210ec90();   // Release

    uint64_t refCount;
};

namespace Render {

class Texture : public RefCountVImpl_FUN_14210ead0
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();       // 0x40
};

class Image : public RefCountVImpl_FUN_14210ead0
{
public:
    virtual ~Image()
    {
        Texture* texture = (Texture*)_InterlockedExchange64((long long*)&pTexture, 0);
        if (texture) {
            texture->Slot8();
            texture->FUN_14210ec90();
        }
        if (pData)
            DAT_146577eb0->Free(pData);
    }

    Texture* pTexture;      // 0x10
    uint64_t pad18;
    void* pData;            // 0x20
};

class TextureImage : public Image
{
public:
    static void operator delete(void* memory) { DAT_146577eb0->Free(memory); }

    void* FUN_142138b10(uint32_t flags);

    char pad28[0x18];
};

void* TextureImage::FUN_142138b10(uint32_t flags)
{
    this->Image::~Image();
    if (flags & 1)
        operator delete(this);
    return this;
}

}
}
}   // namespace f4m_142138b10
