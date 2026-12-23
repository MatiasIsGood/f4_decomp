// src/f4staging/f4blk_141ba0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <float.h>

// @f4 0x141ba6000
namespace f4m_141ba6000 {
uint64_t FUN_141ba62a0();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint32_t FUN_141ba6000(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult161 = FUN_141ba62a0();
    if (!(callResult161 == 0)) {
        const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(callResult161) = value261;
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value321 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value321)->value);
        }
        *reinterpret_cast<uint64_t*>(callResult161) = value321;
    }
    const uint32_t value471 = *reinterpret_cast<const uint32_t*>(arg1 + 0x30);
    return (value471 - 1);
}
}   // namespace f4m_141ba6000

// @f4 0x141ba6040
namespace f4m_141ba6040 {
struct RefObj_141ba6040 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_141ba6040 {
    RefObj_141ba6040* ptr;
    ~QueueElem_141ba6040() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_141ba6040 {
    QueueElem_141ba6040 items[256];
    QueuePage_141ba6040* next;
};

struct PagedQueue_141ba6040 {
    QueuePage_141ba6040* headPage;
    QueuePage_141ba6040** tailNextPtr;
    QueuePage_141ba6040* tailPage;
    QueuePage_141ba6040* freePages;
    QueueElem_141ba6040* writePtr;
    QueueElem_141ba6040* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_141ba6040* queue, QueuePage_141ba6040* page);

inline void PagedQueue_141ba6040::ReleaseHeadPage(bool freeMem) {
    QueuePage_141ba6040* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_141ba6040(PagedQueue_141ba6040* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_141ba6040();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_141ba6040* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_141ba6040

// @f4 0x141ba6190
namespace f4m_141ba6190 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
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

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEA10
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEA10*  m_next;        // 800
};

struct PointerQueueEA10_141ba6190;

void FUN_141ba6220(PointerQueueEA10_141ba6190* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; FUN_141ba6190 drops the front entry.
struct PointerQueueEA10_141ba6190
{
	PointerQueuePageEA10*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void FUN_141ba6190(bool a_arg);
};

void PointerQueueEA10_141ba6190::FUN_141ba6190(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		FUN_141ba6220(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_141ba6190

// @f4 0x141ba6220
namespace f4m_141ba6220 {
struct QueuePage2048141ba6220 {
    void* entries[256];
    QueuePage2048141ba6220* next;
};

struct PagedPointerQueue2048141ba6220 {
    QueuePage2048141ba6220* first;
    QueuePage2048141ba6220** tailLink;
    QueuePage2048141ba6220* last;
    QueuePage2048141ba6220* recycled;
    void** writeCursor;
    QueuePage2048141ba6220* readPage;
};

void FUN_141b137e0(PagedPointerQueue2048141ba6220* queue, QueuePage2048141ba6220* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_141ba6220(PagedPointerQueue2048141ba6220* queue, bool releaseMemory)
{
    QueuePage2048141ba6220* page = queue->first;
    QueuePage2048141ba6220* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        FUN_141b137e0(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048141ba6220* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_141ba6220

// @f4 0x141ba62a0
namespace f4m_141ba62a0 {
extern "C" void* FUN_141b13790(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_141ba62a0(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b13790(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_141ba62a0

// @f4 0x141ba6330
namespace f4m_141ba6330 {
class DispatchInterface141ba6330_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141ba6330_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141ba6330(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141ba6330_2b*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141ba6330_49*>(value5)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141ba6330

// @f4 0x141ba63a0
namespace f4m_141ba63a0 {
struct SaveStream
{
    virtual void Close();
    virtual bool IsOpen() const;
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual void Seek(size_t position);
    virtual size_t Read(void* destination, size_t size);
    virtual size_t Write(const void* source, uint32_t size);

    size_t bytesWritten;

    void WriteValue(const uint32_t& value)
    {
        bytesWritten += Write(&value, sizeof(value));
    }
};

struct SaveContext
{
    SaveStream* GetStream()
    {
        return *reinterpret_cast<SaveStream**>(reinterpret_cast<uint8_t*>(this) + 0x3a0);
    }
};

struct SavedPair
{
    uint32_t first;
    uint32_t second;
};

void FUN_141ba63a0(const SavedPair* pair, SaveContext* context)
{
    context->GetStream()->WriteValue(pair->first);
    context->GetStream()->WriteValue(pair->second);
}
}   // namespace f4m_141ba63a0

// @f4 0x141ba6400
namespace f4m_141ba6400 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141ba6400(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141ba6400

// @f4 0x141ba6410
namespace f4m_141ba6410 {
class NiObject;
class NiCloningProcess;
class NiNode;
class BSGeometry;

extern "C" void FUN_141b10830(unsigned int&, unsigned __int64, unsigned int);

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        FUN_141b10830(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if ((pEntry && pEntry->pNext)) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name).  Only the slots this function calls are named (RTTI casts).
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;   // slot 2
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();               // slot 4
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();       // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);   // slot 26
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction37();
    virtual void VirtualFunction36();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);

    __forceinline void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1 == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            if (kPtr.m_pObject) {
                kPtr.m_pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (pOld) {
                (pOld)->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class NiObjectNET : public NiObject {
};

// src: PC_PDB_2019 (class and member names)
class NiTimeController : public NiObject {
public:
    void CopyMembers(NiTimeController* pkDest, NiCloningProcess& kCloning);

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

// src: PC_PDB_2019 0x141ba6410
void NiTimeController::CopyMembers(NiTimeController* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;
    pkDest->m_fFrequency = m_fFrequency;
    pkDest->m_fPhase = m_fPhase;
    pkDest->m_fLoKeyTime = m_fLoKeyTime;
    pkDest->m_fHiKeyTime = m_fHiKeyTime;
    pkDest->m_fStartTime = m_fStartTime;
    pkDest->m_fLastTime = m_fLastTime;
    pkDest->m_fWeightedLastTime = m_fWeightedLastTime;

    if (m_pkTarget) {
        NiObject* pkClone = nullptr;
        if (kCloning.m_kCloneMap.GetAt(m_pkTarget, pkClone) && m_pkTarget->GetRTTI() == pkClone->GetRTTI()) {
            pkDest->m_pkTarget = static_cast<NiObjectNET*>(pkClone);
        } else {
            pkDest->m_pkTarget = nullptr;
        }
    }

    if (m_spNext.m_pObject) {
        NiTimeController* pClone = static_cast<NiTimeController*>(m_spNext.m_pObject->CreateClone(kCloning));
        NiTimeController* pOld = pkDest->m_spNext.m_pObject;
        if (pOld != pClone) {
            if (pClone) pClone->IncRefCount();
            pkDest->m_spNext.m_pObject = pClone;
            if (pOld) pOld->DecRefCount();
        }
    }
}
}   // namespace f4m_141ba6410

// @f4 0x141ba6580
namespace f4m_141ba6580 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
void FUN_141b94a40();
void FUN_141bb9fe0(uint64_t);

void FUN_141ba6580(int64_t argument1,int64_t argument2)

{
  int64_t *value1;
  int64_t value2;
  
  FUN_141b94a40();
  FUN_141bb9fe0((uint64_t)(argument2));
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x10), (uint64_t)(2));
  value1[1] = value1[1] + value2;
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x14), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x18), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x1c), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x20), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  FUN_141bb9fe0((uint64_t)(argument2));
  *(uint16_t *)(argument1 + 0x10) = *(uint16_t *)(argument1 + 0x10) & 0xff7f | 0x40;
  return;
}
}   // namespace f4m_141ba6580

// @f4 0x141ba6680
namespace f4m_141ba6680 {
uint64_t FUN_141bba1a0(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141ba6680_3c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141ba6680(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult191 = FUN_141bba1a0(arg2);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value241 == callResult191)) {
        if (!(callResult191 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult191)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x40) = callResult191;
        if (!(value241 == 0)) {
            const uint32_t atomicValue511 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value241)->value));
            if (!(atomicValue511 != 0)) {
                const uint64_t value571 = *reinterpret_cast<const uint64_t*>(value241);
                reinterpret_cast<DispatchInterface141ba6680_3c*>(value241)->Invoke();
            }
        }
    }
    const uint64_t callResult661 = FUN_141bba1a0(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = callResult661;
    return callResult661;
}
}   // namespace f4m_141ba6680

// @f4 0x141ba66e0
namespace f4m_141ba66e0 {
// Registers a time controller with the stream: its base object, then the next controller in its chain.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool FUN_141b94a60(NiStream& stream);   // NiObject::RegisterStreamables, called directly

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTimeController); next after CommonLibF4 NiTimeController.h.
class NiTimeController : public NiObject
{
public:
    bool FUN_141ba66e0(NiStream& stream);

    unsigned char unknown010[0x30];
    NiTimeController* next;
};

bool NiTimeController::FUN_141ba66e0(NiStream& stream)
{
    if (!NiObject::FUN_141b94a60(stream))
        return false;
    if (next)
        next->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141ba66e0

// @f4 0x141ba6730
namespace f4m_141ba6730 {
// NiTimeController // src: PDB 1.10.155
struct NiTimeController
{
    void* vtbl;                     // 0x0
    char pad0[8];                   // 0x8
    uint16_t m_uFlags;              // 0x10
    char pad1[2];                   // 0x12
    float m_fFrequency;             // 0x14
    float m_fPhase;                 // 0x18
    float m_fLoKeyTime;             // 0x1c
    float m_fHiKeyTime;             // 0x20
    char pad2[0x14];                // 0x24
    void* m_pkTarget;               // 0x38
    NiTimeController* m_spNext;     // 0x40
};

// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void* vtbl;                     // 0x0
    uint64_t m_uiAbsoluteCurrentPos; // 0x8
};

// NiStream // src: PDB 1.10.155
struct NiStream
{
    void* vtbl;                     // 0x0
    char pad[0x398];                // 0x8
    NiBinaryStream* m_pkOstr;       // 0x3a0
};

// NiObject::SaveBinary // src: PDB 1.10.155
void __fastcall FUN_141b94a80(NiTimeController* object, NiStream* stream);

// NiTimeController::SaveBinary // src: PDB 1.10.155
void __fastcall FUN_141ba6730(NiTimeController* thisObj, NiStream* kStream)
{
    FUN_141b94a80(thisObj, kStream);

    NiTimeController* i = thisObj->m_spNext;
    while (i != nullptr)
    {
        if (((bool (*)(NiTimeController*))((void**)i->vtbl)[0x180 / 8])(i))
            break;
        i = i->m_spNext;
    }
    ((void (*)(NiStream*, void*))((void**)kStream->vtbl)[0x58 / 8])(kStream, i);

    NiBinaryStream* m_pkOstr = kStream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream*, const void*, uint32_t))((void**)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &thisObj->m_uFlags, 2u);
    m_pkOstr = kStream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream*, const void*, uint32_t))((void**)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &thisObj->m_fFrequency, 4u);
    m_pkOstr = kStream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream*, const void*, uint32_t))((void**)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &thisObj->m_fPhase, 4u);
    m_pkOstr = kStream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream*, const void*, uint32_t))((void**)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &thisObj->m_fLoKeyTime, 4u);
    m_pkOstr = kStream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream*, const void*, uint32_t))((void**)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &thisObj->m_fHiKeyTime, 4u);

