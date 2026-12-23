// src/f4staging/f4blk_140f90000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x140f90050
namespace f4m_140f90050 {
extern "C" void FUN_140d09eb0(void* buffer, const void* data, unsigned int size,
                              unsigned int count, int endianFlag);

struct AnimationStreamSaveGame {
    void* vtable;
    void* apSaveGameBuffer;
};

char FUN_140f90050(AnimationStreamSaveGame* self, const void* arVector)  // AnimationStreamSaveGame::WriteImpl  // src: PDB 1.10.155
{
    FUN_140d09eb0(self->apSaveGameBuffer, arVector, 16, 4, 0);
    return 1;
}
}   // namespace f4m_140f90050

// @f4 0x140f90080
namespace f4m_140f90080 {
// AnimationStreamSaveGame, virtual function slot 3 (src: RTTI). The real name of
// this slot is not published, so the address placeholder is kept.
class AnimationStreamSaveGame {
public:
    void* unk00;
    void* unk08;
};

extern "C" void FUN_140d09eb0(void* a1, void* a2, unsigned int a3, unsigned int a4, unsigned int a5);

bool FUN_140f90080(AnimationStreamSaveGame* self, void* arg)
{
    FUN_140d09eb0(self->unk08, arg, 16u, 4u, 0u);
    return true;
}
}   // namespace f4m_140f90080

// @f4 0x140f900b0
namespace f4m_140f900b0 {
struct AnimationSaveBuffer;

struct AnimationTransform {
    float translation[4];
    float rotation[4];
    float scale[4];
};

void FUN_140d09eb0(AnimationSaveBuffer* buffer, const void* data, uint32_t bytes,
    uint32_t elementSize, uint32_t writeFlags);

class AnimationStreamSaveGame {
public:
    virtual void Destroy();
    virtual void WriteValue();
    virtual bool FUN_140f900b0(const AnimationTransform& transform);
    virtual bool WriteRotation(const float* rotation);

    AnimationSaveBuffer* buffer;
};

bool AnimationStreamSaveGame::FUN_140f900b0(const AnimationTransform& transform)
{
    FUN_140d09eb0(buffer, transform.translation, sizeof(transform.translation), sizeof(float), 0);
    FUN_140d09eb0(buffer, transform.scale, sizeof(transform.scale), sizeof(float), 0);
    WriteRotation(transform.rotation);
    return true;
}
}   // namespace f4m_140f900b0

// @f4 0x140f90120
namespace f4m_140f90120 {
class DispatchInterface140f90120_14 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t FUN_140f90120(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    outputValue1 = value1;
    reinterpret_cast<DispatchInterface140f90120_14*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    return 1;
}
}   // namespace f4m_140f90120

// @f4 0x140f90170
namespace f4m_140f90170 {
void FUN_140d09eb0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void FUN_140f90170(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	FUN_140d09eb0(auiArg0, auiArg1, auiArg2, 4, (unsigned int)auiArg3);
}
}   // namespace f4m_140f90170

