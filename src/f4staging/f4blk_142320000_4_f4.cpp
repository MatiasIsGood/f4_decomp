// src/f4staging/f4blk_142320000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1423240c0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1423240c0 {
#define SF_NOVTABLE __declspec(novtable)

// Render::Renderer2DImpl vftables (RenderNotify part, HALNotify part)
extern const void* const DAT_142eeaef0[];
extern const void* const DAT_142eeaf28[];
// Render::HALNotify vftable
extern const void* const DAT_142eead58[];
// vftable restored by the generators' inner members' destructors (no symbol-map name)
extern const void* const DAT_142eeade0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountVImpl
    {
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
        C* operator->() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = (T*)(UPInt)-1;
            pNext = (T*)(UPInt)-1;
        }

        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        ListNode<B> Root;
    };

    namespace Render
    {
        class ThreadCommandQueue;
        class HAL : public RefCountBase<HAL, 2>
        {
        };

        // stand-ins: the game's vftables here have no symbol-map names
        struct HALNotifyVfptr
        {
            const void* const* vfptr;
        };

        class HALNotify : public HALNotifyVfptr, public ListNode<HALNotify>
        {
        public:
            ~HALNotify() { vfptr = DAT_142eead58; }
        };

        namespace ContextImpl
        {
            class SF_NOVTABLE RenderNotify
            {
            public:
                struct ContextNode;

                virtual ~RenderNotify();
                void ReleaseAllContextData();

                List<ContextNode> ActiveContextSet;
                ThreadCommandQueue* pRTCommandQueue;
                char ServiceCommandInstance[24];
            };
        }

        class LinearHeap
        {
        public:
            ~LinearHeap() { ClearAndRelease(); }
            void ClearAndRelease();

            char Data[40];
        };

        // stand-in for the generators' polymorphic members (only the base vftable store survives)
        struct GenVfptr
        {
            ~GenVfptr() { vfptr = DAT_142eeade0; }

            const void* const* vfptr;
        };

        class MeshGenerator
        {
        public:
            LinearHeap Heap1;
            LinearHeap Heap2;
            LinearHeap Heap3;
            LinearHeap Heap4;
            GenVfptr G1;
            char Pad1[0x608 - 0xa8];
            GenVfptr G2;
            char Pad2[0x660 - 0x610];
            GenVfptr G3;
            char Pad3[0x730 - 0x668];
            GenVfptr G4;
            char Pad4[0x9d0 - 0x738];
            GenVfptr G5;
            char Pad5[0xaa8 - 0x9d8];
        };

        class StrokeGenerator
        {
        public:
            LinearHeap Heap1;
            LinearHeap Heap2;
            GenVfptr G1;
            char Pad1[0xa8 - 0x58];
            GenVfptr G2;
            char Pad2[0x178 - 0xb0];
            GenVfptr G3;
            char Pad3[0x1d8 - 0x180];
        };

        struct ToleranceParams
        {
            float Data[18];
        };

        class PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, 71>
        {
        public:
            virtual ~PrimitiveFillManager();

            HAL* pHAL;
            void* FillSet;
            void* Gradients;
        };

        namespace MatrixPoolImpl
        {
            class MatrixPool : public RefCountBase<MatrixPool, 73>
            {
            public:
                virtual ~MatrixPool();

                char Data[120];
            };
        }

        class MeshKeyManager : public RefCountBase<MeshKeyManager, 2>
        {
        public:
            void DestroyAllKeys();
        };

        class GlyphCache : public RefCountBase<GlyphCache, 2>
        {
        };

        struct GlyphCacheParams
        {
            unsigned Data[14];
        };

        class TreeCacheNode;
        struct UpdateNode;

        class Viewport
        {
        public:
            int Data[11];
        };

        class SF_NOVTABLE Renderer2DImpl : public ContextImpl::RenderNotify, public HALNotify
        {
        public:
            virtual ~Renderer2DImpl();

            Ptr<HAL> pHal;
            MeshGenerator MeshGen;
            StrokeGenerator StrokeGen;
            ToleranceParams Tolerances;
            PrimitiveFillManager FillManager;
            MatrixPoolImpl::MatrixPool MPool;
            Ptr<MeshKeyManager> pMeshKeyManager;
            Ptr<GlyphCache> pGlyphCache;
            GlyphCacheParams mGlyphCacheParam;
            List<UpdateNode> mComplexMeshUpdateList;
            Viewport VP;
            List<TreeCacheNode> RenderRoots;
        };

        // src: PC_PDB_2019 0x1423240c0
        Renderer2DImpl::~Renderer2DImpl()
        {
            *reinterpret_cast<const void* const**>(static_cast<ContextImpl::RenderNotify*>(this)) = DAT_142eeaef0;
            HALNotify::vfptr = DAT_142eeaf28;
            ReleaseAllContextData();
            pMeshKeyManager->DestroyAllKeys();
            RemoveNode();
        }
    }
}
}   // namespace f4m_1423240c0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1423242a0
namespace f4m_1423242a0 {
struct Heap;
struct HeapMethods { void* operations[12]; void (*free)(Heap*, void*); };
struct Heap { HeapMethods* methods; };
extern Heap* DAT_146577eb0;

namespace Scaleform { namespace Render {

class TreeCacheNode;
template<class T> struct ListNode {
    T* previous;
    T* next;
    void Unlink() {
        previous->next = next;
        next->previous = previous;
        next = previous = reinterpret_cast<T*>(-1);
    }
};
struct CacheDispatch {};
extern const CacheDispatch DAT_142eead70;
struct CacheObject { const CacheDispatch* dispatch; };
class TreeCacheNode : public CacheObject, public ListNode<TreeCacheNode> {};
namespace FUN_14235f690 {
class TreeCacheContainer : public TreeCacheNode {
public:
    ~TreeCacheContainer();
    char containerState[0xb0];
};
}
using FUN_14235f690::TreeCacheContainer;
struct UpdateArray {
    void* data;
    size_t size;
    char arrayState[0x10];
    void* local[8];
    ~UpdateArray() {
        if (data != local)
            DAT_146577eb0->methods->free(DAT_146577eb0, data);
    }
};
class TreeCacheRoot : public TreeCacheContainer {
public:
    ~TreeCacheRoot();
    UpdateArray updates;
};

// src: PC_PDB_2019 0x1423242a0
TreeCacheRoot::~TreeCacheRoot() {
    dispatch = &DAT_142eead70;
    if (previous) {
        Unlink();
        previous = next = 0;
    }
}
}}
}   // namespace f4m_1423242a0

