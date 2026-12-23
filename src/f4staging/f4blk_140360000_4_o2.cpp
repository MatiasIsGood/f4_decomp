// src/f4staging/f4blk_140360000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>

// @f4 0x140364000
namespace f4m_140364000 {
void FUN_141b41e40(void* apThis, void* apArg);

void** FUN_140364000(void** apThis, void** apOther, void* apArg)
{
	apThis[0] = *apOther;
	*apOther = 0;
	FUN_141b41e40(apThis + 1, apArg);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace f4m_140364000

// @f4 0x140364390
namespace f4m_140364390 {
void FUN_141b59d90(void*, void*, int);

void* FUN_140364390(void* apArg1, void* apArg2)
{
    FUN_141b59d90(apArg1, apArg2, 0x1000);
    return apArg1;
}
}   // namespace f4m_140364390

// @f4 0x140364430
namespace f4m_140364430 {
uint64_t FUN_141ca4d50();
uint64_t FUN_140363050(uint64_t);

extern unsigned char DAT_142c82798[];
extern unsigned char DAT_142c82768[];

uint64_t FUN_140364430(uint64_t arg1)
{
    FUN_141ca4d50();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c82798);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = reinterpret_cast<uintptr_t>(DAT_142c82768);
    if (!(arg1 + 0x100 == 0)) {
        FUN_140363050(arg1 + 0x100);
        *reinterpret_cast<uint64_t*>(arg1 + 0xe500) = arg1 + 0x100;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0xe500) = 0;
    return arg1;
}
}   // namespace f4m_140364430

// @f4 0x1403644a0
namespace f4m_1403644a0 {
extern uint32_t DAT_145c0c3f8;
extern uint32_t DAT_145c0c3fc;
extern uint32_t DAT_145c0c400;

int32_t FUN_14036a690(uint32_t a);
bool FUN_141b83b20(bool a);
void FUN_1403694a0(void* a, void* b, void* c);

struct Pair {
    uint64_t a;
    uint32_t lo;
    uint32_t hi;
};

namespace BGSCombinedCellGeometryDB {
namespace CDX {

class PsgBatchIter {
public:
    virtual void Dummy();
    PsgBatchIter(const Pair* src, void* p1, void* p2);

    Pair first;
    Pair second;
    void* ptr1;
    void* ptr2;
    bool flag;
};

static inline void InitPair(Pair* p, const Pair* src)
{
    p->a = (src->a & ~0x7fULL) | FUN_14036a690(DAT_145c0c3fc);
    *(uint64_t*)((uint8_t*)p + 8) = ((uint64_t)DAT_145c0c400 << 32) | DAT_145c0c3f8;
}

static inline void CopyPair(Pair* dst, const Pair* src)
{
    dst->a = src->a;
    *(uint64_t*)((uint8_t*)dst + 8) = *(const uint64_t*)((const uint8_t*)src + 8);
}

PsgBatchIter::PsgBatchIter(const Pair* src, void* p1, void* p2)
{
    InitPair(&first, src);
    CopyPair(&second, &first);
    ptr1 = p1;
    ptr2 = p2;
    flag = FUN_141b83b20(true);
    FUN_1403694a0(ptr1, ptr2, &first);
}

}
}
}   // namespace f4m_1403644a0

// @f4 0x140364580
namespace f4m_140364580 {
extern "C" void FUN_141b6f0e0(void* self, const char* str);
extern "C" char DAT_142c4bb83;

struct Cls_140364580 {
    uint8_t unk00[0xc];
    uint8_t unk0c[0xc];
    uint8_t unk18[0xc];
    uint8_t unk24[0xc];
};

extern "C" Cls_140364580* FUN_140364580(Cls_140364580* self)
{
    FUN_141b6f0e0(self, ".dds");
    FUN_141b6f0e0(self->unk0c, ".ddx");
    FUN_141b6f0e0(self->unk18, ".btx");
    FUN_141b6f0e0(self->unk24, &DAT_142c4bb83);
    return self;
}
}   // namespace f4m_140364580

// @f4 0x1403645d0
namespace f4m_1403645d0 {
extern const void* const DAT_142c82810[];
extern uint8_t* FUN_141b15980(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeBGSCombinedCellGeometryDBUnpackerThread(uint8_t* fields) {
    FUN_141b15980(fields);
    *reinterpret_cast<const void* const**>(fields) = DAT_142c82810;
    *reinterpret_cast<uint64_t*>(fields + 0x50) = 0;
    return fields;
}
}   // namespace f4m_1403645d0

// @f4 0x140364710
namespace f4m_140364710 {
extern "C" void FUN_141b15980(void* self);
extern "C" void FUN_140364600(void* self);
extern "C" void FUN_141b15a30(void* self, uint32_t a, const char* name);
extern "C" void FUN_141b15ba0(void* self, uint32_t a);
extern "C" void* DAT_1458e3f90;
extern "C" void* DAT_142c82810;

struct Cls_140364710 {
    uint8_t unk00[8];
    uint8_t unk08[0x78];
    uint8_t unk80[0x58];
};

extern "C" Cls_140364710* FUN_140364710(Cls_140364710* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    DAT_1458e3f90 = self;
    FUN_141b15980(rbx);
    uint8_t* rsi = reinterpret_cast<uint8_t*>(self) + 0x80;
    *reinterpret_cast<void**>(rbx) = &DAT_142c82810;
    *reinterpret_cast<void**>(rbx + 0x50) = nullptr;
    FUN_140364600(rsi);
    uint8_t* rbp = rbx + 0x58;
    if (rbx != rbp) {
        do {
            *reinterpret_cast<void**>(rbx + 0x50) = rsi;
            FUN_141b15a30(rbx, 0x10000, "UnpackTrishapeThread");
            FUN_141b15ba0(rbx, 0);
            rbx += 0x58;
        } while (rbx != rbp);
    }
    return self;
}
}   // namespace f4m_140364710

// @f4 0x1403647d0
namespace f4m_1403647d0 {
// The QueuedFile base (vtable ??_7QueuedFile@@6B@ installed by its teardown FUN_141ca7c70): a reference-counted
// object at +0x48 and an owned allocation at +0x50 are the fields that teardown names.
class QueuedFile
{
public:
	virtual ~QueuedFile();

	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_object;   // 48
	void* m_buffer;   // 50
	void* m_unk58;
};

void FUN_141ca7c70(QueuedFile* a_file);

// The member at +0x60 (0x28 bytes), torn down by FUN_141b6d090.
struct QueuedFileMember60
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// The member at +0x88 (0x38 bytes), cleared by FUN_1403684f0.
struct QueuedFileMember88
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
};

// The member at +0xc0, whose teardown FUN_141b10fc0 does nothing.
struct QueuedFileMemberC0
{
	void* m_unk00;
};

void FUN_1403684f0(QueuedFileMember88* a_member, bool a_release);
void FUN_141b10fc0(QueuedFileMemberC0* a_member);
void FUN_141b6d090(QueuedFileMember60* a_member);

// The block at +0x60: three members, cleared and torn down together.
struct QueuedFileParts
{
	QueuedFileMember60 m_member60;   // 00
	QueuedFileMember88 m_member88;   // 28
	QueuedFileMemberC0 m_memberC0;   // 60

