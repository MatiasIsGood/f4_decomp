// src/f4staging/f4blk_142700000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x142704120
namespace f4m_142704120 {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
};
struct BSTObjectArenaScrapAlloc {
  void *heap;
  void *FUN_141b138a0(unsigned) const;
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head, **tailLink, *tail, *freePages;
  T *write, *read;
  unsigned count;
  void reset() {
    tailLink = &head;
    tail = 0;
    write = 0;
    read = 0;
  }
  void releasePage() {
    Page *page = head;
    Page *next = head->next;
    if (page == tail) {
      write = 0;
      read = 0;
      tailLink = &head;
      tail = 0;
    } else
      read = next->entries;
    head->next = freePages;
    freePages = head;
    head = next;
  }
  Page *acquirePage() {
    Page *page = freePages;
    if (page)
      freePages = page->next;
    else
      page = static_cast<Page *>(this->FUN_141b138a0(sizeof(Page)));
    if (page) {
      page->next = 0;
      *tailLink = page;
      tailLink = &page->next;
      return page;
    }
    return 0;
  }

private:
  void *Reserve();

public:
  void append(const T &line) { new (Reserve()) T(line); }
  void popFront() {
    read->~T();
    if (++read >= head->entries + N)
      releasePage();
    --count;
  }
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
extern const BSFixedString DAT_14671e6d0;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
namespace BSScript {
class StackFrame {
public:
  void *owner;
  StackFrame *previous;
};
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> StackTrace;
class Stack {
  char memoryPages[0x58];
  unsigned uiFrames;
  StackFrame *pTop;
  void TranslateStackFrame(const StackFrame &, BSFixedString &, bool) const;

public:
  void ConvertToStackTrace(StackTrace &) const;
};

// src: PC_PDB_2019 0x142704120
void Stack::ConvertToStackTrace(StackTrace &arkStackTrace) const {
  MemoryContext context;

  while (arkStackTrace.count)
    arkStackTrace.popFront();
  while (arkStackTrace.head)
    arkStackTrace.releasePage();
  arkStackTrace.reset();
  if (!uiFrames) {
    arkStackTrace.append(DAT_14671e6d0);
  } else {
    StackFrame *frame = pTop;
    BSFixedString scurrentLine;
    for (; frame; frame = frame->previous) {
      TranslateStackFrame(*frame, scurrentLine, true);
      if (!arkStackTrace.tail ||
          arkStackTrace.write == arkStackTrace.tail->entries + 32) {
        StackTrace::Page *page = arkStackTrace.acquirePage();
        arkStackTrace.tail = page;
        arkStackTrace.write = page ? page->entries : 0;
        if (!arkStackTrace.read)
          arkStackTrace.read = arkStackTrace.write;
      }
      ++arkStackTrace.count;
      new (arkStackTrace.write++) BSFixedString(scurrentLine);
    }
  }
}
} // namespace BSScript
}   // namespace f4m_142704120

// @f4 0x142704440
namespace f4m_142704440 {
struct RefObj
{
    virtual ~RefObj() {}
    volatile long refCount;   // 0x8
    uint32_t pad;
    uint8_t data[1];          // 0x10
};

struct Ref
{
    RefObj* ptr;
    Ref(RefObj* r) : ptr(0) { if (r) { ptr = r; _InterlockedIncrement(&ptr->refCount); } }
    ~Ref() throw() { if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) delete ptr; }
};

struct Inner
{
    uint64_t pad;
    RefObj* ref;              // 0x8
};

struct Visitor
{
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void* Get();      // 0xa0
};

struct Node
{
    uint64_t pad;
    Node* next;               // 0x8
};

struct Owner
{
    uint8_t pad0[0x60];
    Node* head;               // 0x60
    uint8_t pad1[8];
    uint8_t lock[0x28];       // 0x70
    Inner* inner;             // 0x98
};

void FUN_1426ef530(void* a);
void FUN_14270e710(void* a, void* b);
void FUN_142701ff0(Node* n, Visitor* v, void* c);

void FUN_142704440(Owner* self, Visitor* v, void* c)
{
    FUN_1426ef530(self->lock);
    if (self->inner)
    {
        Ref p(self->inner->ref);
        FUN_14270e710(v->Get(), p.ptr->data);
    }
    for (Node* n = self->head; n; n = n->next)
        FUN_142701ff0(n, v, c);
}
}   // namespace f4m_142704440

// @f4 0x142704a50
namespace f4m_142704a50 {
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
  template <class T> int put(const T &value) { return writeValue(value); }
};
namespace BSScript {
struct Object;
struct IHandleReaderWriter;
struct IVMSaveLoadInterface {
  virtual ~IVMSaveLoadInterface();
  virtual bool SaveGame(BSStorage &, const IHandleReaderWriter &, bool) = 0;
  virtual bool LoadGame(const BSStorage &, const IHandleReaderWriter &, bool &,
                        bool &) = 0;
  virtual void MarkSaveInvalid(BSStorage &) = 0;
  virtual unsigned short GetSaveGameVersion() const = 0;
  virtual void CleanupSave() = 0;
  virtual void CleanupLoad() = 0;
  virtual void DropAllRunningData() = 0;
  virtual unsigned __int64 GetSaveHandleForObject(const Object *) const = 0;
};
struct Variable {
  union {
    unsigned __int64 raw;
    unsigned builtin;
  } type;
  unsigned __int64 data;
  Variable() {
    type.raw = 0;
    type.builtin = 0;
    data = 0;
  }
  bool FUN_1426ef6f0(BSStorage &, IVMSaveLoadInterface &) const;
};
struct IStackCallbackFunctor {
  virtual ~IStackCallbackFunctor();
  long references;
};
struct CallbackPtr {
  IStackCallbackFunctor *value;
  CallbackPtr() : value(0) {}
  ~CallbackPtr() {
    IStackCallbackFunctor *object = value;
    if (object) {
      long count = _InterlockedExchangeAdd(&object->references, -1) - 1;
      if (!count)
        delete object;
    }
  }
};
struct IStackCallbackSaveInterface {
  virtual ~IStackCallbackSaveInterface();
  virtual bool SaveStackCallback(BSStorage &, const CallbackPtr &) const = 0;
};
} // namespace BSScript
extern unsigned DAT_145a69260;
extern BSScript::Variable DAT_145a69250;
extern void FUN_142bd23c0();
extern int FUN_142936bcc(void (*)());
inline const BSScript::Variable &emptyValue() {
  if (!(DAT_145a69260 & 1)) {
    unsigned initialized = DAT_145a69260 | 1;
    new (&DAT_145a69250) BSScript::Variable;
    DAT_145a69260 = initialized;
    FUN_142936bcc(FUN_142bd23c0);
  }
  return DAT_145a69250;
}
// src: Stack callback serialization and empty script variable initialization.
bool FUN_142704a50(BSStorage &stream, BSScript::IVMSaveLoadInterface &handles,
                   const BSScript::IStackCallbackSaveInterface &callbacks) {
  const bool metadataWritten =
      stream.put((unsigned char)0) == 0 && stream.put((unsigned char)0) == 0 &&
      emptyValue().FUN_1426ef6f0(stream, handles) &&
      stream.put((unsigned char)0) == 0 && stream.put((unsigned char)0) == 0 &&
      callbacks.SaveStackCallback(stream, BSScript::CallbackPtr());
  if (metadataWritten && stream.put(handles.GetSaveHandleForObject(0)) == 0 &&
      stream.put(0u) == 0)
    return true;
  return false;
}
}   // namespace f4m_142704a50