    ((void (*)(NiStream*, void*))((void**)kStream->vtbl)[0x58 / 8])(kStream, thisObj->m_pkTarget);
}
}   // namespace f4m_141ba6730

// @f4 0x141ba68d0
namespace f4m_141ba68d0 {
struct Controller_141ba68d0;
void FUN_141b94ee0(void*);

extern const char DAT_142e15458;

struct Controller_141ba68d0 {
    const void* vtable;                 
    uint8_t unk08[0x10 - 0x08];         
    uint16_t flags;                     
    uint8_t unk12[0x14 - 0x12];         
    uint8_t unk14[8];                   
    uint32_t unk1c;                     
    uint32_t unk20;                     
    uint32_t unk24;                     
    uint32_t unk28;                     
    uint32_t unk2c;                     
    uint32_t unk30;                     
    uint64_t unk38;                     
    uint64_t unk40;                     
};

Controller_141ba68d0* FUN_141ba68d0(Controller_141ba68d0* controller)
{
    FUN_141b94ee0((void*)controller);
    controller->vtable = &DAT_142e15458;
    controller->flags = 0;
    (&controller->unk2c)[0] = 0;
    controller->unk38 = 0;
    *(uint64_t*)&controller->unk14[0] = 0x3f800000;
    controller->unk1c = 0x7f7fffff;
    controller->unk20 = 0xff7fffff;
    controller->unk24 = 0xff7fffff;
    controller->unk28 = 0xff7fffff;
    (&controller->unk30)[0] = 0xff7fffff;
    controller->unk40 = 0;
    (&controller->flags)[0] = (uint16_t)((controller->flags & 0xff6c) | 0x4c);
    return controller;
}
}   // namespace f4m_141ba68d0

