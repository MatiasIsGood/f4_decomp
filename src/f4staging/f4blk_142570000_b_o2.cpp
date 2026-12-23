// src/f4staging/f4blk_142570000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include "MemoryManager.h"
#include <new>

// @f4 0x14257b020
namespace f4m_14257b020 {
// BSPlatform::BSBethesdaPlatform: the singleton object (destroyed through its virtual destructor).
class BSPlatform_BSBethesdaPlatform {
public:
    virtual ~BSPlatform_BSBethesdaPlatform();
};

extern BSPlatform_BSBethesdaPlatform* g_145a679f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer>
struct BSPlatform_BSBethesdaPlatformSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPlatform_BSBethesdaPlatformSDM::KillSDM()
{
    if (g_145a679f0) {
        g_145a679f0->~BSPlatform_BSBethesdaPlatform();
        g_145a679f0 = nullptr;
    }
}
}   // namespace f4m_14257b020

// @f4 0x14257b050
namespace f4m_14257b050 {
// BSPlatform::BSBethesdaPlatform: the singleton object (destroyed through its virtual destructor).
class BSPlatform_BSBethesdaPlatform {
public:
    virtual ~BSPlatform_BSBethesdaPlatform();
};

extern BSPlatform_BSBethesdaPlatform* g_145a679f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>>>
struct BSPlatform_BSBethesdaPlatformSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPlatform_BSBethesdaPlatformSDMBase::KillSDM()
{
    if (g_145a679f0) {
        g_145a679f0->~BSPlatform_BSBethesdaPlatform();
        g_145a679f0 = nullptr;
    }
}
}   // namespace f4m_14257b050

// @f4 0x14257b0a0
namespace f4m_14257b0a0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint64_t value, uint64_t source, uint64_t context, uint32_t flags);
};

uint64_t FUN_14257b0a0(Object* object, uint64_t value, uint64_t source, uint64_t context)
{
    object->unknown020(value, source, context, 0);
    return value;
}
}   // namespace f4m_14257b0a0

// @f4 0x14257b0c0
namespace f4m_14257b0c0 {
// FUN_14257b0c0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_14257b0c0 {
    Result_14257b0c0();
    Result_14257b0c0(const Result_14257b0c0& a_other);

    uint64_t unk00;  // 00
};

class Object_14257b0c0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_14257b0c0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_14257b0c0 FUN_14257b0c0(void* a_arg1, void* a_arg2);
};

Result_14257b0c0 Object_14257b0c0::FUN_14257b0c0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_14257b0c0

