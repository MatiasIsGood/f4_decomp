// src/f4staging/f4blk_140810000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14081d000
namespace f4m_14081d000 {
struct RefCounted_14081d000
{
    virtual void unk00(int flags) = 0;

    long refCount;      
};

struct Source_14081d000
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(RefCounted_14081d000** out);   
};

struct Target_14081d000
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(bool* flag);   
};

void FUN_141608e00(RefCounted_14081d000* object, Target_14081d000* target, uint8_t flag);

bool FUN_14081d000(Source_14081d000* source, Target_14081d000* target, uint8_t flag)
{
    RefCounted_14081d000* object = 0;
    source->unk20(&object);

    bool result = false;
    if (object != 0)
    {
        bool setFlag = true;
        target->unk38(&setFlag);
        FUN_141608e00(object, target, flag);
        result = true;
    }
    else
    {
        bool setFlag = false;
        target->unk38(&setFlag);
    }

    RefCounted_14081d000* ref = object;
    if (ref != 0 && _InterlockedDecrement(&ref->refCount) == 0)
        ref->unk00(1);

    return result;
}
}   // namespace f4m_14081d000

// @f4 0x14081d0a0
namespace f4m_14081d0a0 {
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Write(const bool& abValue);   // 0x38
};

class BSAnimationGraphManager
{
public:
    bool Save(IAnimationStreamWrite& arWriteTo, bool abSaveClipInfo) const;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefPolicy> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    static bool SaveAnimationGraphManager(IAnimationStreamWrite& arWriteTo, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspGraphManagerToSave, bool abSaveClipInfo);
};

// src: PC_PDB_2019 0x14081d0a0
bool IAnimationGraphManagerHolder::SaveAnimationGraphManager(IAnimationStreamWrite& arWriteTo, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspGraphManagerToSave, bool abSaveClipInfo)
{
    bool bResult = false;
    if (aspGraphManagerToSave)
    {
        arWriteTo.Write(true);
        aspGraphManagerToSave->Save(arWriteTo, abSaveClipInfo);
        bResult = true;
    }
    else
    {
        arWriteTo.Write(false);
    }
    return bResult;
}
}   // namespace f4m_14081d0a0

// @f4 0x14081d120
namespace f4m_14081d120 {
struct Manager_14081d120 {
    virtual void Release(int flags) = 0;
    long refCount;
};

struct ManagerStorage_14081d120 {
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
};

struct Holder_14081d120 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(bool value) = 0;
    virtual void unk20(Manager_14081d120** manager) = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0(Manager_14081d120** manager) = 0;
    virtual void unkc8(Manager_14081d120** manager) = 0;
};

struct Stream_14081d120 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40(bool* flag) = 0;
};

struct Functor_14081d120 {
    Holder_14081d120* holder;
    bool changed;
};

bool FUN_141608f50(Manager_14081d120* manager, Stream_14081d120* stream);
void FUN_141607a50(Manager_14081d120* manager);
void FUN_141607c90(Manager_14081d120* manager);
bool FUN_141609160(Manager_14081d120* manager);
void FUN_14081f220(Manager_14081d120* manager, Functor_14081d120* functor);
bool FUN_141607e40(Manager_14081d120* manager);

class IAnimationStreamRead;

class IAnimationGraphManagerHolder {
public:
    virtual void v00() = 0;
    bool LoadAnimationGraphManager(IAnimationStreamRead& arReadFrom);
};

// src: PC_PDB_2019 0x14081d120
bool IAnimationGraphManagerHolder::LoadAnimationGraphManager(IAnimationStreamRead& arReadFrom)
{
    Holder_14081d120* self = (Holder_14081d120*)this;
    Stream_14081d120* arRead = (Stream_14081d120*)&arReadFrom;
    Manager_14081d120* spmanager = 0;
    self->unk20(&spmanager);
    self->unkc0(&spmanager);

    bool flagOut = true;
    arRead->unk40(&flagOut);
    bool flag = flagOut;

    if (flag)
    {
        if (spmanager != 0)
        {
            FUN_141608f50(spmanager, arRead);
        }
        else
        {
            ManagerStorage_14081d120 manager;
            FUN_141607a50((Manager_14081d120*)&manager);
            FUN_141608f50((Manager_14081d120*)&manager, arRead);
            FUN_141607c90((Manager_14081d120*)&manager);
        }
        flag = flagOut;
    }

    self->unkc8(&spmanager);

    if (!flag)
    {
        if (spmanager != 0 && FUN_141609160(spmanager))
        {
            Functor_14081d120 functor;
            functor.holder = self;
            functor.changed = true;
            FUN_14081f220(spmanager, &functor);
            if (functor.changed != flag && FUN_141607e40(spmanager))
            {
                self->unkc0(&spmanager);
                self->unk18(true);
            }
        }
    }

    Manager_14081d120* sp = spmanager;
    if (sp)
    {
        if (_InterlockedDecrement(&sp->refCount) != 0)
            goto out;
        sp->Release(1);
        return flagOut;
    }
    return flag;
out:
    return flagOut;
}
}   // namespace f4m_14081d120

