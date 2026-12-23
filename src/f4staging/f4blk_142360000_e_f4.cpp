// src/f4staging/f4blk_142360000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x14236e0a0
namespace f4m_14236e0a0 {
extern "C" bool FUN_14236e470(const void* list);

namespace Scaleform {

class Lock {
public:
    CRITICAL_SECTION cs;

    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker {
    public:
        Lock* pLock;
        Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;

    void RemoveNode() {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(-1);
        pNext = reinterpret_cast<T*>(-1);
    }
};

template <class T, class B = T>
class List {
public:
    ListNode<T> Root;

    List() {
        Root.pPrev = static_cast<T*>(&Root);
        Root.pNext = static_cast<T*>(&Root);
    }

    T* GetFirst() { return Root.pNext; }
    T* GetLast() { return Root.pPrev; }
    bool IsEmpty() const { return Root.pNext == static_cast<const T*>(&Root); }

    void Clear() {
        Root.pPrev = static_cast<T*>(&Root);
        Root.pNext = static_cast<T*>(&Root);
    }

    void PushListToFront(List<T, B>& src) {
        if (!src.IsEmpty()) {
            T* pFirst = src.GetFirst();
            T* pLast = src.GetLast();
            src.Clear();
            pLast->pNext = GetFirst();
            pFirst->pPrev = static_cast<T*>(&Root);
            GetFirst()->pPrev = pLast;
            Root.pNext = pFirst;
        }
    }
};

namespace Render {

class MeshKeySet : public ListNode<MeshKeySet> {
public:
    virtual ~MeshKeySet();
};

class MeshKeyManager {
public:
    enum KeySetListType {
        KeySetList_Active = 0,
        KeySetList_Evicted = 1
    };

    uint8_t pad00[0x10];
    Lock KeySetLock;
    List<MeshKeySet, MeshKeySet> KeySets[2];

    void DestroyAllKeys();

private:
    void destroyKeySetList_NTS(KeySetListType type);
};

// src: PC_PDB_2019 0x14236e0a0
void MeshKeyManager::DestroyAllKeys() {
    Lock::Locker lock(&KeySetLock);
    if (!KeySets[KeySetList_Evicted].IsEmpty()) {
        List<MeshKeySet, MeshKeySet> tempList;
        tempList.PushListToFront(KeySets[KeySetList_Evicted]);
        do {
            MeshKeySet* p = tempList.GetFirst();
            p->RemoveNode();
            delete p;
        } while (!FUN_14236e470(&tempList));
    }
    destroyKeySetList_NTS(KeySetList_Active);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14236e0a0

// @f4 0x14236e7e0
namespace f4m_14236e7e0 {
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and unused slots are named by offset)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (class, the allocation tag base; empty)
    template <int Tag>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (class, the reference count core: the volatile count at 0x8)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, the reference count base)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        virtual ~RefCountImpl();

        void Release();
    };

    // src: PDB 1.10.155 (class template, the statistics wrapper of the reference count base)
    template <class ParentT, int Tag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    // src: PDB 1.10.155 (class template, the reference counted base)
    template <class OwnerT, int Tag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Tag>
    {
    public:
        virtual ~RefCountBase();
    };

    // src: PDB 1.10.155 (class template, the pointer holder: the one pointer member)
    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };

    typedef volatile __int64* InterlockTPtr;

    // src: PDB 1.10.155 (struct template, the atomic exchange, written here for pointer values only: the pointer goes through the raw word)
    template <class Val>
    struct AtomicOps
    {
        static Val Exchange_NoSync(volatile Val* p, Val val)
        {
            return reinterpret_cast<Val>(_InterlockedExchange64(reinterpret_cast<InterlockTPtr>(p), reinterpret_cast<__int64>(val)));
        }
    };

    // src: PDB 1.10.155 (class template, the atomic value holder: one volatile value)
    template <class T>
    class AtomicValueBase
    {
    public:
        T Exchange_NoSync(T val) { return AtomicOps<T>::Exchange_NoSync(&Value, val); }

        T volatile Value;
    };

    // src: PDB 1.10.155 (class template, the atomic pointer over the value holder)
    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    };

