// src/f4staging/f4blk_141b10000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b15020
namespace f4m_141b15020 {
struct TaggedRBNode_141b15020 {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uint64_t entryField4;
    TaggedRBNode_141b15020* left;
    TaggedRBNode_141b15020* right;
    uintptr_t parentAndColor;

    TaggedRBNode_141b15020* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b15020*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b15020* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

static inline void RotateInner(TaggedRBNode_141b15020*& root, TaggedRBNode_141b15020* node) {
    TaggedRBNode_141b15020* y = node->left;
    TaggedRBNode_141b15020* p = node->GetParent();
    TaggedRBNode_141b15020* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode_141b15020*& root, TaggedRBNode_141b15020* node) {
    TaggedRBNode_141b15020* y = node->right;
    TaggedRBNode_141b15020* p = node->GetParent();
    TaggedRBNode_141b15020* yr = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, right case)
bool FixupTaggedRBInsertRight_141b15020(TaggedRBNode_141b15020*& root, TaggedRBNode_141b15020*& x, TaggedRBNode_141b15020*& xParent, TaggedRBNode_141b15020* grandParent) {
    TaggedRBNode_141b15020* uncle = grandParent->left;
    if (uncle != 0 && uncle->IsRed()) {
        xParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        xParent = grandParent->GetParent();
        if (xParent == 0) {
            return true;
        }
        x = grandParent;
        grandParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (xParent->parentAndColor & 1) ? true : false;
    } else {
        if (x == xParent->left) {
            RotateInner(root, xParent);
            TaggedRBNode_141b15020* tmp = xParent;
            xParent = x;
            x = tmp;
        }
        xParent->parentAndColor |= 1;
        grandParent->SetBlackMasked(false);
        RotateOuter(root, grandParent);
        return true;
    }
}
}   // namespace f4m_141b15020

// @f4 0x141b15170
namespace f4m_141b15170 {
// Left rotation of a red-black tree about a_node: the parent pointer shares its word with the colour bit (bit 0).
struct TreeNode
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	TreeNode* left;
	TreeNode* right;
	uintptr_t parentAndColor;

	TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~static_cast<uintptr_t>(1)); }
	void SetParent(TreeNode* a_parent)
	{
		parentAndColor &= 1;
		parentAndColor |= reinterpret_cast<uintptr_t>(a_parent);
	}
};

struct Tree
{
	TreeNode* root;

	void FUN_141b15170(TreeNode* a_node);
};

void Tree::FUN_141b15170(TreeNode* a_node)
{
	TreeNode* pivot = a_node->right;
	TreeNode* parent = a_node->GetParent();
	TreeNode* inner = pivot->left;
	pivot->left = a_node;
	a_node->SetParent(pivot);
	a_node->right = inner;
	if (inner)
		inner->SetParent(a_node);
	if (!parent)
		root = pivot;
	else if (parent->left == a_node)
		parent->left = pivot;
	else
		parent->right = pivot;
	pivot->SetParent(parent);
}
}   // namespace f4m_141b15170

// @f4 0x141b151e0
namespace f4m_141b151e0 {
// A red-black tree node.  src: reasoned name
// (the link block starts at +0x28: left, right, parent; the parent pointer's
// low bit carries the node colour)
struct TreeNode {
    uint8_t pad000[0x28];  // 0x00
    TreeNode* left;        // 0x28
    TreeNode* right;       // 0x30
    TreeNode* parent;      // 0x38 (low bit: colour)
};

// Stores a parent pointer while keeping the node's colour bit.
// src: reasoned name (tagged parent update)
static inline void SetParent(TreeNode* node, TreeNode* parent)
{
    node->parent = reinterpret_cast<TreeNode*>(
        reinterpret_cast<uintptr_t>(parent) |
        (reinterpret_cast<uintptr_t>(node->parent) & static_cast<uintptr_t>(1)));
}

// Rotates the subtree rooted at x to the right, relinking x's left child in its
// place and keeping every parent pointer's colour bit.  src: reasoned name
// (red-black tree right rotation; the first argument is the tree's root slot)
void FUN_141b151e0(TreeNode** root, TreeNode* x)
{
    TreeNode* y = x->left;
    TreeNode* parent = x->parent;
    TreeNode* moved = y->right;

    y->right = x;
    SetParent(x, y);

    parent = reinterpret_cast<TreeNode*>(
        reinterpret_cast<uintptr_t>(parent) & ~static_cast<uintptr_t>(1));

    x->left = moved;
    if (moved)
        SetParent(moved, x);

    if (parent == 0)
        *root = y;
    else if (parent->right == x)
        parent->right = y;
    else
        parent->left = y;

    SetParent(y, parent);
}
}   // namespace f4m_141b151e0

