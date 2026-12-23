// src/f4staging/f4blk_142740000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x142747290
namespace f4m_142747290 {
class BSFixedString;
void FUN_141b41ca0(BSFixedString *);
void FUN_141b41e60(BSFixedString *);

class BSFixedString {
public:
  const char *entry;
  BSFixedString() { FUN_141b41ca0(this); }
  ~BSFixedString() { FUN_141b41e60(this); }
};

namespace BSScript {
class ICachedErrorMessage;
}
void FUN_14270a120(BSScript::ICachedErrorMessage *);
void FUN_14270a140(BSScript::ICachedErrorMessage *);
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { FUN_14270a120(this); }
  virtual ~ICachedErrorMessage() { FUN_14270a140(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

struct BSStorage {
  virtual ~BSStorage();
  virtual size_t getSize() const = 0;
  virtual size_t getPosition() const = 0;
  virtual int seek(size_t, int) const = 0;
  virtual int read(size_t, unsigned char *) const = 0;
  virtual int write(size_t, const unsigned char *) = 0;
  struct Buffer {
    size_t size;
    char *start;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;
  int FUN_140466520(size_t);
  template <class T> int writeValue(T value) {
    if (!buffered || !buffer)
      return write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    int result = FUN_140466520(sizeof(T));
    if (result)
      return result;
    Buffer &active = *buffer;
    *reinterpret_cast<T *>(active.cursor) = value;
    active.cursor += sizeof(T);
    return 0;
  }
};

namespace BSScript {
namespace Internal {
class Stack;
struct StackEntry {
  unsigned id;
  Stack *stack;
  StackEntry *next;
};
struct VirtualMachine;
struct WriteStackTableFunctor {
  BSStorage &akStorage;
  const VirtualMachine &vm;
  bool bSuccess;
  int FUN_14275f340(unsigned auiStackID, Stack *const *);
};
struct StackIterator {
  enum Position { First, Last };
  StackEntry *current, *limit;
  StackIterator(unsigned capacity, StackEntry *data, Position pos)
      : current(0), limit(0) {
    if (pos == First) {
      if (data) {
        limit = data + capacity;
        current = data;
        while (!atOccupiedOrEnd())
          ++current;
      }
    } else {
      current = data ? data + capacity : 0;
      limit = current;
    }
  }
  bool atOccupiedOrEnd() const { return current >= limit || current->next != 0; }
  StackIterator &operator++() {
    do {
      ++current;
    } while (current < limit && !current->next);
    return *this;
  }
  bool operator!=(const StackIterator &other) const {
    return current != other.current;
  }
};
struct StackTable {
  char allocator[12];
  unsigned capacity;
  unsigned freeCount;
  char rest[20];
  StackEntry *data;
};
struct VirtualMachine {
  struct Methods {
    void *preceding[61];
    void (*PostError)(const VirtualMachine *, const ICachedErrorMessage &,
                      unsigned);
  } *methods;
  char before[0xbd58];
  StackTable kAllRunningStacks;
  char between[0x30];
  unsigned uiNextStackID;
  bool SaveStackTable(BSStorage &akStorage) const;
};
// src: PC_PDB_2019 0x142747290
bool VirtualMachine::SaveStackTable(BSStorage &akStorage) const {
  bool bOK = akStorage.writeValue(uiNextStackID) == 0 &&
             akStorage.writeValue(kAllRunningStacks.capacity -
                                  kAllRunningStacks.freeCount) == 0;
  if (bOK) {
    WriteStackTableFunctor kwriteFunctor = {akStorage, *this, true};
    StackIterator it(kAllRunningStacks.capacity, kAllRunningStacks.data,
                     StackIterator::First);
    StackIterator end(kAllRunningStacks.capacity, kAllRunningStacks.data,
                      StackIterator::Last);
    int action = 1;
    while (it != end && action == 1) {
      action = kwriteFunctor.FUN_14275f340(it.current->id, &it.current->stack);
      ++it;
    }
    bOK = kwriteFunctor.bSuccess;
  }
  if (!bOK) {
    CachedErrorMessageImpl<const char *> msg(
        "Unable to write stack table to save game");
    methods->PostError(this, msg, 2);
  }
  return bOK;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_142747290

// @f4 0x142747e20
#pragma push_macro("VSLOT")
namespace f4m_142747e20 {
// BSScript::Internal::VirtualMachine::SaveObjects: writes every attached script object (kAttachedScripts, a
// BSTHashMap of handle -> BSTSmallSharedArray<AttachedScript>, walked by an inlined ForEach whose lambda builds a
// WriteSingleObjectFunctor per handle), then the detached scripts (kDetachedScripts) with the invalid handle, and
// posts "Unable to write objects to save game" on failure. No exception frame in the game: builds without /EHsc.
// Uses __forceinline on the hash-map ForEach and on the closure's operator() (the game inlines both). Builds on the
// layout notes of two earlier contributors' attempts (the hash-map entry and the error-message frame).

class BSStorage;

// src: PC_PDB_2019 (class BSFixedString, 8 bytes); private copy: needs the constructor and destructor
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template<class T> class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* p) : pItem(p) {}
    bool operator!=(const BSTArrayIterator& rhs) const { return pItem != rhs.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T* pItem;
};

template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<const T> iterator;
    bool empty() const { return size == 0; }
    iterator begin() const { return iterator(empty() ? 0 : static_cast<const T*>(this->data)); }
    iterator end() const { return iterator(empty() ? 0 : static_cast<const T*>(this->data) + size); }
};

namespace BSContainer {
template <class Container, class Functor>
ForEachResult ForEach(Container& arContainer, Functor& arFunctor) {
    ForEachResult eResult = kContinue;
    for (typename Container::iterator it = arContainer.begin(), itEnd = arContainer.end(); it != itEnd; ++it) {
        eResult = arFunctor(*it);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}

// BSTHashMap<K, V, BSTDefaultScatterTable>: 8-byte head, then the scatter table (capacity +0x0c, free +0x10,
// entries +0x28; entry = key, value, pNext)
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };
    static bool IsEndOrValid(const Entry* p, const Entry* e) { return p >= e || p->pNext != 0; }

    template <class Functor>
    __forceinline BSContainer::ForEachResult ForEach(Functor& arFunctor) const {
        const Entry* pCurrent = 0;
        const Entry* pEnd = 0;
        if (pEntries) {
            pCurrent = pEntries;
            pEnd = pEntries + uiCapacity;
            while (!IsEndOrValid(pCurrent, pEnd))
                ++pCurrent;
        }
        const Entry* pStop = pEntries ? pEntries + uiCapacity : 0;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (pCurrent != pStop && eResult == BSContainer::kContinue) {
            eResult = arFunctor(pCurrent->key, pCurrent->value);
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
        }
        return eResult;
    }

    unsigned __int64 uiHead;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const Entry* pSentinel;
    unsigned __int64 uiAllocPad;
    Entry* pEntries;
};

// BSTSmallSharedArray<T>: size, then one inline element or the heap block
template <class T>
class BSTSmallSharedArray {
public:
    const T* data() const { return uiSize > 1 ? pHeap : &kLocal; }
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const {
        const T* pData = data();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (unsigned int i = 0; i < uiSize && eResult == BSContainer::kContinue; ++i)
            eResult = arFunctor(pData[i]);
        return eResult;
    }
    unsigned int uiSize;
    union {
        T* pHeap;
        T kLocal;
    };
};

namespace BSScript {
class Object;

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    T kMessage;                            // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

#define VSLOT(n) virtual void VirtualSlot##n();
class IVirtualMachine {
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60)
    virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity) const;   // +0x1e8

    void PostError(const char* apMessage, ErrorLogger::Severity aeSeverity) const {
        PostError(Internal::CachedErrorMessageImpl<const char*>(apMessage), aeSeverity);
    }

    volatile unsigned int uiRefCount;   // 08 (BSIntrusiveRefCounted)
};

class IVMObjectBindInterface { public: virtual ~IVMObjectBindInterface(); };
class IVMSaveLoadInterface { public: virtual ~IVMSaveLoadInterface(); };
class IVMDebugInterface { public: virtual ~IVMDebugInterface(); };

class IObjectHandlePolicy {
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5)
    virtual unsigned __int64 EmptyHandle() const;   // +0x30
};

template <class T> class BSTSmartPointer {
public:
    T* get() const { return pObject; }
    T* pObject;
};

namespace Internal {
class VirtualMachine;

// an attached script: the object pointer with a flag in bit 0
class AttachedScript {
public:
    Object* get() const { return reinterpret_cast<Object*>(uiData & ~static_cast<unsigned __int64>(1)); }
    unsigned __int64 uiData;
};

class WriteSingleObjectFunctor {
public:
    WriteSingleObjectFunctor(BSStorage& arStorage, IObjectHandlePolicy& arHandlePolicy, const IVMSaveLoadInterface& arSaveLoadInterface, const VirtualMachine& arVM, unsigned __int64 auiHandle)
        : rStorage(arStorage), rHandlePolicy(arHandlePolicy), rSaveLoadInterface(arSaveLoadInterface), rVM(arVM), uiHandle(auiHandle), bSuccess(true) {}
    BSContainer::ForEachResult operator()(const AttachedScript& arScript) {
        WriteObjectToDisk(arScript.get());
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Object>& arspObject) {
        WriteObjectToDisk(arspObject.get());
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
    void WriteObjectToDisk(const Object* apObject);   // 0x14274b470

    BSStorage& rStorage;                              // 00
    IObjectHandlePolicy& rHandlePolicy;               // 08
    const IVMSaveLoadInterface& rSaveLoadInterface;   // 10
    const VirtualMachine& rVM;                        // 18
    unsigned __int64 uiHandle;                        // 20
    bool bSuccess;                                    // 28
};

// src: PC_PDB_2019 (class BSScript::Internal::VirtualMachine, 0xc080)
class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface {
    bool SaveObjects(BSStorage& akStorage) const;
public:
    char pad28[0x90 - 0x28];
    IObjectHandlePolicy& rkHandlePolicy;                                     // 0090
    char pad98[0xbe00 - 0x98];
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript> > kAttachedScripts;   // be00
    unsigned int uiNextObjectToClean;                                         // be30
    unsigned __int64 NextAttachedObjToClean;                                  // be38
    BSTArray<BSTSmartPointer<Object> > kDetachedScripts;                      // be40
};

// the closure SaveObjects hands to kAttachedScripts.ForEach, inlined in the game (__forceinline): its captures are
// taken before the walk (the save/load interface first, so the conversion keeps its null test) and it carries the
// running result, read back after the walk (a bool& capture lets the optimiser thread the empty-map path)
struct AttachedSaver_142747e20 {
    const IVMSaveLoadInterface& rSaveLoadInterface;
    BSStorage& rStorage;
    IObjectHandlePolicy& rHandlePolicy;
    const VirtualMachine& rVM;
    bool bResult;
    __forceinline BSContainer::ForEachResult operator()(const unsigned __int64& auiHandle, const BSTSmallSharedArray<AttachedScript>& arScripts) {
        WriteSingleObjectFunctor kFunctor(rStorage, rHandlePolicy, rSaveLoadInterface, rVM, auiHandle);
        arScripts.ForEach(kFunctor);
        bResult = (bResult && kFunctor.bSuccess) ? true : false;
        return bResult ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// src: PC_PDB_2019 0x142747e20
bool VirtualMachine::SaveObjects(BSStorage& akStorage) const {
    AttachedSaver_142747e20 kSaver = { *this, akStorage, rkHandlePolicy, *this, true };
    kAttachedScripts.ForEach(kSaver);
    bool bResult = kSaver.bResult;
    if (bResult) {
        WriteSingleObjectFunctor kwriteObjFunctor(akStorage, rkHandlePolicy, *this, *this, rkHandlePolicy.EmptyHandle());
        BSContainer::ForEach(kDetachedScripts, kwriteObjFunctor);
        bResult = kwriteObjFunctor.bSuccess;
    }
    if (!bResult)
        PostError("Unable to write objects to save game", ErrorLogger::kError);
    return bResult;
}
}
}
}   // namespace f4m_142747e20
#pragma pop_macro("VSLOT")