// @f4 0x141ba6950
namespace f4m_141ba6950 {
extern "C" void* DAT_142e15458;
extern "C" void* DAT_142c4cc38;
extern "C" long DAT_145c08e70;

struct NiRefObject_141ba6950 {
    void* vtable;
    long refCount;
    uint32_t pad0c;
};

struct NiTimeController_141ba6950 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    NiRefObject_141ba6950* ref;
};

extern "C" void FUN_141ba6950(NiTimeController_141ba6950* self)
{
    self->vtable = &DAT_142e15458;
    NiRefObject_141ba6950* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vtbl = reinterpret_cast<void**>(ref->vtable);
            reinterpret_cast<void(*)(NiRefObject_141ba6950*)>(vtbl[1])(ref);
        }
    }
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_141ba6950

// @f4 0x141ba69a0
namespace f4m_141ba69a0 {
// Starts a time controller at a time: it becomes active with an invalid last time, and a controller that runs on its
// own start time (not the application's) takes the given time as its start.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 NiTimeController.h and NiFlags.h, the flag
// bits as the NIF format names them (NifTools nif.xml, TimeControllerFlags).
template <class Integral, class Owner>
class NiTFlags
{
public:
    void Set(Integral bits) { flags |= bits; }
    void Clear(Integral bits) { flags &= ~bits; }
    bool Test(Integral bits) const { return (flags & bits) != 0; }

