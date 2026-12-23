// src/f4staging/f4blk_140280000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x14028d0a0
namespace f4m_14028d0a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_14028cd30(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14028d0a0(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 24, 0, 0);
    if (result != 0) {
        FUN_14028cd30(result, object);
    }
}
}   // namespace f4m_14028d0a0

// @f4 0x14028d100
namespace f4m_14028d100 {
// Makes a copy of this region data: creates a new object of the same kind, copies the source into it with option
// 2, and returns it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual TESRegionData* unknown020();
    virtual TESRegionData* unknown028(TESRegionData* source);
    virtual void unknown030(TESRegionData* source, uint32_t option);
};

// src: RTTI (TESRegionDataLandscape)
class TESRegionDataLandscape : public TESRegionData
{
public:
    TESRegionData* FUN_14028d100(TESRegionData* source);
};

TESRegionData* TESRegionDataLandscape::FUN_14028d100(TESRegionData* source)
{
    TESRegionData* copy = unknown020();
    copy->unknown030(source, 2);
    return copy;
}
}   // namespace f4m_14028d100

// @f4 0x14028d300
namespace f4m_14028d300 {
// Whether the landscape region data is loaded: it has a texture at +0x10 whose name FUN_141b42170 reports as set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BSFixedString); its pointer to the pooled string
class BSFixedString
{
public:
    uint32_t FUN_141b42170() const;

    void* data;
};

// src: RTTI (TESTexture), textureName after CommonLibF4 FormComponents.h
class TESTexture
{
public:
    virtual ~TESTexture();

    BSFixedString textureName;   // 08
};

// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
};

// src: RTTI (TESRegionDataLandscape; TESRegionData first); its field is named by its offset
class TESRegionDataLandscape : public TESRegionData
{
public:
    bool FUN_14028d300() const;   // TESRegionData slot 07 of the symbol map's TESRegionDataLandscape vtable

    unsigned char unknown008[0x8];
    TESTexture* unknown010;   // 010
};

bool TESRegionDataLandscape::FUN_14028d300() const
{
    if (unknown010 && unknown010->textureName.FUN_141b42170())
        return true;
    return false;
}
}   // namespace f4m_14028d300