// @f4 0x14257b0e0
namespace f4m_14257b0e0 {
class CallbackWrapper_14257b0e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142579150
{
public:
    ~FUN_142579150();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14257b0e0Ptr
{
public:
    ~CallbackWrapper_14257b0e0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14257b0e0* m_ptr;
    void (*m_deleter)(CallbackWrapper_14257b0e0*);
};

CallbackWrapper_14257b0e0Ptr FUN_142577510(CallbackWrapper_14257b0e0& source);
FUN_142579150 FUN_142577a20(CallbackWrapper_14257b0e0Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14257b0e0.
class CallbackWrapper_14257b0e0
{
public:
    virtual FUN_142579150 MakePtr();
};

// src: PC_PDB_2019 0x14257b0e0
FUN_142579150 CallbackWrapper_14257b0e0::MakePtr()
{
    return FUN_142577a20(FUN_142577510(*this));
}
}   // namespace f4m_14257b0e0

// @f4 0x14257b160
namespace f4m_14257b160 {
// FUN_14257b160: 88 bytes.
// Real name (PC_PDB_2019): bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::MoveData
// Declaration: bnet::BNetErrorResult&& bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::MoveData()
// Decorated: ?MoveData@?$Callback@VBNetErrorResult@bnet@@UEmptyStatus@2@@bnet@@QEAA$$QEAVBNetErrorResult@2@XZ
// Original source file: BSPlatform/BSBethesdaPlatform.cpp
// Tag it: // src: PC_PDB_2019 0x14257b160   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14257b160` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace bnet
{
	typedef __int64 BNetError;

	namespace _impl
	{
		template <class T> class StdAllocator
		{
		};

		namespace _detail
		{
			template <class C, int N, int A, int B, class Alloc> class FixedString
			{
			public:
				FixedString() : m_length(0)
				{
					m_buffer[0] = 0;
				}

				FixedString& operator=(const FixedString& rhs)
				{
					m_length = 0;
					m_buffer[0] = 0;
					Append(rhs.m_buffer, rhs.m_length);
					return *this;
				}

			private:
				void Append(const C* apString, unsigned __int64 auiLength);

				Alloc m_allocator;
				unsigned __int64 m_length;
				C m_buffer[N];
			};
		}

		template <int N, int A, int B, class Alloc> class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
		{
		};
	}

	class BNetErrorResult
	{
	public:
		BNetErrorResult() : m_error(0)
		{
		}

		BNetError m_error;
		_impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
	};

	struct EmptyStatus
	{
	};

	class BaseCallback
	{
	public:
		virtual ~BaseCallback();
	};

	template <class T, class S> class Callback : public BaseCallback
	{
	public:
		T&& MoveData()
		{
			if (!m_dataSet)
				m_data = T();
			return std::move(m_data);
		}

		unsigned __int64 m_operationId;
		bool m_dataSet;
		T m_data;
		BNetError m_error;
		S m_status;
	};

	// src: PC_PDB_2019 0x14257b160
	template BNetErrorResult&& Callback<BNetErrorResult, EmptyStatus>::MoveData();
}
}   // namespace f4m_14257b160

// @f4 0x14257b460
namespace f4m_14257b460 {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

struct TreeNode_14257b460
{
    TreeNode_14257b460* left;
    TreeNode_14257b460* parent;
    TreeNode_14257b460* right;
    char color;
    char isNil;
    uint64_t key;
    void* request;
};

struct NodeAllocator_14257b460
{
    static TreeNode_14257b460* allocate(size_t count)
    {
        void* memory = MemoryManager::Instance().Allocate(count * sizeof(TreeNode_14257b460), 0, false);
        if (memory == 0)
            std::_Xbad_alloc();
        return static_cast<TreeNode_14257b460*>(memory);
    }
    static __forceinline void deallocate(TreeNode_14257b460* node, size_t)
    {
        MemoryManager::Instance().Deallocate(node, false);
    }
    static void construct(TreeNode_14257b460** where, TreeNode_14257b460* const& value)
    {
        ::new (static_cast<void*>(where)) TreeNode_14257b460*(value);
    }
};

struct TreeBuy_14257b460 : NodeAllocator_14257b460
{
    TreeNode_14257b460* myhead;