// @f4 0x141b15250
namespace f4m_141b15250 {
void* FUN_141b15250(void* value)
{
    return value;
}
}   // namespace f4m_141b15250

// @f4 0x141b15260
namespace f4m_141b15260 {
extern "C" __declspec(dllimport) int VirtualFree(void* address, size_t size, uint32_t type);

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class HeapBase_FUN_141b1dfe0
{
public:
    virtual ~HeapBase_FUN_141b1dfe0() throw();

    char pad[0x40];
};

class Region_141b15260
{
public:
    ~Region_141b15260() throw() { VirtualFree(block, 0, 0x8000); }

    void* block;
};

class ScrapHeap : public HeapBase_FUN_141b1dfe0
{
public:
    virtual ~ScrapHeap() throw() {}

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* FUN_141b15260(uint32_t flags);

    Region_141b15260 region;
};

void* ScrapHeap::FUN_141b15260(uint32_t flags)
{
    this->ScrapHeap::~ScrapHeap();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141b15260

// @f4 0x141b152e0
namespace f4m_141b152e0 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, unsigned long long size, unsigned long allocationType, unsigned long protect);

// src: Windows import (VirtualAlloc with MEM_COMMIT, PAGE_READWRITE); true when the pages were committed. Name unknown.
bool FUN_141b152e0(void* unused, void* address, unsigned long long size)
{
    return VirtualAlloc(address, size, 0x1000, 4) != 0;
}
}   // namespace f4m_141b152e0

// @f4 0x141b15310
namespace f4m_141b15310 {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, unsigned long long size, unsigned long freeType);

// src: Windows import (VirtualFree with MEM_DECOMMIT); true when the pages were decommitted. Name unknown.
bool BSPlatformVirtualDeCommit(void* address, unsigned long long size)
{
    return VirtualFree(address, size, 0x4000) == 1;
}
}   // namespace f4m_141b15310