// @f4 0x14081d260
namespace f4m_14081d260 {
struct Object_14081d260 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40(bool* flag) = 0;
};

struct Target_14081d260 {
    uint8_t unk00[0xE0];   
};

struct Holder_14081d260 {
    Target_14081d260* target;   
};

void FUN_141608f50(Target_14081d260* target, Object_14081d260* object);
void FUN_141607a50(Target_14081d260* target);
void FUN_141607c90(Target_14081d260* target);

bool FUN_14081d260(Object_14081d260* object, Holder_14081d260* holder)
{
    bool flag = true;
    object->unk40(&flag);
    if (flag)
    {
        Target_14081d260* target = holder->target;
        if (target)
            FUN_141608f50(target, object);
        else
        {
            Target_14081d260 temp;
            FUN_141607a50(&temp);
            FUN_141608f50(&temp, object);
            FUN_141607c90(&temp);
        }
    }
    return flag;
}
}   // namespace f4m_14081d260

// @f4 0x14081d2f0
namespace f4m_14081d2f0 {
// src: PC_PDB_2019 0x14081d2f0
// IAnimationGraphManagerHolder::RevertAnimationGraphManager impl

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    operator bool() const { return ptr != 0; }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
};

struct Obj_1607e40;
unsigned char target_141607e40(Obj_1607e40*);

class BSAnimationGraphManager {
public:
    long refCount_; // +0x8 (after the vtable pointer)
public:
    virtual void dtor(unsigned int) {}
    bool RevertManager();
    template <class F> void ForEachAnimationGraph(F& f);
};

struct ResetVariableFunctor {
    void* holder;
    bool result;
};

class IAnimationGraphManagerHolder {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void SetGraphCanRevertToDefaults(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfa0();
    virtual void vfa8();
    virtual void vfb0();
    virtual void vfb8();
    virtual void SetAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    bool RevertAnimationGraphManager(const bool);
};

bool IAnimationGraphManagerHolder::RevertAnimationGraphManager(const bool abPerformModifyInitialAnimationStateC)
{
    bool bResult = true;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
    if (GetAnimationGraphManagerImpl(spmanager)) {
        if (spmanager) {
            if (spmanager->RevertManager()) {
                ResetVariableFunctor f;
                f.holder = this;
                f.result = bResult;
                spmanager->ForEachAnimationGraph<ResetVariableFunctor>(f);
                if (f.result) {
                    if (target_141607e40((Obj_1607e40*)spmanager.get())) {
                        if (abPerformModifyInitialAnimationStateC) {
                            SetAnimationGraphManager(spmanager);
                            SetGraphCanRevertToDefaults(true);
                        }
                    } else bResult = false;
                } else bResult = false;
            } else bResult = false;
        } else bResult = false;
    }
    BSAnimationGraphManager* p = spmanager.get();
    if (p) {
        if (_InterlockedDecrement(&p->refCount_) == 0)
            (*((void(__fastcall***)(BSAnimationGraphManager*, unsigned int))p))[0](p, 1);
    }
    return bResult;
}
}   // namespace f4m_14081d2f0

// @f4 0x14081d3c0
namespace f4m_14081d3c0 {
void FUN_14081f540();

void FUN_14081d3c0(void)
{
    FUN_14081f540();
    return;
}
}   // namespace f4m_14081d3c0

// @f4 0x14081d3d0
namespace f4m_14081d3d0 {
void FUN_14081fbe0(void* first, void* second, const uint8_t* value);  // takes the value by address

// src: reasoned name (one instance of a template). Passes the value to 0x14081fbe0 by address.
void FUN_14081d3d0(void* first, void* second, uint8_t value)
{
    FUN_14081fbe0(first, second, &value);
}
}   // namespace f4m_14081d3d0

