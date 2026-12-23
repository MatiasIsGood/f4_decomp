// src/f4staging/f4blk_142440000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14244f040
namespace f4m_14244f040 {
class VirtualObject
{
public:
    virtual void unknown000(int value);

    VirtualObject* next;
};

struct ObjectList
{
    VirtualObject* head;
};

void FUN_14244f040(ObjectList* root)
{
    VirtualObject* object = root->head;
    while (object)
    {
        VirtualObject* current = object;
        object = object->next;
        current->unknown000(1);
    }
}
}   // namespace f4m_14244f040

// @f4 0x14244f4c0
namespace f4m_14244f4c0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14244ef50(void* apThis);

void* FUN_14244f4c0(void* apThis, unsigned int auiFlags)
{
	FUN_14244ef50(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14244f4c0

// @f4 0x14244f500
namespace f4m_14244f500 {
extern "C" void* DAT_143029cb0;
extern "C" void* DAT_146577eb0;

extern "C" void* FUN_14244f500(void* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = &DAT_143029cb0;
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vtable = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(mgr, self);
    }
    return self;
}
}   // namespace f4m_14244f500

// @f4 0x14244f540
namespace f4m_14244f540 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14244f070(void* apThis);

void* FUN_14244f540(void* apThis, unsigned int auiFlags)
{
	FUN_14244f070(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14244f540

// @f4 0x14244f580
namespace f4m_14244f580 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14244f150(void* apThis);

void* FUN_14244f580(void* apThis, unsigned int auiFlags)
{
	FUN_14244f150(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14244f580

// @f4 0x14244f5c0
namespace f4m_14244f5c0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14244f280(void* apThis);

void* FUN_14244f5c0(void* apThis, unsigned int auiFlags)
{
	FUN_14244f280(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14244f5c0

// @f4 0x14244f600
namespace f4m_14244f600 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14244f340(void* apThis);

void* FUN_14244f600(void* apThis, unsigned int auiFlags)
{
	FUN_14244f340(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14244f600

// @f4 0x14244f640
namespace f4m_14244f640 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14244f400(void* apThis);

void* FUN_14244f640(void* apThis, unsigned int auiFlags)
{
	FUN_14244f400(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14244f640

// @f4 0x14244f680
namespace f4m_14244f680 {
// A list node: next link, a cleared pointer and flags.
struct Node_14244f680
{
    Node_14244f680* next;  // 0x00
    void*    unk08; // 0x08
    uint16_t flags; // 0x10
};

// A list header: head, tail and a count whose top bit is a flag.
struct List_14244f680
{
    Node_14244f680* head;  // 0x00
    Node_14244f680* tail;  // 0x08
    uint32_t count; // 0x10
};

struct Object_14244f680
{
    void FUN_14244f680(List_14244f680* list); // wrap the list between this object's two nodes

    uint8_t  unk00[0x10];
    uint32_t count; // 0x10
    uint8_t  unk14[4];
    Node_14244f680  first; // 0x18
    uint8_t  unk30[0x28];
    Node_14244f680  last;  // 0x58
};

void Object_14244f680::FUN_14244f680(List_14244f680* list)
{
    Node_14244f680* b = &last;
    Node_14244f680* a = &first;
    a->next = list->head;
    a->unk08 = NULL;
    a->flags = 0;
    list->tail->next = b;
    b->unk08 = NULL;
    b->flags = 0;
    uint32_t n = (list->count & 0x7fffffff) + 2;
    count = n;
    list->head = a;
    list->tail = b;
    list->count = n;
}
}   // namespace f4m_14244f680

// @f4 0x14244f6d0
namespace f4m_14244f6d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_CacheEffect.cpp, FilterEffect::ChainNext
// src: PC_PDB_2019 0x14244f6d0
namespace Scaleform { namespace Render {

typedef void* SortKeyData;
typedef unsigned int UInt32;
typedef unsigned short UInt16;

enum { Range_Invalid = 0x80000000 };

class BundleEntry;

class BundleEntryRange
{
public:
    BundleEntry* GetFirst() const   { return pFirst; }
    BundleEntry* GetLast() const    { return pLast; }
    unsigned     GetLength() const  { return (unsigned)(Length & ~Range_Invalid); }
    void Init(BundleEntry* first, BundleEntry* last, UInt32 length)
    {
        pFirst = first;
        pLast = last;
        Length = length;
    }
private:
    BundleEntry* pFirst;
    BundleEntry* pLast;
    UInt32       Length;
};

class SortKey
{
protected:
    void*       pImpl;
    SortKeyData Data;
public:
    SortKeyData GetData() const { return Data; }
};

class BundleEntry
{
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    void*         pBundle;
    bool          Removed;
    void*         pSourceNode;

    void     SetNextPattern(BundleEntry* nextPattern) { pNextPattern = nextPattern; }
    BundleEntry* GetNextPattern() const               { return pNextPattern; }
};

class FilterSet
{
public:
    bool IsContributing() const;
};

class CacheEffect
{
public:
    virtual ~CacheEffect();
    virtual void ChainNext(BundleEntryRange* chain, BundleEntryRange* maskChain = 0) = 0;
    inline void ChainNextDefault(BundleEntryRange* chain, BundleEntry& StartEntry, BundleEntry& EndEntry);
protected:
    CacheEffect* pNext;
    UInt32       Length;
};

inline void CacheEffect::ChainNextDefault(BundleEntryRange* chain, BundleEntry& StartEntry, BundleEntry& EndEntry)
{
    StartEntry.SetNextPattern(chain->GetFirst());
    StartEntry.pChain = 0;
    StartEntry.ChainHeight = 0;

    chain->GetLast()->SetNextPattern(&EndEntry);
    EndEntry.pChain = 0;
    EndEntry.ChainHeight = 0;

    Length = chain->GetLength() + 2;
    chain->Init(&StartEntry, &EndEntry, Length);
}

class FilterEffect : public CacheEffect
{
public:
    virtual void ChainNext(BundleEntryRange* chain, BundleEntryRange* maskChain = 0);
private:
    bool            Contributing;
    BundleEntry     StartEntry;
    BundleEntry     EndEntry;
    char            BoundsMatrix[8];
};

void FilterEffect::ChainNext(BundleEntryRange* chain, BundleEntryRange*)
{
    // If the filter does not contribute visually, then don't insert it into the chain
    const FilterSet* filters = (const FilterSet*)this->StartEntry.Key.GetData();

    Contributing = filters && filters->IsContributing();

    if ( Contributing )
    {
        CacheEffect::ChainNextDefault(chain, StartEntry, EndEntry);
    }
    else
    {
        // Chain is unmodified (filter had no effect)
        StartEntry.SetNextPattern(chain->GetFirst());
        EndEntry.SetNextPattern(chain->GetLast());
        Length = chain->GetLength();
    }
}

}}
}   // namespace f4m_14244f6d0

// @f4 0x14244f780
namespace f4m_14244f780 {
void FUN_14244f780(int64_t argument1,int64_t *argument2,uint64_t *argument3)



{

  uint64_t value1;

  int64_t value2;

  int value3;

  

  if (((*(int *)(argument1 + 0xd8) != 0) && (argument3 != (uint64_t *)0x0)) &&

     ((*(uint32_t *)(argument3 + 2) & 0x7fffffff) != 0)) {

    value1 = *argument3;

    *(uint64_t *)(argument1 + 0x20) = 0;

    *(uint16_t *)(argument1 + 0x28) = 0;

    *(uint64_t *)(argument1 + 0x18) = value1;

    *(int64_t **)argument3[1] = (int64_t *)(argument1 + 0x58);

    value2 = *argument2;

    *(uint64_t *)(argument1 + 0x60) = 0;

    *(uint16_t *)(argument1 + 0x68) = 0;

    *(int64_t *)(argument1 + 0x58) = value2;

    *(int64_t *)argument2[1] = argument1 + 0x98;

    *(uint64_t *)(argument1 + 0xa0) = 0;

    *(uint16_t *)(argument1 + 0xa8) = 0;

    value3 = (*(uint32_t *)(argument3 + 2) & 0x7fffffff) + 3 + (*(uint32_t *)(argument2 + 2) & 0x7fffffff);

    *(int *)(argument1 + 0x10) = value3;

    *argument2 = argument1 + 0x18;

    argument2[1] = argument1 + 0x98;

    *(int *)(argument2 + 2) = value3;

    return;

  }

  *(uint64_t *)(argument1 + 0x18) = 0;

  *(int64_t *)(argument1 + 0x58) = *argument2;

  *(int64_t *)(argument1 + 0x98) = argument2[1];

  *(uint32_t *)(argument1 + 0x10) = *(uint32_t *)(argument2 + 2) & 0x7fffffff;

  return;

}
}   // namespace f4m_14244f780

// @f4 0x14244f850
namespace f4m_14244f850 {
// A list node: next link, a cleared pointer and flags.
struct Node_14244f850
{
    Node_14244f850* next;  // 0x00
    void*    unk08; // 0x08
    uint16_t flags; // 0x10
};

// A list header: head, tail and a count whose top bit is a flag.
struct List_14244f850
{
    Node_14244f850* head;  // 0x00
    Node_14244f850* tail;  // 0x08
    uint32_t count; // 0x10
};

struct Object_14244f850
{
    void FUN_14244f850(List_14244f850* list); // wrap the list between this object's two nodes

    uint8_t  unk00[0x10];
    uint32_t count; // 0x10
    uint8_t  unk14[4];
    Node_14244f850  first; // 0x18
    uint8_t  unk30[0x28];
    Node_14244f850  last;  // 0x58
};

void Object_14244f850::FUN_14244f850(List_14244f850* list)
{
    Node_14244f850* b = &last;
    Node_14244f850* a = &first;
    a->next = list->head;
    a->unk08 = NULL;
    a->flags = 0;
    list->tail->next = b;
    b->unk08 = NULL;
    b->flags = 0;
    uint32_t n = (list->count & 0x7fffffff) + 2;
    count = n;
    list->head = a;
    list->tail = b;
    list->count = n;
}
}   // namespace f4m_14244f850

// @f4 0x14244f8a0
namespace f4m_14244f8a0 {
// A singly linked list node with a link to the next node and two cleared state fields.
struct LinkNode
{
    LinkNode* next;
    void* data;
    uint16_t state;
};

// A list with its first and last node; the top bit of the count is a flag kept separately.
struct LinkList
{
    LinkNode* head;
    LinkNode* tail;
    uint32_t count;
};

// An object that brackets a list with a node in front of it and a node behind it.
struct BracketedList
{
    void* vtable;
    void* owner;
    uint32_t count;
    LinkNode front;
    void* firstItem;
    void* lastItem;
    void* current;
    void* userData;
    void* context;
    LinkNode back;

    void FUN_14244f8a0(LinkList* list);
};

// Puts this object's front node before the list's head and its back node after the list's tail.
void BracketedList::FUN_14244f8a0(LinkList* list)
{
    LinkNode* last = &back;
    LinkNode* first = &front;
    first->next = list->head;
    first->data = 0;
    first->state = 0;
    list->tail->next = last;
    last->data = 0;
    last->state = 0;
    uint32_t total = (list->count & 0x7FFFFFFF) + 2;
    count = total;
    list->head = first;
    list->tail = last;
    list->count = total;
}
}   // namespace f4m_14244f8a0

// @f4 0x14244f8f0
namespace f4m_14244f8f0 {
// A list node: next link, a cleared pointer and flags.
struct Node_14244f8f0
{
    Node_14244f8f0* next;  // 0x00
    void*    unk08; // 0x08
    uint16_t flags; // 0x10
};

// A list header: head, tail and a count whose top bit is a flag.
struct List_14244f8f0
{
    Node_14244f8f0* head;  // 0x00
    Node_14244f8f0* tail;  // 0x08
    uint32_t count; // 0x10
};

struct Object_14244f8f0
{
    void FUN_14244f8f0(List_14244f8f0* list); // wrap the list between this object's two nodes

    uint8_t  unk00[0x10];
    uint32_t count; // 0x10
    uint8_t  unk14[4];
    Node_14244f8f0  first; // 0x18
    uint8_t  unk30[0x28];
    Node_14244f8f0  last;  // 0x58
};

void Object_14244f8f0::FUN_14244f8f0(List_14244f8f0* list)
{
    Node_14244f8f0* b = &last;
    Node_14244f8f0* a = &first;
    a->next = list->head;
    a->unk08 = NULL;
    a->flags = 0;
    list->tail->next = b;
    b->unk08 = NULL;
    b->flags = 0;
    uint32_t n = (list->count & 0x7fffffff) + 2;
    count = n;
    list->head = a;
    list->tail = b;
    list->count = n;
}
}   // namespace f4m_14244f8f0

// @f4 0x14244f940
namespace f4m_14244f940 {
struct Node {
    Node* unknown000;
    uint64_t unknown008;
    uint16_t unknown010;
};

struct Container {
    Node* unknown000;
    Node* unknown008;
    uint32_t unknown010;
};

struct Result {
    uint8_t unknown000[0x10];
    uint32_t unknown010;
};

void FUN_14244f940(Result* out, Container* source, Node* dest, Node* value)
{
    dest->unknown000 = source->unknown000;
    dest->unknown008 = 0;
    dest->unknown010 = 0;
    source->unknown008->unknown000 = value;
    value->unknown008 = 0;
    value->unknown010 = 0;
    uint32_t count = source->unknown010;
    count &= 0x7FFFFFFFu;
    count += 2;
    out->unknown010 = count;
    source->unknown000 = dest;
    source->unknown008 = value;
    source->unknown010 = count;
}
}   // namespace f4m_14244f940

// @f4 0x14244f980
namespace f4m_14244f980 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14244f980(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14244f980

// @f4 0x14244f990
namespace f4m_14244f990 {
__int64 FUN_14244f990(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14244f990

// @f4 0x14244f9a0
namespace f4m_14244f9a0 {
struct Object;
struct Arg1;

struct Member18_Object
{
	char data[0x40];
};

struct Member58_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
	Member58_Object k58;
};

struct Arg1
{
	void* p0;
	void* p8;
	unsigned int u10;
};



void FUN_14244f9a0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u10;
	apArg1->p0 = &apThis->k18;
	apArg1->u10 = v0;
	apArg1->p8 = &apThis->k58;
}
}   // namespace f4m_14244f9a0

// @f4 0x14244f9c0
namespace f4m_14244f9c0 {
uint64_t FUN_14244f9c0(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
        *reinterpret_cast<uint64_t*>(arg2) = arg1 + 0x20;
        *reinterpret_cast<uint32_t*>(arg2 + 0x10) = value2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = arg1 + 0x60;
        return arg1 + 0x60;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = value4;
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value2;
    *reinterpret_cast<uint32_t*>(arg2 + 0x10) = value3;
    return value4;
}
}   // namespace f4m_14244f9c0

// @f4 0x14244fa00
namespace f4m_14244fa00 {
namespace Scaleform {
template <class T> class Ptr {
public:
    ~Ptr();

private:
    T* pObject;
};

namespace Render {
class HAL;
class State;
class Bundle;
class TreeCacheNode;
struct SortKeyInterface;
enum StateType : int;
enum MaskEffectState : int;

class SortKey {
    SortKeyInterface* pImpl;
    void* Data;
};

class BundleEntry {
public:
    bool HasNextPattern() const { return pNextPattern != nullptr; }
    BundleEntry* GetNextPattern() const { return pNextPattern; }

private:
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    uint16_t ChainHeight;
    uint16_t IndexHint;
    SortKey Key;
    Ptr<Bundle> pBundle;
    bool Removed;
    TreeCacheNode* pSourceNode;
};

class BundleEntryRange {
public:
    void Init(BundleEntry* first, BundleEntry* last, uint32_t length) {
        pFirst = first;
        pLast = last;
        Length = length;
    }

private:
    BundleEntry* pFirst;
    BundleEntry* pLast;
    uint32_t Length;
};

class CacheEffect {
public:
    virtual ~CacheEffect();
    virtual StateType GetType() const = 0;
    virtual TreeCacheNode* GetSourceNode() const = 0;
    virtual bool Update(HAL*, const State*) = 0;
    virtual void ChainNext(BundleEntryRange*, BundleEntryRange*) = 0;
    virtual void GetRange(BundleEntryRange*) = 0;

protected:
    CacheEffect* pNext;
    uint32_t Length;
};

namespace MatrixPoolImpl {
struct EntryHandle;
}

class HMatrix {
    MatrixPoolImpl::EntryHandle* pHandle;
};

class MaskEffect : public CacheEffect {
public:
    BundleEntry StartEntry, EndEntry, PopEntry;
    MaskEffectState MES;
    HMatrix BoundsMatrix;

    virtual StateType GetType() const;
    virtual TreeCacheNode* GetSourceNode() const;
    virtual bool Update(HAL*, const State*);
    virtual void ChainNext(BundleEntryRange*, BundleEntryRange*);
    virtual void GetRange(BundleEntryRange* result);
};

// src: PC_PDB_2019 0x14244fa00
void MaskEffect::GetRange(BundleEntryRange* result) {
    if (StartEntry.HasNextPattern())
        result->Init(&StartEntry, &PopEntry, Length);
    else
        result->Init(EndEntry.GetNextPattern(), PopEntry.GetNextPattern(), Length);
}
}
}
}   // namespace f4m_14244fa00

// @f4 0x14244fa40
namespace f4m_14244fa40 {
struct FUN_14244fa40_Param {
    uint32_t unknown_0;
    uint32_t unknown_4;
    uint32_t unknown_8;
    uint32_t unknown_c;
    uint32_t unknown_10; 
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;  
};

struct FUN_14244fa40_Out {
    uint64_t unknown_0;   
    uint64_t unknown_8;   
    uint32_t unknown_18;  
};

extern "C" {
    void FUN_14244fa40(FUN_14244fa40_Param* a1, FUN_14244fa40_Out* a2);
}

void FUN_14244fa40(FUN_14244fa40_Param* a1, FUN_14244fa40_Out* a2) {
    uint32_t val = a1->unknown_10;
    
    a2->unknown_0 = (uint64_t)((uint8_t*)a1 + 0x18);
    a2->unknown_8 = (uint64_t)((uint8_t*)a1 + 0x58);
    a2->unknown_18 = val;
}
}   // namespace f4m_14244fa40

// @f4 0x14244fa60
namespace f4m_14244fa60 {
struct FUN_14244fa40_Param {
    uint32_t unknown_0;
    uint32_t unknown_4;
    uint32_t unknown_8;
    uint32_t unknown_c;
    uint32_t unknown_10; 
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;  
};

struct FUN_14244fa40_Out {
    uint64_t unknown_0;   
    uint64_t unknown_8;   
    uint32_t unknown_18;  
};

extern "C" {
    void FUN_14244fa60(FUN_14244fa40_Param* a1, FUN_14244fa40_Out* a2);
}

void FUN_14244fa60(FUN_14244fa40_Param* a1, FUN_14244fa40_Out* a2) {
    uint32_t val = a1->unknown_10;
    
    a2->unknown_0 = (uint64_t)((uint8_t*)a1 + 0x18);
    a2->unknown_8 = (uint64_t)((uint8_t*)a1 + 0x58);
    a2->unknown_18 = val;
}
}   // namespace f4m_14244fa60

// @f4 0x14244fa80
namespace f4m_14244fa80 {
struct FUN_14244fa40_Param {
    uint32_t unknown_0;
    uint32_t unknown_4;
    uint32_t unknown_8;
    uint32_t unknown_c;
    uint32_t unknown_10; 
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;  
};

struct FUN_14244fa40_Out {
    uint64_t unknown_0;   
    uint64_t unknown_8;   
    uint32_t unknown_18;  
};

extern "C" {
    void FUN_14244fa80(FUN_14244fa40_Param* a1, FUN_14244fa40_Out* a2);
}

void FUN_14244fa80(FUN_14244fa40_Param* a1, FUN_14244fa40_Out* a2) {
    uint32_t val = a1->unknown_10;
    
    a2->unknown_0 = (uint64_t)((uint8_t*)a1 + 0x18);
    a2->unknown_8 = (uint64_t)((uint8_t*)a1 + 0x58);
    a2->unknown_18 = val;
}
}   // namespace f4m_14244fa80

// @f4 0x14244faa0
namespace f4m_14244faa0 {
struct UnkObject {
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
    void* unk50;
};

void* FUN_14244faa0(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_14244faa0

// @f4 0x14244fab0
namespace f4m_14244fab0 {
struct UnkObject {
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
    void* unk58;
};

void* FUN_14244fab0(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_14244fab0

// @f4 0x14244fac0
namespace f4m_14244fac0 {
struct UnkObject {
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
    void* unk50;
};

void* FUN_14244fac0(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_14244fac0

// @f4 0x14244fad0
namespace f4m_14244fad0 {
struct UnkObject {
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
    void* unk50;
};

void* FUN_14244fad0(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_14244fad0

// @f4 0x14244fae0
namespace f4m_14244fae0 {
struct UnkObject {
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
    void* unk50;
};

void* FUN_14244fae0(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_14244fae0

// @f4 0x14244faf0
namespace f4m_14244faf0 {
struct UnkObject {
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
    void* unk50;
};

void* FUN_14244faf0(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_14244faf0

// @f4 0x14244fb00
namespace f4m_14244fb00 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_14244fb00()
{
    return 0x1;
}
}   // namespace f4m_14244fb00

// @f4 0x14244fb10
namespace f4m_14244fb10 {
// Returns the fixed value 0x3; what the value means is not known yet.
int FUN_14244fb10()
{
    return 0x3;
}
}   // namespace f4m_14244fb10

// @f4 0x14244fb20
namespace f4m_14244fb20 {
// Returns the fixed value 0x4; what the value means is not known yet.
int FUN_14244fb20()
{
    return 0x4;
}
}   // namespace f4m_14244fb20

// @f4 0x14244fb30
namespace f4m_14244fb30 {
// Returns the fixed value 0x6; what the value means is not known yet.
int FUN_14244fb30()
{
    return 0x6;
}
}   // namespace f4m_14244fb30

// @f4 0x14244fb40
namespace f4m_14244fb40 {
// Returns the fixed value 0x7; what the value means is not known yet.
int FUN_14244fb40()
{
    return 0x7;
}
}   // namespace f4m_14244fb40

// @f4 0x14244fb50
namespace f4m_14244fb50 {
// Returns the fixed value 0x5; what the value means is not known yet.
int FUN_14244fb50()
{
    return 0x5;
}
}   // namespace f4m_14244fb50

// @f4 0x14244fb60
namespace f4m_14244fb60 {
// addr: 0x14214d4b0
// src: reasoned

struct DataA_14214d4b0
{
    uint8_t pad[0xf];
    uint8_t flags;
};

struct DataB_14214d4b0
{
    uint8_t pad[0xf];
    volatile uint8_t flags;
};

struct Holder_14214d4b0
{
    DataA_14214d4b0* data;
};

extern uint8_t DAT_143872fd3[];

void* FUN_14244fb60(Holder_14214d4b0** holder)
{
    DataA_14214d4b0* data = (*holder)->data;
    if ((data->flags & 8) == 0)
        return nullptr;
    DataB_14214d4b0* other = (DataB_14214d4b0*)data;
    uint32_t entry = DAT_143872fd3[(other->flags & 0xf) * 5];
    return (uint8_t*)data + ((int64_t)(int32_t)(entry << 4) + 0x10);
}
}   // namespace f4m_14244fb60

// @f4 0x14244fba0
namespace f4m_14244fba0 {
// src: reasoned
struct Triple_14244fba0
{
    void FUN_14244fba0(void* a, void* b, uint32_t c);

    void*    first;  // 0x00
    void*    second; // 0x08
    uint32_t third;  // 0x10
};

// Sets all three fields.
void Triple_14244fba0::FUN_14244fba0(void* a, void* b, uint32_t c)
{
    first = a;
    second = b;
    third = c;
}
}   // namespace f4m_14244fba0

// @f4 0x14244fbb0
namespace f4m_14244fbb0 {
struct Object_14244fbb0
{
    bool FUN_14244fbb0() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_14244fbb0::FUN_14244fbb0() const
{
    return value == NULL;
}
}   // namespace f4m_14244fbb0

// @f4 0x14244fbc0
namespace f4m_14244fbc0 {
struct Object_14244fbc0
{
    uint64_t value; // 0x00
};

// Sets the 64-bit field at offset 0x0.
void FUN_14244fbc0(Object_14244fbc0* object, uint64_t value)
{
    object->value = value;
}
}   // namespace f4m_14244fbc0

// @f4 0x14244fbd0
namespace f4m_14244fbd0 {
void FUN_14233fe50(void* a, void* b, uint64_t bytes);

// Reasoned: FUN_14233fe50 for a count of 32-bit items.
void FUN_14244fbd0(void* a, void* b, uint64_t count)
{
    FUN_14233fe50(a, b, count * 4);
}
}   // namespace f4m_14244fbd0