// @f4 0x141b15370
namespace f4m_141b15370 {
struct ScrapHeap_FreeBlock {
    unsigned __int64 SizeFlags;
    char pad[24];
};

struct ScrapHeap_FreeTreeNode : public ScrapHeap_FreeBlock {
    ScrapHeap_FreeTreeNode **ppRoot;
    ScrapHeap_FreeTreeNode *pLeftNode;
    ScrapHeap_FreeTreeNode *pRightNode;
    unsigned __int64 ParentAndBlack;
};

inline bool IsRed(ScrapHeap_FreeTreeNode *node)
{
    return ~(unsigned int)node->ParentAndBlack & 1;
}

char FUN_141b14ed0(ScrapHeap_FreeTreeNode **arpTreeRoot, ScrapHeap_FreeTreeNode **pcurrent, ScrapHeap_FreeTreeNode **pparent, ScrapHeap_FreeTreeNode *pnode);
char FUN_141b15020(ScrapHeap_FreeTreeNode **arpTreeRoot, ScrapHeap_FreeTreeNode **pcurrent, ScrapHeap_FreeTreeNode **pparent, ScrapHeap_FreeTreeNode *pnode);

void FUN_141b15370(ScrapHeap_FreeTreeNode **arpTreeRoot, ScrapHeap_FreeTreeNode *apInsertNode, ScrapHeap_FreeTreeNode **arpCurrent) {
    ScrapHeap_FreeTreeNode *pCurrent = *arpTreeRoot;
    if (pCurrent == nullptr) {
        apInsertNode->pLeftNode = nullptr;
        apInsertNode->pRightNode = nullptr;
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = arpTreeRoot;
        *arpTreeRoot = apInsertNode;
        *arpCurrent = apInsertNode;
        return;
    }

    unsigned __int64 insertKey = apInsertNode->SizeFlags & 0x3FFFFFFFFFFFFFFFULL;
    char found = 0;
    ScrapHeap_FreeTreeNode *pParent;
    ScrapHeap_FreeTreeNode *pparent;
    while (true) {
        unsigned __int64 sizeFlags = pCurrent->SizeFlags;
        pParent = pCurrent;
        pparent = pCurrent;
        unsigned __int64 currentKey = sizeFlags & 0x3FFFFFFFFFFFFFFFULL;
        if (insertKey < currentKey) {
            pCurrent = pCurrent->pLeftNode;
        } else if (insertKey > currentKey) {
            pCurrent = pCurrent->pRightNode;
        } else {
            *arpCurrent = pCurrent;
            found = 1;
        }
        if (pCurrent == nullptr) {
            break;
        }
        if (found) {
            return;
        }
    }

    if (!found) {
        ScrapHeap_FreeTreeNode *pcurrent = apInsertNode;
        apInsertNode->pLeftNode = nullptr;
        apInsertNode->pRightNode = nullptr;
        apInsertNode->ParentAndBlack = (unsigned __int64)pParent & 0xFFFFFFFFFFFFFFFEuLL;
        (&apInsertNode->ppRoot)[0] = arpTreeRoot;
        if (insertKey < (pParent->SizeFlags & 0x3FFFFFFFFFFFFFFFULL)) {
            pParent->pLeftNode = apInsertNode;
        } else {
            pParent->pRightNode = apInsertNode;
        }
        if (IsRed(pParent)) {
            while (true) {
                ScrapHeap_FreeTreeNode *pnode = (ScrapHeap_FreeTreeNode *)((unsigned __int64)pParent->ParentAndBlack & 0xFFFFFFFFFFFFFFFEuLL);
                char result;
                if (pParent == pnode->pLeftNode) {
                    result = FUN_141b14ed0(arpTreeRoot, &pcurrent, &pparent, pnode);
                } else {
                    result = FUN_141b15020(arpTreeRoot, &pcurrent, &pparent, pnode);
                }
                if (result) {
                    break;
                }
                pParent = pparent;
            }
        }
        *arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_141b15370

// @f4 0x141b15580
namespace f4m_141b15580 {
struct TaggedRBNode_141b15580 {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode_141b15580** rootPtr;
    TaggedRBNode_141b15580* left;
    TaggedRBNode_141b15580* right;
    uintptr_t parentAndColor;

    TaggedRBNode_141b15580* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b15580*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b15580* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool FUN_141b14c50(TaggedRBNode_141b15580** rootPtr, TaggedRBNode_141b15580*& x, TaggedRBNode_141b15580*& xParent);
extern bool FUN_141b14d90(TaggedRBNode_141b15580** rootPtr, TaggedRBNode_141b15580*& x, TaggedRBNode_141b15580*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_141b15580(TaggedRBNode_141b15580* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_141b15580** rootPtr = node->rootPtr;
    TaggedRBNode_141b15580* x;
    TaggedRBNode_141b15580* xParent;
    TaggedRBNode_141b15580* y = node;
    TaggedRBNode_141b15580* cx;
    TaggedRBNode_141b15580* cp;

    TaggedRBNode_141b15580* left = node->left;
    TaggedRBNode_141b15580* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_141b15580* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_141b14c50(rootPtr, x, xParent);
            } else {
                done = FUN_141b14d90(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_141b15580

// @f4 0x141b158a0
namespace f4m_141b158a0 {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(int64_t* frequency);

extern float DAT_143845850;
extern float DAT_143845854;

void FUN_141b158a0()
{
    int64_t frequency;
    QueryPerformanceFrequency(&frequency);
    const float ticksPerMillisecond = static_cast<float>(frequency) * 0.001f;
    const float millisecondsPerTick = 1.0f / ticksPerMillisecond;
    DAT_143845850 = ticksPerMillisecond;
    DAT_143845854 = millisecondsPerTick;
}
}   // namespace f4m_141b158a0

// @f4 0x141b158f0
namespace f4m_141b158f0 {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* count);

// src: Windows import (QueryPerformanceCounter); the current performance counter. Name unknown.
long long FUN_141b158f0()
{
    long long count = 0;
    QueryPerformanceCounter(&count);
    return count;
}
}   // namespace f4m_141b158f0

// @f4 0x141b15920
namespace f4m_141b15920 {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* freq);
extern "C" float DAT_142c48d60;
extern "C" float DAT_142c4b194;
extern "C" float DAT_143845850;
extern "C" float DAT_143845854;

extern "C" void* FUN_141b15920(void* self)
{
    long long freq;
    QueryPerformanceFrequency(&freq);
    float xmm1 = static_cast<float>(freq);
    xmm1 = xmm1 * DAT_142c4b194;
    float xmm0 = DAT_142c48d60 / xmm1;
    DAT_143845850 = xmm1;
    DAT_143845854 = xmm0;
    return self;
}
}   // namespace f4m_141b15920

// @f4 0x141b15970
namespace f4m_141b15970 {
// Does nothing (an empty override or callback).
void FUN_141b15970()
{
}
}   // namespace f4m_141b15970

// @f4 0x141b15980
namespace f4m_141b15980 {
extern "C" void* DAT_142e0ae68;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* section);

struct BSThread_141b15980 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

extern "C" BSThread_141b15980* FUN_141b15980(BSThread_141b15980* self)
{
    self->vtable = &DAT_142e0ae68;
    InitializeCriticalSection(&self->unk08);
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    return self;
}
}   // namespace f4m_141b15980

// @f4 0x141b159c0
namespace f4m_141b159c0 {
extern "C" void* DAT_142e0ae68;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);

struct BSThread_141b159c0 {
    void* vtable;
    uint8_t unk08[0x28];
    void* handle;
    uint8_t unk38[0x10];
    uint8_t flag48;
};

extern "C" void FUN_141b159c0(BSThread_141b159c0* self)
{
    self->vtable = &DAT_142e0ae68;
    if (self->handle != nullptr) {
        self->flag48 = 0;
        EnterCriticalSection(&self->unk08);
        CloseHandle(self->handle);
        self->handle = nullptr;
        LeaveCriticalSection(&self->unk08);
    }
    DeleteCriticalSection(&self->unk08);
}
}   // namespace f4m_141b159c0

// @f4 0x141b15a30
namespace f4m_141b15a30 {
extern "C" __declspec(dllimport) void* __stdcall GetCurrentThread(void);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* attrs, unsigned long long stackSize, unsigned long (__stdcall* start)(void*), void* param, unsigned long flags, unsigned long* threadId);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int priority);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* thread);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

unsigned long __stdcall FUN_141b15bd0(void* param);

struct ScopedMemoryContext_141b15a30
{
    explicit ScopedMemoryContext_141b15a30(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141b15a30() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSCriticalSection_141b15a30
{
    char data[0x28];
};

class BSThread
{
public:
    enum StackSize { STACK_DEFAULT = 0 };

    virtual ~BSThread();

    // src: PC_PDB_2019 0x141b15a30
    bool Initialize(StackSize aeStackSize, const char* apName);

    BSCriticalSection_141b15a30 CriticalSection;    // 0x08
    void* m_ThreadHandle;                           // 0x30
    void* m_ParentHandle;                           // 0x38
    unsigned int m_ThreadID;                        // 0x40
    unsigned int m_ParentID;                        // 0x44
    volatile bool bThreadIsActive;                  // 0x48
};

bool BSThread::Initialize(StackSize aeStackSize, const char* apName)
{
    ScopedMemoryContext_141b15a30 context(0);
    bool result = m_ThreadHandle == 0;
    if (result)
    {
        m_ParentHandle = GetCurrentThread();
        m_ParentID = GetCurrentThreadId();
        m_ThreadHandle = CreateThread(0, aeStackSize, FUN_141b15bd0, this, 4, (unsigned long*)&m_ThreadID);
        EnterCriticalSection(&CriticalSection);
        if (m_ThreadHandle)
            SetThreadPriority(m_ThreadHandle, -1);
        bThreadIsActive = true;
        ResumeThread(m_ThreadHandle);
        LeaveCriticalSection(&CriticalSection);
    }
    return result;
}
}   // namespace f4m_141b15a30

// @f4 0x141b15b20
namespace f4m_141b15b20 {
// A critical section, as the Windows API lays it out.  src: Win32
struct CriticalSection {
    void* debugInfo;               // 0x00
    long lockCount;                // 0x08
    long recursionCount;           // 0x0c
    void* owningThread;            // 0x10
    void* lockSemaphore;           // 0x18
    unsigned long long spinCount;  // 0x20
};

// Takes the critical section.  src: Win32
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* section);

// Releases the critical section.  src: Win32
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* section);

// Closes the handle.  src: Win32
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

// The object that owns a lock and a handle.  src: reasoned name
struct LockedHandle {
    uint8_t pad00[0x08];       // 0x00
    CriticalSection section;   // 0x08
    void* handle;              // 0x30
    uint8_t pad38[0x10];       // 0x38
    uint8_t field48;           // 0x48
};

// Closes the handle under the lock when one is open.
// src: reasoned name
void LockedHandle_Close(LockedHandle* self)
{
    if (self->handle != NULL) {
        self->field48 = 0;

        EnterCriticalSection(&self->section);
        CloseHandle(self->handle);
        self->handle = NULL;
        LeaveCriticalSection(&self->section);
    }
}
}   // namespace f4m_141b15b20

// @f4 0x141b15b70
namespace f4m_141b15b70 {
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitThread(unsigned long exitCode);

// src: Windows import (ExitThread); ends the calling thread with the code. Name unknown.
void FUN_141b15b70(void* unused, unsigned long exitCode)
{
    ExitThread(exitCode);
}
}   // namespace f4m_141b15b70

// @f4 0x141b15b90
namespace f4m_141b15b90 {
// Does nothing (an empty override or callback).
void FUN_141b15b90()
{
}
}   // namespace f4m_141b15b90

// @f4 0x141b15ba0
namespace f4m_141b15ba0 {
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int priority);

// src: reasoned layout: the thread handle at +0x30
struct Thread_141b15ba0 {
    char unk00[0x30];
    void* handle;  // 30
};

// src: Windows import (SetThreadPriority); sets the thread priority when the thread exists. Name unknown.
void FUN_141b15ba0(const Thread_141b15ba0* thread, int priority)
{
    void* handle = thread->handle;
    if (handle) {
        SetThreadPriority(handle, priority);
    }
}
}   // namespace f4m_141b15ba0

