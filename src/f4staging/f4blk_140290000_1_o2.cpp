// src/f4staging/f4blk_140290000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1402912b0
namespace f4m_1402912b0 {
uint64_t FUN_141b42170(uint64_t);

uint32_t FUN_1402912b0(uint64_t arg1)
{
    if (!(arg1 != 0)) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value1 >> 5)) & 1) == 0)) {
        return 2;
    }
    const uint64_t callResult1 = FUN_141b42170((arg1 + 0x70));
    return (static_cast<uint32_t>(callResult1) == 0) ? 4 : 0;
}
}   // namespace f4m_1402912b0

// @f4 0x140291310
namespace f4m_140291310 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140291310(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140291310

// @f4 0x1402913a0
namespace f4m_1402913a0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402913a0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402913a0

// @f4 0x1402913c0
namespace f4m_1402913c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402913c0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402913c0

// @f4 0x140291450
namespace f4m_140291450 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a3b0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140291450(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a3b0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140291450

// @f4 0x1402914a0
namespace f4m_1402914a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a3b0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1402914a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a3b0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1402914a0

// @f4 0x1402914f0
namespace f4m_1402914f0 {
class TESRegionGrassObject;

unsigned int FUN_1402914f0(const TESRegionGrassObject*)
{
    return 0x1u;
}
}   // namespace f4m_1402914f0

// @f4 0x140291500
namespace f4m_140291500 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140291500(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140291500

// @f4 0x140291510
namespace f4m_140291510 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_140291510(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140291510

// @f4 0x140291520
namespace f4m_140291520 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void FUN_140291520(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace f4m_140291520

// @f4 0x140291530
namespace f4m_140291530 {
void FUN_140291530(float* value, float source)
{
    *value = source;
}
}   // namespace f4m_140291530

// @f4 0x140291540
namespace f4m_140291540 {
// The object this setter writes: a float at +0x04.
struct FloatValueAt04_140291540
{
    uint32_t unk00; // 00
    float value;    // 04
};

void FUN_140291540(FloatValueAt04_140291540* object, float value)
{
    object->value = value;
}
}   // namespace f4m_140291540

// @f4 0x140291550
namespace f4m_140291550 {
struct SimpleListHead { SimpleListHead() : head(0), tail(0) {} void* head; void* tail; };
class TESRegionGrassObjectList : public SimpleListHead { public: TESRegionGrassObjectList(bool owns); virtual ~TESRegionGrassObjectList(); bool ownsObjects; uint32_t count; };
TESRegionGrassObjectList::TESRegionGrassObjectList(bool owns) : ownsObjects(owns), count(0) {}
}   // namespace f4m_140291550

// @f4 0x140291580
namespace f4m_140291580 {
// Fallout4.exe 1.10.163 x64: TESRegionGrassObjectList::~TESRegionGrassObjectList (src: PDB 1.10.155)
// Located at 0x140291580, 38 bytes.
extern const unsigned char DAT_142c6a418[];

extern void FUN_1402918a0(void* this_);
extern void FUN_140291c50(void* this_);

void FUN_140291580(void* this_) {
    // this->__vftable = (TESRegionGrassObjectList_vtbl *)&TESRegionGrassObjectList::`vftable';
    *(void**)this_ = (void*)DAT_142c6a418;
    // TESRegionGrassObjectList::Clear(this);
    FUN_1402918a0(this_);
    // BSSimpleList<TESRegionGrassObject *>::~BSSimpleList(&this->BSSimpleList<TESRegionGrassObject *>);
    // tail call: jumps directly to the base destructor
    FUN_140291c50((char*)this_ + 8);
}
}   // namespace f4m_140291580

// @f4 0x1402915b0
namespace f4m_1402915b0 {
void FUN_1402915f0();

uint8_t FUN_1402915b0(int64_t argument1,int64_t argument2)



{

  int64_t *destination1;

  

  if (argument2 != 0) {

    destination1 = (int64_t *)(argument1 + 8);

    while( true ) {

      if (destination1 == (int64_t *)0x0) {

        FUN_1402915f0();

        return static_cast<uint8_t>(1);

      }

      if (*destination1 == argument2) break;

      destination1 = (int64_t *)destination1[1];

    }

  }

  return static_cast<uint8_t>(0);

}
}   // namespace f4m_1402915b0

// @f4 0x1402915f0
namespace f4m_1402915f0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);
struct Node {void* object;Node* next;Node(void* value):object(value),next(0){}};
struct List {void* field0;Node head;int field18;unsigned int count;void FUN_1402915f0(void*);};
void List::FUN_1402915f0(void* value){if(value){Node* tail=&head;while(tail->next)tail=tail->next;if(tail->object){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);void* storage=DAT_1438cc980.Allocate(sizeof(Node),0,false);Node* node=storage?new(storage)Node(value):0;tail->next=node;}else tail->object=value;}++count;}
}   // namespace f4m_1402915f0

// @f4 0x1402916c0
namespace f4m_1402916c0 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager &GetSingleton() {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
  void Deallocate(void *mem, bool alignmentRequired) throw();

protected:
  static void UpdateInitState(char *storage, unsigned *state) throw();
};

class TESForm {
public:
  virtual ~TESForm();
  char formFields[0xc];
  unsigned formID;
};

class TESRegionGrassObject {
public:
  virtual ~TESRegionGrassObject();
  virtual void Unk01();
  virtual TESForm *GetObject() const;
  virtual TESForm *GetParent() const;
};

template <> class BSSimpleList<TESRegionGrassObject *> {
public:
  TESRegionGrassObject *m_item;
  BSSimpleList<TESRegionGrassObject *> *m_pkNext;
  ~BSSimpleList() throw() { RemoveAll(0, 0); }
  static void operator delete(void *mem) {
    MemoryManager::GetSingleton().Deallocate(mem, false);
  }
  void RemoveAll(void (*apDeallocateFn)(BSSimpleList<TESRegionGrassObject *> *, void *),
                 void *apArg) throw();
  __forceinline void Remove(TESRegionGrassObject *const &item) {
    if (!m_pkNext && !m_item)
      return;
    BSSimpleList *node = this;
    BSSimpleList *prev = this;
    for (; node; node = node->m_pkNext) {
      if (node->m_item == item) {
        if (node == this) {
          if (m_pkNext) {
            BSSimpleList *next = m_pkNext;
            m_pkNext = next->m_pkNext;
            m_item = next->m_item;
            next->m_pkNext = 0;
            delete next;
          } else
            m_item = 0;
        } else {
          prev->m_pkNext = node->m_pkNext;
          node->m_pkNext = 0;
          delete node;
        }
        return;
      }
      prev = node;
    }
  }
};

class TESRegionGrassObjectList : public BSSimpleList<TESRegionGrassObject *> {
public:
  virtual ~TESRegionGrassObjectList();
  bool bOwnsTESRegionGrassObjectMemory;
  unsigned iCount;
  TESRegionGrassObject *Find(unsigned aiFind, int aiParentFind) throw();
  bool RemoveTOL(TESRegionGrassObject *apObject);
};

// src: PC_PDB_2019 0x1402916c0
bool TESRegionGrassObjectList::RemoveTOL(TESRegionGrassObject *apObject) {
  if (!apObject)
    return false;
  if (apObject->GetObject()) {
    TESRegionGrassObject *pFound =
        Find(apObject->GetObject()->formID,
             apObject->GetParent() ? apObject->GetParent()->formID : -1);
    if (pFound) {
      Remove(pFound);
      --iCount;
      if (bOwnsTESRegionGrassObjectMemory)
        delete pFound;
      return true;
    }
  }
  return false;
}
}   // namespace f4m_1402916c0

// @f4 0x140291870
namespace f4m_140291870 {
extern "C" void* FUN_140291990(void* param);
extern "C" void FUN_1402916c0(void* param, void* param2);

void FUN_140291870(void* param)
{
    void* result = FUN_140291990(param);
    FUN_1402916c0(param, result);
}
}   // namespace f4m_140291870

// @f4 0x1402918a0
namespace f4m_1402918a0 {
// FUN_1402918a0: empties a queue: pops each item in turn (the next node's item becomes the front, the node is handed
// to FUN_140292020 and given back to the heap) and deletes the popped item when the queue owns its items; the count
// is 0 afterwards. The queue, its nodes and items are private stand-ins in own words; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;   // the main heap
extern int32_t DAT_1438cce00;         // its initialization state
void FUN_141b0f450(MemoryManager* heap, int32_t* state);   // initializes the heap

inline void FreeMemory(void* pointer)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(pointer, false);
}

struct QueueItem
{
    virtual ~QueueItem();
};

struct QueueNode
{
    void FUN_140292020(void* first, void* second);

    QueueItem* item;
    QueueNode* next;
};

struct ItemQueue
{
    void FUN_1402918a0();

    // Moves the next node's item to the front and lets go of the node.
    void PopFront()
    {
        QueueNode* node = nodes;
        if (node)
        {
            nodes = node->next;
            front = node->item;
            node->next = 0;
            node->FUN_140292020(0, 0);
            FreeMemory(node);
        }
        else
        {
            front = 0;
        }
    }

    uint8_t unknown00[0x8];
    QueueItem* front;
    QueueNode* nodes;
    bool ownsItems;
    uint8_t unknown19[0x3];
    uint32_t count;
};

void ItemQueue::FUN_1402918a0()
{
    QueueItem* item = front;
    while (item)
    {
        PopFront();
        if (ownsItems)
            delete item;
        item = front;
    }
    count = 0;
}
}   // namespace f4m_1402918a0