    Integral flags;
};

// src: RTTI (NiTimeController)
class NiTimeController
{
public:
    enum
    {
        kAppInit = 0x1,
        kActive = 0x8
    };

    virtual ~NiTimeController();
    void FUN_141ba69a0(float time);   // NiTimeController::Start (src: CommonLibF4 NiTimeController.h, slot 0x28)

    unsigned char unknown008[0x8];
    NiTFlags<uint16_t, NiTimeController> flags;
    unsigned char unknown012[0x12];
    float startTime;
    float lastTime;
};

void NiTimeController::FUN_141ba69a0(float time)
{
    flags.Set(kActive);
    lastTime = -FLT_MAX;
    if (flags.Test(kAppInit))
        startTime = time;
}
}   // namespace f4m_141ba69a0

// @f4 0x141ba69c0
namespace f4m_141ba69c0 {
// Stops a time controller: its last time becomes invalid and it is no longer active; a controller that runs on its
// own start time (not the application's) loses that start time too.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 NiTimeController.h and NiFlags.h, the flag
// bits as the NIF format names them (NifTools nif.xml, TimeControllerFlags).
template <class Integral, class Owner>
class NiTFlags
{
public:
    void Set(Integral bits) { flags |= bits; }
    void Clear(Integral bits) { flags &= ~bits; }
    bool Test(Integral bits) const { return (flags & bits) != 0; }

    Integral flags;
};

// src: RTTI (NiTimeController)
class NiTimeController
{
public:
    enum
    {
        kAppInit = 0x1,
        kActive = 0x8
    };