// @f4 0x140f90250
namespace f4m_140f90250 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140f90250(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f90250

// @f4 0x140f902a0
namespace f4m_140f902a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f902a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f902a0

// @f4 0x140f90300
namespace f4m_140f90300 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f90300(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140f90300

// @f4 0x140f90330
namespace f4m_140f90330 {
struct BGSObjectInstance
{
	void* pObject;
};

struct EquippedItem
{
	BGSObjectInstance Item;
};

struct EquippedWeapon : EquippedItem {};

void __fastcall FUN_1400115b0(void* a1, const EquippedWeapon* a2);

__int64 __fastcall FUN_140f90330(const EquippedWeapon* a1, const EquippedWeapon* a2)
{
	FUN_1400115b0(a1->Item.pObject, a2);
	return 1;
}
}   // namespace f4m_140f90330

// @f4 0x140f90670
namespace f4m_140f90670 {
// Always false (a trivial override).
bool FUN_140f90670()
{
    return false;
}
}   // namespace f4m_140f90670

// @f4 0x140f90680
namespace f4m_140f90680 {
// Always false (a trivial override).
bool FUN_140f90680()
{
    return false;
}
}   // namespace f4m_140f90680

// @f4 0x140f90850
namespace f4m_140f90850 {
class BSFixedString {
public:
  const char *pData;
  BSFixedString() throw();
  BSFixedString(const BSFixedString &) throw();
  ~BSFixedString() throw();
  bool operator==(const BSFixedString &rhs) const { return pData == rhs.pData; }
};
class BSTObjectArenaScrapAllocBase {
public:
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const throw();
};
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage) throw()
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs) throw()
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const throw() { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const throw() {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() throw() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena() throw()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena() throw();

  __forceinline unsigned FindIndex(const T &value) const {
    unsigned index = 0;
    for (const_iterator it = begin(), last = end(); it != last; ++index, ++it)
      if (*it == value)
        return index;
    return ~0u;
  }

  const_iterator end() const throw() {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pEnd) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const throw() {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

private:
  __forceinline Page *AllocatePage() {
    Page *pPage = pFree;
    if (pPage)
      pFree = pPage->pNext;
    else
      pPage = static_cast<Page *>(this->Allocate(sizeof(Page)));
    if (pPage) {
      pPage->pNext = 0;
      *ppNext = pPage;
      ppNext = &pPage->pNext;
      return pPage;
    } else {
      return 0;
    }
  }

public:
  __forceinline void push_back(const T &arItem) throw() {
    if (!pTail || reinterpret_cast<char *>(pEnd) ==
                      pTail->buffer + sizeof(pTail->buffer)) {
      Page *pPage = AllocatePage();
      if (pPage)
        pTail = pPage;
      else
        pTail = 0;
      if (!pBegin)
        pBegin = reinterpret_cast<T *>(pPage);
      pEnd = reinterpret_cast<T *>(pPage);
    }
    ++uiSize;
    T *pItem = pEnd++;
    if (pItem)
      new (pItem) T(arItem);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};

class ExtraDataList;
class Actor {
public:
  char referenceState[0x100];
  ExtraDataList *spExtraList;
};
class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *, unsigned, unsigned) throw();
};
extern void FUN_140d06d40(BGSLoadGameBuffer *, BSFixedString &) throw();
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>
    FilenameArena;
class ExtraDataList {
public:
  void SetSavedDynamicIdles(const BSFixedString &,
                            const FilenameArena &) throw();
};
namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f90850
void LoadActiveDynamicIdlesForActor(Actor &arActor,
                                    BGSLoadGameBuffer *apLoadGameBuffer) {
  BSFixedString projectName;
  FUN_140d06d40(apLoadGameBuffer, projectName);
  unsigned uinumIdleToLoad = 0;
  apLoadGameBuffer->LoadDataEndian(&uinumIdleToLoad, 4, 4);
  FilenameArena filenameToLoadA;
  unsigned i = 0;
  if (i >= uinumIdleToLoad)
    return;
  do {
    BSFixedString filename;
    FUN_140d06d40(apLoadGameBuffer, filename);
    if (filenameToLoadA.FindIndex(filename) == ~0u)
      filenameToLoadA.push_back(filename);
  } while (++i < uinumIdleToLoad);
  if (uinumIdleToLoad)
    arActor.spExtraList->SetSavedDynamicIdles(projectName, filenameToLoadA);
}
} // namespace BGSAnimationSystemUtils
}   // namespace f4m_140f90850

// @f4 0x140f90ab0
namespace f4m_140f90ab0 {
class BSFixedString {
public:
    void* data;

    BSFixedString() throw();
    ~BSFixedString() throw();
};

class ExtraDataList;
class BSAnimationGraphManager;

class IAnimationGraphManagerHolder {
public:
    void* vtable;
};

class Actor {
public:
    void* vtable;
    unsigned char padToGraphHolder[0x40];
    IAnimationGraphManagerHolder graphHolder;
    unsigned char padToExtraDataList[0xb0];
    ExtraDataList* extraDataList;
};

struct ArenaPage {
    BSFixedString items[32];
    ArenaPage* next;
};

extern "C" void FUN_141b13830(void* arena) throw();
extern "C" void FUN_141b138c0(void* arena, void* page) throw();
extern "C" void FUN_1400390c0(void* arena) throw();

class LocalArena {
public:
    void* allocator;
    ArenaPage* pHead;
    ArenaPage** ppTail;
    ArenaPage* pCurr;
    ArenaPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    LocalArena() {
        FUN_141b13830(this);
        ppTail = &pHead;
        pHead = 0;
        pCurr = 0;
        pAvail = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        Size = 0;
    }