// @f4 0x140291990
namespace f4m_140291990 {
// Reference: saved FNV tesregiongrassobjectlist.cpp required/optional ID lookup. Target node/object class identities unknown; x64 layouts inferred from saved assembly.
struct Identified {void* field0;void* field8;unsigned field10;int id;};
struct Object {virtual void slot0();virtual void slot1();virtual Identified* First();virtual Identified* Second();};
struct Node {Object* object;Node* next;Object*& Get(){return object;}Node* Next(){return next;}};
struct List {void* field0;Node head;Object* FUN_140291990(int,int);};
Object* List::FUN_140291990(int required,int optional){Node* it=(char*)this!=0?&head:0;Object* result=0;while(it!=0 && it->Get()!=0){Object* object=it->Get();if(object->First()->id==required && ((optional>=0 && object->Second()!=0 && object->Second()->id==optional)||(optional<0 && object->Second()==0))){result=object;break;}it=it->Next();}return result;}
}   // namespace f4m_140291990

// @f4 0x140291a40
namespace f4m_140291a40 {
// src: PC_PDB_2019 class and Copy. Four virtual methods precede Copy after the destructor.
class TESRegionGrassObject {
public:
    virtual ~TESRegionGrassObject();
    virtual void UnidentifiedVirtual1();
    virtual void UnidentifiedVirtual2();
    virtual void UnidentifiedVirtual3();
    virtual void UnidentifiedVirtual4();
    virtual TESRegionGrassObject* Copy(TESRegionGrassObject* apCopyInto) const;
};

// src: Reasoned name for the list's node type.
typedef BSSimpleList<TESRegionGrassObject*> GrassObjectNode;

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// src: PC_PDB_2019 allocation declarations.
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);