// @f4 0x14028d340
namespace f4m_14028d340 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14028d340(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14028d340

// @f4 0x14028d3d0
namespace f4m_14028d3d0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14028d3d0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14028d3d0

// @f4 0x14028d3f0
namespace f4m_14028d3f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14028d3f0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14028d3f0

// @f4 0x14028d460
namespace f4m_14028d460 {
// src: the import's mangled name
class MemoryManager
{
public:
    void Deallocate(void* block, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern void* DAT_142c6a148[]; // ??_7TESRegionDataLandscape@@6B@

// An object deleted through its first virtual (the deleting destructor).
class FUN_14028d460_Owned
{
public:
    virtual void DeleteThis(uint32_t flags);
};

// src: RTTI
class TESRegionDataLandscape
{
public:
    TESRegionDataLandscape* FUN_14028d460(uint32_t flags);
    void FUN_14028c4d0(); // TESRegionData destructor

    void**               vtable; // 0x00
    uint64_t             unk08;
    FUN_14028d460_Owned* data;   // 0x10
};

// The scalar deleting destructor.
TESRegionDataLandscape* TESRegionDataLandscape::FUN_14028d460(uint32_t flags)
{
    vtable = DAT_142c6a148;
    if (data)
        data->DeleteThis(1);
    FUN_14028c4d0();
    if (flags & 1)
        MemoryManager::GetSingleton().Deallocate(this, false);
    return this;
}
}   // namespace f4m_14028d460

// @f4 0x14028d4e0
namespace f4m_14028d4e0 {
// Initializes an object by storing a byte then zeroing two pointers. // src: reasoned name

struct Holder {
    void* first;
    void* second;
    char marker;
};

Holder* InitHolder(Holder* self, char marker)
{
    self->marker = marker;
    self->first = 0;
    self->second = 0;
    return self;
}
}   // namespace f4m_14028d4e0

// @f4 0x14028d500
namespace f4m_14028d500 {
void FUN_14028d8c0(void*);
void FUN_14028dba0(void*);

void FUN_14028d500(void* apArg1)
{
    FUN_14028d8c0(apArg1);
    FUN_14028dba0(apArg1);
}
}   // namespace f4m_14028d500

// @f4 0x14028d530
namespace f4m_14028d530 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* manager, int* initState);

struct Item
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual uint32_t GetKey();
};

struct Node
{
    Item* item;
    Node* next;

    Node(Item* i) : item(i), next(0) {}
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
};

struct Holder
{
    Item* current;
    Node* history;
};

void* FUN_14028da80(Holder* self, uint32_t key);

bool FUN_14028d530(Holder* self, Item* item)
{
    if (item)
    {
        uint32_t key = item->GetKey();
        if (!FUN_14028da80(self, key))
        {
            if (self->current)
            {
                Node* node = new Node(self->current);
                node->next = self->history;
                self->history = node;
            }
            self->current = item;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14028d530

// @f4 0x14028d5f0
namespace f4m_14028d5f0 {
struct Object_14028d5f0
{
    virtual void unk00(uint32_t flags) = 0;    
    virtual void unk08() = 0;                  
    virtual void unk10() = 0;                  
    virtual uint32_t unk18() = 0;              
};

struct Node_14028d5f0
{
    Object_14028d5f0* object;                  
    Node_14028d5f0* next;                      
};

struct List_14028d5f0 : Node_14028d5f0
{
    uint8_t flag;                              
};

extern "C" {

Object_14028d5f0* FUN_14028da80(List_14028d5f0* list, uint32_t id);
void FUN_14028ded0(Node_14028d5f0* node, uint32_t a, uint32_t b);
}
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f2e0(void*,void*,bool);
void FUN_141b0f450(void*,int*);

bool FUN_14028d5f0(List_14028d5f0* list, Object_14028d5f0* object)
{
    if (object == 0)
        return false;

    Object_14028d5f0* target = object;
    Node_14028d5f0* it = list;
    if (list != 0)
    {
        do
        {
            if (it->object == object)
                goto found;
            it = it->next;
        } while (it != 0);
    }
    target = FUN_14028da80(list, object->unk18());
found:
    if (target == 0)
        return false;

    Node_14028d5f0* firstNode = list->next;
    if (firstNode != 0 || list->object != 0)
    {
        Node_14028d5f0* current = list;
        Node_14028d5f0* prev = list;
        while (current != 0)
        {
            if (current->object == target)
            {
                if (current == list)
                {
                    if (firstNode != 0)
                    {
                        list->next = firstNode->next;
                        list->object = firstNode->object;
                        firstNode->next = 0;
                        FUN_14028ded0(firstNode, 0, 0);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), &DAT_1438cce00);
                        FUN_141b0f2e0((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), firstNode, 0);
                    }
                    else
                    {
                        list->object = 0;
                    }
                }
                else
                {
                    prev->next = current->next;
                    current->next = 0;
                    FUN_14028ded0(current, 0, 0);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), &DAT_1438cce00);
                    FUN_141b0f2e0((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), current, 0);
                }
                break;
            }
            prev = current;
            current = current->next;
        }
    }

    if (list->flag != 0)
        target->unk00(1);
    return true;
}
}   // namespace f4m_14028d5f0

// @f4 0x14028d760
namespace f4m_14028d760 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence);
public:
    static __forceinline MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* ptr, bool aligned);
};

enum REGION_DATA_ID { RDI_NONE };

class TESRegionData {
public:
    virtual ~TESRegionData();
    virtual void unk08();
    virtual void unk10();
    virtual REGION_DATA_ID GetType() const;
};

