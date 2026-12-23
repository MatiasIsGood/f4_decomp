// src/f4staging/f4blk_140080000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140080160
namespace f4m_140080160 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140080160
{
    explicit ScopedMemoryContext_140080160(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140080160() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

struct Node_140080160
{
    virtual Node_140080160* Destroy(uint32_t flags);
    Node_140080160* next;       // 0x08
};

struct List_140080160
{
    Node_140080160* head;       // 0x00
    void* self;                 // 0x08
    void* buffer;               // 0x10
};

void FUN_140080160(List_140080160* list, bool destroy)
{
    ScopedMemoryContext_140080160 scope(0x5e);
    if (destroy)
    {
        Node_140080160* node = list->head;
        while (node)
        {
            list->head = node->next;
            node->Destroy(1);
            node = list->head;
        }
    }
    void* buffer = list->buffer;
    list->head = 0;
    list->self = list;
    if (buffer)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(buffer, false);
        list->buffer = 0;
    }
}
}   // namespace f4m_140080160

// @f4 0x140080230
namespace f4m_140080230 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSExtraData
{
    virtual ~BSExtraData() throw();
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class BaseExtraList
{
public:
    void RemoveAllDefault(bool abDelete);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PC_PDB_2019 0x140080230
void BaseExtraList::RemoveAllDefault(bool abDelete)
{
    ScopedMemoryContext scope(0x5e);
    BSExtraData** ppPrev = &pHead;
    while (BSExtraData* pExtra = *ppPrev) {
        unsigned char ucType = pExtra->ucType;
        switch (ucType) {
        case 0x10: case 0x2d: case 0x37: case 0x4e: case 0x51: case 0x53: case 0x61:
        case 0x6d: case 0x74: case 0x75: case 0x77: case 0x79: case 0x80: case 0x91:
        case 0xa2: case 0xa5: case 0xaa: case 0xad: case 0xd4:
            ppPrev = &pExtra->pNext;
            break;
        default:
            if (&pExtra->pNext == ppTail)
                ppTail = ppPrev;
            *ppPrev = pExtra->pNext;
            if (abDelete)
                delete pExtra;
            if (pFlags) {
                unsigned int uiIndex = ucType >> 3;
                if (uiIndex < 0x1b)
                    pFlags[uiIndex] &= ~(unsigned char)(1 << (ucType & 7));
            }
            break;
        }
    }
}
}   // namespace f4m_140080230

// @f4 0x1400808d0
namespace f4m_1400808d0 {
// src: PC_PDB_2019 0x1400808d0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, the lock policy)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (members and methods this function uses; the size, 0x8)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (Lock and Unlock with their parameter): the write-lock policy of the shared header's BSAutoLock
template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& aLock) { aLock.LockForWrite(); }
    static void Unlock(T& aLock) { aLock.UnlockWrite(); }
};