    // src: PDB 1.10.155 (class, the lock: a critical section, with its scoped locker)
    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { plock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        _RTL_CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (struct template, the list link; the PDB also lists a raw-pointer alias of each link, not written here)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;

        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = reinterpret_cast<T*>(~size_t(0));
            pNext = reinterpret_cast<T*>(~size_t(0));
        }
    };

    // src: PDB 1.10.155 (class template, the intrusive list: the root link)
    template <class T, class Link = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        void Clear() { Root.pNext = Root.pPrev = (T*)&Root; }

        T* GetFirst() { return (T*)Root.pNext; }
        T* GetLast() { return (T*)Root.pPrev; }

        bool IsEmpty() const { return Root.pNext == (const T*)(const Link*)&Root; }

        void PushListToFront(List<T>& src)
        {
            if (!src.IsEmpty())
            {
                T* pfirst = src.GetFirst();
                T* plast = src.GetLast();
                src.Clear();
                plast->pNext = Root.pNext;
                pfirst->pPrev = (T*)&Root;
                Root.pNext->pPrev = plast;
                Root.pNext = pfirst;
            }
        }

    private:
        ListNode<Link> Root;
    };

    namespace Render
    {
        class MeshKeySet;
    }

    // The game's out-of-line copy of List<MeshKeySet, MeshKeySet>::IsEmpty has no name in the shared map.
    // src: PDB 1.10.155 (Scaleform::List<Scaleform::Render::MeshKeySet,Scaleform::Render::MeshKeySet>::IsEmpty, called as a free function over its this pointer)
    bool FUN_14236e470(const List<Render::MeshKeySet>* list);

    namespace Render
    {
        class MeshKeyManager;
        class MeshKey;
        class MeshKeySet;

        // src: PDB 1.10.155 (class, the mesh key manager: the lock, the live and kill lists)
        class MeshKeyManager : public RefCountBase<MeshKeyManager, 65>
        {
        public:
            enum KeySetListType
            {
                KeySet_LiveList,
                KeySet_KillList,
                KeySet_List_Count
            };

            void ProcessKillList();

            Lock KeySetLock;
            List<MeshKeySet> KeySets[KeySet_List_Count];
            MemoryHeap* pRenderHeap;

            Lock* getLock() { return &KeySetLock; }

        private:
            void destroyKeySetList_NTS(KeySetListType type);
        };

        // src: PDB 1.10.155 (class, the mesh provider interface: the slots named by offset)
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018() = 0;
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
        };

        // src: PDB 1.10.155 (class, the reference counted mesh provider: the count base, then the interface)
        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            virtual ~MeshProvider_RCImpl();
        };

        // src: PDB 1.10.155 (class, the handle a provider holds on its key set: the manager and the key set)
        class MeshKeySetHandle
        {
        public:
            void releaseCache_NoNotify()
            {
                MeshKeyManager* manager = pManager.Exchange_NoSync(0);
                if (manager)
                    manager->Release();
            }

            AtomicPtr<MeshKeyManager> pManager;
            MeshKeySet* volatile pKeySet;
        };

        // src: PDB 1.10.155 (class, a mesh provider that can own a key set: the provider and its handle)
        class MeshProvider_KeySupport : public MeshProvider_RCImpl
        {
        public:
            virtual ~MeshProvider_KeySupport();

            MeshKeySetHandle hKeySet;
        };

        // src: PDB 1.10.155 (class, a group of mesh keys of one provider: a list link, the provider interface, the manager)
        class MeshKeySet : public ListNode<MeshKeySet>, public MeshProvider, public NewOverrideBase<65>
        {
        public:
            virtual ~MeshKeySet();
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

            void releaseDelegate_RenderThread()
            {
                if (pDelegate)
                {
                    MeshKeySetHandle& handle = pDelegate->hKeySet;

                    handle.pKeySet = 0;
                    handle.releaseCache_NoNotify();
                    pDelegate = 0;
                }
            }

            Ptr<MeshKeyManager> pManager;
            MeshProvider_KeySupport* pDelegate;
            List<MeshKey> Meshes;
        };
    }
}

using namespace Scaleform;
using namespace Scaleform::Render;

// src: PC_PDB_2019 0x14236ec10 (function name)
// @f4-second-body 0x14236ec10
void MeshKeyManager::destroyKeySetList_NTS(KeySetListType type)
{
    if (KeySets[type].IsEmpty())
        return;

    List<MeshKeySet> list;
    list.PushListToFront(KeySets[type]);

    do
    {
        MeshKeySet* keySet = list.GetFirst();

        if (type != KeySet_KillList)
            keySet->releaseDelegate_RenderThread();

        keySet->RemoveNode();
        delete keySet;
    } while (!FUN_14236e470(&list));
}