void FUN_14028ded0(BSSimpleList<TESRegionData*>* apList, void (*apFunc)(TESRegionData*, void*), void* apArg);

class TESRegionDataList : public BSSimpleList<TESRegionData*> {
public:
    bool bOwnsDataMemory;
    bool RemoveRDL(REGION_DATA_ID aRemove);
    __forceinline TESRegionData* GetRDL(REGION_DATA_ID aId) {
        TESRegionData* pRet = 0;
        for (BSSimpleList<TESRegionData*>* pNode = this; pNode; pNode = pNode->m_pkNext) {
            TESRegionData* pItem = pNode->m_item;
            if (pItem && pItem->GetType() == aId) {
                pRet = pItem;
                break;
            }
        }
        return pRet;
    }};

// src: PC_PDB_2019 0x14028d760
bool TESRegionDataList::RemoveRDL(REGION_DATA_ID aRemove)
{
    TESRegionData* pData = GetRDL(aRemove);
    if (!pData)
        return false;
    BSSimpleList<TESRegionData*>* pNext = m_pkNext;
    if (pNext || m_item) {
        BSSimpleList<TESRegionData*>* pCur = this;
        BSSimpleList<TESRegionData*>* pPrev = this;
        while (pCur) {
            if (pCur->m_item == pData)
                break;
            pPrev = pCur;
            pCur = pCur->m_pkNext;
        }
        if (pCur) {
            if (pCur == this) {
                if (pNext) {
                    m_pkNext = pNext->m_pkNext;
                    m_item = pNext->m_item;
                    pNext->m_pkNext = 0;
                    FUN_14028ded0(pNext, 0, 0);
                    MemoryManager::GetSingleton()->Deallocate(pNext, false);
                } else {
                    m_item = 0;
                }
            } else {
                pPrev->m_pkNext = pCur->m_pkNext;
                pCur->m_pkNext = 0;
                FUN_14028ded0(pCur, 0, 0);
                MemoryManager::GetSingleton()->Deallocate(pCur, false);
            }
        }
    }
    if (bOwnsDataMemory)
        delete pData;
    return true;
}
}   // namespace f4m_14028d760

// @f4 0x14028d8c0
namespace f4m_14028d8c0 {
extern "C" int FUN_14028dd80(void* self);
extern "C" void FUN_14028ded0(void* self, void* a, void* b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_14028d8c0 {
    void* unk00;
    void* unk08;
    uint8_t unk10;
};

extern "C" void FUN_14028d8c0(Cls_14028d8c0* self)
{
    if (FUN_14028dd80(self) == 0) {
        return;
    }
    for (;;) {
        void* rdi = self->unk08;
        void* rsi = self->unk00;
        if (rdi != nullptr) {
            void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8);
            self->unk08 = rax;
            void* rax2 = *reinterpret_cast<void**>(rdi);
            self->unk00 = rax2;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8) = nullptr;
            FUN_14028ded0(rdi, nullptr, nullptr);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
        } else {
            self->unk00 = nullptr;
        }
        if (self->unk10 != 0 && rsi != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(rsi);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rsi, 1);
        }
        if (FUN_14028dd80(self) == 0) {
            break;
        }
    }
}
}   // namespace f4m_14028d8c0

