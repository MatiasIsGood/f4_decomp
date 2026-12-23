// src/f4staging/f4blk_142070000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142073900
namespace f4m_142073900 {
// src: PC_PDB_2019 0x142073900 (function name)
// src: PDB 1.10.155 (class, member, method and template names, layouts and base classes of the stand-in types below)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (RefCountNTSImplCore, RefCountNTSImpl, RefCountWeakSupportImpl with their members and
    // layouts); the count is declared mutable here so that the const AddRef can count (our spelling)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

    protected:
        mutable int RefCount;
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    class WeakPtrProxy;

    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    private:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (class, members, IsAlive, GetObjectA, AddRef, Release): the proxy a weak pointer holds
    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        bool IsAlive() const { return pObject != 0; }

        RefCountWeakSupportImpl* GetObjectA() const { return pObject; }

        void AddRef() { RefCount++; }

        void Release()
        {
            RefCount--;
            if (RefCount == 0)
                delete this;
        }

    private:
        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    // src: PDB 1.10.155 (class template, member pObject, the T* constructor, the destructor, Clear, the conversions)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr(T* apObject)
        {
            if (apObject)
                apObject->AddRef();
            pObject = apObject;
        }

        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        void Clear()
        {
            if (pObject)
                pObject->Release();
            pObject = 0;
        }

        T* GetPtr() const { return pObject; }

        T* operator->() const { return pObject; }

        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class template, member pProxy, the conversion to Ptr, GetObjectThroughProxy)
    template <class T>
    class WeakPtr
    {
    public:
        operator Ptr<T>() const;

    private:
        // a dead proxy is let go; an object whose count already fell to zero reads as gone
        T* GetObjectThroughProxy() const
        {
            T* liveObject = 0;

            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    liveObject = static_cast<T*>(pProxy->GetObjectA());
                    if (liveObject->GetRefCount() == 0)
                        liveObject = 0;
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return liveObject;
        }

        mutable Ptr<WeakPtrProxy> pProxy;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class); the stand-in keeps only the weak-support base the conversion reads through
        class DisplayObject : public RefCountWeakSupportImpl
        {
        };
    }

    template <>
    WeakPtr<GFx::DisplayObject>::operator Ptr<GFx::DisplayObject>() const
    {
        return Ptr<GFx::DisplayObject>(GetObjectThroughProxy());
    }
}
}   // namespace f4m_142073900

// @f4 0x142073990
namespace f4m_142073990 {
// src: PC_PDB_2019 0x142073990 (function name)
// src: PDB 1.10.155 (class, member, method and template names, layouts and base classes of the stand-in types below)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (RefCountNTSImplCore, RefCountNTSImpl, RefCountWeakSupportImpl with their members and
    // layouts); the count is declared mutable here so that the const AddRef can count (our spelling)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

    protected:
        mutable int RefCount;
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    class WeakPtrProxy;

    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    private:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (class, members, IsAlive, GetObjectA, AddRef, Release): the proxy a weak pointer holds
    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        bool IsAlive() const { return pObject != 0; }

        RefCountWeakSupportImpl* GetObjectA() const { return pObject; }

        void AddRef() { RefCount++; }

        void Release()
        {
            RefCount--;
            if (RefCount == 0)
                delete this;
        }

    private:
        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    // src: PDB 1.10.155 (class template, member pObject, the T* constructor, the destructor, Clear, the conversions)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr(T* apObject)
        {
            if (apObject)
                apObject->AddRef();
            pObject = apObject;
        }

        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        void Clear()
        {
            if (pObject)
                pObject->Release();
            pObject = 0;
        }

        T* GetPtr() const { return pObject; }

        T* operator->() const { return pObject; }

        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class template, member pProxy, the conversion to Ptr, GetObjectThroughProxy)
    template <class T>
    class WeakPtr
    {
    public:
        operator Ptr<T>() const;

    private:
        // a dead proxy is let go; an object whose count already fell to zero reads as gone
        T* GetObjectThroughProxy() const
        {
            T* liveObject = 0;

            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    liveObject = static_cast<T*>(pProxy->GetObjectA());
                    if (liveObject->GetRefCount() == 0)
                        liveObject = 0;
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return liveObject;
        }

        mutable Ptr<WeakPtrProxy> pProxy;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class); the stand-in keeps only the weak-support base the conversion reads through
        class DisplayObject : public RefCountWeakSupportImpl
        {
        };

        // src: PDB 1.10.155 (class and its base); the stand-in adds none of its members
        class InteractiveObject : public DisplayObject
        {
        };
    }

    template <>
    WeakPtr<GFx::InteractiveObject>::operator Ptr<GFx::InteractiveObject>() const
    {
        return Ptr<GFx::InteractiveObject>(GetObjectThroughProxy());
    }
}
}   // namespace f4m_142073990
