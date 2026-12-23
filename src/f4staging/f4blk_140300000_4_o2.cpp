// src/f4staging/f4blk_140300000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140304000
namespace f4m_140304000 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESBoundObject*, BSSimpleList<BGSStaticCollection::REF_COL_DATA>*>: one slot of the hash table.
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry {
    void* key;
    void* value;
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject*, BSSimpleList<BGSStaticCollection::REF_COL_DATA>*>>
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140304000(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryAllocator::FUN_140304000(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry), 0, false);
}
}   // namespace f4m_140304000

// @f4 0x140304050
namespace f4m_140304050 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140304050(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140304050

// @f4 0x140304100
namespace f4m_140304100 {
extern "C" void FUN_140302b90(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140304100(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_140302b90(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140304100

// @f4 0x140304170
namespace f4m_140304170 {
struct RefBase_140304170 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140304170 {
    RefBase_140304170* obj;
};
struct Elem16_140304170 {
    RefBase_140304170* obj;
    uint64_t unk08;
};

struct ScrapArr_140304170 {
    Elem16_140304170* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_140304170(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140304170::FUN_140304170(bool freeMem) {
    Elem16_140304170* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_140304170

// @f4 0x1403041f0
namespace f4m_1403041f0 {
// Reference-counted render shape: vtable at offset 0, intrusive count at offset 8 // src: PDB 1.10.155
struct BSTriShape
{
    virtual void FirstVirtual() {}
    virtual void ReleaseRef() {}
    long uiRefCount;
};

// BSTArrayHeapAllocator::Deallocate // src: PDB 1.10.155
struct ShapeArray;
void FUN_141b111f0(ShapeArray* apArray);

// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct ShapeArray
{
    BSTriShape** pBuffer;
    unsigned __int64 reserved;
    unsigned int iSize;
};

// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator>::Clear // src: PDB 1.10.155
void FUN_1403041f0(ShapeArray* this_, bool abFreeMemory)
{
    BSTriShape** pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                BSTriShape* pObject = *pBuffer;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->uiRefCount);
                    if (oldCount == 0)
                        pObject->ReleaseRef();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            FUN_141b111f0(this_);
        this_->iSize = 0;
    }
}
}   // namespace f4m_1403041f0

// @f4 0x140304270
namespace f4m_140304270 {

class NiNode;
template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelDB> ModelHandle;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" ModelDB* DAT_1458cd0a0;

template <>
inline ModelHandle::~RHandleType() {
    ModelEntry* pEntry = this->pEntry;
    if (pEntry) {
        ModelDB* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140304270
template <>
void BSTArray<ModelHandle, BSTArrayHeapAllocator>::Clear(bool abFreeMemory) {
    ModelHandle* pData = (ModelHandle*)this->data;
    if (pData) {
        uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize; ++i)
            pData[i].~ModelHandle();
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140304270

// @f4 0x140304320
namespace f4m_140304320 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 32 pointers, then the link to the next page.
struct PointerQueuePage_140304320
{
	NiPointer<NiRefObject>      m_items[32];  // 000
	PointerQueuePage_140304320* m_next;       // 100
};

// A queue of reference-counted pointers kept in a chain of pages, with a list of spare pages for reuse.
struct PointerQueue_140304320
{
	void*                        unk00;       // 00
	PointerQueuePage_140304320*  m_frontPage; // 08
	PointerQueuePage_140304320** m_tailLink;  // 10
	PointerQueuePage_140304320*  m_backPage;  // 18
	PointerQueuePage_140304320*  m_freePages; // 20
	NiPointer<NiRefObject>*      m_back;      // 28
	NiPointer<NiRefObject>*      m_front;     // 30
	unsigned int                 m_count;     // 38

	void FUN_141b138c0(PointerQueuePage_140304320* a_page);

	void RemoveFrontPage(bool a_freeMemory)
	{
		PointerQueuePage_140304320* next = m_frontPage->m_next;
		if (m_frontPage == m_backPage) { m_back = 0; m_front = 0; m_tailLink = &m_frontPage; m_backPage = 0; }
		else { m_front = next->m_items; }
		if (a_freeMemory) { FUN_141b138c0(m_frontPage); }
		else { m_frontPage->m_next = m_freePages; m_freePages = m_frontPage; }
		m_frontPage = next;
	}

	void FUN_140304320(bool a_freeMemory);
};

// Empties the queue: releases every pointer front to back, returns each emptied page to the spare list (or frees it
// when a_freeMemory is set), then resets the queue and, when a_freeMemory is set, frees the spare pages too.
void PointerQueue_140304320::FUN_140304320(bool a_freeMemory)
{
	while (m_count) {
		m_front->Release();
		++m_front;
		if (m_front >= m_frontPage->m_items + 32) {
			RemoveFrontPage(a_freeMemory);
		}
		--m_count;
	}

	while (m_frontPage) {
		RemoveFrontPage(a_freeMemory);
	}

	m_backPage = 0;
	m_back = 0;
	m_front = 0;
	m_tailLink = &m_frontPage;

	if (a_freeMemory) {
		while (m_freePages) {
			PointerQueuePage_140304320* next = m_freePages->m_next;
			FUN_141b138c0(m_freePages);
			m_freePages = next;
		}
	}
}
}   // namespace f4m_140304320

// @f4 0x140304480
namespace f4m_140304480 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 32 pointers, then the link to the next page.
struct PointerQueuePage_140304480
{
	NiPointer<NiRefObject>      m_items[32];  // 000
	PointerQueuePage_140304480* m_next;       // 100
};

// A queue of reference-counted pointers kept in a chain of pages, with a list of spare pages for reuse.
struct PointerQueue_140304480
{
	void*                        unk00;       // 00
	PointerQueuePage_140304480*  m_frontPage; // 08
	PointerQueuePage_140304480** m_tailLink;  // 10
	PointerQueuePage_140304480*  m_backPage;  // 18
	PointerQueuePage_140304480*  m_freePages; // 20
	NiPointer<NiRefObject>*      m_back;      // 28
	NiPointer<NiRefObject>*      m_front;     // 30
	unsigned int                 m_count;     // 38

	void FUN_141b138c0(PointerQueuePage_140304480* a_page);

	void RemoveFrontPage(bool a_freeMemory)
	{
		PointerQueuePage_140304480* next = m_frontPage->m_next;
		if (m_frontPage == m_backPage) { m_back = 0; m_front = 0; m_tailLink = &m_frontPage; m_backPage = 0; }
		else { m_front = next->m_items; }
		if (a_freeMemory) { FUN_141b138c0(m_frontPage); }
		else { m_frontPage->m_next = m_freePages; m_freePages = m_frontPage; }
		m_frontPage = next;
	}

	void FUN_140304480(bool a_freeMemory);
};

// Empties the queue: releases every pointer front to back, returns each emptied page to the spare list (or frees it
// when a_freeMemory is set), then resets the queue and, when a_freeMemory is set, frees the spare pages too.
void PointerQueue_140304480::FUN_140304480(bool a_freeMemory)
{
	while (m_count) {
		m_front->Release();
		++m_front;
		if (m_front >= m_frontPage->m_items + 32) {
			RemoveFrontPage(a_freeMemory);
		}
		--m_count;
	}

	while (m_frontPage) {
		RemoveFrontPage(a_freeMemory);
	}

	m_backPage = 0;
	m_back = 0;
	m_front = 0;
	m_tailLink = &m_frontPage;

	if (a_freeMemory) {
		while (m_freePages) {
			PointerQueuePage_140304480* next = m_freePages->m_next;
			FUN_141b138c0(m_freePages);
			m_freePages = next;
		}
	}
}
}   // namespace f4m_140304480

// @f4 0x1403045e0
namespace f4m_1403045e0 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_1403045e0(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1403045e0

// @f4 0x140304730
namespace f4m_140304730 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue_140304730;
void FUN_140305410(SmartPointerQueue_140304730* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue_140304730
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void FUN_140304730(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue_140304730::FUN_140304730(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		FUN_140305410(this, a_flag);
	--m_count;
}
}   // namespace f4m_140304730

// @f4 0x140304790
namespace f4m_140304790 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue_140304790;
void FUN_140305490(SmartPointerQueue_140304790* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue_140304790
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void FUN_140304790(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue_140304790::FUN_140304790(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		FUN_140305490(this, a_flag);
	--m_count;
}
}   // namespace f4m_140304790

// @f4 0x1403047f0
namespace f4m_1403047f0 {
struct Page_1403047f0 {
    uint32_t items[32];
    Page_1403047f0* next;
};

struct ChunkQueue_1403047f0 {
    uint64_t unk00;
    Page_1403047f0* head;
    Page_1403047f0** tailNext;
    Page_1403047f0* tail;
    Page_1403047f0* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;
};

extern "C" void FUN_141b138c0(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem_1403047f0(ChunkQueue_1403047f0* q, bool freePages)
{
    q->curItem += 1;
    Page_1403047f0* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(cur) + 0x80)) {
        Page_1403047f0* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace f4m_1403047f0

// @f4 0x1403048a0
namespace f4m_1403048a0 {
// Stand-in pointee with an atomic refcount at +0x00 (lock-inc'd here).  src: reasoned
class RefCountedThing {
public:
    volatile long refCount;
};

// Stand-in owner of FUN_1403048a0.  src: reasoned (staging file, no RTTI for it yet)
class Holder {
public:
    uint8_t          unknown_00[0x1C0];
    RefCountedThing* field1C0;   // +0x1C0, refcounted pointer
    uint64_t         field1C8;   // +0x1C8, copied by the tail call

    void FUN_1403048a0(Holder* other);
};

// Placeholder callees (Q9 debt): bound by address, signatures inferred from this call site.
extern void FUN_1427d0450(Holder* holder);
extern void FUN_140305270(RefCountedThing* thing);
extern void FUN_1401957b0(void* destField, void* srcField);

void Holder::FUN_1403048a0(Holder* other)
{
    FUN_1427d0450(this);
    RefCountedThing* src = field1C0;
    RefCountedThing* old = other->field1C0;
    if (src != old) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        other->field1C0 = src;
        FUN_140305270(old);
    }
    return FUN_1401957b0(&other->field1C8, &field1C8);
}
}   // namespace f4m_1403048a0

// @f4 0x140304900
namespace f4m_140304900 {
extern uint8_t DAT_142c72df8[];
extern uint8_t DAT_142c73138[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_140324310(uint64_t);
void FUN_140052c50(uint64_t);

uint64_t * FUN_140304900(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)FUN_141b0efd0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0xb0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    FUN_140324310((uint64_t)(destination1));
    FUN_140052c50((uint64_t)(destination1 + 0xd));
    *destination1 = (uint64_t)DAT_142c72df8;
    *(uint8_t *)((int64_t)destination1 + 0x1a) = 0x25;
    destination1[0xd] = (uint64_t)DAT_142c73138;
    destination1[0x15] = 0;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_140304900

// @f4 0x140304990
namespace f4m_140304990 {
// The derived vtable of the created facade.  src: RTTI
extern "C" char DAT_142c732b8[];

// The memory manager's one-time construction flag.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;

// The engine memory manager singleton.  src: reasoned name
extern "C" char DAT_1438cc980[];

// Builds the memory manager on first use.  src: traced callee
extern "C" void FUN_141b0f450(void* manager, void* once);

// Allocates a block through the memory manager.  src: traced callee
extern "C" void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t align, bool flag);

// Initialises the new facade and copies the base from the source.
// src: traced callee
extern "C" void FUN_1427d04c0(void* facade);
extern "C" void FUN_1427d0450(void* self, void* facade, void* arg);

// Releases the replaced reference.  src: traced callee
extern "C" void FUN_140305270(void* object);

// Copies the second reference member.  src: traced callee
extern "C" void FUN_1401957b0(void* dest, void* source);

// A reference-counted object: the count leads the object.
// src: reasoned name
struct RefCounted {
    volatile long count;  // 0x00
};

// A facade owning two reference members at 0x1c0 and 0x1c8.  src: reasoned name
struct RootFacade {
    void* vtable;            // 0x000
    uint8_t pad08[0x1b8];    // 0x008
    void* field1c0;          // 0x1c0
    void* field1c8;          // 0x1c8
};

// Creates a copy of the facade and fills it from the source.
// src: reasoned name
RootFacade* RootFacade_Clone(RootFacade* self, void* arg)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    RootFacade* facade = (RootFacade*)FUN_141b0efd0(DAT_1438cc980, 0x1d0, 0x10, true);
    if (facade != NULL) {
        FUN_1427d04c0(facade);
        void*& vtable = facade->vtable;
        vtable = DAT_142c732b8;
        facade->field1c0 = NULL;
        facade->field1c8 = NULL;
    } else {
        facade = NULL;
    }

    FUN_1427d0450(self, facade, arg);

    void* source = self->field1c0;
    void* old = facade->field1c0;
    if (source != old) {
        if (source != NULL)
            _InterlockedIncrement(&((RefCounted*)source)->count);
        facade->field1c0 = source;
        FUN_140305270(old);
    }

    FUN_1401957b0(&facade->field1c8, &self->field1c8);
    return facade;
}
}   // namespace f4m_140304990

// @f4 0x140304a70
namespace f4m_140304a70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140304a70(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140304a70

// @f4 0x140304ac0
namespace f4m_140304ac0 {
struct Element96_140304ac0 { char bytes[0x60]; };
void FUN_140302b90(Element96_140304ac0* e);
struct Element96Array_140304ac0 { Element96_140304ac0* data; void DestroyRange(uint32_t index, uint32_t count); };
void Element96Array_140304ac0::DestroyRange(uint32_t index, uint32_t count) { Element96_140304ac0* p = data + index; for (uint32_t i = 0; i < count; i++) FUN_140302b90(&p[i]); }
}   // namespace f4m_140304ac0

// @f4 0x140304b00
namespace f4m_140304b00 {
// FUN_140304b00: destroys a run of entries of an array (from the given position, the given count): each entry's object
// pointer lets go of its reference. NiRefObject and NiPointer are private stand-ins with CommonLibF4's names
// (NiRefObject.h, NiSmartPointer.h); the array and its entries are in own words.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    T* _ptr;
};

struct ObjectEntry
{
    NiPointer<NiRefObject> object;
    uint8_t unknown008[0x8];
};

struct ObjectEntryArray
{
    void FUN_140304b00(uint32_t index, uint32_t count);

    ObjectEntry* data;
};

void ObjectEntryArray::FUN_140304b00(uint32_t index, uint32_t count)
{
    ObjectEntry* first = data + index;
    for (uint32_t i = 0; i < count; ++i)
        first[i].~ObjectEntry();
}
}   // namespace f4m_140304b00

// @f4 0x140304b50
namespace f4m_140304b50 {
struct RefCounted  // src: reasoned
{
	virtual ~RefCounted() {}
	virtual void DeleteThis() {}
	long refCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &refCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

template <typename T>
struct RefPtr  // src: reasoned
{
	T* ptr;

	~RefPtr()
	{
		if ( ptr )
		{
			ptr->DecRef();
		}
	}
};

template <typename T>
struct ArrayView  // src: reasoned
{
	T* data;

	void FUN_140304b50( uint32_t startIndex, uint32_t count );  // src: reasoned
};

template <typename T>
void ArrayView<T>::FUN_140304b50( uint32_t startIndex, uint32_t count )
{
	T* item = &data[startIndex];
	for ( uint32_t i = 0; i < count; ++i )
	{
		item->~T();
		++item;
	}
}

template void ArrayView< RefPtr<RefCounted> >::FUN_140304b50( uint32_t startIndex, uint32_t count );
}   // namespace f4m_140304b50

// @f4 0x140304ba0
namespace f4m_140304ba0 {
class NiNode;
template<class T> class NiPointer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource {
template<class Value, class Args> class Entry;
template<class Traits> class EntryDB;
template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
typedef EntryDB<BSModelDB::DBTraits> ModelDB;
typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;
template<class T> class EntryQueue {
    unsigned lock;
    T* head;
    T** tail;
public:
    void FUN_14000e6f0(T*) throw();
};
template<class T, unsigned Count> struct EntryBucketQueue {
    EntryQueue<T> Buckets[Count];
    volatile unsigned uiStep;
    void PushAbsolute(T* apEntry, unsigned step) {
        Buckets[step % Count].FUN_14000e6f0(apEntry);
    }
    void Push(T* apEntry, unsigned auiStepDelay) {
        PushAbsolute(apEntry, uiStep + auiStepDelay);
    }
};
template<> class EntryDB<BSModelDB::DBTraits> {
    unsigned char databaseInterface[0x100];
    unsigned char baseState[0x80];
    unsigned char ECache[0x80];
    unsigned char EStreamer[0x88500];
public:
    EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
};
}
extern BSResource::ModelDB* DAT_1458cd0a0;
extern bool FUN_141b6e100(BSResource::ModelEntry*) throw();

namespace BSResource {
template<class T, class DB> class RHandleType {
    T* pEntry;
public:
    ~RHandleType() {
        T* entry = pEntry;
        if (entry) {
            DB* db = DAT_1458cd0a0;
            if (FUN_141b6e100(entry)) {
                db->ReleaseQueue.Push(entry, 511);
            }
        }
    }
};
}
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::ModelDB> ModelHandle;
template<>
// src: PC_PDB_2019 0x140304ba0
void BSTArray<ModelHandle, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    ModelHandle* next = static_cast<ModelHandle*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ModelHandle();
}
}   // namespace f4m_140304ba0

// @f4 0x140304cc0
namespace f4m_140304cc0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140304cc0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140304cc0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140304cc0

// @f4 0x140304d20
namespace f4m_140304d20 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_140304d20(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140304d20

// @f4 0x140304dc0
namespace f4m_140304dc0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSStaticCollection factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSStaticCollectionFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x25);
}
}   // namespace f4m_140304dc0

// @f4 0x140304dd0
namespace f4m_140304dd0 {
struct Object_140304dd0
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_140304dd0(const Object_140304dd0* object)
{
    return object->value;
}
}   // namespace f4m_140304dd0

// @f4 0x140304de0
namespace f4m_140304de0 {
// Returns the object itself.
void* FUN_140304de0(void* self) { return self; }
}   // namespace f4m_140304de0

// @f4 0x140304df0
namespace f4m_140304df0 {
// BSTScatterTableEntry<TESBoundObject*, BSSimpleList<BGSStaticCollection::REF_COL_DATA>*>: one slot of the hash table.
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry {
    void* key;
    void* value;
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* next;
};

// BSTScatterTableKernel for keys TESBoundObject* and values BSSimpleList<BGSStaticCollection::REF_COL_DATA>*: the counts of a hash table.
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* FUN_140304df0(TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryKernel::FUN_140304df0(TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* entries)
{
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140304df0

// @f4 0x140304e60
namespace f4m_140304e60 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSStaticCollection factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSStaticCollectionFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace f4m_140304e60

// @f4 0x140304e70
namespace f4m_140304e70 {
struct Object_140304e70
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_140304e70(const Object_140304e70* object)
{
    return object->value;
}
}   // namespace f4m_140304e70

// @f4 0x140304e80
namespace f4m_140304e80 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSStaticCollection factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSStaticCollectionFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x45);
}
}   // namespace f4m_140304e80

// @f4 0x140304e90
namespace f4m_140304e90 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_140304e90(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140304e90

// @f4 0x140304eb0
namespace f4m_140304eb0 {
// src: reasoned name

extern unsigned char DAT_1458e3120[];

void* FUN_140304eb0()
{
    return DAT_1458e3120;
}
}   // namespace f4m_140304eb0

// @f4 0x140304ec0
namespace f4m_140304ec0 {
struct Obj {
    char m_pad_0x0[0xac];
    float m_value;
};

float FUN_140304ec0(Obj* self) { return self->m_value; }
}   // namespace f4m_140304ec0

// @f4 0x140304ed0
namespace f4m_140304ed0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140304ed0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140304ed0

// @f4 0x140304f40
namespace f4m_140304f40 {
struct DispatchView140304f40 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void FUN_141b10d50(void* storage, const DispatchView140304f40* view, uint32_t index, uint32_t width);

void FUN_140304f40(void* self, uint32_t index)
{
    DispatchView140304f40 view = { DAT_142c4a948, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_140304f40

// @f4 0x140304fa0
namespace f4m_140304fa0 {
class BGSStaticCollection
{
public:
    class RootFacade;
};

BGSStaticCollection::RootFacade* FUN_140304fa0(BGSStaticCollection::RootFacade* self)
{
    return self;
}
}   // namespace f4m_140304fa0

// @f4 0x140304fb0
namespace f4m_140304fb0 {
// Virtual slot 68 of BGSStaticCollection::RootFacade: always reports zero.
int FUN_140304fb0()
{
    return 0;
}
}   // namespace f4m_140304fb0

// @f4 0x140304fc0
namespace f4m_140304fc0 {
// Virtual slot 69 of BGSStaticCollection::RootFacade: a no-op that returns 0.
int FUN_140304fc0() { return 0; }
}   // namespace f4m_140304fc0

// @f4 0x140304fd0
namespace f4m_140304fd0 {
class BGSStaticCollection
{
public:
    class RootFacade;
};

int FUN_140304fd0(const BGSStaticCollection::RootFacade*)
{
    return 0;
}
}   // namespace f4m_140304fd0

// @f4 0x140304fe0
namespace f4m_140304fe0 {
void FUN_140304fe0()
{
}
}   // namespace f4m_140304fe0

// @f4 0x140304ff0
namespace f4m_140304ff0 {
void* FUN_140304ff0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140304ff0
