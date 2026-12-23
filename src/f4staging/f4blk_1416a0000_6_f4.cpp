// src/f4staging/f4blk_1416a0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1416a6b70
namespace f4m_1416a6b70 {
class BSAnimationDBData;

namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> HkxDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, HkxDB>::CArgs> HkxEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
        static EntryDB* GetSingleton();
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType() : pEntry(0) {}
        ~RHandleType() {
            T* pEntry = this->pEntry;
            if (pEntry) {
                DB* pDB = DB::GetSingleton();
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry))
                    pDB->ReleaseQueue.Push(pEntry);
            }
        }
    };
}

extern "C" HkxDB* DAT_1438ccfd0;
inline HkxDB* HkxDB::GetSingleton() { return DAT_1438ccfd0; }

typedef BSResource::RHandleType<HkxEntry, HkxDB> HkxHandle;

// File-local helpers of this unit (LoadIdle and AddLoadedIdle in an unnamed namespace).
bool FUN_1416a8310(const BSFixedString& arAnimationFilename, HkxHandle& arHandle);
uint32_t FUN_1416a7a30(const BSFixedString& arAnimationName, HkxHandle& arIdleHandle, uint64_t auiAnimGraph);

class AnimationFileManagerSingleton {
public:
    bool LoadSavedIdle(const BSFixedString& arAnimationFilename, uint64_t auiAnimationGraph) const;
};

// src: PC_PDB_2019 0x1416a6b70
bool AnimationFileManagerSingleton::LoadSavedIdle(const BSFixedString& arAnimationFilename, uint64_t auiAnimationGraph) const {
    bool bResult = false;
    HkxHandle tempHandle;
    if (FUN_1416a8310(arAnimationFilename, tempHandle))
        bResult = FUN_1416a7a30(arAnimationFilename, tempHandle, auiAnimationGraph) != (uint32_t)-1;
    return bResult;
}
}   // namespace f4m_1416a6b70

// @f4 0x1416a6c20
namespace f4m_1416a6c20 {
class BSFixedString {
public:
  const char *data;
};
struct LoadedIdleAnimData {
  BSFixedString AnimationFilename;
  void *IdleHandle;
  void *spBindingWithTriggers;
  unsigned __int64 uiTemplate, uiAnimationGraph;
  ~LoadedIdleAnimData();
};
struct LoadingIdleAnimData {
  BSFixedString EventName;
  BSFixedString AnimationFilename;
  void *IdleHandle;
  unsigned __int64 spAnimGraph;
  void *spManager;
  ~LoadingIdleAnimData();
};

enum VisitAction { Stop, Continue };
struct IdleVisitor {
  VisitAction operator()(LoadedIdleAnimData &item, bool &remove) const {
    remove = item.uiTemplate == 0xffffffffu;
    return Continue;
  }
};
struct IterBase {
  ~IterBase() {}
};
template <class T> struct Iter : IterBase {
  T *ptr;
  Iter(T *p) : ptr(p) {}
  template <class A> Iter(A &a, unsigned i) {
    ptr = !a.size ? 0 : static_cast<T *>(a.data) + i;
  }
  Iter(const Iter &it) : ptr(it.ptr) {}
  Iter &operator=(const Iter &o) {
    if (this != &o)
      ptr = o.ptr;
    return *this;
  }
  ~Iter() {}
  bool operator!=(const Iter &other) const { return ptr != other.ptr; }
  Iter &operator++() {
    ++ptr;
    return *this;
  }
  T &operator*() const { return *ptr; }
  T *operator->() const { return ptr; }
};

template <class T> struct IdleArray : BSTArrayHeapAllocator, BSTArrayBase {
  Iter<T> begin() const { return !size ? 0 : static_cast<T *>(data); }
  Iter<T> end() const { return !size ? 0 : static_cast<T *>(data) + size; }
  void clear() {
    if (data) {
      T *p = static_cast<T *>(data);
      if (size)
        for (size_t count = size; count; --count) {
          p->~T();
          ++p;
        }
      size = 0;
    }
  }
};
class BSReadWriteLock;
extern void FUN_141b109b0(BSReadWriteLock *);
extern void FUN_141b10c00(BSReadWriteLock *);
extern void FUN_1416aa7c0(void *, void *);
extern unsigned FUN_1416a7a30(const BSFixedString &, void *, unsigned __int64);
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern IdleArray<LoadedIdleAnimData> DAT_145b02f38;
extern IdleArray<LoadingIdleAnimData> DAT_145b02f70;
extern BSReadWriteLock DAT_145b02f50;
extern char DAT_145b02f58;
struct Context {
  unsigned previous;
  Context() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x73; }
  ~Context() { DAT_146a8c9c0 = previous; }
};
class AnimationFileManagerSingleton {
public:
  void Update();
};
// src: PC_PDB_2019 0x1416a6c20
void AnimationFileManagerSingleton::Update() {
  Context context;
  FUN_141b109b0(&DAT_145b02f50);
  VisitAction action = Continue;
  IdleVisitor visitor;
  Iter<LoadedIdleAnimData> it(DAT_145b02f38, 0);
  while (it != Iter<LoadedIdleAnimData>(DAT_145b02f38, DAT_145b02f38.size) &&
         action == Continue) {
    bool remove;
    action = visitor(*it, remove);
    if (remove) {
      unsigned index = static_cast<unsigned>(
          it.ptr - static_cast<LoadedIdleAnimData *>(DAT_145b02f38.data));
      unsigned tail = DAT_145b02f38.size - index - 1;
      unsigned moves = tail < 1 ? tail : 1;
      (static_cast<LoadedIdleAnimData *>(DAT_145b02f38.data) + index)
          ->~LoadedIdleAnimData();
      DAT_145b02f38.MoveItems(DAT_145b02f38.data, index,
                              DAT_145b02f38.size - moves, moves,
                              sizeof(LoadedIdleAnimData));
      --DAT_145b02f38.size;
      it = Iter<LoadedIdleAnimData>(DAT_145b02f38, index);
    } else
      ++it;
  }
  DAT_145b02f70.clear();
  FUN_1416aa7c0(&DAT_145b02f58, &DAT_145b02f70);
  for (auto &item : DAT_145b02f70)
    FUN_1416a7a30(item.AnimationFilename, &item.IdleHandle, item.spAnimGraph);
  FUN_141b10c00(&DAT_145b02f50);
}
}   // namespace f4m_1416a6c20