public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

// src: PC_PDB_2019 class layout and members.
class TESRegionGrassObjectList : public GrassObjectNode {
public:
    explicit TESRegionGrassObjectList(bool ownsObjectMemory)
        : GrassObjectNode([]() -> GrassObjectNode {
              GrassObjectNode head = {nullptr, nullptr};
              return head;
          }()),
          iCount(0)
    {
        bOwnsTESRegionGrassObjectMemory = ownsObjectMemory;
    }

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);

    virtual ~TESRegionGrassObjectList();
    void AddTailSimple(TESRegionGrassObject* grassObject);
    TESRegionGrassObjectList* Copy(TESRegionGrassObjectList* apCopyInto);

private:
    // src: Reasoned name for locating the node that holds an object.
    const GrassObjectNode* FindNode(TESRegionGrassObject* grassObject) const
    {
        const GrassObjectNode* node = this;
        while (node && node->m_item != grassObject) {
            node = node->m_pkNext;
        }
        return node;
    }

    bool bOwnsTESRegionGrassObjectMemory;
    unsigned int iCount;
};

// src: PC_PDB_2019 0x140291a40
TESRegionGrassObjectList* TESRegionGrassObjectList::Copy(TESRegionGrassObjectList* apCopyInto)
{
    GrassObjectNode* node = this;
    TESRegionGrassObjectList* destination =
        apCopyInto ? apCopyInto : new TESRegionGrassObjectList(bOwnsTESRegionGrassObjectMemory);

    for (; node; node = node->m_pkNext) {
        TESRegionGrassObject* const& grassObject = node->m_item;
        if (!grassObject) {
            break;
        }

        if (destination->bOwnsTESRegionGrassObjectMemory) {
            TESRegionGrassObject* copy = grassObject->Copy(nullptr);
            if (copy && !destination->FindNode(copy)) {
                destination->AddTailSimple(copy);
            } else {
                delete copy;
            }
        } else if (!destination->FindNode(grassObject)) {
            destination->AddTailSimple(grassObject);
        }
    }
    return destination;
}
}   // namespace f4m_140291a40