// @f4 0x142324bd0
namespace f4m_142324bd0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1423658c0(void *, void *, unsigned short, bool);
extern void FUN_14235f9a0(void *, void *, unsigned);

extern void FUN_142360920(void *);
extern void FUN_142362db0(void *);
extern void *FUN_14213f900(void *);
namespace Scaleform {
namespace Render {
struct TreeCacheNode;
namespace ContextImpl {
class Context;
class Entry {
public:
  char state[24];
  TreeCacheNode *cache;
  char treeState[24];
};
class EntryChange {
public:
  Entry *pNode;
  unsigned Bits;
};
} // namespace ContextImpl
template <class T, int N> class PagedItemBuffer {
public:
  struct Page {
    Page *next;
    unsigned count;
    T items[N];
  };
  Page *first;
};
struct NodeData {
  char state[10];
  unsigned short flags;
};
struct SnapshotPage {
  char header[40];
  size_t entries[72];
};
struct EntryPage {
  char header[40];
  SnapshotPage *display;
  void *previous;
  ContextImpl::Entry entries[72];
};
struct Root;
struct TreeCacheNode {
  struct Methods {
    void *destroy;
    void (*change)(TreeCacheNode *, unsigned);
  } *methods;
  char linkState[0x10];
  Root *root;
  ContextImpl::Entry *pNode;
  void *owner;
  TreeCacheNode *pParent;
  char bounds[0x10];
  unsigned short Depth, Flags;
  unsigned UpdateFlags;
  bool hasBit(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
  NodeData *GetDisplayData() const {
    EntryPage *page =
        reinterpret_cast<EntryPage *>(size_t(pNode) & ~size_t(4095));
    unsigned slot = unsigned(pNode - page->entries);
    return reinterpret_cast<NodeData *>(page->display->entries[slot] &
                                        ~size_t(1));
  }
};
struct RootLinks {
  Root *prev, *next;
  bool IsNull(Root *node) const;
};
struct RootVirtual {
  struct Methods {
    void *entries[12];
    void (*force)(Root *);
  } *methods;
};
struct Root : RootVirtual, RootLinks {
  Root *parent;
  ContextImpl::Entry *entry;
};
inline bool RootLinks::IsNull(Root *node) const {
  return node == static_cast<const Root *>(this);
}
struct MeshLink {
  MeshLink *prev, *next;
};
struct MeshBase {
  char mesh[0xa0];
};
class Renderer2DImpl;
class ComplexMesh : public MeshBase {
  friend class Renderer2DImpl;
  MeshLink UpdateListNode;
  bool updateFills();
};
struct MeshKeyManager {
  char manager[0x10];
  char lock;
};
struct CriticalGuard {
  void *lock;
  CriticalGuard(void *p) : lock(p) { EnterCriticalSection(lock); }
  ~CriticalGuard() { LeaveCriticalSection(lock); }
};
class Renderer2DImpl {
  char renderState[0xdd0 - sizeof(void *)];
  MeshKeyManager *pMeshKeyManager;
  char glyphState[0x40];
  MeshLink mComplexMeshUpdateList;
  char VP[0x30];
  RootLinks RenderRoots;

protected:
  virtual void EntryChanges(ContextImpl::Context &,
                            PagedItemBuffer<ContextImpl::EntryChange, 63> &,
                            bool);
};
// src: PC_PDB_2019 0x142324bd0
void Renderer2DImpl::EntryChanges(
    ContextImpl::Context &context,
    PagedItemBuffer<ContextImpl::EntryChange, 63> &cb, bool forceUpdateImages) {
  for (PagedItemBuffer<ContextImpl::EntryChange, 63>::Page *page = cb.first;
       page; page = page->next) {
    for (unsigned i = 0; i < page->count; ++i) {
      ContextImpl::EntryChange &change = page->items[i];
      if (!change.pNode)
        continue;
      TreeCacheNode *node = change.pNode->cache;
      if (!node)
        continue;
      if (change.Bits & 0x3730)
        node->methods->change(node, change.Bits);
      Root *root = node->root;
      if (change.Bits & 0x7e208c) {
        unsigned flags = 0;
        if (change.Bits & 4) {
          node->Flags ^= (node->GetDisplayData()->flags ^ node->Flags) & 1;
          flags |= 0x1000000;
        }
        if (change.Bits & 0x40000)
          FUN_1423658c0(node, node->GetDisplayData(), node->Depth + 1, false);
        if (change.Bits & 8)
          flags |= 0x2000000;
        if (change.Bits & 0x7e0000) {
          node->UpdateFlags |= change.Bits & 0x7e0000;
          flags |= 0x1000000;
        }
        if (change.Bits & 0x2000)
          flags |= 0x1000000;
        if (root && flags && node->pParent)
          FUN_14235f9a0(root, node->pParent, flags);
      }
      if (root && (change.Bits & 0x12003)) {
        FUN_14235f9a0(root, node, change.Bits & 0x12003);
        if ((change.Bits & 1) && node->hasBit(5))
          FUN_14235f9a0(root, node->pParent, 0x2000001);
      }
    }
  }
  if (forceUpdateImages) {
    CriticalGuard guard(&pMeshKeyManager->lock);
    for (MeshLink *link = mComplexMeshUpdateList.next;
         link != &mComplexMeshUpdateList; link = link->next)
      reinterpret_cast<ComplexMesh *>(reinterpret_cast<char *>(link) -
                                      offsetof(ComplexMesh, UpdateListNode))
          ->updateFills();
  }
  for (Root *root = RenderRoots.next; !RenderRoots.IsNull(root);
       root = root->next) {
    if (forceUpdateImages && FUN_14213f900(root->entry) == &context)
      root->methods->force(root);
    FUN_142360920(root);
    FUN_142362db0(root);
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142324bd0