// @f4 0x141b15bc0
namespace f4m_141b15bc0 {
// Does nothing (an empty override or callback).
void FUN_141b15bc0()
{
}
}   // namespace f4m_141b15bc0

// @f4 0x141b15bd0
namespace f4m_141b15bd0 {
void FUN_141b1cfb0();

void FUN_141b15bd0(void)
{
    FUN_141b1cfb0();
    return;
}
}   // namespace f4m_141b15bd0

// @f4 0x141b15be0
namespace f4m_141b15be0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x27];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    unsigned char m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e0ae68[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);

Object* FUN_141b15be0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e0ae68;
    if (apArg1->m30 != 0)
    {
        apArg1->m48 = 0;
        EnterCriticalSection(&apArg1->m8);
        CloseHandle(apArg1->m30);
        apArg1->m30 = 0;
        LeaveCriticalSection(&apArg1->m8);
    }
    DeleteCriticalSection(&apArg1->m8);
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
}   // namespace f4m_141b15be0

// @f4 0x141b15ca0
namespace f4m_141b15ca0 {
struct Object;
struct Owner;
Owner* FUN_141b16520(Object* object);
void FUN_141b165d0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_141b15ca0(Object* object)
{
    FUN_141b165d0(FUN_141b16520(object), object);
}
}   // namespace f4m_141b15ca0