	void Teardown()
	{
		FUN_1403684f0(&m_member88, true);
		FUN_141b10fc0(&m_memberC0);
		FUN_141b6d090(&m_member60);
	}
};

class QueuedFile_1403647d0 : public QueuedFile
{
public:
	QueuedFileParts m_parts;   // 60

	void FUN_1403647d0();
};

// Teardown: clears the member at +0x88, tears down the members at +0xc0 and +0x60, then the QueuedFile base.
void QueuedFile_1403647d0::FUN_1403647d0()
{
	m_parts.Teardown();
	FUN_141ca7c70(this);
}
}   // namespace f4m_1403647d0

// @f4 0x140364820
namespace f4m_140364820 {
void FUN_1403684f0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_140364820(void* apArg1)
{
    FUN_1403684f0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_140364820

// @f4 0x140364870
namespace f4m_140364870 {
struct Node_140364870 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_140364870* next;
    };
    uint32_t count;
};

struct Tree_140364870;
extern "C" void FUN_140360440(Tree_140364870* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_140364870* self, void* node);
extern "C" void FUN_141b13890(Tree_140364870* self);

struct Tree_140364870 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_140364870* root;
    Node_140364870* freeList;

    void FUN_140364870();
};

void Tree_140364870::FUN_140364870() {
    Node_140364870* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_140360440(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_140360440(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_140364870* cur = freeList; cur != nullptr; ) {
        Node_140364870* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_140364870

// @f4 0x140364a00
namespace f4m_140364a00 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);
void FUN_141b13890(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void FUN_140364a00(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        FUN_141b138c0(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    FUN_141b13890(queue);
}
}   // namespace f4m_140364a00

// @f4 0x140364b20
namespace f4m_140364b20 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);
void FUN_141b13890(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void FUN_140364b20(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        FUN_141b138c0(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    FUN_141b13890(queue);
}
}   // namespace f4m_140364b20

// @f4 0x140364c40
namespace f4m_140364c40 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);
struct RefObj_140364c40 {
    virtual void ReleaseThis(uint32_t flags) = 0;
    uint8_t pad08[0x28];
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis(1);
        return r;
    }
};
struct SmartPtr_140364c40 {
    RefObj_140364c40* ptr;
    ~SmartPtr_140364c40() { if (ptr) ptr->DecRef(); }
};
struct Item_140364c40 {
    uint64_t pad00[2];
    SmartPtr_140364c40 obj;
};
struct Page_140364c40 { Item_140364c40 items[32]; Page_140364c40* next; };
struct ChunkQueue_140364c40 {
    uint64_t unk00; Page_140364c40* head; Page_140364c40** tailNext; Page_140364c40* tail;
    Page_140364c40* freeList; Item_140364c40* headPtr; Item_140364c40* curItem; uint32_t count;
    void PopFront() {
        Page_140364c40* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, head); head = next;
    }
    ~ChunkQueue_140364c40();
};

// Releases remaining queued smart-pointer items and frees active and free-list pages.
// src: reasoned name
ChunkQueue_140364c40::~ChunkQueue_140364c40() {
    while (count != 0) { curItem->~Item_140364c40(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_140364c40* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_140364c40

// @f4 0x140364d90
namespace f4m_140364d90 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj_140364e60
{
public:
    virtual ~RefObj_140364e60();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry_140364e60
{
    void* key;
    RefObj_140364e60* value;
    Entry_140364e60* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table_140364e60
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry_140364e60* pTable;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void FUN_14036c040(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);
void FUN_141b0f2e0(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void FUN_140364d90(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                FUN_14036c040(pEntry, &pEntry->value);
                RefObj_140364e60* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace f4m_140364d90

// @f4 0x140364e60
namespace f4m_140364e60 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj_140364e60
{
public:
    virtual ~RefObj_140364e60();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry_140364e60
{
    void* key;
    RefObj_140364e60* value;
    Entry_140364e60* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table_140364e60
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry_140364e60* pTable;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void FUN_14036c050(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);
void FUN_141b0f2e0(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void FUN_140364e60(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                FUN_14036c050(pEntry, &pEntry->value);
                RefObj_140364e60* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace f4m_140364e60