// @f4 0x14028d9a0
namespace f4m_14028d9a0 {
struct TESRegionDataList;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct TESRegionDataList
{
    Object4* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object5* vf4();
};

struct Object5
{
    virtual unsigned char vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
unsigned char FUN_14028d530(void*, void*);
Object2* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14028d9a0(TESRegionDataList* apThis, void* apCopyIntoList)
{
    Object3* value6;
    void* result;
    Object2* result2;
    int value3;
    TESRegionDataList* cur;
    Object5* result3;
    unsigned char result4;
    unsigned char result5;
    unsigned char result6;
    value6 = (Object3*)apCopyIntoList;
    if (apCopyIntoList == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            result = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        result2 = (Object2*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x18, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            value3 = apThis->m10;
            result2->m0 = 0;
            result2->m8 = 0;
            result2->m10 = value3;
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        value6 = (Object3*)value5;
    }
    cur = (TESRegionDataList*)apThis;
    while (cur != 0)
    {
        unsigned char value12;
        if (value6->m10 != 0)
        {
            result3 = (Object5*)cur->m0->vf4();
            result4 = FUN_14028d530(value6, result3);
            if (!(result4 == 0 && result3 != 0))
            {
                goto L_b3;
            }
            result5 = result3->vf0(1);
            value12 = result5;
        }
        else
        {
            result6 = FUN_14028d530(value6, cur->m0);
            value12 = result6;
        }
        L_b3: ;
        cur = (TESRegionDataList*)cur->m8;
    }
    return value6;
}
}   // namespace f4m_14028d9a0

// @f4 0x14028da80
namespace f4m_14028da80 {
struct Node
{
    virtual void unknown000();
    virtual void unknown008();
    virtual uint32_t unknown010();
    virtual uint32_t unknown018();
    Node* next;
};

struct Entry
{
    Node* node;
    Entry* next;
};

Node* FUN_14028da80(Entry* object, uint32_t count)
{
    Entry* current = object;
    while (current != nullptr)
    {
        Node* node = current->node;
        if (node != nullptr)
        {
            if (node->unknown018() == count)
                return node;
        }
        current = current->next;
    }
    return nullptr;
}
}   // namespace f4m_14028da80

// @f4 0x14028daf0
namespace f4m_14028daf0 {
class Node_14028daf0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual bool unk38();
};

struct Container_14028daf0
{
    Node_14028daf0* node;
};

bool FUN_14028daf0(Container_14028daf0* container)
{
    if (container == 0)
        return true;

    bool again = true;
    do
    {
        if (container->node == 0)
            return true;
        again = container->node->unk38();
    } while (again);

    return false;
}
}   // namespace f4m_14028daf0

// @f4 0x14028db30
namespace f4m_14028db30 {
struct Context;

// A member of the list; its third virtual function detaches it, which makes the next member the first.
class Member {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Detach(Context* context);
};

// A list that only remembers its first member.
struct MemberList {
    Member* first;
};

// Detaches members until the list is empty.
void FUN_14028db30(MemberList* list, Context* context)
{
    if (list) {
        Member* member = list->first;
        if (member) {
            member->Detach(context);
            FUN_14028db30(list, context);
        }
    }
}
}   // namespace f4m_14028db30

// @f4 0x14028dba0
namespace f4m_14028dba0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_14028dba0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_14028dba0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_14028dba0

// @f4 0x14028dc40
namespace f4m_14028dc40 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_14028ded0(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14028dc40 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls14028dc40* FUN_14028dc40(int flags);
};

Cls14028dc40* Cls14028dc40::FUN_14028dc40(int flags)
{
    FUN_14028ded0(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14028dc40

// @f4 0x14028dca0
namespace f4m_14028dca0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_14028dca0(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_14028dca0

// @f4 0x14028dd80
namespace f4m_14028dd80 {
struct Node {
    uint64_t key;
    Node* next;
};

uint32_t FUN_14028dd80(Node* node)
{
    uint32_t count = 0;
    while (node) {
        if (node->key)
            ++count;
        node = node->next;
    }
    return count;
}
}   // namespace f4m_14028dd80

// @f4 0x14028dda0
namespace f4m_14028dda0 {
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

void FUN_14028ded0(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_14028dda0(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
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
                FUN_14028ded0(second, 0);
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
            FUN_14028ded0(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_14028dda0

// @f4 0x14028ded0
namespace f4m_14028ded0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_14028ded0(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    FUN_14028ded0(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_14028ded0

// @f4 0x14028dfa0
namespace f4m_14028dfa0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void FUN_14028ded0(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_14028dfa0(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            FUN_14028ded0(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_14028dfa0