// @f4 0x14081d3f0
namespace f4m_14081d3f0 {
void FUN_14081f940(void* first, void* second, const uint32_t* value);  // takes the value by address

// src: reasoned name (one instance of a template). Passes the value to 0x14081f940 by address.
void FUN_14081d3f0(void* first, void* second, uint32_t value)
{
    FUN_14081f940(first, second, &value);
}
}   // namespace f4m_14081d3f0

// @f4 0x14081d410
namespace f4m_14081d410 {
void FUN_14081f9e0(void* first, void* second, const float* value);  // takes the value by address

// src: reasoned name (one instance of a template). Passes the value to 0x14081f9e0 by address.
void FUN_14081d410(void* first, void* second, float value)
{
    FUN_14081f9e0(first, second, &value);
}
}   // namespace f4m_14081d410

// @f4 0x14081d430
namespace f4m_14081d430 {
void FUN_14081fa80();

void FUN_14081d430(void)
{
    FUN_14081fa80();
    return;
}
}   // namespace f4m_14081d430

// @f4 0x14081d440
namespace f4m_14081d440 {
void FUN_14081fb30();

void FUN_14081d440(void)
{
    FUN_14081fb30();
    return;
}
}   // namespace f4m_14081d440

// @f4 0x14081d450
namespace f4m_14081d450 {
void FUN_14081daa0();

void FUN_14081d450(void)
{
    FUN_14081daa0();
    return;
}
}   // namespace f4m_14081d450

// @f4 0x14081d460
namespace f4m_14081d460 {
struct DispatchObject14081d460 { const void* dispatch; };
extern const char DAT_142d05d68[];

DispatchObject14081d460* FUN_14081d460(DispatchObject14081d460* self)
{
    self->dispatch = DAT_142d05d68;
    return self;
}
}   // namespace f4m_14081d460

// @f4 0x14081d480
namespace f4m_14081d480 {
// src: RTTI
class IAnimationGraphManagerHolder
{
public:
    IAnimationGraphManagerHolder() {}
    virtual ~IAnimationGraphManagerHolder();

    void FUN_14081d480();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IAnimationGraphManagerHolder::FUN_14081d480()
{
    this->IAnimationGraphManagerHolder::IAnimationGraphManagerHolder();
}
}   // namespace f4m_14081d480

// @f4 0x14081d4a0
namespace f4m_14081d4a0 {
class UpdateArgument;

// src: reasoned name. An object updated through its virtuals at slots 8 and 9.
class TwoSlotObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Prepare();  // slot 0x8
    virtual void Apply(UpdateArgument* argument);  // slot 9

    void FUN_14081d4a0(UpdateArgument* argument);
};

// Prepares the object (slot 8), then applies the argument (slot 9).
void TwoSlotObject::FUN_14081d4a0(UpdateArgument* argument)
{
    Prepare();
    Apply(argument);
}
}   // namespace f4m_14081d4a0

// @f4 0x14081d4e0
namespace f4m_14081d4e0 {
class RefCounted_14081d4e0
{
public:
    virtual void Destroy(uint32_t flags);
    uint32_t refCount;              // 0x08
};

class BSScrapArrayAllocator
{
public:
    void* allocator;                // 0x00
    RefCounted_14081d4e0** data;    // 0x08
    uint32_t capacity;              // 0x10
};

struct ScrapArray_14081d4e0
{
    BSScrapArrayAllocator alloc;    // 0x00
    BSTArrayBase base;              // 0x18
};

struct Target_14081d4e0
{
    void* object;
};

class Owner_14081d4e0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a();
    virtual bool Collect(ScrapArray_14081d4e0* out);    // 0x58
    virtual void Finish(Target_14081d4e0* target);      // 0x60

    void FUN_14081d4e0(Target_14081d4e0* target);
};

void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize) throw();
void FUN_141b114b0(BSScrapArrayAllocator* a) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141608550(void* object, ScrapArray_14081d4e0* a);
void FUN_141607e40(void* object);

