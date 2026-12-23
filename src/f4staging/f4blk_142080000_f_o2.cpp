// src/f4staging/f4blk_142080000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14208f060
namespace f4m_14208f060 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208f060
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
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

    void FUN_14210ec90(void* object);

    
    class AmpMovieObjectDesc
    {
    public:
        // RefCountImpl::Release, not yet named in the shared symbol map.
        void Release() { FUN_14210ec90(this); }
    };
    

    template void ConstructorMov<Ptr<AmpMovieObjectDesc> >::DestructArray(Ptr<AmpMovieObjectDesc>* p, UPInt count);
}
}   // namespace f4m_14208f060

// @f4 0x14208f0b0
namespace f4m_14208f0b0 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208f0b0
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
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

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

        mutable int RefCount;
    };

    namespace GFx { 
    class DisplayObjectBase : public RefCountNTSImpl
    {
    };
    } 

    template void ConstructorMov<Ptr<GFx::DisplayObjectBase> >::DestructArray(Ptr<GFx::DisplayObjectBase>* p, UPInt count);
}
}   // namespace f4m_14208f0b0

// @f4 0x14208f100
namespace f4m_14208f100 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208f100
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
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

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

        mutable int RefCount;
    };

    namespace GFx { 
    class InteractiveObject : public RefCountNTSImpl
    {
    };
    } 

    template void ConstructorMov<Ptr<GFx::InteractiveObject> >::DestructArray(Ptr<GFx::InteractiveObject>* p, UPInt count);
}
}   // namespace f4m_14208f100

// @f4 0x14208f150
namespace f4m_14208f150 {
struct RefCounted_142084670;
void FUN_1420c6790(RefCounted_142084670*);

struct RefCounted_14208f150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;     
};