// @f4 0x141b15cd0
namespace f4m_141b15cd0 {
struct Object;
struct Owner;
Owner* FUN_141b16520(Object* object);
void FUN_141b167b0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_141b15cd0(Object* object)
{
    FUN_141b167b0(FUN_141b16520(object), object);
}
}   // namespace f4m_141b15cd0

// @f4 0x141b15d70
namespace f4m_141b15d70 {
// Does nothing (an empty override or callback).
void FUN_141b15d70()
{
}
}   // namespace f4m_141b15d70

// @f4 0x141b15d80
namespace f4m_141b15d80 {
void FUN_141b15d80(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15d80

// @f4 0x141b15da0
namespace f4m_141b15da0 {
// FUN_141b15da0: a variadic function that does nothing with its arguments.  src: reasoned name (placeholder kept)
void FUN_141b15da0(void* first, void* second, ...)
{
}
}   // namespace f4m_141b15da0

// @f4 0x141b15dc0
namespace f4m_141b15dc0 {
void FUN_141b15dc0(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15dc0

// @f4 0x141b15de0
namespace f4m_141b15de0 {
void FUN_141b15de0(int a, int b, int c, ...)
{
}
}   // namespace f4m_141b15de0

// @f4 0x141b15df0
namespace f4m_141b15df0 {
// Does nothing (an empty override or callback).
void FUN_141b15df0()
{
}
}   // namespace f4m_141b15df0

// @f4 0x141b15e00
namespace f4m_141b15e00 {
void FUN_141b15e00(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e00

// @f4 0x141b15e20
namespace f4m_141b15e20 {
void FUN_141b15e20(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e20

// @f4 0x141b15e40
namespace f4m_141b15e40 {
void FUN_141b15e40(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e40

// @f4 0x141b15e60
namespace f4m_141b15e60 {
void FUN_141b15e60(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e60

// @f4 0x141b15e80
namespace f4m_141b15e80 {
void FUN_141b15e80(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15e80

// @f4 0x141b15ea0
namespace f4m_141b15ea0 {
void FUN_141b15ea0(const char* apFormat, ...)
{
}
}   // namespace f4m_141b15ea0

// @f4 0x141b15ec0
namespace f4m_141b15ec0 {
// Reasoned: a logging function compiled out (its arguments are ignored).
void FUN_141b15ec0(void* context, const char* format, ...)
{
}
}   // namespace f4m_141b15ec0

// @f4 0x141b15ee0
namespace f4m_141b15ee0 {
// Does nothing (an empty override or callback).
void FUN_141b15ee0()
{
}
}   // namespace f4m_141b15ee0

// @f4 0x141b15ef0
namespace f4m_141b15ef0 {
// A writable table of bytes, one per slot.
extern unsigned char DAT_145b5b720[];

// Stores a_value in slot a_slot of the table.
void FUN_141b15ef0(int a_slot, unsigned char a_value)
{
	DAT_145b5b720[a_slot] = a_value;
}
}   // namespace f4m_141b15ef0

// @f4 0x141b15f10
namespace f4m_141b15f10 {
// A writable table of bytes, one per slot.
extern unsigned char DAT_145b5b720[];

// Returns the byte in slot a_slot of the table.
unsigned char FUN_141b15f10(int a_slot)
{
	return DAT_145b5b720[a_slot];
}
}   // namespace f4m_141b15f10

// @f4 0x141b15f30
namespace f4m_141b15f30 {
extern uint8_t DAT_145b5b718;

// Sets the global value.
void FUN_141b15f30(uint8_t value)
{
    DAT_145b5b718 = value;
}
}   // namespace f4m_141b15f30

// @f4 0x141b15f40
namespace f4m_141b15f40 {
extern __declspec(thread) unsigned int DAT_146a8c9c4;

// src: reasoned; stores the thread-local value. Name unknown.
void FUN_141b15f40(unsigned int value)
{
    DAT_146a8c9c4 = value;
}
}   // namespace f4m_141b15f40

// @f4 0x141b15f70
namespace f4m_141b15f70 {
extern __declspec(thread) unsigned int DAT_146a8c9c4;

// src: reasoned; the thread-local value. Name unknown.
unsigned int FUN_141b15f70()
{
    return DAT_146a8c9c4;
}
}   // namespace f4m_141b15f70

// @f4 0x141b15fa0
namespace f4m_141b15fa0 {
extern void* DAT_143845860[];

void* FUN_141b15fa0(int32_t index)
{
    return DAT_143845860[index];
}
}   // namespace f4m_141b15fa0

// @f4 0x141b15fc0
namespace f4m_141b15fc0 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* s1, const char* s2);
extern "C" char* DAT_143845860;

extern "C" uint32_t FUN_141b15fc0(const char* name)
{
    uint32_t index = 0;
    char** table = &DAT_143845860;
    do {
        if (_stricmp(*table, name) == 0) {
            break;
        }
        ++index;
        ++table;
    } while (index < 0x22);
    return index;
}
}   // namespace f4m_141b15fc0
