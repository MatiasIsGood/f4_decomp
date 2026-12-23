// src/f4staging/f4blk_141480000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xutility>
#include <yvals.h>

// @f4 0x141487030
namespace f4m_141487030 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void FUN_141487030(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_141487030

// @f4 0x141487070
namespace f4m_141487070 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void FUN_141487070(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_141487070

// @f4 0x1414870b0
namespace f4m_1414870b0 {
extern void FreeDefaultAlignedAllocation(void*);

// src: REASONED frees heap-backed string storage and restores the inline empty-string state.
void ClearInlineStringAt18(void*, uintptr_t* fields) {
    if (fields[6] >= 16) {
        FreeDefaultAlignedAllocation(reinterpret_cast<void*>(fields[3]));
    }
    fields[6] = 15;
    fields[5] = 0;
    reinterpret_cast<char*>(fields)[0x18] = 0;
}
}   // namespace f4m_1414870b0

// @f4 0x1414870f0
namespace f4m_1414870f0 {
extern void FreeDefaultAlignedAllocation(void*);

// src: REASONED frees heap-backed string storage and restores the inline empty-string state.
void ClearInlineStringAt18_1414870f0(void*, uintptr_t* fields) {
    if (fields[6] >= 16) {
        FreeDefaultAlignedAllocation(reinterpret_cast<void*>(fields[3]));
    }
    fields[6] = 15;
    fields[5] = 0;
    reinterpret_cast<char*>(fields)[0x18] = 0;
}
}   // namespace f4m_1414870f0

// @f4 0x141487130
namespace f4m_141487130 {
extern void FreeDefaultAlignedAllocation(void*);

// src: REASONED frees heap-backed string storage and restores the inline empty-string state.
void ClearInlineStringAt18_141487130(void*, uintptr_t* fields) {
    if (fields[6] >= 16) {
        FreeDefaultAlignedAllocation(reinterpret_cast<void*>(fields[3]));
    }
    fields[6] = 15;
    fields[5] = 0;
    reinterpret_cast<char*>(fields)[0x18] = 0;
}
}   // namespace f4m_141487130

// @f4 0x141487170
namespace f4m_141487170 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void FUN_141487170(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_141487170

// @f4 0x1414871b0
namespace f4m_1414871b0 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void FUN_1414871b0(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_1414871b0

// @f4 0x1414871f0
namespace f4m_1414871f0 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void FUN_1414871f0(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_1414871f0

// @f4 0x141487230
namespace f4m_141487230 {
// FUN_141487230: a sort entry point: passes the range and the (empty) comparison object on to FUN_141483640. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_141487230 {
};

void FUN_141483640(void* a_first, void* a_last, Less_141487230 a_pred);

void FUN_141487230(void* a_first, void* a_last, Less_141487230 a_pred)
{
    FUN_141483640(a_first, a_last, a_pred);
}
}   // namespace f4m_141487230

// @f4 0x1414875c0
namespace f4m_1414875c0 {
// The range constructor.  src: traced callee
extern "C" void* FUN_141482ef0(void* self, void* a4);

// The range filler.  src: traced callee
extern "C" void FUN_141483de0(void* self, void* a2, void* a3, void* a4, void* a5);

// The owner.  src: reasoned name
struct Owner {
    uint8_t m_pad000[4];
};

// Builds the range and returns the first argument.  src: reasoned name
void* FUN_1414875c0(Owner* self, void* a2, void* volatile a3, void* a4)
{
    void* result = FUN_141482ef0(self, a4);
    FUN_141483de0(self, a2, a3, (char*)result + 0x20, result);
    return a2;
}
}   // namespace f4m_1414875c0

// @f4 0x141487610
namespace f4m_141487610 {
// std::map<Json::Value::CZString, Json::Value>::insert with a hint, jsoncpp's
// value map.  src: PDB 1.10.155
//
// The owning container of the ordered tree.
struct JsonMap;

// One stored key/value pair.  src: PDB 1.10.155 (pair<CZString, Value>)
struct JsonMapPair {
    void* key;    // 0x00, Json::Value::CZString
    void* value;  // 0x08, Json::Value
};

// A node of the red-black tree.  src: PDB 1.10.155 (_Tree_node)
struct TreeNode {
    TreeNode* left;      // 0x00
    TreeNode* parent;    // 0x08
    TreeNode* right;     // 0x10
    char color;          // 0x18
    char isNil;          // 0x19
    char pad[6];         // 0x1a
    JsonMapPair pair;    // 0x20
};

// A tree iterator, one node pointer.  src: PDB 1.10.155 (_Tree_iterator)
struct TreeIterator {
    TreeNode* node;
};

// Allocates a node and copies the value into it.  src: PDB 1.10.155 (_Buynode)
TreeNode* FUN_141482f60(JsonMap* map, const JsonMapPair* value);

// Links the new node at the hinted position.  src: PDB 1.10.155 (_Insert_hint)
void FUN_141483de0(JsonMap* map, TreeIterator* result, const TreeNode* where, const JsonMapPair* value, TreeNode* node);

// src: PDB 1.10.155 std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,...>>::insert
TreeIterator* FUN_141487610(JsonMap* map, TreeIterator* result, TreeIterator where, const JsonMapPair* value)
{
    TreeNode* node = FUN_141482f60(map, value);
    FUN_141483de0(map, result, where.node, &node->pair, node);
    return result;
}
}   // namespace f4m_141487610

// @f4 0x141487660
namespace f4m_141487660 {
// FUN_141487660: a sort entry point: passes the range and the (empty) comparison object on to FUN_1414844d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_141487660 {
};

void FUN_1414844d0(void* a_first, void* a_last, Less_141487660 a_pred);

void FUN_141487660(void* a_first, void* a_last, Less_141487660 a_pred)
{
    FUN_1414844d0(a_first, a_last, a_pred);
}
}   // namespace f4m_141487660

// @f4 0x141487720
namespace f4m_141487720 {
void* AllocateDefaultAlignedBytes(uint64_t size);

// The runtime's out-of-memory throw helper.
// src: shared symbol map (__imp_? _Xbad_alloc@std@@YAXXZ)
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// One link of the list: two pointers.
// src: reasoned name
class Link {
public:
    void* next;  // +0x00
    void* prev;  // +0x08

    Link() : next(NULL), prev(NULL) {}

    // The engine's aligned default allocator.
    // src: shared symbol map
    static void* operator new(size_t size)
    {
        return AllocateDefaultAlignedBytes(size);
    }
};

// The list object.
// src: reasoned name
struct LinkList {
    Link* head;  // +0x00
    void* first;   // +0x08
    void* second;  // +0x10
    void* third;   // +0x18
    void* fourth;  // +0x20
};

// Creates the sentinel link and points it back at the list.
// src: reasoned name
LinkList* InitLinkList(LinkList* self)
{
    self->head = NULL;
    self->first = NULL;
    self->second = NULL;
    self->third = NULL;
    self->fourth = NULL;
    Link* link = static_cast<Link*>(AllocateDefaultAlignedBytes(sizeof(Link)));
    if (link == NULL)
        std::_Xbad_alloc();
    self->head = link;
    link->next = NULL;
    link->prev = NULL;
    self->head->next = self;
    return self;
}
}   // namespace f4m_141487720

// @f4 0x141487780
namespace f4m_141487780 {
uint64_t FUN_1400030d0(uint32_t);

uint64_t FUN_141487780(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = FUN_1400030d0(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    if (!(callResult1 != 0)) {
        std::_Xbad_alloc();
    }
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value10) = arg1;
    return arg1;
}
}   // namespace f4m_141487780

// @f4 0x1414877e0
namespace f4m_1414877e0 {
uint64_t FUN_1400030d0(uint32_t);

uint64_t FUN_1414877e0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = FUN_1400030d0(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    if (!(callResult1 != 0)) {
        std::_Xbad_alloc();
    }
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value10) = arg1;
    return arg1;
}
}   // namespace f4m_1414877e0

// @f4 0x141487840
namespace f4m_141487840 {
extern "C" {
    extern void* DAT_142c17858;
    extern void* DAT_142c17860;
}

struct FUN_141487840_Node {
    FUN_141487840_Node* next;
};

struct FUN_141487840_Source {
    FUN_141487840_Node* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_141487840_Result {
    FUN_141487840_Node* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" FUN_141487840_Result* FUN_141487840(FUN_141487840_Result* self, FUN_141487840_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    FUN_141487840_Node* node = src->head;
    if (node != nullptr) {
        FUN_141487840_Node* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(DAT_142c17860)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_141487840

// @f4 0x1414878a0
namespace f4m_1414878a0 {
namespace std
{
    class __declspec(dllimport) _Lockit
    {
    public:
        explicit _Lockit(int kind);
        ~_Lockit();
    private:
        int _Locktype;
    };
}

struct Container_1414878a0
{
    void* proxy;                    // 0x00
};

struct Iterator_1414878a0
{
    void* proxy;                    // 0x00
    void* nextIter;                 // 0x08
    void* ptr;                      // 0x10

    Iterator_1414878a0* FUN_1414878a0(void* node, const Container_1414878a0* container);
};

Iterator_1414878a0* Iterator_1414878a0::FUN_1414878a0(void* node, const Container_1414878a0* container)
{
    proxy = 0;
    nextIter = 0;
    if (container == 0)
    {
        std::_Lockit lock(3);
    }
    else
    {
        proxy = container->proxy;
    }
    ptr = node;
    return this;
}
}   // namespace f4m_1414878a0

// @f4 0x141487910
namespace f4m_141487910 {
extern "C" {
    extern void* DAT_142c17858;
    extern void* DAT_142c17860;
}

struct FUN_141487840_Node {
    FUN_141487840_Node* next;
};

struct FUN_141487840_Source {
    FUN_141487840_Node* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_141487840_Result {
    FUN_141487840_Node* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" FUN_141487840_Result* FUN_141487910(FUN_141487840_Result* self, FUN_141487840_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    FUN_141487840_Node* node = src->head;
    if (node != nullptr) {
        FUN_141487840_Node* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(DAT_142c17860)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_141487910

// @f4 0x141487970
namespace f4m_141487970 {
// Checked container iterator constructor: adopts the owner's proxy, then stores the element pointer.

struct ContainerProxy;

struct ContainerBase
{
    ContainerProxy* proxy;
};

struct CheckedIterator
{
    ContainerProxy* proxy;
    CheckedIterator* nextIter;
    void* ptr;

    void Adopt(const ContainerBase* parent)
    {
        if (parent == 0) {
            std::_Lockit lock(_LOCK_DEBUG);
        } else {
            proxy = parent->proxy;
        }
    }
};

CheckedIterator* FUN_141487970(CheckedIterator* self, void* ptr, const ContainerBase* parent)
{
    self->proxy = 0;
    self->nextIter = 0;
    self->Adopt(parent);
    self->ptr = ptr;
    return self;
}
}   // namespace f4m_141487970

// @f4 0x1414879e0
namespace f4m_1414879e0 {
extern "C" {
    extern void* DAT_142c17858;
    extern void* DAT_142c17860;
}

struct FUN_141487840_Node {
    FUN_141487840_Node* next;
};

struct FUN_141487840_Source {
    FUN_141487840_Node* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_141487840_Result {
    FUN_141487840_Node* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" FUN_141487840_Result* FUN_1414879e0(FUN_141487840_Result* self, FUN_141487840_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    FUN_141487840_Node* node = src->head;
    if (node != nullptr) {
        FUN_141487840_Node* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(DAT_142c17860)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_1414879e0

// @f4 0x141487a40
namespace f4m_141487a40 {
// Checked container iterator constructor: adopts the owner's proxy, then stores the element pointer.

struct ContainerProxy;

struct ContainerBase_141487a40
{
    ContainerProxy* proxy;
};

struct CheckedIterator_141487a40
{
    ContainerProxy* proxy;
    CheckedIterator_141487a40* nextIter;
    void* ptr;

    void Adopt(const ContainerBase_141487a40* parent)
    {
        if (parent == 0) {
            std::_Lockit lock(_LOCK_DEBUG);
        } else {
            proxy = parent->proxy;
        }
    }
};

CheckedIterator_141487a40* FUN_141487a40(CheckedIterator_141487a40* self, void* ptr, const ContainerBase_141487a40* parent)
{
    self->proxy = 0;
    self->nextIter = 0;
    self->Adopt(parent);
    self->ptr = ptr;
    return self;
}
}   // namespace f4m_141487a40

// @f4 0x141487ab0
namespace f4m_141487ab0 {
extern "C" {
    extern void* DAT_142c17858;
    extern void* DAT_142c17860;
}

struct FUN_141487840_Node {
    FUN_141487840_Node* next;
};

struct FUN_141487840_Source {
    FUN_141487840_Node* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_141487840_Result {
    FUN_141487840_Node* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" FUN_141487840_Result* FUN_141487ab0(FUN_141487840_Result* self, FUN_141487840_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    FUN_141487840_Node* node = src->head;
    if (node != nullptr) {
        FUN_141487840_Node* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(DAT_142c17860)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_141487ab0

// @f4 0x141487b10
namespace f4m_141487b10 {
// Checked container iterator constructor: adopts the owner's proxy, then stores the element pointer.

struct ContainerProxy;

struct ContainerBase_141487b10
{
    ContainerProxy* proxy;
};

struct CheckedIterator_141487b10
{
    ContainerProxy* proxy;
    CheckedIterator_141487b10* nextIter;
    void* ptr;

    void Adopt(const ContainerBase_141487b10* parent)
    {
        if (parent == 0) {
            std::_Lockit lock(_LOCK_DEBUG);
        } else {
            proxy = parent->proxy;
        }
    }
};

CheckedIterator_141487b10* FUN_141487b10(CheckedIterator_141487b10* self, void* ptr, const ContainerBase_141487b10* parent)
{
    self->proxy = 0;
    self->nextIter = 0;
    self->Adopt(parent);
    self->ptr = ptr;
    return self;
}
}   // namespace f4m_141487b10

// @f4 0x141487b80
namespace f4m_141487b80 {
struct IteratorNode
{
    IteratorNode *next;
};

struct IteratorState
{
    IteratorNode *node;
    void *owner;
    void *value;
};

IteratorState *FUN_141487b80(IteratorState *result, const IteratorState *source)
{
    result->node = 0;
    result->owner = 0;
    if (source->node) {
        if (!source->node->next) {
            std::_Lockit lock(3);
        } else {
            result->node = source->node->next->next;
        }
    }
    result->value = source->value;
    return result;
}
}   // namespace f4m_141487b80

// @f4 0x141487be0
namespace f4m_141487be0 {
struct StreamRegistration
{
    void* sharedState;
    void* next;
    void* stream;
};

StreamRegistration* FUN_141487be0(StreamRegistration* registration, void* stream, const StreamRegistration* source)
{
    registration->sharedState = 0;
    registration->next = 0;
    if (source == 0)
    {
        {
            std::_Lockit lock(_LOCK_DEBUG);
        }
        registration->stream = stream;
    }
    else
    {
        void* sharedState = source->sharedState;
        registration->stream = stream;
        registration->sharedState = sharedState;
    }
    return registration;
}
}   // namespace f4m_141487be0

// @f4 0x141487c50
namespace f4m_141487c50 {
extern "C" {
    extern void* DAT_142c17858;
    extern void* DAT_142c17860;
}

struct FUN_141487840_Node {
    FUN_141487840_Node* next;
};

struct FUN_141487840_Source {
    FUN_141487840_Node* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_141487840_Result {
    FUN_141487840_Node* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" FUN_141487840_Result* FUN_141487c50(FUN_141487840_Result* self, FUN_141487840_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    FUN_141487840_Node* node = src->head;
    if (node != nullptr) {
        FUN_141487840_Node* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(DAT_142c17860)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_141487c50

// @f4 0x141487cb0
namespace f4m_141487cb0 {
// Checked container iterator constructor: adopts the owner's proxy, then stores the element pointer.

struct ContainerProxy;

struct ContainerBase_141487cb0
{
    ContainerProxy* proxy;
};

struct CheckedIterator_141487cb0
{
    ContainerProxy* proxy;
    CheckedIterator_141487cb0* nextIter;
    void* ptr;

    void Adopt(const ContainerBase_141487cb0* parent)
    {
        if (parent == 0) {
            std::_Lockit lock(_LOCK_DEBUG);
        } else {
            proxy = parent->proxy;
        }
    }
};

CheckedIterator_141487cb0* FUN_141487cb0(CheckedIterator_141487cb0* self, void* ptr, const ContainerBase_141487cb0* parent)
{
    self->proxy = 0;
    self->nextIter = 0;
    self->Adopt(parent);
    self->ptr = ptr;
    return self;
}
}   // namespace f4m_141487cb0

// @f4 0x141487d90
namespace f4m_141487d90 {
void* FUN_14148cf40(void*);

void* FUN_141487d90(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14148cf40(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487d90

// @f4 0x141487e10
namespace f4m_141487e10 {
void* FUN_14148cf90(void*);

void* FUN_141487e10(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14148cf90(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487e10

// @f4 0x141487e40
namespace f4m_141487e40 {
void* FUN_14148cf40(void*);

void* FUN_141487e40(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14148cf40(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487e40

// @f4 0x141487e70
namespace f4m_141487e70 {
void* FUN_14148cf90(void*);

void* FUN_141487e70(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14148cf90(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487e70

// @f4 0x141487ea0
namespace f4m_141487ea0 {
void* FUN_14148cf40(void*);

void* FUN_141487ea0(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14148cf40(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487ea0

// @f4 0x141487ed0
namespace f4m_141487ed0 {
void* FUN_14148cf90(void*);

void* FUN_141487ed0(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14148cf90(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487ed0

// @f4 0x141487f00
namespace f4m_141487f00 {
void* FUN_14148cf40(void*);

void* FUN_141487f00(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14148cf40(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487f00

// @f4 0x141487f30
namespace f4m_141487f30 {
void* FUN_14148cf90(void*);

void* FUN_141487f30(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14148cf90(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487f30
