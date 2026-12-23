// src/f4staging/f4blk_140080000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x14008f050
namespace f4m_14008f050 {
struct Extra14008f050 {
    uint8_t pad00[0x18];
    uint8_t data[8];   // 18
};
// Find the extra data of a type.
Extra14008f050* FUN_1400436a0(void* list, uint8_t type);

// The data of the list's extra of type 0x53, or null.
void* FUN_14008f050(void* list)
{
    Extra14008f050* extra = FUN_1400436a0(list, 0x53);
    return extra != NULL ? extra->data : NULL;
}
}   // namespace f4m_14008f050

// @f4 0x14008f080
namespace f4m_14008f080 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

template <int A, int B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H> class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; return *this; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle() throw();
};

struct ActivateRefChild
{
    ObjectRefHandle hChild;
    float fDelay;
    ActivateRefChild() throw() : fDelay(0.0f) {}
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }
};

class BSExtraData
{
public:
    void* vfptr;
    BSExtraData* next;
    uint32_t pad10;
    uint32_t pad14;
};

class ExtraActivateRefChildren : public BSExtraData
{
public:
    ExtraActivateRefChildren() throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }

    BSSimpleList<ActivateRefChild*> ChildList;    // 0x18
    void* pad28;
};

class ExtraDataList;
extern BSExtraData* FUN_1400436a0(ExtraDataList const* self, unsigned char acType) throw();  // ExtraDataList::GetExtraData

class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    void AddActivateRefChild(TESObjectREFR* apChild);
};

static __forceinline BSSimpleList<ActivateRefChild*>* MakeNode(void* memory, ActivateRefChild* item) throw()
{
    BSSimpleList<ActivateRefChild*>* node = (BSSimpleList<ActivateRefChild*>*)memory;
    node->m_pkNext = 0;
    node->m_item = item;
    return node;
}

// src: PC_PDB_2019 0x14008f080
void ExtraDataList::AddActivateRefChild(TESObjectREFR* apChild)
{
    if (apChild)
    {
        ScopedMemoryContext scope(0x5e);
        ExtraActivateRefChildren* pExtra = (ExtraActivateRefChildren*)FUN_1400436a0(this, 0x53);
        if (!pExtra)
        {
            pExtra = new ExtraActivateRefChildren;
            AddExtra(pExtra);
        }
        bool bFound = false;
        ObjectRefHandle hchild = apChild->GetHandle();
        BSSimpleList<ActivateRefChild*>* head = &pExtra->ChildList;
        BSSimpleList<ActivateRefChild*>* node = head;
        while (node && (node->m_pkNext || node->m_item) && !bFound)
        {
            if (node->m_item->hChild.uiHandle == hchild.uiHandle)
                bFound = true;
            node = node->m_pkNext;
        }
        if (!bFound)
        {
            ActivateRefChild* pChild = new ActivateRefChild;
            pChild->hChild = hchild;
            if (head->m_item)
            {
                void* memory = MemoryManagerAllocate(0x10);
                BSSimpleList<ActivateRefChild*>* newNode = memory ? MakeNode(memory, head->m_item) : 0;
                newNode->m_pkNext = head->m_pkNext;
                head->m_pkNext = newNode;
            }
            head->m_item = pChild;
        }
    }
}
}   // namespace f4m_14008f080

// @f4 0x14008f400
namespace f4m_14008f400 {
extern "C" void* FUN_1400436a0(void* owner, uint8_t type);

// src: reasoned name from the type lookup and float assignment
void SetType53ExtraDataValue(void* owner, float value)
{
    void* extraData = FUN_1400436a0(owner, 0x53);
    if (extraData)
        *reinterpret_cast<float*>(static_cast<char*>(extraData) + 0x28) = value;
}
}   // namespace f4m_14008f400

// @f4 0x14008f430
namespace f4m_14008f430 {
extern "C" {
const uint8_t* FUN_1400436a0(const void* form, uint8_t type);
extern float DAT_142c4b1f0;
}

// src: reasoned name from the extra-data type and fallback value
float GetExtraData53Float(const void* form)
{
    const uint8_t* extra = FUN_1400436a0(form, 0x53);
    if (extra)
        return *reinterpret_cast<const float*>(extra + 0x28);

    return DAT_142c4b1f0;
}
}   // namespace f4m_14008f430