    TreeNode_14257b460* FUN_14257b460();
};

TreeNode_14257b460* TreeBuy_14257b460::FUN_14257b460()
{
    TreeNode_14257b460* node = allocate(1);
    try
    {
        construct(&node->left, myhead);
        construct(&node->parent, myhead);
        construct(&node->right, myhead);
    }
    catch (...)
    {
        deallocate(node, 1);
        throw;
    }
    return node;
}
}   // namespace f4m_14257b460

// @f4 0x14257b520
namespace f4m_14257b520 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14257b520(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14257b520

// @f4 0x14257b560
namespace f4m_14257b560 {
struct AsyncRequestNode {
    AsyncRequestNode* Left;
    AsyncRequestNode* Parent;
    AsyncRequestNode* Right;
    uint8_t Color;
    uint8_t Isnil;
    uint8_t pad[0x16];
};

extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
void FUN_141b0f450(void* pool, unsigned* initState);
void FUN_141b0f2e0(void* pool, void* block, bool releaseNode);
void FUN_14257b560(void* map, AsyncRequestNode* root);
}

// Erases a whole subtree, freeing each node once its children are gone.
void FUN_14257b560(void* map, AsyncRequestNode* root)
{
    AsyncRequestNode* last = root;
    AsyncRequestNode* node = root;
    if (node->Isnil == 0) {
        do {
            FUN_14257b560(map, node->Right);
            node = node->Left;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, last, false);
            last = node;
        } while (node->Isnil == 0);
    }
}
}   // namespace f4m_14257b560

// @f4 0x14257b5e0
namespace f4m_14257b5e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14257b5e0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14257b5e0

// @f4 0x14257b620
namespace f4m_14257b620 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14257b620(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14257b620

// @f4 0x14257b7f0
namespace f4m_14257b7f0 {
struct Node_14025d170 {
    Node_14025d170* left;
    Node_14025d170* parent;
    Node_14025d170* right;
    uint8_t unk18;
    uint8_t color;
};

struct Tree_14025d170 {
    Node_14025d170* root;
};

extern "C" void FUN_14257b7f0(Tree_14025d170* self, Node_14025d170* node)
{
    Node_14025d170* successor = node->right;
    node->right = successor->left;
    Node_14025d170* child = successor->left;
    if (child->color == 0) {
        child->parent = node;
    }
    successor->parent = node->parent;
    Node_14025d170* root = self->root;
    if (node == root->parent) {
        root->parent = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    Node_14025d170* parent = node->parent;
    if (node == parent->left) {
        parent->left = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    parent->right = successor;
    successor->left = node;
    node->parent = successor;
}
}   // namespace f4m_14257b7f0

// @f4 0x14257b850
namespace f4m_14257b850 {
// src: reasoned (std::_Tree node: left, parent, right, colour, isnil at +0x19)
struct Node_141b375a0 {
    Node_141b375a0* left;    // 00
    Node_141b375a0* parent;  // 08
    Node_141b375a0* right;   // 10
    char color;              // 18
    bool isnil;              // 19
};

// src: reasoned (std::_Tree::_Max); the rightmost node below the given one. Name unknown.
Node_141b375a0* FUN_14257b850(Node_141b375a0* node)
{
    while (!node->right->isnil) {
        node = node->right;
    }
    return node;
}
}   // namespace f4m_14257b850

// @f4 0x14257b880
namespace f4m_14257b880 {
// src: reasoned (std::_Tree node: left, parent, right, colour, isnil at +0x19)
struct Node_141b375d0 {
    Node_141b375d0* left;    // 00
    Node_141b375d0* parent;  // 08
    Node_141b375d0* right;   // 10
    char color;              // 18
    bool isnil;              // 19
};

// src: reasoned (std::_Tree::_Min); the leftmost node below the given one. Name unknown.
Node_141b375d0* FUN_14257b880(Node_141b375d0* node)
{
    while (!node->left->isnil) {
        node = node->left;
    }
    return node;
}
}   // namespace f4m_14257b880

// @f4 0x14257b8a0
namespace f4m_14257b8a0 {
__int64 FUN_14257b8a0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14257b8a0

// @f4 0x14257b8b0
namespace f4m_14257b8b0 {
// A node whose pointer block starts at offset 0x20.
struct PayloadHolderG {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* block;
};

// Returns the address of the node's pointer block.
void** FUN_14257b8b0(PayloadHolderG* self)
{
    return &self->block;
}
}   // namespace f4m_14257b8b0

// @f4 0x14257b8c0
namespace f4m_14257b8c0 {
// A node whose pointer block starts at offset 8.
struct PayloadHolderH {
    void* unk00;
    void* block;
};

// Returns the address of the node's pointer block.
void** FUN_14257b8c0(PayloadHolderH* self)
{
    return &self->block;
}
}   // namespace f4m_14257b8c0

// @f4 0x14257b8d0
namespace f4m_14257b8d0 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void FUN_14257b8d0(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257b8d0

// @f4 0x14257b920
namespace f4m_14257b920 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void FUN_14257b920(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257b920

// @f4 0x14257b970
namespace f4m_14257b970 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void FUN_14257b970(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257b970

// @f4 0x14257b9c0
namespace f4m_14257b9c0 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void FUN_14257b9c0(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257b9c0

// @f4 0x14257ba10
namespace f4m_14257ba10 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void FUN_14257ba10(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257ba10

// @f4 0x14257ba60
namespace f4m_14257ba60 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void FUN_14257ba60(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257ba60

// @f4 0x14257bab0
namespace f4m_14257bab0 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void FUN_14257bab0(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257bab0

// @f4 0x14257bb00
namespace f4m_14257bb00 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void FUN_14257bb00(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257bb00

// @f4 0x14257bb50
namespace f4m_14257bb50 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void FUN_14257bb50(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257bb50

// @f4 0x14257bba0
namespace f4m_14257bba0 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void FUN_14257bba0(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257bba0

// @f4 0x14257bbf0
namespace f4m_14257bbf0 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void FUN_14257bbf0(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257bbf0

// @f4 0x14257bc40
namespace f4m_14257bc40 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void FUN_14257bc40(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257bc40

// @f4 0x14257bcc0
namespace f4m_14257bcc0 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    uint8_t color;
    bool sentinel;
};

struct OrderedTree
{
    TreeNode* header;

    void FUN_14257bcc0(TreeNode* pivot);
};

void OrderedTree::FUN_14257bcc0(TreeNode* pivot)
{
    TreeNode* promoted = pivot->left;
    pivot->left = promoted->right;
    if (!promoted->right->sentinel)
        promoted->right->parent = pivot;
    promoted->parent = pivot->parent;
    if (pivot == header->parent)
        header->parent = promoted;
    else if (pivot == pivot->parent->right)
        pivot->parent->right = promoted;
    else
        pivot->parent->left = promoted;
    promoted->right = pivot;
    pivot->parent = promoted;
}
}   // namespace f4m_14257bcc0

// @f4 0x14257bd20
namespace f4m_14257bd20 {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle14257bd20 {
public:
    void FUN_14257bd20(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle14257bd20::FUN_14257bd20(void* object) {
    unk18 = object;
}
}   // namespace f4m_14257bd20

// @f4 0x14257bd30
namespace f4m_14257bd30 {
// A node whose payload pointer sits at offset 0x18.
struct PayloadHolderI {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Stores a new payload pointer in the node.
void FUN_14257bd30(PayloadHolderI* self, void* value)
{
    self->payload = value;
}
}   // namespace f4m_14257bd30

// @f4 0x14257bd40
namespace f4m_14257bd40 {
// A node whose payload pointer sits at offset 0x18.
struct PayloadHolderJ {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Stores a new payload pointer in the node.
void FUN_14257bd40(PayloadHolderJ* self, void* value)
{
    self->payload = value;
}
}   // namespace f4m_14257bd40

// @f4 0x14257bd50
namespace f4m_14257bd50 {
// A node whose payload pointer sits at offset 0x18.
struct PayloadHolderK {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Stores a new payload pointer in the node.
void FUN_14257bd50(PayloadHolderK* self, void* value)
{
    self->payload = value;
}
}   // namespace f4m_14257bd50

// @f4 0x14257bd60
namespace f4m_14257bd60 {
struct Setter14257bd60 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void FUN_14257bd60(Setter14257bd60* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bd60

// @f4 0x14257bd70
namespace f4m_14257bd70 {
struct Setter14257bd70 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void FUN_14257bd70(Setter14257bd70* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bd70

// @f4 0x14257bd80
namespace f4m_14257bd80 {
struct Setter14257bd80 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void FUN_14257bd80(Setter14257bd80* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bd80

// @f4 0x14257bd90
namespace f4m_14257bd90 {
struct Setter14257bd90 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void FUN_14257bd90(Setter14257bd90* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bd90

// @f4 0x14257bda0
namespace f4m_14257bda0 {
struct Setter14257bda0 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void FUN_14257bda0(Setter14257bda0* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bda0

// @f4 0x14257bdb0
namespace f4m_14257bdb0 {
struct Setter14257bdb0 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void FUN_14257bdb0(Setter14257bdb0* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bdb0

// @f4 0x14257bdc0
namespace f4m_14257bdc0 {
struct Setter14257bdc0 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void FUN_14257bdc0(Setter14257bdc0* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bdc0

// @f4 0x14257bdd0
namespace f4m_14257bdd0 {
struct Setter14257bdd0 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void FUN_14257bdd0(Setter14257bdd0* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bdd0

// @f4 0x14257bde0
namespace f4m_14257bde0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14257bde0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bde0

// @f4 0x14257be10
namespace f4m_14257be10 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14257be10(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257be10

// @f4 0x14257be40
namespace f4m_14257be40 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14257be40(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257be40

// @f4 0x14257be70
namespace f4m_14257be70 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14257be70(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257be70

// @f4 0x14257bea0
namespace f4m_14257bea0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14257bea0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bea0

// @f4 0x14257bed0
namespace f4m_14257bed0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14257bed0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bed0

// @f4 0x14257bf00
namespace f4m_14257bf00 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14257bf00(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bf00

// @f4 0x14257bf30
namespace f4m_14257bf30 {
struct SubordinateLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void SetDetachedState(bool detached) = 0;
};

struct SubordinateHolder : SubordinateLink {
    uint64_t field_8;
    uint64_t field_10;
    SubordinateLink* subordinate;
};

void FUN_14257bf30(SubordinateHolder* object) {
    SubordinateLink* subordinate = object->subordinate;
    if (subordinate) {
        subordinate->SetDetachedState(subordinate != object);
        object->subordinate = nullptr;
    }
}
}   // namespace f4m_14257bf30

// @f4 0x14257bf60
namespace f4m_14257bf60 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14257bf60(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bf60

// @f4 0x14257bf90
namespace f4m_14257bf90 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14257bf90(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bf90

// @f4 0x14257bfc0
namespace f4m_14257bfc0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14257bfc0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bfc0

// @f4 0x14257bff0
namespace f4m_14257bff0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14257bff0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bff0
