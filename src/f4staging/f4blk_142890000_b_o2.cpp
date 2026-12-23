// src/f4staging/f4blk_142890000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x14289b000
namespace f4m_14289b000 {
void* FUN_141b7cd40(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* FUN_14289b000(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = FUN_141b7cd40(apThis, 0x104, apName, "textures\\");
	return apThis;
}
}   // namespace f4m_14289b000

// @f4 0x14289b060
namespace f4m_14289b060 {
void FUN_14289b970(void* object, void* destination);

int FUN_14289b060(void** source, void* value)
{
    FUN_14289b970(*source, &value);
    return 1;
}
}   // namespace f4m_14289b060

// @f4 0x14289b0a0
namespace f4m_14289b0a0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14289b0a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14289b0a0

// @f4 0x14289b120
namespace f4m_14289b120 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14289b120(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14289b120

// @f4 0x14289b1b0
namespace f4m_14289b1b0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14289b1b0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14289b1b0

// @f4 0x14289b1d0
namespace f4m_14289b1d0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_14289b1d0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14289b1d0

// @f4 0x14289b220
namespace f4m_14289b220 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_14289b220(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14289b220

// @f4 0x14289b240
namespace f4m_14289b240 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void FUN_140109b50(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_14289b240(void* item)
{
    FUN_140109b50(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_14289b240

// @f4 0x14289b270
namespace f4m_14289b270 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A bounding sphere.  src: RTTI (NiBound); layout src: reasoned
struct NiBound {
    float center[3];
    float radius;
};

// The collision object of a scene-graph object.  src: RTTI
class NiCollisionObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_6de13da0cc2c4a0949c61a1af02a6b9c_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_14289b270(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// The allocator of a linked list.  src: modding community (Buffout 4 PDB, name)
struct BSTListHeapAllocator;

// A linked list.  src: modding community (Buffout 4 PDB, name)
template <class T, class Allocator>
class BSTList;

template <>
class BSTList<NiAVObject*, BSTListHeapAllocator> {
public:
    // BSTList<NiAVObject*,BSTListHeapAllocator>::AddFront  // src: modding community (Buffout 4 PDB)
    void FUN_14289b970(NiAVObject*& object);
};

// _lambda_6de13da0cc2c4a0949c61a1af02a6b9c_: puts each child in a list (its type has no name in C++).
struct ListChildren6de13da0 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        list->FUN_14289b970(child);
        return BSContainer::kContinue;
    }

    BSTList<NiAVObject*, BSTListHeapAllocator>* list;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::FUN_14289b270<ListChildren6de13da0>(ListChildren6de13da0& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace f4m_14289b270

// @f4 0x14289b3d0
namespace f4m_14289b3d0 {
void* FUN_141b7cd40(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* FUN_14289b3d0(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = FUN_141b7cd40(apThis, 0x104, apName, "materials\\");
	return apThis;
}
}   // namespace f4m_14289b3d0

// @f4 0x14289b400
namespace f4m_14289b400 {
extern "C" void FUN_141b41d70(void* self, void* other);

struct Cls_14289b400 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
};

extern "C" Cls_14289b400* FUN_14289b400(Cls_14289b400* self, Cls_14289b400* other)
{
    FUN_141b41d70(self, other);
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    return self;
}
}   // namespace f4m_14289b400

// @f4 0x14289b440
namespace f4m_14289b440 {
struct Object_14289b440 {
    char head[8];
    char name[0x10];  // 08
    void* extra;      // 18
};
void FUN_141b41d70(Object_14289b440* object);
const char* FUN_141b41fe0(void* name);
void FUN_141b6f0e0(void* name, const char* text);

// Constructs the object from the source name: its head, the name text at +8, and a null +0x18.
Object_14289b440* FUN_14289b440(Object_14289b440* object, void* source)
{
    FUN_141b41d70(object);
    FUN_141b6f0e0(object->name, FUN_141b41fe0(source));
    object->extra = 0;
    return object;
}
}   // namespace f4m_14289b440

// @f4 0x14289b480
namespace f4m_14289b480 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14289bb80(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_14289b480(void* apArg1)
{
    FUN_14289bb80(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_14289b480

// @f4 0x14289b4e0
namespace f4m_14289b4e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14289bc00(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_14289b4e0(void* apArg1)
{
    FUN_14289bc00(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_14289b4e0

// @f4 0x14289b540
namespace f4m_14289b540 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14289bc90(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_14289b540(void* apArg1)
{
    FUN_14289bc90(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_14289b540

// @f4 0x14289b6c0
namespace f4m_14289b6c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14289b6c0(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14289b6c0

// @f4 0x14289b750
namespace f4m_14289b750 {
namespace BSResource {
struct ID {
    unsigned int file;
    unsigned int extension;
    unsigned int directory;
};
}

class BSShaderData;

// src: PC_PDB_2019 0x14289b750
class BSResourceReloadManager {
public:
    struct MaterialReloadData {
        BSFixedString MaterialPath;
        BSResource::ID MaterialResID;
        BSShaderData* pShaderData;
    };
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager* GetSingleton() // src: Reasoned name for accessing the shared memory manager.
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence); // src: PC_PDB_2019 0x141b0f450
};

// src: Reasoned names for the list links and stored value.
template <class T>
class BSTListNode {
public:
    BSTListNode* pNext;
    BSTListNode* pPrevious;
    T value;
};

// src: PC_PDB_2019 0x14289b750
template <class T>
class BSTListHeapAllocator {
protected:
    static BSTListNode<T>* AllocateNode() // src: Reasoned name for allocating node storage.
    {
        return static_cast<BSTListNode<T>*>(
            MemoryManager::GetSingleton()->Allocate(sizeof(BSTListNode<T>), 0, false));
    }
};

template <class T, template <class> class Allocator>
class BSTList : private Allocator<T> {
public:
    bool AddBack(const T& aValue);

private:
    BSTListNode<T>* CreateNode(const T& aValue); // src: PC_PDB_2019 0x14289bf10

    bool CreateList() // src: Reasoned name for allocating and linking the sentinel.
    {
        pList = this->AllocateNode();
        if (pList) {
            pList->pNext = pList;
            pList->pPrevious = pList;
        }
        return pList != nullptr;
    }

    BSTListNode<T>* pList;
};

// src: PC_PDB_2019 0x14289b750
template <class T, template <class> class Allocator>
bool BSTList<T, Allocator>::AddBack(const T& aValue)
{
    bool added = false;
    if (pList || CreateList()) {
        BSTListNode<T>* node = CreateNode(aValue);
        if (node) {
            node->pNext = pList;
            node->pPrevious = pList->pPrevious;
            pList->pPrevious->pNext = node;
            pList->pPrevious = node;
            added = true;
        }
    }
    return added;
}

template bool BSTList<BSResourceReloadManager::MaterialReloadData, BSTListHeapAllocator>::AddBack(
    const BSResourceReloadManager::MaterialReloadData& aValue);
}   // namespace f4m_14289b750

// @f4 0x14289b970
namespace f4m_14289b970 {
// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager& Instance();
    void* Allocate(size_t size, unsigned int alignment, bool alignmentRequired);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x1400048a0
inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: PC_PDB_2019 0x14289b970
class NiAVObject;
class BSTListHeapAllocator {
protected:
    static void* Allocate(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

// src: reasoned names for the two links and stored value
template <class T>
class BSTListNode {
public:
    BSTListNode* next;
    BSTListNode* previous;
    T value;
};

// src: PC_PDB_2019 0x14289b970
template <class T, class Allocator>
class BSTList : private Allocator {
public:
    bool AddFront(const T& aValue);

private:
    bool CreateList()
    {
        sentinel = static_cast<BSTListNode<T>*>(Allocator::Allocate(sizeof(BSTListNode<T>)));
        if (sentinel) {
            sentinel->next = sentinel;
            sentinel->previous = sentinel;
        }
        return sentinel != nullptr;
    }

    BSTListNode<T>* sentinel;  // src: reasoned name for the circular list anchor
};

// src: PC_PDB_2019 0x14289b970
template <>
bool BSTList<NiAVObject*, BSTListHeapAllocator>::AddFront(NiAVObject* const& aValue)
{
    bool inserted = false;
    if (sentinel || CreateList()) {
        BSTListNode<NiAVObject*>* node =
            static_cast<BSTListNode<NiAVObject*>*>(Allocate(sizeof(BSTListNode<NiAVObject*>)));
        if (node) {
            new (&node->value) NiAVObject*(aValue);
            node->previous = sentinel;
            node->next = sentinel->next;
            sentinel->next->previous = node;
            sentinel->next = node;
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14289b970

// @f4 0x14289ba60
namespace f4m_14289ba60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14289ba60()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_14289ba60

// @f4 0x14289baa0
namespace f4m_14289baa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14289baa0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 48, 0, false);
}
}   // namespace f4m_14289baa0

// @f4 0x14289bae0
namespace f4m_14289bae0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14289bae0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_14289bae0

// @f4 0x14289bb80
namespace f4m_14289bb80 {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_14289bb80(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace f4m_14289bb80

// @f4 0x14289bc00
namespace f4m_14289bc00 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14289bc00 {
    Node_14289bc00* next;
    Node_14289bc00* prev;
    uint8_t unk10[0x10];
};

struct List_14289bc00 {
    Node_14289bc00* head;
};

extern "C" void FUN_14289bc00(List_14289bc00* self)
{
    Node_14289bc00* node = self->head;
    if (node != nullptr) {
        Node_14289bc00* cur = node->next;
        if (cur != node) {
            do {
                Node_14289bc00* next = cur->next;
                FUN_141b41e60(&cur->unk10);
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, cur, false);
                cur = next;
            } while (cur != self->head);
        }
        Node_14289bc00* head = self->head;
        head->prev = head;
        self->head->next = self->head;
    }
}
}   // namespace f4m_14289bc00

// @f4 0x14289bc90
namespace f4m_14289bc90 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14289bc00 {
    Node_14289bc00* next;
    Node_14289bc00* prev;
    uint8_t unk10[0x10];
};

struct List_14289bc00 {
    Node_14289bc00* head;
};

extern "C" void FUN_14289bc90(List_14289bc00* self)
{
    Node_14289bc00* node = self->head;
    if (node != nullptr) {
        Node_14289bc00* cur = node->next;
        if (cur != node) {
            do {
                Node_14289bc00* next = cur->next;
                FUN_141b41e60(&cur->unk10);
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, cur, false);
                cur = next;
            } while (cur != self->head);
        }
        Node_14289bc00* head = self->head;
        head->prev = head;
        self->head->next = self->head;
    }
}
}   // namespace f4m_14289bc90

// @f4 0x14289bd30
namespace f4m_14289bd30 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_14289bd30 {
    void* data;
};

struct Sub_14289bd30 {
    BSFixedString_14289bd30 str;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
};

struct Obj_14289bd30 {
    uint64_t unk00;
    uint64_t unk08;
    Sub_14289bd30 sub;
};

extern "C" void FUN_14289bd30(Obj_14289bd30* self, Sub_14289bd30* src)
{
    Sub_14289bd30* dst = &self->sub;
    if (dst != nullptr) {
        FUN_141b41d70(&dst->str, &src->str);
        dst->unk08 = src->unk08;
        dst->unk0c = src->unk0c;
        dst->unk10 = src->unk10;
        dst->unk18 = src->unk18;
    }
}
}   // namespace f4m_14289bd30

// @f4 0x14289bd90
namespace f4m_14289bd90 {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* initState);

bool FUN_14289bd90(ListNode** result)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ListNode* node = (ListNode*)DAT_1438cc980.Allocate(0x18, 0, false);
    *result = node;
    if (node != NULL)
    {
        node->next = node;
        (*result)->prev = *result;
    }
    return *result != NULL;
}
}   // namespace f4m_14289bd90

// @f4 0x14289bdf0
namespace f4m_14289bdf0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct ListNode {
    ListNode* next;
    ListNode* prev;
    uint8_t unk10[0x20];
};

// Allocates an empty circular list head; true on success.
bool FUN_14289bdf0(ListNode** head) {
    *head = static_cast<ListNode*>(GetMemoryManager().Allocate(0x30, 0, false));
    if (*head) {
        (*head)->next = *head;
        (*head)->prev = *head;
    }
    return *head != 0;
}
}   // namespace f4m_14289bdf0

// @f4 0x14289be50
namespace f4m_14289be50 {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* initState);

bool FUN_14289be50(ListNode** result)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ListNode* node = (ListNode*)DAT_1438cc980.Allocate(0x18, 0, false);
    *result = node;
    if (node != NULL)
    {
        node->next = node;
        (*result)->prev = *result;
    }
    return *result != NULL;
}
}   // namespace f4m_14289be50

// @f4 0x14289beb0
namespace f4m_14289beb0 {
// FUN_14289beb0: makes a new 24-byte node on the heap and builds a copy of the given value in it; returns the node (or
// null). The list's own fields are not used. The list, its node and the value are private stand-ins in own words;
// MemoryManager::Allocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct NodeValue
{
    void* data;
};

struct ListNode
{
    ListNode* links[2];
    NodeValue value;
};

struct NodeList
{
    ListNode* FUN_14289beb0(const NodeValue& value);
};

ListNode* NodeList::FUN_14289beb0(const NodeValue& value)
{
    ListNode* node = static_cast<ListNode*>(GetMemoryManager().Allocate(sizeof(ListNode), 0, false));
    if (node)
        new (&node->value) NodeValue(value);
    return node;
}
}   // namespace f4m_14289beb0

// @f4 0x14289bf10
namespace f4m_14289bf10 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    void* data;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);

struct Triple {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Item {
    BSFixedString name;
    Triple triple;
    uint32_t pad14;
    uint64_t value18;

    Item(const Item& other) throw()
        : name(other.name), triple(other.triple), value18(other.value18)
    {
    }
};

struct Node {
    void* next;
    void* prev;
    Item item;
};

Node* FUN_14289bf10(void* unused, const Item* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* node = (Node*)DAT_1438cc980.Allocate(sizeof(Node), 0, false);
    if (node) {
        Item* slot = &node->item;
        if (slot)
            new (slot) Item(*source);
    }
    return node;
}
}   // namespace f4m_14289bf10

// @f4 0x14289bfa0
namespace f4m_14289bfa0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void FUN_141b41d70(void* self, const void* other);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14289bfa0 {
    uint8_t unk00[0x10];
    uint8_t str[8];
};

extern "C" Cls_14289bfa0* FUN_14289bfa0(void* self, const void* other)
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Cls_14289bfa0* obj = static_cast<Cls_14289bfa0*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
    if (obj != nullptr) {
        void* str = &obj->str;
        if (str != nullptr) {
            FUN_141b41d70(str, other);
            return obj;
        }
    }
    return obj;
}
}   // namespace f4m_14289bfa0