// @f4 0x14008f460
namespace f4m_14008f460 {
extern "C" {
    void* FUN_1400436a0(void* a1, uint8_t type);
}

uint32_t* FUN_14008f460(void* a1, uint32_t* out)
{
    *out = 0;
    void* p = FUN_1400436a0(a1, 0x68);
    if (p) *out = *(uint32_t*)((char*)p + 0x18);
    return out;
}
}   // namespace f4m_14008f460

// @f4 0x14008f490
namespace f4m_14008f490 {
// src: PC_PDB_2019 0x14008f490 (Shared/ExtraData/ExtraDataList.cpp)
// ExtraDataList::SetOpenCloseActivateRef: stores the handle of the reference that opens or closes this one in the
// list's ExtraOpenCloseActivateRef (creating it when missing), or removes that extra when the handle is not valid.

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arOther) { uiHandle = arOther.uiHandle; return *this; }

    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, Manager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kOpenCloseActivateRef = 0x68
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    BSExtraData(EXTRA_DATA_TYPE aeType) : pNext(0), usFlags(0), eType((uint8_t)aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    BSExtraData* pNext;      // 08
    uint16_t usFlags;        // 10
    uint8_t eType;           // 12
};

// src: PC_PDB_2019 (ExtraOpenCloseActivateRef)
class ExtraOpenCloseActivateRef : public BSExtraData
{
public:
    ExtraOpenCloseActivateRef() : BSExtraData(kOpenCloseActivateRef) {}
    virtual ~ExtraOpenCloseActivateRef();

    BSPointerHandle<TESObjectREFR> hActivateRef;   // 18
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetOpenCloseActivateRef(BSPointerHandle<TESObjectREFR> ahRef) throw();

    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* FUN_1400436a0(ExtraDataList* apList, unsigned char aeType);

// src: PC_PDB_2019 0x14008f490
void ExtraDataList::SetOpenCloseActivateRef(BSPointerHandle<TESObjectREFR> ahRef) throw()
{
    MemoryContextScope scope(0x5e);
    TESObjectREFR* pRef;
    {
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
        pRef = spRef;
    }
    if (pRef)
    {
        ExtraOpenCloseActivateRef* pExtra = (ExtraOpenCloseActivateRef*)FUN_1400436a0(this, kOpenCloseActivateRef);
        if (!pExtra)
        {
            pExtra = new ExtraOpenCloseActivateRef();
            AddExtra(pExtra);
        }
        pExtra->hActivateRef = ahRef;
    }
    else
    {
        RemoveExtra(kOpenCloseActivateRef);
    }
}
}   // namespace f4m_14008f490

// @f4 0x14008f5c0
namespace f4m_14008f5c0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kSayToTopicInfo and the locked ExtraDataList lookup.
BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list)
{
    const unsigned char sayToTopicInfoType = 0x71;
    return FUN_1400436a0(list, sayToTopicInfoType);
}
}   // namespace f4m_14008f5c0

// @f4 0x14008f5d0
namespace f4m_14008f5d0 {
extern "C" {
void* FUN_1400436a0(void* owner, uint8_t type);
float FUN_1400bc380(void* entry);
uint32_t FUN_1400bc3b0(void* entry);
}

// src: reasoned name from the type-specific lookup and default outputs.
void GetType30EntryValues(void* owner, float* value, uint32_t* data)
{
    *value = 1.0f;
    *data = 0;
    void* entry = FUN_1400436a0(owner, 0x1e);
    if (entry) {
        *value = FUN_1400bc380(entry);
        *data = FUN_1400bc3b0(entry);
    }
}
}   // namespace f4m_14008f5d0

// @f4 0x14008f630
namespace f4m_14008f630 {
extern "C" {
    void* FUN_1400436a0(void* a1, uint8_t type);
}

uint32_t FUN_14008f630(void* a1)
{
    void* p = FUN_1400436a0(a1, 0x1e);
    if (p) return *(uint32_t*)((char*)p + 0x18);
    return 4;
}
}   // namespace f4m_14008f630