void Owner_14081d4e0::FUN_14081d4e0(Target_14081d4e0* target)
{
    if (target->object)
    {
        ScrapArray_14081d4e0 arr;
        arr.alloc.allocator = 0;
        arr.alloc.data = 0;
        arr.alloc.capacity = 0;
        FUN_141b10d00(&arr.base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&arr.alloc);
        FUN_141b10d50(&arr.base, functor, 0x40, 8);
        if (Collect(&arr) && target->object)
            FUN_141608550(target->object, &arr);
        FUN_141607e40(target->object);
        Finish(target);
        RefCounted_14081d4e0** p = arr.alloc.data;
        if (p)
        {
            uint32_t n = arr.base.size;
            if (n)
            {
                uint64_t k = n;
                do
                {
                    RefCounted_14081d4e0* o = *p;
                    if (o && _InterlockedDecrement((long*)&o->refCount) == 0)
                        o->Destroy(1);
                    ++p;
                    --k;
                } while (k);
            }
            FUN_141b114b0(&arr.alloc);
            arr.base.size = 0;
        }
        FUN_141b10fc0(&arr.base);
    }
}
}   // namespace f4m_14081d4e0

// @f4 0x14081d7a0
namespace f4m_14081d7a0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern const char DAT_142c4bb83[];
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned next) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = next; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
template <unsigned N> class BSStaticStringT {
public:
  char buffer[N];
  char *data;
  unsigned short length, capacity;
  const char *c_str() const { return data ? data : DAT_142c4bb83; }
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  const T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
class BShkbAnimationGraph {
public:
  virtual ~BShkbAnimationGraph();
  volatile long refCount;
  bool Init(const char *filename) { return InitImpl(filename); }

private:
  bool InitImpl(const char *);
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p = 0) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &p) : ptr(p.ptr) {
    if (p.ptr)
      _InterlockedIncrement(&p.ptr->refCount);
  }
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *heap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
template <class T, class Alloc, unsigned N> class BSTObjectArena : public Alloc {
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head;
  Page **appendLink;
  Page *tail;
  Page *freePages;
  T *back;
  T *front;

public:
  unsigned count;
  BSTObjectArena() : head(0), appendLink(&head), tail(0), freePages(0), back(0), front(0), count(0) {}
  ~BSTObjectArena();
  void Push(const T &value) {
    if (!tail || back == tail->values + N) {
      Page *page = freePages;
      if (page)
        freePages = page->next;
      else
        page = static_cast<Page *>(Allocate(sizeof(Page)));
      if (page) {
        page->next = 0;
        *appendLink = page;
        appendLink = &page->next;
      }
      tail = page;
      back = reinterpret_cast<T *>(page);
      if (!front)
        front = back;
    }
    ++count;
    T *entry = back++;
    new (entry) T(value);
  }
};
typedef BSTSmartPointer<BShkbAnimationGraph> GraphPointer;
typedef BSTObjectArena<GraphPointer, BSTObjectArenaScrapAlloc, 32> GraphArena;
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  volatile long refCount;
  char managerState[0xd4];
  BSAnimationGraphManager(const GraphArena &, int);
  static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPointer;
class BSFixedString;
class NiAVObject;
class BSAnimationGraphChannel;
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const BSFixedString &);
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationStateImpl(bool);
  virtual bool GetAnimationGraphManagerImpl(ManagerPointer &) const;
  virtual bool SetAnimationGraphManagerImpl(const ManagerPointer &);
  virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject *> &) const;
  virtual bool ConstructAnimationGraph(GraphPointer &);
  virtual bool InitializeAnimationGraphVariables(const GraphPointer &) const;
  virtual bool SetupAnimEventSinks(const GraphPointer &);
  virtual void DoFailedToLoadGraph() const;
  virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>> &);
  virtual void PostCreateAnimationGraphManager(ManagerPointer &);
  virtual void PostChangeAnimationManager(const ManagerPointer &, const ManagerPointer &);
  virtual bool ShouldUpdateAnimation();
  virtual unsigned GetGraphVariableCacheSize() const;