// @f4 0x140291b70
namespace f4m_140291b70 {
struct Sample;
struct SampleData;

struct SampleProvider
{
    virtual void Destroy(uint32_t flags);
    virtual void Reset();
    virtual SampleData* GetData();
    virtual bool IsReady() const;
    virtual uint32_t GetSampleCount() const;
    virtual Sample* GetSample(uint32_t index);
};

template <class T>
struct ListNode
{
    T* value;
    ListNode* next;
};

struct SampleSources
{
    uint64_t listState;
    ListNode<SampleProvider> providers;
};

struct SampleSet
{
    uint64_t listState;
    ListNode<Sample> samples;

    void FUN_140291b70(float lower, SampleSources* source, float upper);
};

void FUN_1402915f0(SampleSet* set, Sample* sample);

template <class T>
bool Contains(const ListNode<T>* node, T* value)
{
    while (node)
    {
        if (node->value == value)
            return true;
        node = node->next;
    }
    return false;
}

void SampleSet::FUN_140291b70(float lower, SampleSources* source, float upper)
{
    if (lower > 1.0f)
        lower *= 0.01f;
    if (upper > 1.0f)
        upper *= 0.01f;

    if (!source || !(lower >= 0.0f) || lower > 1.0f || !(upper >= 0.0f) || upper > 1.0f)
        return;

    ListNode<SampleProvider>* node = &source->providers;
    while (node)
    {
        SampleProvider* provider = node->value;
        if (!provider)
            break;
        if (provider->GetData())
        {
            Sample* sample = node->value->GetSample(0);
            if (sample && !Contains(&samples, sample))
                FUN_1402915f0(this, sample);
        }
        node = node->next;
    }
}
}   // namespace f4m_140291b70

// @f4 0x140291c50
namespace f4m_140291c50 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_140291c50(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_140291c50(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140291c50

// @f4 0x140291cf0
namespace f4m_140291cf0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_140292020(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140291cf0 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140291cf0* FUN_140291cf0(int flags);
};

Cls140291cf0* Cls140291cf0::FUN_140291cf0(int flags)
{
    FUN_140292020(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140291cf0

// @f4 0x140291d50
namespace f4m_140291d50 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142c6a418[];
void FUN_1402918a0(Object* apThis);
void FUN_140291c50(void* apThis);

Object* FUN_140291d50(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c6a418;
	FUN_1402918a0(apThis);
	FUN_140291c50(&apThis->k8);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140291d50

// @f4 0x140291dc0
namespace f4m_140291dc0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140291dc0 {
    explicit ListNode140291dc0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140291dc0* next;  // 08

    void FUN_140291dc0(void* const& value, ListNode140291dc0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140291dc0::FUN_140291dc0(void* const& value, ListNode140291dc0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140291dc0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode140291dc0), 0, false);
        node->next = memory ? new (memory) ListNode140291dc0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140291dc0

// @f4 0x140291ef0
namespace f4m_140291ef0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_140292020(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_140291ef0(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                FUN_140292020(second, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            FUN_140292020(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_140291ef0