    virtual ~NiTimeController();
    void FUN_141ba69c0();   // NiTimeController::Stop (src: CommonLibF4 NiTimeController.h, slot 0x29)

    unsigned char unknown008[0x8];
    NiTFlags<uint16_t, NiTimeController> flags;
    unsigned char unknown012[0x12];
    float startTime;
    float lastTime;
};

void NiTimeController::FUN_141ba69c0()
{
    flags.Clear(kActive);
    lastTime = -FLT_MAX;
    if (flags.Test(kAppInit))
        startTime = -FLT_MAX;
}
}   // namespace f4m_141ba69c0

// @f4 0x141ba69f0
namespace f4m_141ba69f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
    uint8_t padc[0x2c];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void FUN_141b97b70(void*, void*);
void FUN_141b97c30(void*, void*);

void FUN_141ba69f0(Object* apArg1, Object3* apArg2)
{
    void* value;
    Object4* cur;
    if ((void*)apArg1->m38 != (void*)apArg2)
    {
        _InterlockedIncrement((long*)&apArg1->m8);
        if (apArg1->m38 != 0 && apArg1->m38->m18 != 0)
        {
            FUN_141b97c30(apArg1->m38, apArg1);
        }
        apArg1->m38 = (Object2*)apArg2;
        if (apArg2 != 0)
        {
            value = apArg2->m18;
            cur = (Object4*)value;
            while (cur != 0)
            {
                if ((void*)cur == (void*)apArg1)
                {
                    goto L_5d;
                }
                cur = (Object4*)cur->m40;
            }
            FUN_141b97b70(apArg2, apArg1);
        }
        L_5d: ;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8);
        if (count0 == 0)
        {
            apArg1->vf1();
        }
    }
}
}   // namespace f4m_141ba69f0

// @f4 0x141ba6a70
namespace f4m_141ba6a70 {
extern const float DAT_142c4b1f4;struct Controller{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void Update(float);void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;Controller* next;};struct Object;struct PairNode;struct Object{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual Object* GetNode();virtual void v5();virtual void v6();virtual void v7();virtual PairNode* GetPair();void* p8;void* p10;Controller* controller;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;Object** children;unsigned short capacity,end,count,grow;void FUN_141ba6a70(float time);};struct PairNode{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;Object* first;Object* second;};void Object::FUN_141ba6a70(float time){Controller* c=controller;while(c){c->Update(time);c=c->next;}PairNode* p=GetPair();if(p){if(p->second&&p->second->controller)p->second->FUN_141ba6a70(time);if(p->first&&p->first->controller)p->first->FUN_141ba6a70(time);}if(GetNode()){for(unsigned i=0;i<end;++i){Object* child=children[i];if(child)child->FUN_141ba6a70(time);}}}
}   // namespace f4m_141ba6a70

// @f4 0x141ba6b50
namespace f4m_141ba6b50 {
extern const float DAT_142c4b1f4;struct Controller{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void Update(float);void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;Controller* next;};struct Object;struct PairNode;struct Object{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual Object* GetNode();virtual void v5();virtual void v6();virtual void v7();virtual PairNode* GetPair();void* p8;void* p10;Controller* controller;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;Object** children;unsigned short capacity,end,count,grow;void FUN_141ba6b50();};struct PairNode{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;Object* first;Object* second;};void Object::FUN_141ba6b50(){Controller* c=controller;while(c){c->Update(-FLT_MAX);c=c->next;}PairNode* p=GetPair();if(p){if(p->second&&p->second->controller)p->second->FUN_141ba6b50();if(p->first&&p->first->controller)p->first->FUN_141ba6b50();}if(GetNode()){for(unsigned i=0;i<end;++i){Object* child=children[i];if(child)child->FUN_141ba6b50();}}}
}   // namespace f4m_141ba6b50

// @f4 0x141ba6c40
namespace f4m_141ba6c40 {
struct Node_141ba6c40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    uint8_t unk08data[0x38];      
    Node_141ba6c40* next;         
};

struct SubObject_141ba6c40
{
    uint8_t unk00[0x18];          
    uint64_t unk18;               
};

