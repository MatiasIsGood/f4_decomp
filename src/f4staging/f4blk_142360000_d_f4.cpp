// src/f4staging/f4blk_142360000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x14236df70
#pragma push_macro("SF_NOVTABLE")
namespace f4m_14236df70 {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::MeshKeySet vftable (no symbol-map name)
extern const void* const DAT_142f00450[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, const void* info = 0);
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class Lock
    {
    public:
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = static_cast<T*>(&Root); }

        void PushBack(T* p)
        {
            p->pPrev = Root.pPrev;
            p->pNext = static_cast<T*>(&Root);
            Root.pPrev->pNext = p;
            Root.pPrev = p;
        }

        ListNode<B> Root;
    };

    namespace Render
    {
        class MeshKeySet;
        class MeshKeyManager;

        struct ToleranceParams;

        class MeshKey : public ListNode<MeshKey>
        {
        public:
            MeshKeySet* pKeySet;
            void* pMesh;
            unsigned short Size;
            unsigned short Flags;
            unsigned UseCount;
            float Data[1];
        };

        class MeshKeySetHandle
        {
        public:
            MeshKeyManager* volatile pManager;
            MeshKeySet* volatile pKeySet;
        };

        class MeshProvider_KeySupport
        {
        public:
            virtual ~MeshProvider_KeySupport();

            void* RefCountData;
            void* unk10;
            MeshKeySetHandle hKeySet;
        };

        // The game's MeshKeySet vftable (DAT_142f00450) has no symbol-map name, so its ctor stores it by hand.
        class SF_NOVTABLE MeshKeySet : public ListNode<MeshKeySet>
        {
        public:
            MeshKeySet(MeshKeyManager* manager, MeshProvider_KeySupport* provider)
                : pManager((*reinterpret_cast<const void* const**>(this) = DAT_142f00450, manager)), pProvider(provider) {}
            virtual ~MeshKeySet();

            static void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size); }
            static void operator delete(void* p, MemoryHeap* heap);

            MeshKey* CreateKey(const float* keyData, unsigned flags);

        private:
            MeshKey* findMatchingKey(unsigned layer, unsigned flags, const float* keyData, const ToleranceParams& cfg);

        public:
            Ptr<MeshKeyManager> pManager;
            MeshProvider_KeySupport* pProvider;
            List<MeshKey> Meshes;

            friend class MeshKeyManager;
        };

        class MeshKeyManager : public RefCountVImpl
        {
        public:
            MeshKey* CreateMatchingKey(MeshProvider_KeySupport* provider, unsigned layer, unsigned flags, const float* keyData, const ToleranceParams& cfg);

            Lock KeySetLock;
            List<MeshKeySet> KeySets;
            void* unk48;
            void* unk50;
            MemoryHeap* pRenderHeap;
        };

        // src: PC_PDB_2019 0x14236df70
        MeshKey* MeshKeyManager::CreateMatchingKey(MeshProvider_KeySupport* provider, unsigned layer, unsigned flags, const float* keyData, const ToleranceParams& cfg)
        {
            MeshKeySetHandle& handle = provider->hKeySet;
            if (!handle.pManager)
            {
                AddRef();
                handle.pManager = this;
            }
            if (!handle.pKeySet)
            {
                Lock::Locker lock(&KeySetLock);
                handle.pKeySet = new (pRenderHeap) MeshKeySet(this, provider);
                if (!handle.pKeySet)
                    return 0;
                KeySets.PushBack(handle.pKeySet);
            }
            MeshKeySet* keySet = handle.pKeySet;
            MeshKey* key = keySet->findMatchingKey(layer, flags, keyData, cfg);
            if (key)
            {
                key->UseCount++;
                return key;
            }
            return keySet->CreateKey(keyData, flags);
        }
    }
}
}   // namespace f4m_14236df70
#pragma pop_macro("SF_NOVTABLE")