// @f4 0x14008f660
namespace f4m_14008f660 {
// src: PC_PDB_2019 0x14008f660

struct MemoryManager;
class ExtraDataList;

// The level-modifier extra (type 0x1e) of a levelled creature.
struct ExtraLevCreaModifier
{
    void* vtable;
    void* next;
    uint8_t type;
    uint32_t flags;
    int32_t iModifier;
};

extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

ExtraLevCreaModifier* FUN_1400436a0(ExtraDataList* list, uint8_t type);   // ExtraDataList::GetByType
bool FUN_140043ea0(ExtraDataList* list, uint8_t type);                    // ExtraDataList::RemoveExtra
void* FUN_140042fa0(ExtraDataList* list, ExtraLevCreaModifier* extra);    // ExtraDataList::AddExtra
ExtraLevCreaModifier* FUN_1400bc320(void* memory);                        // ExtraLevCreaModifier::ExtraLevCreaModifier
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

enum { LEV_CREA_MODIFIER_NONE = 4 };

// Stores the levelled-creature modifier in the list, removing the record for the "none" value.
void FUN_14008f660(ExtraDataList* list, int32_t aiVal)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (aiVal != LEV_CREA_MODIFIER_NONE)
    {
        ExtraLevCreaModifier* extra = FUN_1400436a0(list, 0x1e);
        if (extra)
        {
            extra->iModifier = aiVal;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraLevCreaModifier));
            extra = memory ? FUN_1400bc320(memory) : 0;
            extra->iModifier = aiVal;
            FUN_140042fa0(list, extra);
        }
    }
    else
    {
        FUN_140043ea0(list, 0x1e);
    }
    scope.Leave();
}
}   // namespace f4m_14008f660

// @f4 0x14008f740
namespace f4m_14008f740 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

struct Extra_14008f740
{
    Extra_14008f740* FUN_1400bd100(uint8_t value) throw(); // constructor

    uint8_t unk00[0x18];
    uint8_t value; // 0x18
    uint8_t unk19[7];
};

struct Owner_14008f740
{
    Extra_14008f740* FUN_1400436a0(uint8_t type) throw();
    void             FUN_140042fa0(Extra_14008f740* extra) throw();
    void             FUN_14008f740(uint8_t value);
};

// Sets the value of the owner's type-0x4D extra data, adding the extra data when it is missing.
void Owner_14008f740::FUN_14008f740(uint8_t value)
{
    MemoryContextScope scope(0x5E);
    Extra_14008f740* extra = FUN_1400436a0(0x4D);
    if (extra)
    {
        extra->value = value;
    }
    else
    {
        Extra_14008f740* created = static_cast<Extra_14008f740*>(FUN_141b0efd0(&MemoryManager::GetSingleton(), sizeof(Extra_14008f740), 0, false));
        FUN_140042fa0(created ? created->FUN_1400bd100(value) : NULL);
    }
}
}   // namespace f4m_14008f740

// @f4 0x14008f800
namespace f4m_14008f800 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kNoRumors type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveNoRumorsExtraData(ExtraDataList* list)
{
    const unsigned char noRumorsType = 0x4d;
    return FUN_140043ea0(list, noRumorsType);
}
}   // namespace f4m_14008f800

// @f4 0x14008f810
namespace f4m_14008f810 {
class ExtraDataList;

bool FUN_140023f30(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLeveledCreature type and the extra-data presence test.
bool ContainsLeveledCreatureExtraData(const ExtraDataList* list)
{
    const unsigned char leveledCreatureType = 0x2d;
    return FUN_140023f30(list, leveledCreatureType);
}
}   // namespace f4m_14008f810

// @f4 0x14008f820
namespace f4m_14008f820 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_14008f820(void* a)
{
    void* r = FUN_1400436a0(a, 0x2d);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_14008f820

// @f4 0x14008f850
namespace f4m_14008f850 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_14008f850(void* a, uint32_t idx)
{
    void* r = FUN_1400436a0(a, 0x2d);
    if (r) return *(void**)((char*)r + (uint64_t)idx * 8 + 0x20);
    return nullptr;
}
}   // namespace f4m_14008f850

// @f4 0x14008f990
namespace f4m_14008f990 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
uint32_t FUN_14008f990(void* a)
{
    void* r = FUN_1400436a0(a, 0xa);
    if (r) return *(uint32_t*)((char*)r + 0x18);
    return 0;
}
}   // namespace f4m_14008f990