void FUN_14208f150(uint64_t* slots, uint64_t count)
{
    uint64_t* slot = slots + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                RefCounted_14208f150* object = (RefCounted_14208f150*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    FUN_1420c6790((RefCounted_142084670*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace f4m_14208f150

// @f4 0x14208f1b0
namespace f4m_14208f1b0 {
struct ScrapItemRefCounted_14208f1b0
{
    uint8_t unk00[0x18];              
    int32_t refCount;                 
};

void FUN_1421aca00(ScrapItemRefCounted_14208f1b0* item);

void FUN_14208f1b0(ScrapItemRefCounted_14208f1b0** data, uint64_t count)
{
    ScrapItemRefCounted_14208f1b0** cursor = data - 1 + count;
    while (count != 0)
    {
        ScrapItemRefCounted_14208f1b0* item = *cursor;
        if (item != 0)
        {
            if ((uintptr_t)item & 1)
                *cursor = (ScrapItemRefCounted_14208f1b0*)((uintptr_t)item - 1);
            else if (--item->refCount == 0)
                FUN_1421aca00(item);
        }
        --cursor;
        --count;
    }
}
}   // namespace f4m_14208f1b0

// @f4 0x14208f210
namespace f4m_14208f210 {
struct RefCounted_142084670;
void FUN_1420c6790(RefCounted_142084670*);

struct RefCounted_14208f210
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;     
};

void FUN_14208f210(uint64_t* slots, uint64_t count)
{
    uint64_t* slot = slots + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                RefCounted_14208f210* object = (RefCounted_14208f210*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    FUN_1420c6790((RefCounted_142084670*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace f4m_14208f210

// @f4 0x14208f270
namespace f4m_14208f270 {
struct RefCounted_142084670;
void FUN_1420c6790(RefCounted_142084670*);

struct RefCounted_14208f270
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;     
};

void FUN_14208f270(uint64_t* slots, uint64_t count)
{
    uint64_t* slot = slots + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                RefCounted_14208f270* object = (RefCounted_14208f270*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    FUN_1420c6790((RefCounted_142084670*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace f4m_14208f270

// @f4 0x14208f2d0
namespace f4m_14208f2d0 {
struct RefCounted_142084670;
void FUN_1420c6790(RefCounted_142084670*);

struct RefCounted_14208f2d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;     
};

void FUN_14208f2d0(uint64_t* slots, uint64_t count)
{
    uint64_t* slot = slots + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                RefCounted_14208f2d0* object = (RefCounted_14208f2d0*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    FUN_1420c6790((RefCounted_142084670*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace f4m_14208f2d0

// @f4 0x14208f330
namespace f4m_14208f330 {
struct RefCounted_142084670;
void FUN_1420c6790(RefCounted_142084670*);

struct RefCounted_14208f330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;     
};

void FUN_14208f330(uint64_t* slots, uint64_t count)
{
    uint64_t* slot = slots + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                RefCounted_14208f330* object = (RefCounted_14208f330*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    FUN_1420c6790((RefCounted_142084670*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace f4m_14208f330

// @f4 0x14208f390
namespace f4m_14208f390 {
struct RefCounted_142084670;
void FUN_1420c6790(RefCounted_142084670*);

struct RefCounted_14208f390
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;     
};

void FUN_14208f390(uint64_t* slots, uint64_t count)
{
    uint64_t* slot = slots + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                RefCounted_14208f390* object = (RefCounted_14208f390*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    FUN_1420c6790((RefCounted_142084670*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace f4m_14208f390

// @f4 0x14208f3f0
namespace f4m_14208f3f0 {
struct RefCounted_142084670;
void FUN_1420c6790(RefCounted_142084670*);

struct RefCounted_14208f3f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;     
};

void FUN_14208f3f0(uint64_t* slots, uint64_t count)
{
    uint64_t* slot = slots + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                RefCounted_14208f3f0* object = (RefCounted_14208f3f0*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    FUN_1420c6790((RefCounted_142084670*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace f4m_14208f3f0

// @f4 0x14208f450
namespace f4m_14208f450 {
namespace Scaleform { namespace GFx { namespace AS3 {

template <unsigned N> class RefCountBaseGC
{
    void ReleaseInternal() const;
public:
    void Release()
    {
        if (RefCount & 0x3FFFFF) {
            --RefCount;
            ReleaseInternal();
        }
    }
    char pad00[0x20];
    uint32_t RefCount;
};

namespace Instances { namespace fl { class XML : public RefCountBaseGC<328> {}; } }

template <class T> struct SPtr
{
    ~SPtr()
    {
        if (pObject) {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }
    T* pObject;
};

} } }

namespace Scaleform {
template <class T> struct ConstructorMov { static void DestructArray(T* p, size_t count); };

// src: PC_PDB_2019 0x14208f450
template <>
void ConstructorMov<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XML> >::DestructArray(GFx::AS3::SPtr<GFx::AS3::Instances::fl::XML>* p, size_t count)
{
    for (p += count - 1; count != 0; --count, --p)
        p->~SPtr();
}
}
}   // namespace f4m_14208f450

// @f4 0x14208f4b0
namespace f4m_14208f4b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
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

extern Object3* DAT_146577eb0;

void FUN_14208f4b0(void* apArg1, unsigned __int64 apArg2)
{
    Object* cur = (Object*)((uint8_t*)((uint8_t*)apArg1 - 8) + apArg2 * 8);
    unsigned __int64 cur2 = apArg2;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            void* value3 = cur->m0;
            if (--cur->m0->m0 == 0)
            {
                DAT_146577eb0->vf12(value3);
            }
        }
        cur = (Object*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
}
}   // namespace f4m_14208f4b0

// @f4 0x14208f500
namespace f4m_14208f500 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208f500
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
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



    namespace GFx
    {
        class ASStringManager;

        class ASStringNode
        {
        public:
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            void ReleaseNode();

            const char*      pData;
            ASStringManager* pManager;
            ASStringNode*    pNextAlloc;
            uint32_t         RefCount;
            uint32_t         HashFlags;
            uint32_t         Size;
        };

        class ASConstString
        {
        public:
            ~ASConstString() { pNode->Release(); }

        protected:
            mutable ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        };
    }

    template void ConstructorMov<GFx::ASString >::DestructArray(GFx::ASString* p, UPInt count);
}
}   // namespace f4m_14208f500

// @f4 0x14208f550
namespace f4m_14208f550 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208f550
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    namespace GFx { namespace AS3
    {
        class Value
        {
        public:
            unsigned long Flags;
            void*         Bonus;
            void*         VS1;
            void*         VS2;
        };

        class CallFrame
        {
        public:
            ~CallFrame();

            bool         DiscardResult;
            bool         ACopy;
            UPInt        ScopeStackBaseInd;
            const UPInt* CP;
            void*        pRegisterFile;
            void*        pHeap;
            void*        pFile;
            UPInt        MBIIndex;
            const void*  pSavedScope;
            const void*  OriginationTraits;
            void*        pScopeStack;
            Value*       PrevInitialStackPos;
            void*        DefXMLNamespace;
            Value*       PrevFirstStackPos;
            Value        Invoker;
        };
    } }

    template void ConstructorMov<GFx::AS3::CallFrame>::DestructArray(GFx::AS3::CallFrame* p, UPInt count);
}
}   // namespace f4m_14208f550

// @f4 0x14208f5b0
namespace f4m_14208f5b0 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208f5b0
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    namespace GFx { namespace AS3
    {
        class GASRefCountBase;

        template<class T>
        class SPtr
        {
        public:
            T* pObject;
        };

        namespace Abc
        {
            enum MultinameKind
            {
                MN_QName = 0x07
            };
        }

        class Value
        {
        public:
            unsigned long Flags;
            void*         Bonus;
            void*         VS1;
            void*         VS2;
        };

        class Multiname
        {
        public:
            ~Multiname();

            Abc::MultinameKind    Kind;
            SPtr<GASRefCountBase> Obj;
            Value                 Name;
        };
    } }

    template void ConstructorMov<GFx::AS3::Multiname>::DestructArray(GFx::AS3::Multiname* p, UPInt count);
}
}   // namespace f4m_14208f5b0

// @f4 0x14208f620
namespace f4m_14208f620 {
// src: PC_PDB_2019 0x14208f620
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Array.h / SF_Memory.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const void* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const void* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;

            class WeakProxy
            {
            public:
                void Release()
                {
                    if (--RefCount == 0)
                        DAT_146577eb0->Free(this);
                }

                int RefCount;
            };
        }
    }
}

// Value::ReleaseInternal (not in the symbol map).
void FUN_1420c6890(Scaleform::GFx::AS3::Value* pValue);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            FUN_1420c6890(this);
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

            private:
                void ReleaseWeakRef()
                {
                    Bonus->Release();
                    Flags &= ~(kKindMask | kWeakRef);
                    Bonus = 0;
                    value.VPtr[0] = 0;
                    value.VPtr[1] = 0;
                }

            public:
                unsigned int Flags;
                WeakProxy* Bonus;
                union
                {
                    unsigned __int64 VU64[2];
                    void* VPtr[2];
                } value;
            };
        }
    }
}


namespace Scaleform
{
    template <class T>
    struct ConstructorMov
    {
        static void DestructArray(T* p, UPInt count);
    };
}

template <>
void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Value>::DestructArray(Scaleform::GFx::AS3::Value* p, Scaleform::UPInt count)
{
    p += count - 1;
    for (UPInt i = 0; i < count; ++i, --p)
        p->~Value();
}
}   // namespace f4m_14208f620

// @f4 0x14208f7d0
namespace f4m_14208f7d0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;
    typedef long SInt32;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    namespace GFx
    {
        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Object;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release() const
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                void* unk00[4];
                mutable unsigned RefCount;
            };

            struct WeakProxy
            {
                int RefCount;
            };

            class Value
            {
            public:
                ~Value() { ReleaseIfRefCounted(); }

                int GetKind() const { return (int)(Flags & 0x1F); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            DAT_146577eb0->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.p1 = 0;
                        value.p2 = 0;
                    }
                    else
                        ReleaseInternal();
                }
                void ReleaseIfRefCounted()
                {
                    if (IsRefCounted())
                        Release();
                }

            private:
                void ReleaseInternal();

            public:
                unsigned Flags;
                union
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                struct
                {
                    void* p1;
                    void* p2;
                } value;
            };

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
                SPInt Get() const { return Index; }

            private:
                SPInt Index;
            };

            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown,
                    BT_Value,
                    BT_ValueArray,
                    BT_ObjectAS,
                    BT_ObjectCpp,
                    BT_Boolean,
                    BT_Int,
                    BT_UInt,
                    BT_Number,
                    BT_String
                };

                BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
                SInt32 GetValueInd() const { return ValueInd; }
                bool IsCppBinding() const { return CppBinding != 0; }

                __forceinline void DestroyPrimitiveMember(Object& obj) const
                {
                    char* p = (char*)&obj + GetValueInd();
                    switch (GetBindingType())
                    {
                    case BT_ValueArray:
                        ((Value*)p)->~Value();
                        break;
                    case BT_ObjectAS:
                        {
                            UPInt& v = *(UPInt*)p;
                            if (v)
                            {
                                UPInt ptr = v & ~(UPInt)6;
                                if (ptr & 1)
                                    v = (UPInt)((int)v & 6) + (ptr - 1);
                                else
                                    ((const RefCountBaseGC<328>*)ptr)->Release();
                            }
                        }
                        break;
                    case BT_String:
                        {
                            ASStringNode* node = *(ASStringNode**)p;
                            if (node)
                                node->Release();
                        }
                        break;
                    default:
                        break;
                    }
                }

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                void* pNs;
                void* CTraits;
                void* File;
                const void* TI;
            };

            class Slots
            {
            public:
                struct Entry
                {
                    ASString First;
                    SPInt Prev;
                    SlotInfo Second;
                };

                UPInt GetSlotInfoNum() const { return VArraySize + FirstOwnSlotNum; }
                struct EntryView_14208f7d0
                {
                    const Entry* pItems;
                    EntryView_14208f7d0(const Entry* apItems) : pItems(apItems) {}
                    const Entry& operator[](UPInt i) const { return pItems[i]; }
                };

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind.Get() < 0 || (UPInt)ind.Get() < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);
                    const EntryView_14208f7d0& kEntries = EntryView_14208f7d0(VArray);
                    return kEntries[(UInt32)ind.Get() - FirstOwnSlotNum].Second;
                }

            public:
                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                Entry* VArray;
                UPInt VArraySize;
                UPInt VArrayPolicy;
                void* Set;
            };

            class GCBase
            {
            public:
                virtual ~GCBase();

                void* unk08[4];
            };

            class Traits : public GCBase, public Slots
            {
            public:
                void DestructTail(Object& obj) const;
            };

            // src: PC_PDB_2019 0x14208f7d0
            void Traits::DestructTail(Object& obj) const
            {
                UPInt i = GetSlotInfoNum();
                while (i > 0)
                {
                    --i;
                    const SlotInfo& si = GetSlotInfo(AbsoluteIndex(i));
                    if (si.IsCppBinding())
                        continue;
                    si.DestroyPrimitiveMember(obj);
                }
            }
        }
    }
}
}   // namespace f4m_14208f7d0

// @f4 0x14208f920
namespace f4m_14208f920 {
namespace Scaleform {

typedef size_t UPInt;

// A counted pointer.
template <class C>
class Ptr {
public:
    Ptr(const Ptr<C>& other) : pObject(other.pObject)
    {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }

    C* pObject;
};

// A growable array of plain items.
template <class T>
class ArrayLH {
public:
    const UPInt& GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
};

namespace Render {

namespace ContextImpl {

struct EntryData;
struct EntryPage;

// The current data of every entry of one page.
struct SnapshotPage {
    SnapshotPage* pPrev;
    SnapshotPage* pNext;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    EntryPage* pEntryPage;
    EntryData* pData[72];
};

// A node handle of the render context; its data lives in the page's snapshot.
class Entry {
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0) {
            destroyHelper();
        }
    }

protected:
    void destroyHelper();

    inline EntryPage* getEntryPage() const;
    inline ptrdiff_t getIndex() const;

    EntryData* pNative;
    UPInt RefCount;
    void* pChange;
    void* pPropagateNext;
    Entry* pParent;
    Entry* pPrev;
    Entry* pNext;
};

// A page of entries; pages are 4 KB aligned so an entry finds its page from its own address.
struct EntryPage {
    EntryPage* pPrev;
    EntryPage* pNext;
    UPInt UseCount;
    void* pContext;
    SnapshotPage* pSnapshotPage;
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[72];
};

inline EntryPage* Entry::getEntryPage() const
{
    return reinterpret_cast<EntryPage*>(reinterpret_cast<UPInt>(this) & ~static_cast<UPInt>(0xfff));
}

inline ptrdiff_t Entry::getIndex() const
{
    const Entry* first = getEntryPage()->Entries;
    const intptr_t distance = reinterpret_cast<intptr_t>(this) - reinterpret_cast<intptr_t>(first);
    return distance / static_cast<ptrdiff_t>(sizeof(Entry));
}

// The data common to every entry.
struct EntryData {
    void* pVTable;
    UPInt Type;
};

} // namespace ContextImpl

class TreeNode;

// The children of a container: up to two nodes in place, or a counted block of more.
class TreeNodeArray {
public:
    struct ArrayData {
        UPInt RefCount;
        UPInt Size;
        TreeNode* pNodes[1];
    };

    UPInt GetSize() const
    {
        if (!pNodes[0]) {
            return 0;
        }
        if (hasArrayData()) {
            return getArrayData()->Size;
        }
        return pNodes[1] ? 2 : 1;
    }

    TreeNode* GetAt(UPInt index) const
    {
        return (hasArrayData() ? getArrayData()->pNodes : pNodes)[index];
    }

private:
    bool hasArrayData() const { return (reinterpret_cast<UPInt>(pNodes[0]) & 1) != 0; }
    ArrayData* getArrayData() const
    {
        return reinterpret_cast<ArrayData*>(reinterpret_cast<UPInt>(pNodes[0]) & ~static_cast<UPInt>(1));
    }

    TreeNode* pNodes[2];
};

class TreeNode : public ContextImpl::Entry {
public:
    // The display state of a node (matrices, bounds, states).
    struct NodeData : ContextImpl::EntryData {
        // src: reasoned layout for state preceding the child list
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
    };

    TreeNode* GetParent() const { return static_cast<TreeNode*>(pParent); }
};

class TreeContainer : public TreeNode {
public:
    struct NodeData : TreeNode::NodeData {
        TreeNodeArray Children;
    };

    UPInt GetSize() const
    {
        const UPInt slot = static_cast<UPInt>(getIndex()) & UINT32_MAX;
        const ContextImpl::SnapshotPage* snapshot = getEntryPage()->pSnapshotPage;
        return static_cast<const NodeData*>(snapshot->pData[slot])->Children.GetSize();
    }

    TreeNode* GetAt(UPInt index) const
    {
        const ContextImpl::SnapshotPage& snapshot = *getEntryPage()->pSnapshotPage;
        const unsigned slot = static_cast<unsigned>(getIndex());
        return static_cast<const NodeData&>(*snapshot.pData[slot]).Children.GetAt(index);
    }
    void Remove(UPInt index, UPInt count);
};

} // namespace Render

namespace GFx {

class ASMovieRootBase;
class InteractiveObject;

class DisplayObjectBase {
public:
    Render::TreeNode* GetRenderNode() const;
    void SetParent(InteractiveObject* parent) { pParent = parent; }

    void* pVTable;
    UPInt RefCount;
    void* pWeakProxy;
    void* pLogVTable;
    ASMovieRootBase* pASRoot;
    uint32_t Id;
    int Depth;
    unsigned CreateFrame;
    InteractiveObject* pParent;
};

struct ButtonRecord;

class Button {
public:
    // One character of a button state and the record that placed it.
    struct CharToRec {
        DisplayObjectBase* Char;
        const ButtonRecord* Record;
    };

    // The characters shown in one button state and the render container that holds them.
    // src: PC_PDB_2019 0x1420a2df0
    struct StateCharacters {
        Ptr<Render::TreeContainer> pRenContainer;
        ArrayLH<CharToRec> Characters;
    };

    // src: reasoned layout for object state preceding the state arrays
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    StateCharacters States[4];
};

namespace AS3 {

class AvmButton {
public:
    virtual bool DetachChild(DisplayObjectBase* child);

    Button* GetButton() const { return pDispObj; }

    void* pAvmBaseVTable;
    void* pAS3Obj;
    Button* pDispObj;
};

// Removes the child from the up, over and down states: clears its parent and takes its render node out of
// the container that shows it. Returns whether the child was found in any state.
// src: PC_PDB_2019 0x14208f920
bool AvmButton::DetachChild(DisplayObjectBase* child)
{
    Button* button = GetButton();
    bool detached = false;
    for (int stateIndex = 0; stateIndex < 3; ++stateIndex) {
        // Q14: Bind the size before retaining the container and read it when scanning the characters.
        const UPInt& count = button->States[stateIndex].Characters.GetSize();
        const Button::StateCharacters& state = button->States[stateIndex];
        // Q14: Keep the state container retained for the duration of the scan.
        Render::TreeContainer* container = state.pRenContainer.pObject;
        if (container)
            container->AddRef();
        for (UPInt index = 0, remaining = count; remaining; ++index, --remaining) {
            if (state.Characters[index].Char == child) {
                child->SetParent(0);
                if (child->GetRenderNode()) {
                    Render::TreeContainer* parent =
                        static_cast<Render::TreeContainer*>(child->GetRenderNode()->GetParent());
                    if (parent) {
                        // Q14: Initialize the index before inspecting the child list.
                        UPInt childIndex = 0;
                        const UPInt childCount = parent->GetSize();
                        if (childCount) {
                            do {
                                Render::TreeNode* sibling = parent->GetAt(childIndex);
                                Render::TreeNode* renderNode = child->GetRenderNode();
                                if (sibling != renderNode) {
                                    ++childIndex;
                                } else {
                                    parent->Remove(childIndex, 1);
                                    break;
                                }
                            } while (childIndex < childCount);
                        }
                    }
                }
                detached = true;
            }
        }
        if (container)
            container->Release();
    }
    return detached;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14208f920

// @f4 0x14208fb10
namespace f4m_14208fb10 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14208fb10()
{
    return false;
}
}   // namespace f4m_14208fb10

// @f4 0x14208fb20
namespace f4m_14208fb20 {
void* FUN_1420c70e0();

bool FUN_14208fb20()
{
    return (FUN_1420c70e0() != 0);
}
}   // namespace f4m_14208fb20

// @f4 0x14208fb40
namespace f4m_14208fb40 {
// FUN_14208fb40: increments a 64-bit counter through the second parameter.
void FUN_14208fb40(int unused, uint64_t* value)
{
    (void)unused;
    ++*value;
}
}   // namespace f4m_14208fb40

// @f4 0x14208fb50
namespace f4m_14208fb50 {
// src: PC_PDB_2019 0x14208fb50
// Scaleform::GFx::AS3::SocketBuffer::DiscardReadBytes

typedef unsigned __int64 UPInt;

class ArrayLHByte
{
public:
    void FUN_1420c7dc0(void* pSource, UPInt auiCount);

    void Resize(UPInt auiNewSize)
    {
        if (auiNewSize < uiSize)
        {
            if (auiNewSize < uiCapacity / 2)
                FUN_1420c7dc0(this, auiNewSize);
        }
        else
        {
            if (auiNewSize > uiCapacity)
                FUN_1420c7dc0(this, auiNewSize + auiNewSize / 4);
        }
        uiSize = auiNewSize;
    }

    unsigned char* pData;        // +0x00
    UPInt uiSize;                // +0x08
    UPInt uiCapacity;            // +0x10
};

class SocketBuffer
{
public:
    void DiscardReadBytes();

    unsigned char m_pad[0x10];   // +0x00
    ArrayLHByte m_kBuffer;       // +0x10
    int m_iBytesRead;            // +0x28
};

void SocketBuffer::DiscardReadBytes()
{
    const int iReadPos = m_iBytesRead;
    if (iReadPos <= 0)
        return;

    for (UPInt i = (UPInt)m_iBytesRead; i < m_kBuffer.uiSize; ++i)
        m_kBuffer.pData[i - (UPInt)m_iBytesRead] = m_kBuffer.pData[i];

    m_kBuffer.Resize(m_kBuffer.uiSize - (UPInt)m_iBytesRead);
    m_iBytesRead = 0;
}
}   // namespace f4m_14208fb50

// @f4 0x14208fe20
namespace f4m_14208fe20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
    uint8_t pad50[0x328];
    int m378; // +0x378
};

struct Object2
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void FUN_142093e80(Object*);
void FUN_142093ff0(void*, int);

void FUN_14208fe20(Object* apArg1)
{
    if (apArg1->m378 != 0)
    {
        FUN_142093ff0(apArg1->m48, apArg1->m378);
        if (apArg1->m48->ma8 != 0)
        {
            apArg1->m48->ma8 = 0;
        }
        apArg1->m378 = 0;
    }
    FUN_142093e80(apArg1);
    if (apArg1->m48->ma8 != 0)
    {
        apArg1->m48->ma8 = 0;
    }
}
}   // namespace f4m_14208fe20

// @f4 0x14208fe80
namespace f4m_14208fe80 {
// Empty stub: returns immediately without touching any state.
void FUN_14208fe80() {
}
}   // namespace f4m_14208fe80

// @f4 0x14208fe90
namespace f4m_14208fe90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class InteractiveObject
{
public:
    uint8_t unknown000[0xc8];
    void (*pDisplayCallback)(void *);
    void *DisplayCallbackUserPtr;

    void FUN_14208fe90();
};

void InteractiveObject::FUN_14208fe90()
{
    if (pDisplayCallback != NULL)
        pDisplayCallback(DisplayCallbackUserPtr);
}

} }
}   // namespace f4m_14208fe90

// @f4 0x14208feb0
namespace f4m_14208feb0 {
// Empty stub: returns immediately without touching any state.
void FUN_14208feb0() {
}
}   // namespace f4m_14208feb0

// @f4 0x14208fec0
namespace f4m_14208fec0 {
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
namespace AS3 {
class AvmDisplayObj;
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmDisplayObj {
public:
    bool DoesAbcBelongTo(Scaleform::GFx::MovieDefImpl * defImpl);
};
}
}
}

// src: PC_PDB_2019 0x14208fec0
bool Scaleform::GFx::AS3::AvmDisplayObj::DoesAbcBelongTo(Scaleform::GFx::MovieDefImpl * defImpl)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)defImpl;
    struct { uint64_t v; } w_v1;
    int64_t v2;

    w_v1.v = *(uint64_t *)(self + 0x10);
    if (w_v1.v == 0) {
        w_v1.v = *(uint64_t *)(self + 8);
    }
    if ((w_v1.v & 1) != 0) {
        w_v1.v = w_v1.v - 1;
    }
    if (w_v1.v != 0) {
        v2 = (*(int64_t (**)(int64_t *))(**(int64_t **)(w_v1.v + 0x28) + 0x38))(*(int64_t **)(w_v1.v + 0x28));
        if ((v2 != 0) && (*(uint8_t **)(*(int64_t *)(v2 + 0x98) + 0x170) == a1)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14208fec0

// @f4 0x14208ff40
namespace f4m_14208ff40 {
// src: PC_PDB_2019 0x14208ff40
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class ValueStack {
public:
    void PopReserved(Value* v, bool b);
};
class CtxHolder2 { public: char pad[0xa8]; char flag; };
class CtxHolder1 { public: char pad[0x28]; CtxHolder2* p; };
class CallFrame {
public:
    char b0;
    char pad[0x27];
    CtxHolder1* ctx;
    char pad2[0x20];
    Value* pValue;
    char pad3[0x30];
    ~CallFrame();
};
class VM {
public:
    char pad[0xe8];
    char pad2[8];
    unsigned __int64 CallStackSize;
    char pad3[0x10];
    CallFrame** CallStackPages;
    char pad4[0x1c0];
private:
    void DropCallFrame();
};
void VM::DropCallFrame()
{
    CallFrame** pages = CallStackPages;
    unsigned __int64 i = CallStackSize - 1;
    CallFrame* cf = &pages[i >> 6][i & 0x3f];
    CtxHolder2* h = cf->ctx->p;
    ((ValueStack*)((char*)h + 0x40))->PopReserved(cf->pValue, (cf->b0 == 0 && h->flag == 0) ? true : false);
    if (CallStackSize != 0) {
        unsigned __int64 j = CallStackSize - 1;
        CallFrame* c2 = &CallStackPages[j >> 6][j & 0x3f];
        c2->~CallFrame();
        --CallStackSize;
    }
}
}}}
}   // namespace f4m_14208ff40