// src: PC_PDB_2019 0x14236e7e0 (function name)
void MeshKeyManager::ProcessKillList()
{
    Lock::Locker scopeLock(getLock());
    destroyKeySetList_NTS(KeySet_KillList);
}
}   // namespace f4m_14236e7e0

// @f4 0x14236eaa0
namespace f4m_14236eaa0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshKey.cpp, MeshKeyManager::destroyKeySet
// src: PC_PDB_2019 0x14236eaa0

extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
}
void FUN_14210ec90(void* p);
bool FUN_14236e470(const void* list);

namespace Scaleform {

typedef size_t UPInt;

template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};

template<class T, class B = T> class List
{
public:
    typedef T ValueType;

    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
    ValueType* GetFirst() { return (ValueType*)Root.pNext; }
    ValueType* GetLast () { return (ValueType*)Root.pPrev; }
    bool IsEmpty() const { return Root.pVoidNext == (const T*)(const B*)&Root; }
    void PushListToFront(List<T>& src)
    {
        if (!src.IsEmpty())
        {
            ValueType* pfirst = src.GetFirst();
            ValueType* plast  = src.GetLast();
            src.Clear();
            plast->pNext   = Root.pNext;
            pfirst->pPrev  = (ValueType*)&Root;
            Root.pNext->pPrev = plast;
            Root.pNext        = pfirst;
        }
    }
private:
    List(const List<T>&);
    const List<T>& operator = (const List<T>&);
    ListNode<B> Root;
};

class Lock {
public:
    char cs[40];
    class Locker {
    public:
        Lock* pLock;
        Locker(Lock* plock) : pLock(plock) { EnterCriticalSection(pLock); }
        ~Locker() { LeaveCriticalSection(pLock); }
    };
};

class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore() {}
    int RefCount;
};
class RefCountImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release() { FUN_14210ec90(this); }
};

namespace Render {

class MeshKeyManager;
class MeshKeySet;

class MeshKeySetHandle {
public:
    MeshKeyManager* pManager;
    MeshKeySet* pKeySet;
    void releaseCache_NoNotify();
};

class MeshProvider_KeySupport {
public:
    virtual ~MeshProvider_KeySupport();
    char pad[0x10];
    MeshKeySetHandle hKeySet;
};

class MeshProvider {
public:
    virtual ~MeshProvider();
};

class MeshKeySet : public MeshProvider, public ListNode<MeshKeySet>
{
public:
    void*                     pManager;
    MeshProvider_KeySupport*  pDelegate;
    char                      Meshes[16];
    void releaseDelegate_RenderThread();
};

class MeshKeyManager : public RefCountImpl
{
public:
    enum KeySetListType { KeySet_LiveList, KeySet_KillList, KeySet_List_Count };
    Lock             KeySetLock;
    List<MeshKeySet> KeySets[KeySet_List_Count];
    void*            pRenderHeap;

    Lock* getLock() { return &KeySetLock; }
    void destroyKeySet(MeshKeySet* keySet);
    void destroyKeySetList_NTS(KeySetListType type);
};

inline void MeshKeySetHandle::releaseCache_NoNotify()
{
    MeshKeyManager* manager = (MeshKeyManager*)_InterlockedExchange64((__int64*)&pManager, 0);
    if (manager)
        manager->Release();
}

inline void MeshKeySet::releaseDelegate_RenderThread()
{
    if (pDelegate)
    {
        MeshKeySetHandle& handle = pDelegate->hKeySet;
        handle.pKeySet = 0;
        handle.releaseCache_NoNotify();
        pDelegate = 0;
    }
}

inline void MeshKeyManager::destroyKeySetList_NTS(KeySetListType type)
{
    if (KeySets[type].IsEmpty())
        return;

    List<MeshKeySet> list;
    list.PushListToFront(KeySets[type]);

    do {
        MeshKeySet* keySet = list.GetFirst();

        if (type != KeySet_KillList)
        {
            keySet->releaseDelegate_RenderThread();
        }

        keySet->RemoveNode();
        delete keySet;
    } while(!FUN_14236e470(&list));
}

void MeshKeyManager::destroyKeySet(MeshKeySet* keySet)
{
    Lock::Locker scopeLock(getLock());

    keySet->releaseDelegate_RenderThread();
    keySet->RemoveNode();
    delete keySet;

    if (!KeySets[KeySet_KillList].IsEmpty())
        destroyKeySetList_NTS(KeySet_KillList);
}

}}
}   // namespace f4m_14236eaa0