    __forceinline void Clear(bool freeMemory) {
        if (Size != 0) {
            ArenaPage** head = &pHead;
            do {
                reinterpret_cast<BSFixedString*>(pCurrHeadPos)->~BSFixedString();
                pCurrHeadPos += sizeof(BSFixedString);
                ArenaPage** next = &pHead->next;
                if (pCurrHeadPos >= reinterpret_cast<char*>(next)) {
                    ArenaPage* nextPage = *next;
                    if (*head == pCurr) {
                        pCurrAddPos = 0;
                        pCurrHeadPos = 0;
                        ppTail = head;
                        pCurr = 0;
                    } else {
                        pCurrHeadPos = reinterpret_cast<char*>(nextPage);
                    }
                    if (!freeMemory) {
                        *next = pAvail;
                        pAvail = *head;
                    } else {
                        FUN_141b138c0(this, *head);
                    }
                    *head = nextPage;
                }
                --Size;
            } while (Size != 0);
        }

        while (pHead != 0) {
            ArenaPage* page = pHead;
            ArenaPage* next = page->next;
            if (page == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = reinterpret_cast<char*>(next);
            }
            if (!freeMemory) {
                page->next = pAvail;
                pAvail = page;
            } else {
                FUN_141b138c0(this, page);
            }
            pHead = next;
        }

        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        ppTail = &pHead;
        if (freeMemory) {
            while (pAvail != 0) {
                ArenaPage* next = pAvail->next;
                FUN_141b138c0(this, pAvail);
                pAvail = next;
            }
        }
    }

    ~LocalArena() throw() {
        FUN_1400390c0(this);
    }
};

static_assert(sizeof(BSFixedString) == 8, "BSFixedString layout");
static_assert(sizeof(ArenaPage) == 0x108, "arena page layout");
static_assert(sizeof(LocalArena) == 0x40, "arena layout");

struct LoadActiveIdlesCapture {
    BSFixedString* projectName;
    LocalArena* arena;
};

struct HkbGraphVisitor {
    LoadActiveIdlesCapture* capture;
};

extern "C" bool FUN_14009b270(ExtraDataList* list, const BSFixedString* projectName,
                               LocalArena* arena);
extern "C" bool FUN_1416a6980(void* singleton, const BSAnimationGraphManager* manager);
extern "C" void FUN_14081d2f0(IAnimationGraphManagerHolder* holder, bool force);
extern "C" void FUN_140f95fb0(const BSAnimationGraphManager* manager,
                               const HkbGraphVisitor* visitor);
extern "C" void FUN_14009b1a0(ExtraDataList* list, const BSFixedString* projectName,
                               const LocalArena* arena);
extern "C" void FUN_141b41d40(BSFixedString* destination, const char* text);
extern "C" int FUN_142936bcc(void (*destructor)());
extern "C" void FUN_142b57d10();
extern "C" BSFixedString DAT_1458d4170;
extern "C" unsigned int DAT_1458d4178;
extern "C" void* DAT_1459db6a8;
extern "C" char DAT_142c4bb83;

namespace BGSAnimationSystemUtils {

// src: PC_PDB_2019 0x140f90ab0
void ApplyActiveDynamicIdlesForLoadedActor(Actor& actor,
                                           const BSAnimationGraphManager& manager) {
    LocalArena loadedDynamicIdleA;
    BSFixedString projectName;
    if (FUN_14009b270(actor.extraDataList, &projectName, &loadedDynamicIdleA)) {
        if (FUN_1416a6980(DAT_1459db6a8, &manager)) {
            FUN_14081d2f0(&actor.graphHolder, false);
        }
        LoadActiveIdlesCapture loadActiveIdles = { &projectName, &loadedDynamicIdleA };
        HkbGraphVisitor myhkbVisitor = { &loadActiveIdles };
        FUN_140f95fb0(&manager, &myhkbVisitor);
        loadedDynamicIdleA.Clear(true);
    }
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_14009b1a0(actor.extraDataList, &DAT_1458d4170, &loadedDynamicIdleA);
}

}
}   // namespace f4m_140f90ab0