protected:
  void InitializeGraphManager(ManagerPointer &);
  bool CreateAnimationGraphManager(const BSScrapArray<BSStaticStringT<260>> &arProjectFilenameA) throw();
};
// src: PC_PDB_2019 0x14081d7a0
bool IAnimationGraphManagerHolder::CreateAnimationGraphManager(
    const BSScrapArray<BSStaticStringT<260>> &arProjectFilenameA) throw() {
  MemoryContext context(0x73);
  bool result = false;
  GraphArena spgraphA;
  bool initialized = false;
  for (unsigned i = 0; i < arProjectFilenameA.size; ++i) {
    const BSStaticStringT<260> &filename = arProjectFilenameA[i];
    GraphPointer spnewGraph;
    if (ConstructAnimationGraph(spnewGraph) && spnewGraph.ptr->Init(filename.c_str())) {
      InitializeAnimationGraphVariables(spnewGraph);
      SetupAnimEventSinks(spnewGraph);
      initialized = true;
    } else
      DoFailedToLoadGraph();
    if (spnewGraph.ptr)
      spgraphA.Push(spnewGraph);
  }
  if (initialized && spgraphA.count > 0) {
    ManagerPointer spnewAnimGraphManager(new BSAnimationGraphManager(spgraphA, GetGraphVariableCacheSize()));
    InitializeGraphManager(spnewAnimGraphManager);
    {
      ManagerPointer oldManager;
      GetAnimationGraphManagerImpl(oldManager);
      if (SetAnimationGraphManagerImpl(spnewAnimGraphManager) && spnewAnimGraphManager.ptr != oldManager.ptr)
        PostChangeAnimationManager(spnewAnimGraphManager, oldManager);
    }
    result = true;
  }
  return result;
}
}   // namespace f4m_14081d7a0

// @f4 0x14081daa0
namespace f4m_14081daa0 {
// addr: 0x14081daa0
// src: reasoned from disassembly; PC_PDB_2019 0x14081daa0 (IAnimationGraphManagerHolder_14081daa0::SetAnimationGraphTargets)

class NiAVObject;

extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141b10d00(BSTArrayBase* self);
void FUN_141b10fc0(BSTArrayBase* self);

struct ContextGuard_14081daa0
{
    ContextGuard_14081daa0(int ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    void Leave() { DAT_146a8c9c0 = saved; }
    int saved;
};

class BSScrapArrayAllocator_14081daa0
{
public:
    // BSScrapArrayAllocator::Deallocate
    void FUN_141b114b0();

    void* m_pHeap;
    void* m_pBlock;
    unsigned int m_uiCapacity;
};

template <class T>
class BSScrapArray_14081daa0
{
public:
    BSScrapArrayAllocator_14081daa0 m_allocator;
    BSTArrayBase m_base;
};

class NiRefObject_14081daa0
{
public:
    virtual ~NiRefObject_14081daa0();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            delete this;
    }

    volatile long m_uiRefCount;
};

class BSAnimationGraphManager_14081daa0 : public NiRefObject_14081daa0
{
public:
    // BSAnimationGraphManager::SetTargets
    bool FUN_141607f80(const BSScrapArray_14081daa0<NiAVObject*>& aTargets, bool abMapBonesC);
};

class IAnimationGraphManagerHolder_14081daa0
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual bool GetAnimationGraphManager(BSAnimationGraphManager_14081daa0*& apManager);
    virtual void Unk_05();
    virtual bool GetNodesToAnimate(BSScrapArray_14081daa0<NiAVObject*>& aNodes);

    // IAnimationGraphManagerHolder::SetAnimationGraphTargets
    bool FUN_14081daa0(bool abMapBonesC);
};

bool IAnimationGraphManagerHolder_14081daa0::FUN_14081daa0(bool abMapBonesC)
{
    bool result = false;
    BSScrapArray_14081daa0<NiAVObject*> nodeToAnimateA;
    nodeToAnimateA.m_allocator.m_pHeap = 0;
    nodeToAnimateA.m_allocator.m_pBlock = 0;
    nodeToAnimateA.m_allocator.m_uiCapacity = 0;
    FUN_141b10d00(&nodeToAnimateA.m_base);
    if (GetNodesToAnimate(nodeToAnimateA)) {
        ContextGuard_14081daa0 guard(0x73);
        BSAnimationGraphManager_14081daa0* spManager = 0;
        bool bSet = false;
        if (GetAnimationGraphManager(spManager))
            bSet = spManager->FUN_141607f80(nodeToAnimateA, abMapBonesC);
        result = bSet;
        BSAnimationGraphManager_14081daa0* pManager = spManager;
        if (pManager)
            pManager->DecRefCount();
        guard.Leave();
    }
    if (nodeToAnimateA.m_allocator.m_pBlock) {
        nodeToAnimateA.m_allocator.FUN_141b114b0();
        nodeToAnimateA.m_base.size = 0;
    }
    FUN_141b10fc0(&nodeToAnimateA.m_base);
    return result;
}
}   // namespace f4m_14081daa0