// @f4 0x14008f9c0
namespace f4m_14008f9c0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_14008f9c0
{
    explicit ScopedMemoryContext_14008f9c0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14008f9c0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Entry_14008f9c0
{
    char pad00[0x18];
    uint32_t value;         // 0x18
    uint32_t pad1c;
};

struct Table_14008f9c0
{
    Entry_14008f9c0* FUN_1400436a0(uint8_t key) throw();
    void FUN_140042fa0(Entry_14008f9c0* entry) throw();
    void FUN_140043ea0(uint8_t key) throw();

    void FUN_14008f9c0(uint32_t value) throw();
};

Entry_14008f9c0* FUN_14007f490(Entry_14008f9c0* self) throw();

void Table_14008f9c0::FUN_14008f9c0(uint32_t value) throw()
{
    ScopedMemoryContext_14008f9c0 scope(0x5e);
    if (value != 0)
    {
        Entry_14008f9c0* entry = FUN_1400436a0(0xa);
        if (entry)
        {
            entry->value = value;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Entry_14008f9c0* memory = (Entry_14008f9c0*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
            Entry_14008f9c0* node = memory ? FUN_14007f490(memory) : 0;
            node->value = value;
            FUN_140042fa0(node);
        }
    }
    else
    {
        FUN_140043ea0(0xa);
    }
}
}   // namespace f4m_14008f9c0

// @f4 0x14008fb90
namespace f4m_14008fb90 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_14008fb90(void* a)
{
    void* r = FUN_1400436a0(a, 0x92);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_14008fb90

// @f4 0x14008fbc0
namespace f4m_14008fbc0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_14008fbc0
{
    explicit ScopedMemoryContext_14008fbc0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14008fbc0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSExtraData
{
    BSExtraData() throw() : next(0), pad10(0) {}
    virtual void v0();
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type;
};

class ExtraBadPosition : public BSExtraData
{
public:
    ExtraBadPosition() throw() { type = 0x93; }
    virtual void v0();
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void FUN_140042fa0(BSExtraData* node) throw();

    void FUN_14008fbc0() throw();
};

void ExtraDataList::FUN_14008fbc0() throw()
{
    ScopedMemoryContext_14008fbc0 scope(0x5e);
    if (!GetByType(0x93))
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false);
        BSExtraData* node = memory ? new (memory) ExtraBadPosition() : 0;
        FUN_140042fa0(node);
    }
}
}   // namespace f4m_14008fbc0

// @f4 0x14008fc80
namespace f4m_14008fc80 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kBadPosition type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveBadPositionExtraData(ExtraDataList* list)
{
    const unsigned char badPositionType = 0x93;
    return FUN_140043ea0(list, badPositionType);
}
}   // namespace f4m_14008fc80

// @f4 0x14008fc90
namespace f4m_14008fc90 {
class ExtraDataList;

bool FUN_140023f30(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kBadPosition type and the extra-data presence test.
bool ContainsBadPositionExtraData(const ExtraDataList* list)
{
    const unsigned char badPositionType = 0x93;
    return FUN_140023f30(list, badPositionType);
}
}   // namespace f4m_14008fc90

// @f4 0x14008fca0
namespace f4m_14008fca0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPoison and the locked ExtraDataList lookup.
BSExtraData* GetPoisonExtraData(const ExtraDataList* list)
{
    const unsigned char poisonType = 0x3e;
    return FUN_1400436a0(list, poisonType);
}
}   // namespace f4m_14008fca0

// @f4 0x14008fcb0
namespace f4m_14008fcb0 {
class ExtraDataList;
class BSExtraData;
class AlchemyItem;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);
AlchemyItem* FUN_1400bc460(const BSExtraData* poison);

// src: CommonLibF4 kPoison and the caller that caches the applied poison.
AlchemyItem* GetAppliedPoison(const ExtraDataList* list)
{
    const unsigned char poisonType = 0x3e;
    BSExtraData* poison = FUN_1400436a0(list, poisonType);
    return poison ? FUN_1400bc460(poison) : 0;
}
}   // namespace f4m_14008fcb0