// src: PDB 1.10.155 (members, the virtual destructor; the size, 0x18)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (members, ClearHasExtra and its parameter; the size, 0x18). ClearHasExtra as the game's own copy
// shows it (0x14007fea0): the type's bit in the flag bytes is cleared.
class BaseExtraList
{
public:
    void ClearHasExtra(unsigned char acType)
    {
        if (pFlags)
        {
            unsigned int uiIndex = acType >> 3;
            if (uiIndex < 27)
                pFlags[uiIndex] &= ~(1 << (acType & 7));
        }
    }

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, IsCopyableExtra,
// RemoveAllCopyableExtra; the size, 0x28)
class ExtraDataList
{
public:
    static bool IsCopyableExtra(const BSExtraData* apExtra);
    void RemoveAllCopyableExtra(bool abDelete);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Removes every copyable extra data from the list (with the list locked for writing, in the game's extra data memory
// context): each one is unlinked, its type's flag cleared and the tail kept right, and it is deleted when asked. The
// memory context's other arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::RemoveAllCopyableExtra(bool abDelete)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSExtraData** ppLink = &ExtraData.pHead;
    for (BSExtraData* pExtra = *ppLink; pExtra; pExtra = *ppLink)
    {
        if (IsCopyableExtra(pExtra))
        {
            ExtraData.ClearHasExtra(pExtra->cEtype);
            if (&pExtra->pNext == ExtraData.ppTail)
                ExtraData.ppTail = ppLink;
            *ppLink = pExtra->pNext;
            if (abDelete)
                delete pExtra;
        }
        else
        {
            ppLink = &pExtra->pNext;
        }
    }
}
}   // namespace f4m_1400808d0

// @f4 0x1400809d0
namespace f4m_1400809d0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
  unsigned saved;

public:
  explicit MemoryContext(unsigned context) : saved(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
};
class BSReadWriteLock {
public:
  unsigned uiWriterThread, uiLock;
  void LockForWrite();
  void UnlockWrite();
};
class BSAutoWriteLock {
  BSReadWriteLock *pLock;

public:
  explicit BSAutoWriteLock(BSReadWriteLock &lock) : pLock(&lock) {
    lock.LockForWrite();
  }
  ~BSAutoWriteLock() {
    if (pLock)
      pLock->UnlockWrite();
  }
};
class BSExtraData {
public:
  virtual ~BSExtraData();
  BSExtraData *pNext;
  unsigned short usFlags;
  unsigned char cEtype;
};
class BaseExtraList {
public:
  BSExtraData *pHead;
  BSExtraData **ppTail;
  unsigned char *pFlags;
  void ClearType(unsigned char type) {
    if (pFlags) {
      unsigned byte = type >> 3;
      if (byte < 27) {
        pFlags[byte] &= ~static_cast<unsigned char>(1 << (type & 7));
      }
    }
  }
};
struct ThreadFlags {
  unsigned flags;
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
extern __declspec(thread) ThreadFlags DAT_146a8c8bc;
extern __declspec(thread) bool DAT_146a8c6f8;
extern bool DAT_1436e9c18;
class BGSSaveLoadGame {
public:
  char saveLoadState[0x360];
  unsigned iGlobalFlags;
  bool TestFlag(unsigned bit) const { return (iGlobalFlags >> bit) & 1; }
};
class Main {
public:
  char mainState[0x25];
  bool bResetGame;
};
extern BGSSaveLoadGame *DAT_145a73360;
extern Main *DAT_145aa4278;
enum CellExtraType {
  kHavok = 1,
  kCell3D = 2,
  kRegionList = 4,
  kCellDetachTime = 10,
  kCellPrevisRefs = 21,
  kWaterData = 170,
  kCellCombinedRefs = 197
};
class ExtraDataList {
  unsigned refCount;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;

public:
  void RemoveNonPersistentCellData();
};
// src: PC_PDB_2019 0x1400809d0
void ExtraDataList::RemoveNonPersistentCellData() {
  MemoryContext context(94);
  BSAutoWriteLock guard(ExtraRWLock);
  BSExtraData **link = &ExtraData.pHead;
  while (BSExtraData *extra = *link) {
    bool remove;
    switch (extra->cEtype) {
    case kCellPrevisRefs:
    case kCellCombinedRefs:
      remove = !DAT_1436e9c18;
      break;
    case kHavok:
    case kCell3D:
    case kWaterData:
      remove = !DAT_146a8c8bc.TestFlag(2) && !DAT_146a8c6f8;
      break;
    case kRegionList:
      remove = false;
      break;
    case kCellDetachTime:
      remove = DAT_145a73360->TestFlag(1) || DAT_145aa4278->bResetGame;
      break;
    default:
      remove = true;
      break;
    }
    if (remove) {
      ExtraData.ClearType(extra->cEtype);
      if (&extra->pNext == ExtraData.ppTail)
        ExtraData.ppTail = link;
      *link = extra->pNext;
      delete extra;
    } else {
      link = &extra->pNext;
    }
  }
}
}   // namespace f4m_1400809d0

// @f4 0x140080c50
namespace f4m_140080c50 {
// Copies one extra-data entry from another list into this list: a switch on
// the entry type, each case adding or updating the matching entry here.

void* AllocateDefaultAlignedBytes(size_t size);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern uint32_t DAT_1438cce04;
void FUN_141b0f450(MemoryManager* heap, int* state);
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    void Enter(uint32_t context)
    {
        old = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct GameHeap
{
    static void* operator new(size_t n) { return AllocateDefaultAlignedBytes(n); }
};

class BSExtraData
{
public:
    explicit BSExtraData(uint8_t t) : next(0), flags(0), type(t) {}
    virtual ~BSExtraData();
    static void* operator new(size_t n) { return AllocateDefaultAlignedBytes(n); }
    void MergeFlags(const BSExtraData* from) { flags |= from->flags; }
    BSExtraData* next; // 08
    uint16_t flags;    // 10
    uint8_t type;      // 12
};

class ExtraDataList
{
public:
    void SetLeveledItem(uint32_t id);
};

class ExtraFromAlias : public BSExtraData
{
public:
    ExtraFromAlias() : BSExtraData(0x95), quest(0), alias(0xffffffff) {}
    void* quest;    // 18
    uint32_t alias; // 20
};

struct OwnerData
{
    OwnerData() : owner(0), rank(0), flag(0) {}
    void* owner;   // 00
    uint32_t rank; // 08
    uint8_t flag;  // 0c
};

struct RefPair
{
    RefPair() : first(0), second(0) {}
    void* first;
    void* second;
};

struct NullHandle
{
    NullHandle() : value(DAT_1438cce04) {}
    uint32_t value;
};

class ExtraOwnership : public BSExtraData
{
public:
    ExtraOwnership() : BSExtraData(0x21) {}
    OwnerData data; // 18
};

class ExtraLitWaterRefs : public BSExtraData
{
public:
    ExtraLitWaterRefs() : BSExtraData(0x81) {}
    RefPair refs; // 18
};

class ExtraWaterLightRefs : public BSExtraData
{
public:
    ExtraWaterLightRefs() : BSExtraData(0x80) {}
    RefPair refs; // 18
};

class ExtraFlags : public BSExtraData
{
public:
    ExtraFlags() : BSExtraData(0xa0), value(0) {}
    uint32_t value; // 18
};

struct DecalScale
{
    DecalScale()
    {
        height = 1.0f;
        width = 1.0f;
    }
    float width;
    float height;
};

class ExtraProjectedDecalData : public BSExtraData
{
public:
    ExtraProjectedDecalData() : BSExtraData(0xbe) {}
    DecalScale scale; // 18
};

struct RadioData
{
    RadioData() : source(0), id(0), volume(1.0f), enabled(true), muted(false) {}
    void* source;  // 00
    uint32_t id;   // 08
    float volume;  // 0c
    bool enabled;  // 10
    bool muted;    // 11
};

class ExtraRadioReceiver : public BSExtraData
{
public:
    ExtraRadioReceiver() : BSExtraData(0xc0) {}
    RadioData data; // 18
};

class ExtraRadioRepeater : public BSExtraData
{
public:
    ExtraRadioRepeater() : BSExtraData(0x82), first(0), second(0), flag(0) {}
    NullHandle handle; // 18
    uint32_t first;  // 1c
    uint32_t second; // 20
    uint8_t flag;    // 24
};

class ExtraOutfitItem : public BSExtraData
{
public:
    explicit ExtraOutfitItem(uint32_t id) throw();
    uint32_t id; // 18
};

class SomeClass
{
public:
    void CopyArraysLocked(const SomeClass& other);
    uint64_t body[7];
};

class ExtraActorValueStorage : public BSExtraData
{
public:
    ExtraActorValueStorage() throw();
    SomeClass storage; // 18
};

class TESWorldSpace : public TESForm
{
};
class TESObjectCELL : public TESForm
{
};

struct PackageInfo : GameHeap
{
    PackageInfo() : first(0), target(0), second(0), value(0) {}
    uint8_t first;  // 00
    void* target;   // 08
    uint8_t second; // 10
    uint32_t value; // 14
};

struct FourValues : GameHeap
{
    FourValues() : a(0), b(0), c(0), d(0) {}
    uint32_t a, b, c, d;
};

struct KindValue : GameHeap
{
    KindValue() : value(0x16) {}
    uint32_t value;
};

struct RefNode
{
    void* item;    // 00
    RefNode* next; // 08
};

struct ItemEntry
{
    void* item;    // 00
    uint8_t flag;  // 08
};

struct ItemNode
{
    ItemEntry* item; // 00
    ItemNode* next;  // 08
};

struct HandleNode
{
    uint32_t value;   // 00
    HandleNode* next; // 08
};

struct LinkData
{
    uint64_t unk00;
    uint64_t unk08;
    HandleNode head; // 10
    uint8_t flag;    // 20
    void* first;     // 28
    void* second;    // 30
};

struct Triple
{
    void* a;
    void* b;
    void* c;
};

struct Pair
{
    void* a;
    void* b;
};

class TextCopy_FUN_141ca97f0 : public GameHeap
{
public:
    TextCopy_FUN_141ca97f0(void* text, uint32_t used, uint32_t limit) throw();
    uint64_t body[3];
};

struct TextData
{
    void* text;     // 00
    uint32_t unk08; // 08
    uint32_t used;  // 0c
    uint32_t size;  // 10
    void* c_str() const { return text; }
    uint32_t length() const { return used; }
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount; // 08
};

template <class T> struct ArrayView
{
    T* data;       // 00
    uint64_t cap;  // 08
    uint32_t size; // 10
    T* begin() { return size == 0 ? 0 : data; }
    T* end() { return size == 0 ? 0 : data + size; }
};

template <class T> static inline T& At(void* p, size_t off)
{
    return *(T*)((uint8_t*)p + off);
}

bool FUN_1400807b0(BSExtraData* src);
BSExtraData* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_140043ea0(ExtraDataList* list, uint8_t type);
void FUN_140042fa0(ExtraDataList* list, BSExtraData* entry);

BSExtraData* FUN_1400bd080(void* mem, void* arg);
BSExtraData* FUN_1400baa70(void* mem);
BSExtraData* FUN_1400a9fa0(void* mem);
BSExtraData* FUN_1400a9ff0(void* mem);
BSExtraData* FUN_1400a96b0(void* mem);
BSExtraData* FUN_1400c5bf0(void* mem);
BSExtraData* FUN_1400a9140(void* mem);
BSExtraData* FUN_1400c3e40(void* mem, void* arg);
BSExtraData* FUN_1400aa190(void* mem, void* a, void* b, uint32_t c);
void* FUN_1400dfe90(void* mem);
void FUN_1400e0620(void* obj, void* from);
void* FUN_1400de7f0(void* mem);
void FUN_1400de950(void* obj, void* from);
void* FUN_1400ded90(void* mem);
void FUN_1400dee50(void* obj, void* from);
void* FUN_140723ac0(void* mem);
void FUN_140723b30(void* obj, void* from);
void FUN_141ca9a00(void* obj);
void FUN_1400baaf0(BSExtraData* to, BSExtraData* from);
void FUN_1400baf60(BSExtraData* to, BSExtraData* from);
void FUN_1400bb460(BSExtraData* to, BSExtraData* from);
void FUN_1400bbfc0(BSExtraData* to, BSExtraData* from);
void FUN_1400bb950(BSExtraData* to, BSExtraData* from);
void FUN_1400c5500(BSExtraData* to, BSExtraData* from);
void FUN_1400c5c60(BSExtraData* to, BSExtraData* from);
void FUN_1400c0b90(BSExtraData* to, BSExtraData* from);
void FUN_1400b7920(BSExtraData* to, void** a, void** b);
void FUN_1400b48f0(RefNode* node, void* a, void* b);
void FUN_1400b12e0(RefNode* list, RefNode* from, void* a, void* b);
void FUN_1400a60b0(BSExtraData* src, ExtraDataList** list, bool flag);
void* FUN_1400bc460(BSExtraData* src);
void* FUN_1401bbb90(void* p);
void* FUN_141b41fe0(void* p);
BSExtraData* FUN_14003c970(BSExtraData* src);
BSExtraData* FUN_1400943f0(ExtraDataList* list);

void FUN_140096430(ExtraDataList* list, uint8_t v);
void FUN_1400869d0(ExtraDataList* list, void* v);
void FUN_140086ab0(ExtraDataList* list, uint32_t v);
void FUN_140089630(ExtraDataList* list, uint32_t v);
void FUN_140097c70(ExtraDataList* list, uint16_t a, uint32_t b);
void FUN_140086fb0(ExtraDataList* list, uint16_t v);
void FUN_1400974c0(ExtraDataList* list, uint32_t v);
void FUN_140086b90(ExtraDataList* list, bool v);
void FUN_14008a5e0(ExtraDataList* list, uint8_t v);
void FUN_1400879d0(ExtraDataList* list, uint8_t v);
void FUN_140086ec0(ExtraDataList* list, float v);
void FUN_140087090(ExtraDataList* list, float v);
void FUN_140087160(ExtraDataList* list, float v);
void FUN_140087410(ExtraDataList* list, float v);
void FUN_1400862a0(ExtraDataList* list, PackageInfo* v);
void FUN_140086640(ExtraDataList* list, void* v);
void FUN_1400863c0(ExtraDataList* list, void* v);
void FUN_14008b960(ExtraDataList* list, void* v);
void FUN_140086500(ExtraDataList* list, void* v);
void FUN_140087ab0(ExtraDataList* list, TESWorldSpace* world, TESObjectCELL* cell, void* pos, float z);
void FUN_140088830(ExtraDataList* list, void* v);
void FUN_140088ab0(ExtraDataList* list, void* v);
void FUN_140088fe0(ExtraDataList* list, BSExtraData* v);
void FUN_140096eb0(ExtraDataList* list, float a, float b);
void FUN_14008a960(ExtraDataList* list, uint32_t* v);
void FUN_14008fce0(ExtraDataList* list, void* a, uint32_t b);
void FUN_140098ec0(ExtraDataList* list, void* a, uint16_t b, uint8_t c);
void FUN_14008cb10(ExtraDataList* list, uint32_t* v);
void FUN_140094cc0(ExtraDataList* list, void* v);
void FUN_14008d350(ExtraDataList* list, void* v);
void FUN_14008d600(ExtraDataList* list, void* v);
void FUN_14008d950(ExtraDataList* list, void* v);
void FUN_140095320(ExtraDataList* list, void* v);
void FUN_140095430(ExtraDataList* list, void* v);
void FUN_140095540(ExtraDataList* list, void* v);
void FUN_140095650(ExtraDataList* list, void* v);
void FUN_140087bd0(ExtraDataList* list, uint32_t* a, uint32_t* b);
void FUN_140087ed0(ExtraDataList* list, void* a, uint32_t b, uint32_t* c, uint8_t d, uint8_t e, uint8_t f);
void FUN_1400880c0(ExtraDataList* list, void* v);
void FUN_140088970(ExtraDataList* list, void* item, uint8_t flag);
void FUN_14008abd0(ExtraDataList* list, uint32_t* v);
void FUN_14008bf90(ExtraDataList* list, uint32_t* v);
void FUN_14008c560(ExtraDataList* list, uint32_t* v);
void FUN_14008d840(ExtraDataList* list, void* v);
void FUN_14008e1d0(ExtraDataList* list, uint8_t v);
void FUN_14008ff90(ExtraDataList* list, uint32_t* v);
void FUN_1400900d0(ExtraDataList* list, uint32_t* v);
void FUN_1400901f0(ExtraDataList* list, void* v);
void FUN_140090390(ExtraDataList* list, void* v);
void FUN_140090600(ExtraDataList* list, void* v);
void FUN_140090710(ExtraDataList* list, void* v);
void FUN_140090820(ExtraDataList* list, void* v);
void FUN_14008f660(ExtraDataList* list, uint32_t v);
void FUN_14008aad0(ExtraDataList* list, bool a, float b);
void FUN_140086d60(ExtraDataList* list, bool v);
void FUN_140095ea0(ExtraDataList* list, uint8_t v);
void FUN_140092110(ExtraDataList* list, float v);
void FUN_140096cc0(ExtraDataList* list, BSExtraData* v);
void FUN_1400959c0(ExtraDataList* list, BSExtraData* v);
void FUN_1400938f0(ExtraDataList* list, void* v);
void FUN_1400909d0(ExtraDataList* list, void* v);
void FUN_140090f20(ExtraDataList* list, void* v);
void FUN_140093a40(ExtraDataList* list, void* v);
void FUN_140090b40(ExtraDataList* list, void* v);
void FUN_140091220(ExtraDataList* list, FourValues* v);
void FUN_140091380(ExtraDataList* list, int index, uint32_t* v);
void FUN_140091550(ExtraDataList* list, uint32_t* v);
void FUN_140091af0(ExtraDataList* list, void* v);
void FUN_140091c30(ExtraDataList* list, void* v);
void FUN_140092010(ExtraDataList* list, KindValue* v);
void FUN_140093cb0(ExtraDataList* list, void* v);
void FUN_140090d30(ExtraDataList* list, NiRefObject* v);
void FUN_1400978b0(ExtraDataList* list, bool v);
void FUN_1400985d0(ExtraDataList* list, void* a, void* b, void* c);
void FUN_140092240(ExtraDataList* list, float v);
void FUN_140092460(ExtraDataList* list, float v);
void FUN_140092690(ExtraDataList* list, float v);
void FUN_1400928c0(ExtraDataList* list, float v);
void FUN_140092af0(ExtraDataList* list, float v);
void FUN_140092d20(ExtraDataList* list, float v);
void FUN_14008faa0(ExtraDataList* list, void* v);
void FUN_1400979b0(ExtraDataList* list, float v);
void FUN_140097af0(ExtraDataList* list, float v);
void FUN_140096250(ExtraDataList* list, void* v);
void FUN_140098260(ExtraDataList* list, uint8_t a, uint8_t b);
void FUN_140097d80(ExtraDataList* list, uint32_t* v);
void FUN_140098000(ExtraDataList* list, uint32_t* v);
void FUN_14008a180(ExtraDataList* list, void* v);
void FUN_140097ec0(ExtraDataList* list, uint32_t* v);
void FUN_1400990b0(ExtraDataList* list, void* v);
void FUN_140099d50(ExtraDataList* list, void* v);
void FUN_14009a800(ExtraDataList* list, void* a, void* b, void* c, void* d);
void FUN_14009aac0(ExtraDataList* list, void* v);
void FUN_14009b740(ExtraDataList* list, void* v);
void FUN_140095760(ExtraDataList* list, void* v);

static inline void CopyLinkFields(BSExtraData* to, BSExtraData* from)
{
    At<void*>(to, 0x20) = At<void*>(from, 0x20);
    At<void*>(to, 0x28) = At<void*>(from, 0x28);
    At<uint32_t>(to, 0x30) = At<uint32_t>(from, 0x30);
}

struct EntrySlot
{
    BSExtraData* e;
};

void FUN_140080c50(ExtraDataList* list, BSExtraData* src)
{
    uint32_t handle = 0;
    EntrySlot slot;
    BSExtraData*& e = slot.e;
    ContextSave save;
    if (!src)
        return;
    if (!FUN_1400807b0(src))
        return;
    save.Enter(0x5e);
    switch (src->type)
    {
    case 0x95:
    {
        ExtraFromAlias* e = (ExtraFromAlias*)FUN_1400436a0(list, 0x95);
        if (!e)
        {
            e = new ExtraFromAlias();
            FUN_140042fa0(list, e);
        }
        e->quest = ((ExtraFromAlias*)src)->quest;
        e->alias = ((ExtraFromAlias*)src)->alias;
        break;
    }
    case 0x4b:
    {
        e = FUN_1400436a0(list, 0x4b);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x40);
            if (mem)
                e = FUN_1400bd080(mem, 0);
            else
                e = 0;
            FUN_140042fa0(list, e);
        }
        At<uint32_t>(e, 0x30) = At<uint32_t>(src, 0x30);
        At<uint32_t>(e, 0x34) = At<uint32_t>(src, 0x34);
        At<uint32_t>(e, 0x38) = At<uint32_t>(src, 0x38);
        At<uint32_t>(e, 0x18) = At<uint32_t>(src, 0x18);
        At<uint32_t>(e, 0x1c) = At<uint32_t>(src, 0x1c);
        At<uint32_t>(e, 0x20) = At<uint32_t>(src, 0x20);
        At<uint32_t>(e, 0x24) = At<uint32_t>(src, 0x24);
        At<uint32_t>(e, 0x28) = At<uint32_t>(src, 0x28);
        At<uint32_t>(e, 0x2c) = At<uint32_t>(src, 0x2c);
        break;
    }
    case 0xd:
        FUN_140096430(list, At<uint8_t>(src, 0x18));
        break;
    case 0x21:
    {
        ExtraOwnership* e = (ExtraOwnership*)FUN_1400436a0(list, 0x21);
        if (!e)
        {
            e = new ExtraOwnership();
            FUN_140042fa0(list, e);
        }
        e->data.owner = ((ExtraOwnership*)src)->data.owner;
        e->data.rank = ((ExtraOwnership*)src)->data.rank;
        e->data.flag = ((ExtraOwnership*)src)->data.flag;
        break;
    }
    case 0x22:
        FUN_1400869d0(list, At<void*>(src, 0x18));
        break;
    case 0x23:
        FUN_140086ab0(list, At<uint32_t>(src, 0x18));
        break;
    case 0xc9:
        FUN_140089630(list, At<uint32_t>(src, 0x18));
        break;
    case 0x9f:
        FUN_140097c70(list, At<uint16_t>(src, 0x18), At<uint32_t>(src, 0x1c));
        break;
    case 0x24:
        FUN_140086fb0(list, At<uint16_t>(src, 0x18));
        break;
    case 0x6a:
        FUN_1400974c0(list, At<uint32_t>(src, 0x18));
        break;
    case 0x96:
        FUN_140086b90(list, true);
        break;
    case 0x49:
        FUN_14008a5e0(list, At<uint8_t>(src, 0x18));
        break;
    case 0x8e:
        if (!FUN_1400436a0(list, 0x8e))
            FUN_140042fa0(list, new ExtraOutfitItem(At<uint32_t>(src, 0x18)));
        break;
    case 0x30:
        FUN_1400879d0(list, At<uint8_t>(src, 0x18));
        break;
    case 0x2e:
        list->SetLeveledItem(At<uint32_t>(src, 0x18));
        break;
    case 0x25:
        FUN_140086ec0(list, At<float>(src, 0x18));
        break;
    case 0x27:
        FUN_140087090(list, At<float>(src, 0x18));
        break;
    case 0x28:
        FUN_140087160(list, At<float>(src, 0x18));
        break;
    case 0x2f:
        FUN_140087410(list, At<float>(src, 0x18));
        break;
    case 0x2a:
    {
        PackageInfo* info = new PackageInfo();
        *info = *At<PackageInfo*>(src, 0x18);
        FUN_1400862a0(list, info);
        break;
    }
    case 0x64:
        FUN_140086640(list, &At<void*>(src, 0x18));
        break;
    case 0x2b:
    {
        void* made = 0;
        void* mem = AllocateDefaultAlignedBytes(0x28);
        if (mem)
            made = FUN_1400dfe90(mem);
        FUN_1400e0620(made, At<void*>(src, 0x18));
        FUN_1400863c0(list, made);
        break;
    }
    case 0xa8:
        FUN_14008b960(list, At<void*>(src, 0x18));
        break;
    case 0x2c:
    {
        void* made = 0;
        void* mem = AllocateDefaultAlignedBytes(0x18);
        if (mem)
            made = FUN_1400de7f0(mem);
        FUN_1400de950(made, At<void*>(src, 0x18));
        FUN_140086500(list, made);
        break;
    }
    case 0x18:
    {
        TESWorldSpace* world = dynamic_cast<TESWorldSpace*>(At<TESForm*>(src, 0x18));
        TESObjectCELL* cell = dynamic_cast<TESObjectCELL*>(At<TESForm*>(src, 0x18));
        FUN_140087ab0(list, world, cell, &At<float>(src, 0x20), At<float>(src, 0x2c));
        break;
    }
    case 0x14:
        FUN_140088830(list, At<void*>(src, 0x18));
        break;
    case 0x13:
        FUN_140088ab0(list, &At<void*>(src, 0x18));
        break;
    case 0x1d:
        FUN_140088fe0(list, src);
        break;
    case 0x26:
        FUN_140096eb0(list, At<float>(src, 0x18), At<float>(src, 0x1c));
        break;
    case 0x45:
        handle = At<uint32_t>(src, 0x18);
        FUN_14008a960(list, &handle);
        break;
    case 0x3e:
        FUN_14008fce0(list, FUN_1400bc460(src), At<uint32_t>(src, 0x18));
        break;
    case 0x9b:
        FUN_140098ec0(list, At<void*>(src, 0x20), At<uint16_t>(src, 0x18), At<uint8_t>(src, 0x1a));
        break;
    case 0x38:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        FUN_14008cb10(list, &h);
        break;
    }
    case 0x2:
        FUN_140094cc0(list, At<void*>(src, 0x18));
        break;
    case 0x3:
        FUN_14008d350(list, At<void*>(src, 0x18));
        break;
    case 0x8b:
    {
        FUN_140043ea0(list, 0x8b);
        ArrayView<void*>* refs = &At<ArrayView<void*> >(src, 0x18);
        for (void** it = refs->begin(), **last = refs->end(); it != last; ++it)
            FUN_14008d600(list, *it);
        break;
    }
    case 0x90:
        FUN_14008d950(list, At<void*>(src, 0x18));
        break;
    case 0x7:
        FUN_140095320(list, At<void*>(src, 0x18));
        break;
    case 0x7d:
        FUN_140095430(list, At<void*>(src, 0x18));
        break;
    case 0x8:
        FUN_140095540(list, At<void*>(src, 0x18));
        break;
    case 0x56:
        FUN_140095650(list, At<void*>(src, 0x18));
        break;
    case 0x1c:
    {
        uint32_t second = At<uint32_t>(src, 0x1c);
        uint32_t first = At<uint32_t>(src, 0x18);
        FUN_140087bd0(list, &first, &second);
        break;
    }
    case 0x19:
    {
        uint32_t h = At<uint32_t>(src, 0x24);
        FUN_140087ed0(list, At<void*>(src, 0x18), At<uint32_t>(src, 0x20), &h, At<uint8_t>(src, 0x28),
                      At<uint8_t>(src, 0x29), At<uint8_t>(src, 0x2a));
        break;
    }
    case 0x1a:
        FUN_1400880c0(list, At<void*>(src, 0x18));
        break;
    case 0x1b:
        for (ItemNode* n = At<ItemNode*>(src, 0x18); n; n = n->next)
        {
            ItemEntry* item = n->item;
            if (item)
                FUN_140088970(list, item->item, item->flag);
        }
        break;
    case 0x20:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        FUN_14008abd0(list, &h);
        break;
    }
    case 0x36:
    {
        uint32_t h = At<uint32_t>(src, 0x1c);
        FUN_14008bf90(list, &h);
        uint8_t state = At<uint8_t>(src, 0x18);
        BSExtraData* e = FUN_1400436a0(list, 0x36);
        if (e)
            At<uint8_t>(e, 0x18) = state;
        break;
    }
    case 0xac:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        FUN_14008c560(list, &h);
        break;
    }
    case 0x3a:
        FUN_14008d840(list, At<void*>(src, 0x18));
        break;
    case 0x50:
        FUN_140043ea0(list, 0x50);
        if (At<uint32_t>(src, 0x30) != 0 || At<uint8_t>(src, 0x38) != 0)
        {
            ExtraDataList* target = list;
            FUN_1400a60b0(src, &target, true);
            FUN_14008e1d0(list, At<uint8_t>(src, 0x38));
        }
        break;
    case 0x52:
    {
        BSExtraData* e = FUN_1400436a0(list, 0x52);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x30);
            if (mem)
                e = FUN_1400baa70(mem);
            else
                e = 0;
            FUN_140042fa0(list, e);
        }
        FUN_1400baaf0(e, src);
        break;
    }
    case 0x61:
    {
        BSExtraData* e = FUN_1400436a0(list, 0x61);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x30);
            if (mem)
                e = FUN_1400a9fa0(mem);
            else
                e = 0;
            FUN_140042fa0(list, e);
        }
        FUN_1400baf60(e, src);
        break;
    }
    case 0x62:
    {
        BSExtraData* e = FUN_1400436a0(list, 0x62);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x30);
            if (mem)
                e = FUN_1400a9ff0(mem);
            else
                e = 0;
            FUN_140042fa0(list, e);
        }
        FUN_1400bb460(e, src);
        break;
    }
    case 0x81:
    {
        BSExtraData* e = FUN_1400436a0(list, 0x81);
        if (!e)
        {
            e = new ExtraLitWaterRefs();
            FUN_140042fa0(list, e);
        }
        FUN_1400bbfc0(e, src);
        break;
    }
    case 0x80:
    {
        BSExtraData* e = FUN_1400436a0(list, 0x80);
        if (!e)
        {
            e = new ExtraWaterLightRefs();
            FUN_140042fa0(list, e);
        }
        FUN_1400bb950(e, src);
        break;
    }
    case 0x43:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        FUN_14008ff90(list, &h);
        break;
    }
    case 0xbc:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        FUN_1400900d0(list, &h);
        break;
    }
    case 0x70:
        FUN_1400901f0(list, At<void*>(src, 0x18));
        break;
    case 0x89:
        FUN_140090390(list, At<void*>(src, 0x18));
        break;
    case 0x63:
        FUN_140090600(list, At<void*>(src, 0x18));
        break;
    case 0x60:
        FUN_140090710(list, At<void*>(src, 0x18));
        break;
    case 0x5f:
    {
        void* from = At<void*>(src, 0x18);
        void* made = 0;
        if (from)
        {
            void* mem = AllocateDefaultAlignedBytes(0xc);
            if (mem)
                made = FUN_1400ded90(mem);
            FUN_1400dee50(made, from);
        }
        FUN_140090820(list, made);
        break;
    }
    case 0x1e:
        FUN_14008f660(list, At<uint32_t>(src, 0x18));
        break;
    case 0x47:
        FUN_14008aad0(list, true, At<float>(src, 0x18));
        break;
    case 0x3d:
        FUN_140086d60(list, true);
        break;
    case 0x54:
        FUN_140095ea0(list, At<uint8_t>(src, 0x18));
        break;
    case 0x59:
        FUN_140092110(list, At<float>(src, 0x18));
        break;
    case 0x5b:
        FUN_140096cc0(list, src);
        break;
    case 0x57:
        FUN_1400959c0(list, src);
        break;
    case 0x67:
        FUN_1400938f0(list, FUN_1401bbb90(At<void*>(src, 0x18)));
        break;
    case 0x5e:
        FUN_1400909d0(list, At<void*>(src, 0x18));
        break;
    case 0x75:
        FUN_140090f20(list, At<void*>(src, 0x18));
        break;
    case 0x6b:
    {
        void* made = 0;
        void* mem = AllocateDefaultAlignedBytes(0x20);
        if (mem)
            made = FUN_140723ac0(mem);
        FUN_140723b30(made, At<void*>(src, 0x18));
        FUN_140093a40(list, made);
        break;
    }
    case 0x6d:
        FUN_140090b40(list, At<void*>(src, 0x18));
        break;
    case 0x72:
    {
        FourValues* values = new FourValues();
        FourValues* from = At<FourValues*>(src, 0x18);
        values->a = from->a;
        values->b = from->b;
        values->c = from->c;
        values->d = from->d;
        FUN_140091220(list, values);
        break;
    }
    case 0x73:
    {
        uint32_t* handles = At<uint32_t*>(src, 0x18);
        for (int i = 0; i < 2; ++i)
        {
            uint32_t h = handles[i];
            FUN_140091380(list, i, &h);
        }
        break;
    }
    case 0x77:
    {
        LinkData* data = At<LinkData*>(src, 0x18);
        for (HandleNode* n = &data->head; n && n->value; n = n->next)
        {
            uint32_t h = n->value;
            FUN_140091550(list, &h);
        }
        uint8_t flag = data->flag != 0;
        BSExtraData* e = FUN_1400436a0(list, 0x77);
        if (e)
            At<LinkData*>(e, 0x18)->flag = flag != 0;
        FUN_140091af0(list, data->first);
        FUN_140091c30(list, data->second);
        break;
    }
    case 0x6e:
    {
        KindValue* kind = new KindValue();
        kind->value = At<KindValue*>(src, 0x18)->value;
        FUN_140092010(list, kind);
        break;
    }
    case 0x6f:
    {
        RefNode* n = At<RefNode*>(src, 0x18);
        while (n && n->item)
            FUN_140093cb0(list, n->item);
        break;
    }
    case 0x74:
    {
        NiRefObject* obj = At<NiRefObject*>(src, 0x18);
        if (obj)
        {
            _InterlockedIncrement(&obj->refCount);
            if (_InterlockedDecrement(&obj->refCount) == 0)
                obj->DeleteThis();
        }
        FUN_140090d30(list, obj);
        break;
    }
    case 0x7c:
        FUN_1400978b0(list, true);
        break;
    case 0x87:
    {
        e = FUN_1400943f0(list);
        At<uint32_t>(e, 0x1c) = At<uint32_t>(src, 0x1c);
        At<uint32_t>(e, 0x20) = At<uint32_t>(src, 0x20);
        At<uint32_t>(e, 0x24) = At<uint32_t>(src, 0x24);
        At<uint32_t>(e, 0x28) = At<uint32_t>(src, 0x28);
        At<uint32_t>(e, 0x18) = At<uint32_t>(src, 0x18);
        RefNode* refs = &At<RefNode>(e, 0x30);
        while (refs->next)
        {
            RefNode* node = refs->next;
            RefNode* after = node->next;
            node->next = 0;
            RefNode* dead = refs->next;
            if (dead)
            {
                FUN_1400b48f0(dead, 0, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(dead, false);
            }
            refs->next = after;
        }
        refs->item = 0;
        for (RefNode* n = &At<RefNode>(src, 0x30); n; n = n->next)
        {
            if (n->item)
                FUN_1400b12e0(refs, n, 0, 0);
        }
        break;
    }
    case 0x88:
        FUN_140043ea0(list, 0x88);
        for (uint32_t i = 0; i < At<uint32_t>(src, 0x28); ++i)
        {
            Triple* item = &At<Triple*>(src, 0x18)[i];
            FUN_1400985d0(list, item->a, item->b, item->c);
        }
        break;
    case 0x99:
    {
        BSExtraData* e = FUN_1400436a0(list, 0x99);
        if (e)
        {
            CopyLinkFields(e, src);
            FUN_1400c0b90(e, src);
            goto merge_flags;
        merge_flags:
            e->flags |= src->flags;
        }
        else
        {
            BSExtraData* made = 0;
            void* mem = AllocateDefaultAlignedBytes(0x48);
            if (mem)
                made = FUN_1400aa190(mem, At<void*>(src, 0x20), At<void*>(src, 0x28), At<uint32_t>(src, 0x30));
            FUN_1400c0b90(made, src);
            made->flags |= src->flags;
            FUN_140042fa0(list, made);
        }
        break;
    }
    case 0x91:
        FUN_140092240(list, At<float>(src, 0x18));
        FUN_140092460(list, At<float>(src, 0x1c));
        FUN_140092690(list, At<float>(src, 0x20));
        FUN_1400928c0(list, At<float>(src, 0x24));
        FUN_140092af0(list, At<float>(src, 0x28));
        FUN_140092d20(list, At<float>(src, 0x2c));
        break;
    case 0x92:
        FUN_14008faa0(list, At<void*>(src, 0x18));
        break;
    case 0x94:
        FUN_1400979b0(list, At<float>(src, 0x18));
        break;
    case 0x97:
        FUN_140097af0(list, At<float>(src, 0x18));
        break;
    case 0x48:
        FUN_140096250(list, At<void*>(src, 0x18));
        break;
    case 0x9a:
        FUN_140098260(list, At<uint8_t>(src, 0x18), At<uint8_t>(src, 0x19));
        break;
    case 0x7b:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        FUN_140097d80(list, &h);
        break;
    }
    case 0x9d:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        FUN_140098000(list, &h);
        break;
    }
    case 0xa3:
        FUN_14008a180(list, At<void*>(src, 0x18));
        break;
    case 0xa4:
    {
        uint32_t h = At<uint32_t>(src, 0x18);
        FUN_140097ec0(list, &h);
        break;
    }
    case 0xa6:
        FUN_1400990b0(list, FUN_141b41fe0(&At<void*>(src, 0x20)));
        break;
    case 0x35:
        FUN_140042fa0(list, FUN_14003c970(src));
        break;
    case 0xaa:
    {
        FUN_140099d50(list, At<void*>(src, 0x18));
        BSExtraData* e = FUN_1400436a0(list, 0xaa);
        if (!e)
        {
            TextData* text = At<TextData*>(src, 0x20);
            if (!text || text->size == 0)
                break;
            void* mem = AllocateDefaultAlignedBytes(0x28);
            if (mem)
                e = FUN_1400c3e40(mem, 0);
            else
                e = 0;
            FUN_140042fa0(list, e);
            if (!e)
                break;
        }
        void* old = At<void*>(e, 0x20);
        if (old)
        {
            FUN_141ca9a00(old);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(old, false);
        }
        void* copy = 0;
        if (At<TextData*>(src, 0x20) && At<TextData*>(src, 0x20)->used != 0)
        {
            copy = new TextCopy_FUN_141ca97f0(At<TextData*>(src, 0x20)->c_str(), At<TextData*>(src, 0x20)->length(), 0x400);
        }
        At<void*>(e, 0x20) = copy;
        break;
    }
    case 0xb4:
        FUN_14009a800(list, &At<uint32_t>(src, 0x1c), &At<uint32_t>(src, 0x18), &At<uint32_t>(src, 0x20),
                      &At<uint32_t>(src, 0x2c));
        break;
    case 0xc:
    {
        BSExtraData* e = FUN_1400436a0(list, 0xc);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x38);
            if (mem)
                e = FUN_1400a96b0(mem);
            else
                e = 0;
            FUN_140042fa0(list, e);
        }
        FUN_1400c5500(e, src);
        break;
    }
    case 0xb9:
        FUN_14009aac0(list, At<void*>(src, 0x18));
        break;
    case 0xba:
    {
        BSExtraData* e = FUN_1400436a0(list, 0xba);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x28);
            if (mem)
                e = FUN_1400c5bf0(mem);
            else
                e = 0;
            FUN_140042fa0(list, e);
        }
        FUN_1400c5c60(e, src);
        break;
    }
    case 0xa0:
    {
        ExtraFlags* e = (ExtraFlags*)FUN_1400436a0(list, 0xa0);
        if (!e)
        {
            e = new ExtraFlags();
            FUN_140042fa0(list, e);
        }
        e->value = ((ExtraFlags*)src)->value;
        break;
    }
    case 0xbe:
    {
        ExtraProjectedDecalData* e = (ExtraProjectedDecalData*)FUN_1400436a0(list, 0xbe);
        if (!e)
        {
            e = new ExtraProjectedDecalData();
            FUN_140042fa0(list, e);
        }
        e->scale = ((ExtraProjectedDecalData*)src)->scale;
        break;
    }
    case 0xc0:
    {
        ExtraRadioReceiver* e = (ExtraRadioReceiver*)FUN_1400436a0(list, 0xc0);
        if (!e)
        {
            e = new ExtraRadioReceiver();
            FUN_140042fa0(list, e);
        }
        e->data = ((ExtraRadioReceiver*)src)->data;
        break;
    }
    case 0x82:
    {
        ExtraRadioRepeater* e = (ExtraRadioRepeater*)FUN_1400436a0(list, 0x82);
        if (!e)
        {
            e = new ExtraRadioRepeater();
            FUN_140042fa0(list, e);
        }
        *e = *(ExtraRadioRepeater*)src;
        break;
    }
    case 0xc1:
    {
        BSExtraData* e = FUN_1400436a0(list, 0xc1);
        if (!e)
        {
            void* mem = AllocateDefaultAlignedBytes(0x30);
            if (mem)
                e = FUN_1400a9140(mem);
            else
                e = 0;
            FUN_140042fa0(list, e);
        }
        ArrayView<Pair>* pairs = &At<ArrayView<Pair> >(src, 0x18);
        for (Pair* it = pairs->begin(), *last = pairs->end(); it != last; ++it)
            FUN_1400b7920(e, &it->a, &it->b);
        break;
    }
    case 0xc2:
    {
        ExtraActorValueStorage* e = (ExtraActorValueStorage*)FUN_1400436a0(list, 0xc2);
        if (!e)
        {
            e = new ExtraActorValueStorage();
            FUN_140042fa0(list, e);
        }
        e->storage.CopyArraysLocked(((ExtraActorValueStorage*)src)->storage);
        break;
    }
    case 0xca:
    {
        FUN_14009b740(list, At<void*>(src, 0x18));
        BSExtraData* e = FUN_1400436a0(list, 0xca);
        if (e)
        {
            At<uint32_t>(e, 0x20) = At<uint32_t>(src, 0x20);
            At<uint32_t>(e, 0x24) = At<uint32_t>(src, 0x24);
            At<uint32_t>(e, 0x28) = At<uint32_t>(src, 0x28);
        }
        break;
    }
    case 0x76:
        FUN_140095760(list, At<void*>(src, 0x18));
        break;
    }
    save.Restore();
}
}   // namespace f4m_140080c50