// @f4 0x14081dd10
namespace f4m_14081dd10 {
// The per-thread flag this call raises.  src: reasoned name
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;

// The refcounted result object.  src: reasoned name
class RefObject
{
public:
    virtual void DeleteThis(uint32_t uiFlags);  // 0x00
    uint32_t m_uiRefCount;                      // 0x08
};

// Holds the saved thread flag.  src: reasoned name
struct FlagSave
{
    uint32_t m_uiSaved;
};

// The object that produces the result.  src: reasoned name
class ResultSource
{
public:
    virtual void Slot0();                       // 0x00
    virtual void Slot1();                       // 0x08
    virtual void Slot2();                       // 0x10
    virtual void Slot3();                       // 0x18
    virtual bool GetResult(void** ppResult);    // 0x20
};

// Processes the produced result.  src: reasoned name
extern "C" bool FUN_141607f80(void* pResult, void* pArg, bool bFlag);

// Drops one reference to the result.  src: reasoned name
inline void ReleaseResult(RefObject* pResult)
{
    if (pResult != NULL && _InterlockedDecrement((long*)&pResult->m_uiRefCount) == 0)
        pResult->DeleteThis(1);
}

// Collects the result and runs the handler under the thread flag.  src: reasoned name
bool FUN_14081dd10(ResultSource* pThis, void* pArg, bool bFlag)
{
    bool bHandled = false;
    FlagSave kSave;
    kSave.m_uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x73;
    void* pResult = NULL;
    if (pThis->GetResult(&pResult))
        bHandled = FUN_141607f80(pResult, pArg, bFlag);

    ReleaseResult((RefObject*)pResult);

    DAT_146a8c9c0 = kSave.m_uiSaved;
    return bHandled;
}
}   // namespace f4m_14081dd10

// @f4 0x14081ddc0
namespace f4m_14081ddc0 {
struct RefCountedHandle_14081ddc0
{
    virtual void unk00(int flags);  
    long refCount;                     
};

struct DataSource_14081ddc0
{
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20(RefCountedHandle_14081ddc0** out);  
    virtual bool unk28(RefCountedHandle_14081ddc0** out);  
    virtual void unk30();  
    virtual void unk38();  
    virtual void unk40();  
    virtual void unk48();  
    virtual void unk50();  
    virtual void unk58();  
    virtual void unk60();  
    virtual void unk68(RefCountedHandle_14081ddc0** first, RefCountedHandle_14081ddc0** second);  
};

static inline void ReleaseHandle_14081ddc0(RefCountedHandle_14081ddc0* handle)
{
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->unk00(1);
}

void FUN_14081ddc0(DataSource_14081ddc0* source)
{
    RefCountedHandle_14081ddc0* first;
    RefCountedHandle_14081ddc0* second;
    second = 0;
    first = 0;

    source->unk20(&first);

    if (source->unk28(&second) && second != first)
        source->unk68(&second, &first);

    ReleaseHandle_14081ddc0(first);
    ReleaseHandle_14081ddc0(second);
}
}   // namespace f4m_14081ddc0

// @f4 0x14081de60
namespace f4m_14081de60 {
// addr: 0x14081de60
// src: reasoned; PC_PDB_2019 0x14081de60 (IAnimationGraphManagerHolder::SetAnimationGraphManager)

struct BSAnimationGraphManager_14081de60
{
    virtual void DeleteThis(int flags);

    volatile long refCount;
};

class IAnimationGraphManagerHolder_14081de60
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager_14081de60*& aspOut);
    virtual bool SetAnimationGraphManagerImpl(BSAnimationGraphManager_14081de60*& aspIn);
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void PostChangeAnimationManager(BSAnimationGraphManager_14081de60*& aspNew, BSAnimationGraphManager_14081de60*& aspOld);

    bool FUN_14081de60(BSAnimationGraphManager_14081de60*& aspAnimGraphMgr);
};

bool IAnimationGraphManagerHolder_14081de60::FUN_14081de60(BSAnimationGraphManager_14081de60*& aspAnimGraphMgr)
{
    BSAnimationGraphManager_14081de60* spoldManager = 0;
    GetAnimationGraphManagerImpl(spoldManager);
    const bool result = SetAnimationGraphManagerImpl(aspAnimGraphMgr);
    if (result && aspAnimGraphMgr != spoldManager)
        PostChangeAnimationManager(aspAnimGraphMgr, spoldManager);
    if (BSAnimationGraphManager_14081de60* p = spoldManager)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
    return result;
}
}   // namespace f4m_14081de60
