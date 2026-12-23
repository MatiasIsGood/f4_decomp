// src/f4staging/f4blk_142100000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142107040
namespace f4m_142107040 {
// src: PC_PDB_2019 0x142107040 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    struct ConstructorMov
    {
        static void Construct(void* place, const T& source) { ::new (place) T(source); }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH : public ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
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

    // src: PDB 1.10.155 (member, GetSize, operator[], PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (AddRef, Release)
        class Resource
        {
        public:
            void AddRef();
            void Release();
        };

        class MovieDef : public Resource
        {
        };

        class FontResource : public Resource
        {
        };
    }

    template <class T> class Ptr;

    template <>
    class Ptr<GFx::MovieDef>
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& other)
        {
            if (other.pObject)
            {
                other.pObject->AddRef();
            }
            pObject = other.pObject;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        Ptr& operator=(GFx::MovieDef* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        operator GFx::MovieDef*() const { return pObject; }

        GFx::MovieDef* pObject;
    };

    template <>
    class Ptr<GFx::FontResource>
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& other)
        {
            if (other.pObject)
            {
                other.pObject->AddRef();
            }
            pObject = other.pObject;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        Ptr& operator=(GFx::FontResource* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        operator GFx::FontResource*() const { return pObject; }

        GFx::FontResource* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (header helper G_SetFlag)
        template <unsigned long Mask> void G_SetFlag(unsigned long& flags, bool state);

        template <>
        inline void G_SetFlag<2>(unsigned long& flags, bool state)
        {
            if (state)
            {
                flags |= 2;
            }
            else
            {
                flags &= ~2;
            }
        }

        // src: PDB 1.10.155 (members, FontDesc, SetRegisteredFontsChanged)
        class MovieImpl
        {
        public:
            struct FontDesc
            {
                Ptr<MovieDef> pMovieDef;
                Ptr<FontResource> pFont;
            };

            bool RegisterFont(MovieDef* md, FontResource* fontRes);

            void SetRegisteredFontsChanged(bool changed) { G_SetFlag<2>(Flags2, changed); }

            uint8_t unknown000[0x2f84];
            unsigned long Flags2;
            uint8_t unknown2f88[0x10];
            ArrayLH<FontDesc, 2, ArrayDefaultPolicy> RegisteredFonts;
        };

        bool MovieImpl::RegisterFont(MovieDef* md, FontResource* fontRes)
        {
            for (unsigned __int64 i = 0, count = RegisteredFonts.GetSize(); i < count; ++i)
            {
                if (RegisteredFonts[i].pFont == fontRes && RegisteredFonts[i].pMovieDef == md)
                {
                    return false;
                }
            }

            FontDesc desc;
            desc.pFont = fontRes;
            desc.pMovieDef = md;
            RegisteredFonts.PushBack(desc);
            SetRegisteredFontsChanged(true);
            return true;
        }
    }
}
}   // namespace f4m_142107040

// @f4 0x142107150
namespace f4m_142107150 {
// RefCountImpl::Release.  src: traced callee 0x14210ec90
extern "C" void FUN_14210ec90(void* apObject);

namespace Scaleform {

// The geolocation/accelerometer state interface.  src: reasoned from the
// v-table slots (slot 0 = deleting dtor, +0x08 Register, +0x10 Unregister,
// +0x18 ?, +0x20 IsAccelerometerSupported)
class State {
public:
    virtual ~State();                                 // slot 0

    virtual bool RegisterAccelerometer(int aiId);     // v-table +0x08
    virtual bool UnregisterAccelerometer(int aiId);   // v-table +0x10
    virtual void Unk18();                             // v-table +0x18
    virtual bool IsAccelerometerSupported();          // v-table +0x20
};

// The intrusive smart pointer.  src: Scaleform::Ptr
template <class T>
class Ptr {
public:
    T* pObject;   // +0x00

    Ptr(T* apObject = 0) : pObject(apObject) {}
    ~Ptr()
    {
        if (pObject)
            FUN_14210ec90(pObject);
    }

    T* operator->() const { return pObject; }
};

// src: reasoned from the v-table slot used here
class StateBag {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual State* GetState(int aeState);   // v-table +0x18
};

// src: PC_PDB_2019 (Scaleform::GFX::Movie)
class Movie {
public:
    virtual void Unk00();
    uint8_t m_pad008[8];   // to +0x10
};

// src: PC_PDB_2019 0x142107150 (Scaleform::GFX::MovieImpl)
class MovieImpl : public Movie, public StateBag {
public:
    bool RegisterGeolocation(int geolocationId);
};

}

// Registers a geolocation with the movie's state object.  The state type is
// 11 (the accelerometer siblings use 10); the register slot is +0x08.
// The Ptr destructor makes this an /EHsc-less build, and the positive guard
// keeps the false-return block after the epilogue.
bool Scaleform::MovieImpl::RegisterGeolocation(int geolocationId)
{
    Ptr<State> pState = GetState(11);
    if (pState.pObject)
        return pState->RegisterAccelerometer(geolocationId);

    return false;
}
}   // namespace f4m_142107150

// @f4 0x1421077e0
namespace f4m_1421077e0 {
// src: PC_PDB_2019 0x1421077e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], RemoveAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void RemoveAt(unsigned __int64 index);

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (slot 0, member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { RefCount++; }
        void Release() const;

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (member, constructors, destructor, operator==)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        bool operator==(T* p) const { return pObject == p; }

        T* pObject;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            // src: PDB 1.10.155 (member, AddRef, Release, destroyHelper)
            class Entry
            {
            public:
                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        destroyHelper();
                    }
                }

                uint8_t unknown000[0x8];
                unsigned __int64 RefCount;

            protected:
                void destroyHelper();
            };
        }

        // src: PDB 1.10.155 (base)
        class TreeNode : public ContextImpl::Entry
        {
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (base)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        };

        class DisplayObjContainer : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (IndirectTransPair with its members and constructor, member, RemoveIndirectTransformPair)
        class MovieImpl
        {
        public:
            struct IndirectTransPair
            {
                IndirectTransPair() : OrigParentDepth(-1) {}

                Ptr<Render::TreeNode> TransformParent;
                Ptr<DisplayObjectBase> Obj;
                Ptr<DisplayObjContainer> OriginalParent;
                int OrigParentDepth;
            };

            IndirectTransPair RemoveIndirectTransformPair(DisplayObjectBase* obj);

            uint8_t unknown000[0x3128];
            ArrayLH<IndirectTransPair, 2, ArrayDefaultPolicy> IndirectTransformPairs;
        };

        MovieImpl::IndirectTransPair MovieImpl::RemoveIndirectTransformPair(DisplayObjectBase* obj)
        {
            // hands back the pair of the object and drops it from the list; an empty pair when there is none
            for (unsigned __int64 index = 0, count = IndirectTransformPairs.GetSize(); index < count; ++index)
            {
                if (IndirectTransformPairs[index].Obj == obj)
                {
                    IndirectTransPair pair = IndirectTransformPairs[index];
                    IndirectTransformPairs.RemoveAt(index);
                    return pair;
                }
            }
            return IndirectTransPair();
        }
    }
}
}   // namespace f4m_1421077e0
