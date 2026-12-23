// src/f4staging/f4blk_142700000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x142700150
namespace f4m_142700150 {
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
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_ed52ef639a81ab429eb20fc90f4a2884_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_142700150(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_ed52ef639a81ab429eb20fc90f4a2884_: the work done on each property (its type has no name in C++).
struct Worked52ef63 {
    // _lambda_ed52ef639a81ab429eb20fc90f4a2884_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_1426ffca0(BSFixedString& key, BSScript::BoundScript::SimpleValue& value);

    BSContainer::ForEachResult operator()(BSFixedString& key, BSScript::BoundScript::SimpleValue& value) { return FUN_1426ffca0(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::FUN_142700150<Worked52ef63>(Worked52ef63& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_142700150

// @f4 0x142700670
namespace f4m_142700670 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* FUN_141b138a0(Pool* pool, uint32_t size);
bool FUN_142700560(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_142700670(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = FUN_141b138a0(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return FUN_142700560(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_142700670

// @f4 0x142700710
namespace f4m_142700710 {
struct Arg;
void FUN_142700670(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_142700710(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_142700670(a, b, c, d, false);
}
}   // namespace f4m_142700710

// @f4 0x142700760
namespace f4m_142700760 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* FUN_141b10d00(uint32_t* size);
bool FUN_141b10d50(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of 32-byte records taken from a scrap heap.
class RecordScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
RecordScrapArray* FUN_142700760(RecordScrapArray* array, uint32_t capacity)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    FUN_141b10d00(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    FUN_141b10d50(&array->size, &functor, capacity, 0x20);
    return array;
}
}   // namespace f4m_142700760

// @f4 0x1427007d0
namespace f4m_1427007d0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>
class BSScript_BoundScript_PropertySettingScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_BoundScript_PropertySettingScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_BoundScript_PropertySettingScrapBSTArray* BSScript_BoundScript_PropertySettingScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 32  /* sizeof(BSScript::BoundScript::PropertySetting) */);
    return this;
}
}   // namespace f4m_1427007d0

// @f4 0x142700840
namespace f4m_142700840 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_142700840(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142700840

// @f4 0x142700890
namespace f4m_142700890 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_142700890(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142700890

// @f4 0x1427008e0
namespace f4m_1427008e0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1427008e0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1427008e0

// @f4 0x142700930
namespace f4m_142700930 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_142700930(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142700930

// @f4 0x142700990
namespace f4m_142700990 {
void FUN_141b41d70(void* apThis);

void* FUN_142700990(void* apThis)
{
	FUN_141b41d70(apThis);
	return apThis;
}
}   // namespace f4m_142700990

// @f4 0x1427009b0
namespace f4m_1427009b0 {
void FUN_141b41ca0(void* apThis);

void* FUN_1427009b0(void* apThis)
{
	FUN_141b41ca0(apThis);
	return apThis;
}
}   // namespace f4m_1427009b0

// @f4 0x1427009d0
namespace f4m_1427009d0 {
void FUN_141b41ca0(void*);

void* FUN_1427009d0(void* apArg1)
{
    FUN_141b41ca0(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace f4m_1427009d0

// @f4 0x1427009f0
namespace f4m_1427009f0 {
struct Object_142700a50 {
    char head[8];
    char value[1];  // 08
};
void FUN_141b41d70(Object_142700a50* object);
void FUN_1426fd360(void* value, void* source);

// Copy-constructs the object: its head through FUN_141b41d70, its value at +8 through FUN_1426fd360.
Object_142700a50* FUN_1427009f0(Object_142700a50* object, Object_142700a50* other)
{
    FUN_141b41d70(object);
    FUN_1426fd360(object->value, other->value);
    return object;
}
}   // namespace f4m_1427009f0

// @f4 0x142700a20
namespace f4m_142700a20 {
// Stand-in for the leading string member; its default constructor is FUN_141b41ca0.
class Name_FUN_141b41ca0
{
public:
    Name_FUN_141b41ca0();

    const char* data;
};

class Entry_142700a20 : public Name_FUN_141b41ca0
{
public:
    Entry_142700a20();

    uint16_t low;              // 0x08
    uint16_t high;             // 0x0a
    void* first;               // 0x10
    void* second;              // 0x18
};

Entry_142700a20::Entry_142700a20()
{
    low = 0;
    high = 1;
    second = 0;
    first = 0;
}
}   // namespace f4m_142700a20

// @f4 0x142700a50
namespace f4m_142700a50 {
struct Object_142700a50 {
    char head[8];
    char value[1];  // 08
};
void FUN_141b41d70(Object_142700a50* object);
void FUN_1426fd360(void* value, void* source);

// Constructs the object (FUN_141b41d70) with its value at +8 built from the source.
Object_142700a50* FUN_142700a50(Object_142700a50* object, void* unused, void* source)
{
    FUN_141b41d70(object);
    FUN_1426fd360(object->value, source);
    return object;
}
}   // namespace f4m_142700a50

// @f4 0x142700a80
namespace f4m_142700a80 {
struct Object
{
    uint8_t unknown000[0x8];
    uint16_t unknown008;
    uint16_t unknown00a;
    uint8_t unknown00c[0x4];
    void* unknown010;
    void* unknown018;
};

void FUN_141b41ca0(Object* object);

Object* FUN_142700a80(Object* object)
{
    FUN_141b41ca0(object);
    object->unknown008 = 0;
    object->unknown00a = 1;
    object->unknown018 = nullptr;
    object->unknown010 = nullptr;
    return object;
}
}   // namespace f4m_142700a80

// @f4 0x142700ac0
namespace f4m_142700ac0 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void FUN_141b10fc0(BSTArrayBase*) throw();

struct Value_142700ac0 {
    uint8_t bytes[0x18];
};
void FUN_1426fe570(Value_142700ac0*) throw();

struct Element_142700ac0 {
    BSFixedString name;             // 0x00
    Value_142700ac0 value;          // 0x08
};

struct Array_142700ac0 : BSScrapArrayAllocator {
    BSTArrayBase base;              // 0x18

    void FUN_142700ac0() throw();
};

void Array_142700ac0::FUN_142700ac0() throw()
{
    Element_142700ac0* e = (Element_142700ac0*)data;
    if (e) {
        uint32_t n = base.size;
        if (n != 0) {
            uint64_t i = n;
            do {
                FUN_1426fe570(&e->value);
                e->name.~BSFixedString();
                ++e;
                --i;
            } while (i != 0);
        }
        Deallocate();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_142700ac0

// @f4 0x142700b40
namespace f4m_142700b40 {
class BSFixedString {
public:
    ~BSFixedString() throw();

    const char* pData;
};

template <class T>
class BSTScrapSet {
public:
    struct Entry {
        T key;
    };
};

struct BSTObjectArenaScrapAllocBase {
    ~BSTObjectArenaScrapAllocBase() throw();

    void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void Deallocate(void* pBlock) const throw();
};

template <class Key, class Value, class Entry, class Allocator, uint32_t AllocSize, uint32_t MinSize>
class BSTBTreePolicy : public Allocator {
public:
    struct NoOpFunctor {};

    struct Node {
        Entry aEntries[6];
        Node* pChildren[7];
        uint32_t uiEntryCount;
    };

    ~BSTBTreePolicy();

private:
    template <class Functor>
    void ClearNode(Node** ppNode, Functor& rFunctor, bool bFree) throw();

    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

// src: PC_PDB_2019 0x142700b40
template <>
BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy() {
    Node** ppRoot = &pRoot;
    Node* pNode = *ppRoot;
    if (pNode) {
        uint32_t uiCount = pNode->uiEntryCount;
        if (uiCount > 0) {
            NoOpFunctor kFunctor;
            Node** ppChild = pNode->pChildren;
            BSTScrapSet<BSFixedString>::Entry* pEntry = pNode->aEntries;
            do {
                ClearNode(ppChild, kFunctor, true);
                pEntry->key.~BSFixedString();
                ++ppChild;
                ++pEntry;
                --uiCount;
            } while (uiCount != 0);
            ClearNode(ppChild, kFunctor, true);
        }
        BSTObjectArenaScrapAlloc::Deallocate(pNode);
        uiAllocatedSize -= 6;
    }
    *ppRoot = 0;
    for (Node* pAvail = pAvailNodes; pAvail; ) {
        Node* pCur = pAvail;
        pAvail = pAvail->pChildren[0];
        BSTObjectArenaScrapAlloc::Deallocate(pCur);
    }
    uiActiveEntry = 0;
}
}   // namespace f4m_142700b40

// @f4 0x142700c40
namespace f4m_142700c40 {
struct FixedString142700c40 {
    const char* data;
};
// BSFixedString destructor.
void FUN_141b41e60(FixedString142700c40* string);
// Destructor of the member at +8.
void FUN_1426fe570(void* member);

// A named entry: the name, then its data.
struct NamedEntry142700c40 {
    FixedString142700c40 name;  // 00
    char data[8];               // 08

    void FUN_142700c40();
};

// Destructor: destroy the data, then the name.
void NamedEntry142700c40::FUN_142700c40()
{
    FUN_1426fe570(data);
    FUN_141b41e60(&name);
}
}   // namespace f4m_142700c40

// @f4 0x142700c60
namespace f4m_142700c60 {
struct FixedString142700c60 {
    const char* data;
};
// BSFixedString destructor.
void FUN_141b41e60(FixedString142700c60* string);
// Destructor of the member at +8.
void FUN_1426fe570(void* member);

// A named entry: the name, then its data.
struct NamedEntry142700c60 {
    FixedString142700c60 name;  // 00
    char data[8];               // 08

    void FUN_142700c60();
};

// Destructor: destroy the data, then the name.
void NamedEntry142700c60::FUN_142700c60()
{
    FUN_1426fe570(data);
    FUN_141b41e60(&name);
}
}   // namespace f4m_142700c60

// @f4 0x142700c80
namespace f4m_142700c80 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

// Allocates base + count 32-byte entries on the engine heap.
void* FUN_142700c80(size_t base, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, base + (static_cast<size_t>(count) << 5), 0, false);
}
}   // namespace f4m_142700c80

// @f4 0x142700cf0
namespace f4m_142700cf0 {
void FUN_141b41ed0(void* apThis);

void* FUN_142700cf0(void* apThis)
{
	FUN_141b41ed0(apThis);
	return apThis;
}
}   // namespace f4m_142700cf0

// @f4 0x142700d10
namespace f4m_142700d10 {
void FUN_141b41ed0(void*);
void* FUN_142700d10(void* apArg1, void* apArg2)
{
    FUN_141b41ed0(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_142700d10

// @f4 0x142700d50
namespace f4m_142700d50 {
struct BSFixedString
{
    uint8_t data[8];
};

namespace BSScript {
namespace BoundScript {

struct SimpleValue
{
};

struct PropertySetting
{
    BSFixedString name;
    SimpleValue value;

    PropertySetting& operator=(const PropertySetting& __that);
};

}
}

extern "C" BSFixedString& FUN_141b41ed0(BSFixedString* thisObj, const BSFixedString* other);
extern "C" void FUN_1426fe570(BSScript::BoundScript::SimpleValue* value);
extern "C" BSScript::BoundScript::SimpleValue* FUN_1426fd360(BSScript::BoundScript::SimpleValue* thisObj, const BSScript::BoundScript::SimpleValue* other);

// src: PC_PDB_2019 0x142700d50
BSScript::BoundScript::PropertySetting& BSScript::BoundScript::PropertySetting::operator=(BSScript::BoundScript::PropertySetting const& __that)
{
    FUN_141b41ed0(&name, &__that.name);
    const BSScript::BoundScript::SimpleValue* otherValuePtr = (const BSScript::BoundScript::SimpleValue*)((uint8_t*)&__that + 8);
    BSScript::BoundScript::SimpleValue* valuePtr = &value;
    if (otherValuePtr != valuePtr) {
        FUN_1426fe570(valuePtr);
        if (valuePtr) {
            FUN_1426fd360(valuePtr, otherValuePtr);
        }
    }
    return *this;
}
}   // namespace f4m_142700d50

// @f4 0x142700db0
namespace f4m_142700db0 {
uint64_t FUN_141b41e40(uint64_t);
uint64_t FUN_141b41fc0(uint64_t, uint64_t);
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_1426ffdb0(uint64_t, uint64_t);

uint64_t FUN_142700db0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    FUN_141b41e40(reinterpret_cast<uintptr_t>(&outputValue1));
    FUN_141b41fc0(arg2, arg1);
    FUN_141b41fc0(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    FUN_141b41e60(reinterpret_cast<uintptr_t>(&outputValue1));
    FUN_1426ffdb0(arg1 + 0x8, arg2 + 0x8);
    return arg1;
}
}   // namespace f4m_142700db0

// @f4 0x142700e10
namespace f4m_142700e10 {
// Stand-ins for the engine types; the shared headers do not define them yet.
struct NameString {
    unsigned char bytes[8];
};

struct SimpleValue {
    unsigned char bytes[8];
};

void FUN_141b41ed0(NameString* self, const NameString* other);
void FUN_1426fe570(SimpleValue* self);
void FUN_1426fd360(SimpleValue* self, const SimpleValue* other);

namespace BSScript {
namespace {
struct StructElement {
    NameString name;
    SimpleValue value;
    StructElement& operator=(const StructElement& other);
};

// src: PC_PDB_2019 0x142700e10
StructElement& StructElement::operator=(const StructElement& other) {
    FUN_141b41ed0(&name, &other.name);
    SimpleValue* src = const_cast<SimpleValue*>(&other.value);
    SimpleValue* dst = &value;
    if (src != dst) {
        FUN_1426fe570(dst);
        if (dst != nullptr)
            FUN_1426fd360(dst, src);
    }
    return *this;
}
} // namespace
} // namespace BSScript
}   // namespace f4m_142700e10

// @f4 0x142700e70
namespace f4m_142700e70 {
struct Key_142700e70 {
    void* type;     // 00
    char rest[1];   // 08
};
bool FUN_1426fe0a0(void* a, void* b);

// True when both keys have the same type and FUN_1426fe0a0 says their rests are equal.
bool FUN_142700e70(Key_142700e70* a, Key_142700e70* b)
{
    if (a->type == b->type && FUN_1426fe0a0(a->rest, b->rest)) {
        return true;
    }
    return false;
}
}   // namespace f4m_142700e70

// @f4 0x142700ed0
namespace f4m_142700ed0 {
// src: PC_PDB_2019 0x140042ca0
// Shared/ExtraData/BGSObjectInstanceExtra.cpp: SimpleValue::`vector deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class TESForm;
struct ContainerItemExtra;

namespace BSScript {
namespace BoundScript {
struct SimpleValue
{
public:
    static void Destroy(SimpleValue* p) { p->DestructValue(); }
private:
    void DestructValue();
public:

    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    unsigned short sCount;
    unsigned short sLevel;
    unsigned char cChanceNone;
};

// Destroys one SimpleValue, or (flag 2) an array of them whose element count is stored just before the first.
void* FUN_142700ed0(SimpleValue* pObject, unsigned int uiFlags)
{
    if (uiFlags & 2)
    {
        unsigned __int64* puiBlock = reinterpret_cast<unsigned __int64*>(pObject) - 1;
        int iCount = *reinterpret_cast<int*>(puiBlock);
        SimpleValue* pElement = pObject + iCount;
        while (--iCount >= 0)
            SimpleValue::Destroy(--pElement);
        if (uiFlags & 1)
            MemoryManager::GetSingleton().Deallocate(puiBlock, false);
        return puiBlock;
    }

    SimpleValue::Destroy(pObject);
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pObject, false);
    return pObject;
}
}
}
}   // namespace f4m_142700ed0

// @f4 0x142700fb0
namespace f4m_142700fb0 {
struct Scratch;

struct StringSlot_142700fb0 {
    void* unk00;   
};

struct Element_142700fb0 {
    StringSlot_142700fb0 unk00;   
    StringSlot_142700fb0 unk08;   
    uint64_t unk10;               
    uint64_t unk18;               
};

struct CountHeader_142700fb0 {
    int32_t count;   
    int32_t unk04;   
};

void FUN_1426fe570(StringSlot_142700fb0* slot);
void FUN_141b41e60(Scratch*);
void FUN_141b0f2e0(void*,void*,bool);
void FUN_141b0f450(void*,int*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

static inline void releaseBlock_142700fb0(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), &DAT_1438cce00);
    FUN_141b0f2e0((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), block, 0);
}

void* FUN_142700fb0(Element_142700fb0* data, int flags)
{
    if (flags & 2)
    {
        int32_t remaining = reinterpret_cast<const CountHeader_142700fb0*>(data)[-1].count;
        Element_142700fb0* end = data + remaining;
        while (--remaining >= 0)
        {
            --end;
            FUN_1426fe570(&end->unk08);
            FUN_141b41e60((Scratch*)&end->unk00);
        }
        if (flags & 1)
            releaseBlock_142700fb0(reinterpret_cast<CountHeader_142700fb0*>(data) - 1);
        return reinterpret_cast<CountHeader_142700fb0*>(data) - 1;
    }
    FUN_1426fe570(&data->unk08);
    FUN_141b41e60((Scratch*)&data->unk00);
    if (flags & 1)
        releaseBlock_142700fb0(data);
    return data;
}
}   // namespace f4m_142700fb0