// @f4 0x1416a6e50
namespace f4m_1416a6e50 {
class BSAnimationGraphManager;
class BShkbAnimationGraph;
class BSAnimationDBData;
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

private:
    unsigned int writerThread;
    unsigned int lockState;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

namespace BShkbHkxDB {
    struct DBTraits;
}

namespace BSResource {
    template <class Traits> class EntryDB;
    template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template <class Data, class Args> class Entry;

    template <class EntryType, class DB>
    class RHandleType {
        mutable EntryType* entry;
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> IdleDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, IdleDB>::CArgs> IdleEntry;

struct LoadingIdleAnimData {
    BSFixedString animationName;
    BSFixedString eventName;
    BSResource::RHandleType<IdleEntry, IdleDB> resourceHandle;
    BSTSmartPointer<BShkbAnimationGraph> graph;
    BSTSmartPointer<BSAnimationGraphManager> manager;
};

struct LoadedIdleAnimData;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }
};

struct IdleRequestVisitor {
    const LoadingIdleAnimData& idle;
    bool& accepted;
};

extern BSTArray<LoadedIdleAnimData> DAT_145b02f38;
extern BSReadWriteLock DAT_145b02f50;
extern BSTArray<LoadingIdleAnimData> DAT_145b02f70;
extern "C" void FUN_1416a9a50(BSAnimationGraphManager*, const IdleRequestVisitor&);
extern "C" void FUN_1416a8cc0(BSTArray<LoadedIdleAnimData>*, const LoadingIdleAnimData* const&, bool);

inline bool SendIdleRequest(const LoadingIdleAnimData& idle)
{
    bool accepted = false;
    const IdleRequestVisitor visitor = { idle, accepted };
    FUN_1416a9a50(idle.manager.get(), visitor);
    return accepted;
}

enum MEM_CONTEXT { MC_ANIMATION = 0x73 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

class AnimationFileManagerSingleton {
public:
    void UpdateForManager(const BSTSmartPointer<BSAnimationGraphManager>& manager);
};

// src: PC_PDB_2019 0x1416a6e50
void AnimationFileManagerSingleton::UpdateForManager(const BSTSmartPointer<BSAnimationGraphManager>& manager)
{
    AutoMemContext context(MC_ANIMATION);
    DAT_145b02f50.LockForRead();
    const unsigned int notFound = static_cast<unsigned int>(-1);
    unsigned int index = notFound;
    for (unsigned int i = 0; i < DAT_145b02f70.GetSize(); ++i) {
        if (index != notFound)
            break;
        if (DAT_145b02f70[i].manager.get() == manager.get())
            index = i;
    }
    const bool requested = index != notFound && SendIdleRequest(DAT_145b02f70[index]);
    DAT_145b02f50.UnlockRead();
    if (index != notFound && !requested) {
        DAT_145b02f50.LockForWrite();
        const LoadingIdleAnimData* idle = &DAT_145b02f70[index];
        FUN_1416a8cc0(&DAT_145b02f38, idle, true);
        DAT_145b02f50.UnlockWrite();
    }
}
}   // namespace f4m_1416a6e50