// @f4 0x14008fdf0
namespace f4m_14008fdf0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
uint32_t FUN_14008fdf0(void* a)
{
    void* r = FUN_1400436a0(a, 0x3e);
    if (r) return *(uint32_t*)((char*)r + 0x18);
    return 0;
}
}   // namespace f4m_14008fdf0

// @f4 0x14008fe20
namespace f4m_14008fe20 {
extern "C" {
uint8_t* FUN_1400436a0(void* object, uint8_t type);
void FUN_1400acfa0(void* output, const void* value);
}

// src: reasoned name
bool TryCopyType63Value(void* object, void* output)
{
    uint8_t* entry = FUN_1400436a0(object, 0x3f);
    if (entry)
        FUN_1400acfa0(output, entry + 0x18);
    return entry != 0;
}
}   // namespace f4m_14008fe20

// @f4 0x14008fe60
namespace f4m_14008fe60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_14008fe60
{
    explicit ScopedMemoryContext_14008fe60(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14008fe60() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct REFR_LIGHT
{
    REFR_LIGHT& operator=(const REFR_LIGHT& other) throw();

    void* spLight;      // 0x00
    void* spBSLight;    // 0x08
    float fWantDimmer;  // 0x10
};

struct BSExtraData
{
    char pad00[0x12];
    uint8_t type;       // 0x12
    char pad13[0x5];
};

class ExtraLight : public BSExtraData
{
public:
    ExtraLight(const REFR_LIGHT& lightData) throw();

    REFR_LIGHT LightData;   // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    ExtraLight* SetSpellEffectLight(const REFR_LIGHT& arLightData);
};

void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

// src: PC_PDB_2019 0x14008fe60
ExtraLight* ExtraDataList::SetSpellEffectLight(const REFR_LIGHT& arLightData)
{
    ScopedMemoryContext_14008fe60 scope(0x5e);
    ExtraLight* extra = (ExtraLight*)GetByType(0x3f);
    if (extra)
    {
        extra->LightData = arLightData;
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
        extra = memory ? new (memory) ExtraLight(arLightData) : 0;
        extra->type = 0x3f;
        FUN_140042fa0(this, extra);
    }
    return extra;
}
}   // namespace f4m_14008fe60

// @f4 0x14008ff50
namespace f4m_14008ff50 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
extern "C" uint32_t DAT_1438cce04;
void* FUN_14008ff50(void* a, uint32_t* out)
{
    *out = DAT_1438cce04;
    void* r = FUN_1400436a0(a, 0x43);
    if (r) *out = *(uint32_t*)((char*)r + 0x18);
    return out;
}
}   // namespace f4m_14008ff50

// @f4 0x14008ff90
namespace f4m_14008ff90 {
struct MemoryManager;
struct ExtraDataList;

struct ExtraReference
{
    const void* dispatch;
    ExtraReference* next;
    uint16_t flags;
    uint8_t type;
    uint32_t state;
    uint32_t handle;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern const uint32_t DAT_1438cce04;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraReference* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_140043ea0(ExtraDataList* list, uint8_t type);
void FUN_140042fa0(ExtraDataList* list, ExtraReference* extra);
ExtraReference* FUN_1400bc610(void* storage);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

inline ExtraReference* SetReferenceHandle(ExtraReference* extra, const uint32_t& handle)
{
    extra->handle = handle;
    return extra;
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

void FUN_14008ff90(ExtraDataList* list, const uint32_t& handle)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    const uint8_t recordType = 0x43;
    if (handle != DAT_1438cce04)
    {
        ExtraReference* extra = FUN_1400436a0(list, recordType);
        if (extra)
        {
            extra->handle = handle;
        }
        else
        {
            void* storage = AllocateExtra(sizeof(ExtraReference));
            FUN_140042fa0(list, SetReferenceHandle(storage ? FUN_1400bc610(storage) : 0, handle));
        }
    }
    else
    {
        FUN_140043ea0(list, recordType);
    }
    scope.Leave();
}
}   // namespace f4m_14008ff90