struct Result_141ba6c40
{
    uint8_t unk00[0x130];         
    SubObject_141ba6c40* sub130;  
    SubObject_141ba6c40* sub138;  
};

struct Self_141ba6c40
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual Result_141ba6c40* unk40();
    uint8_t unk08data[0x10];      
    Node_141ba6c40* chain;        
    uint8_t unk20data[0x108];     
    void** children;              
    uint8_t unk130[2];            
    uint16_t childCount;          
};

extern void FUN_141ba6c40_notify130(SubObject_141ba6c40* object);
extern void FUN_141ba6c40_notify138(SubObject_141ba6c40* object);
extern void FUN_141ba6c40_notifyChild(void* object);

void FUN_141ba6c40(Self_141ba6c40* self)
{
    Node_141ba6c40* node = self->chain;
    while (node != 0) {
        node->unk148();
        node = node->next;
    }

    Result_141ba6c40* result = self->unk40();
    if (result != 0) {
        SubObject_141ba6c40* first = result->sub138;
        if (first != 0 && first->unk18 != 0)
            FUN_141ba6c40_notify138(first);
        SubObject_141ba6c40* second = result->sub130;
        if (second != 0 && second->unk18 != 0)
            FUN_141ba6c40_notify130(second);
    }

    if (self->unk20() != 0) {
        for (uint32_t i = 0; i < self->childCount; ++i) {
            void* child = self->children[i];
            if (child != 0)
                FUN_141ba6c40_notifyChild(child);
        }
    }
}
}   // namespace f4m_141ba6c40

// @f4 0x141ba6d10
namespace f4m_141ba6d10 {
struct Node {
    uint32_t FUN_141ba6d10();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Node* next;
};

// Counts the nodes of the chain that starts at this node.
uint32_t Node::FUN_141ba6d10()
{
    uint32_t count = 0;
    for (Node* node = this; node; node = node->next) {
        ++count;
    }
    return count;
}
}   // namespace f4m_141ba6d10

// @f4 0x141ba6f60
namespace f4m_141ba6f60 {
class BSAttachRefController;

void FUN_141ba6f60(BSAttachRefController*)
{
}
}   // namespace f4m_141ba6f60

// @f4 0x141ba6f70
namespace f4m_141ba6f70 {
// Finishes cloning a time controller: its base object's part, then the next controller in its chain.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-20 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& cloning);

    void FUN_141b94ce0(NiCloningProcess& cloning);   // NiObject::ProcessClone, the base class's own

    unsigned char unknown008[0x8];
};


class NiTimeController;

// src: RTTI (NiTimeController); the field as the NIF format names it (NifTools nif.xml).
class NiTimeController : public NiObject
{
public:
    void FUN_141ba6f70(NiCloningProcess& cloning);

    unsigned char unknown010[0x30];
    NiTimeController* nextController;
};

void NiTimeController::FUN_141ba6f70(NiCloningProcess& cloning)
{
    NiObject::FUN_141b94ce0(cloning);
    if (nextController)
        nextController->ProcessClone(cloning);
}
}   // namespace f4m_141ba6f70

// @f4 0x141ba6fb0
namespace f4m_141ba6fb0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_141ba6fb0(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace f4m_141ba6fb0

// @f4 0x141ba6fd0
namespace f4m_141ba6fd0 {
struct Stream;

struct StreamDispatch
{
    void (*operations[6])();
    size_t (*Transfer)(Stream* stream, wchar_t* buffer, size_t byteCount);
};

struct Stream
{
    const StreamDispatch* dispatch;
    uint64_t position;

    void FUN_141ba6fd0(wchar_t* buffer, uint32_t characterCount);
};

void Stream::FUN_141ba6fd0(wchar_t* buffer, uint32_t characterCount)
{
    const uint32_t byteCount = characterCount * sizeof(wchar_t);
    position += dispatch->Transfer(this, buffer, byteCount);
}
}   // namespace f4m_141ba6fd0

// @f4 0x141ba6ff0
namespace f4m_141ba6ff0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void FUN_141ba6ff0(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141ba6ff0(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141ba6ff0
