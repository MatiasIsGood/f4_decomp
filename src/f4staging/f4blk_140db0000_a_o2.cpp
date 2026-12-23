// src/f4staging/f4blk_140db0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140dba000
namespace f4m_140dba000 {
void FUN_1405ba7a0(void*, void*, void*);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls FUN_1405ba7a0).
void FUN_140dba000(void* p0, void* p1)
{
    FUN_1405ba7a0(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0xE0), p0, p1);
}
}   // namespace f4m_140dba000

// @f4 0x140dba020
namespace f4m_140dba020 {
// Adds an item to an actor's inventory unless it is already there; an item
// that is already present and equipped is unequipped instead. The add is
// announced, and for the player without silent mode a notification with the
// item name is shown.

class BSString
{
public:
    char*    data;
    uint16_t size;
    uint16_t capacity;
};

int FormatBSString(BSString* out, const char* fmt, ...);

class MemoryManager;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* manager, int* initState);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct TESForm
{
    void*    vtable;
    uint8_t  pad08[0x12];
    uint8_t  formType;
};

struct ResourceScope
{
    bool permitLoading;
    bool permitMutation;
};

struct ReadLock;
struct InventoryEntries;
struct FindItemFunctor;

struct Inventory
{
    uint8_t          pad00[0x58];
    uint8_t          entries[0x20];
    uint8_t          lock[0x08];

    void ForEachItem(FindItemFunctor* functor);
};


struct FindItemFunctor
{
    TESForm** item;
    bool*     found;
    bool*     equipped;
    uint16_t* count;
};

struct RefCounted
{
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct ItemHandle
{
    void*       owner;
    RefCounted* extra;
};

class Actor
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void UnequipItem(TESForm* item, bool silent);

    uint8_t    pad08[0xf0];
    Inventory* inventory;
};

struct ItemNotifier;
struct Interface;

extern Actor*        DAT_1459d6fd0;
extern ItemNotifier* DAT_1459d75c8;
extern Interface*    DAT_145aa4388;
extern const char*   DAT_14372e558;
extern char          DAT_142c4bb83[];

void FUN_140ec2130(ResourceScope* scope, bool permitLoading, bool permitMutation);
void FUN_140ec2180(ResourceScope* scope);
void FUN_141b10930(ReadLock* lock);
void FUN_141b10bf0(ReadLock* lock);
void FUN_140dd2380(void* entries, FindItemFunctor* functor);
void FUN_1403fbb00(Actor* actor, TESForm* item, void** extraList, uint32_t count,
                   void* owner, void* reserved, void* extra);
void FUN_1402f7b50(ItemHandle* handle, TESForm* item, void* extraList);
void FUN_140e1bcd0(ItemNotifier* notifier, Actor* actor, ItemHandle* handle, void* container,
                   uint32_t count, void* extraList, bool announce, bool silent, bool showMessage,
                   bool fromContainer, bool silent2);
const char* FUN_1401599b0(TESForm* item);
void FUN_140ae1e90(const char* text, const char* sound, bool showAlways, bool queue);
void FUN_140ea0630(Interface* ui);

struct ReadGuard
{
    ReadLock* lock;
    void Enter(ReadLock* readLock) { lock = readLock; FUN_141b10930(lock); }
    void Leave() { if (lock) FUN_141b10bf0(lock); }
};

inline void Inventory::ForEachItem(FindItemFunctor* functor)
{
    ReadGuard guard;
    guard.Enter(reinterpret_cast<ReadLock*>(lock));
    FUN_140dd2380(entries, functor);
    guard.Leave();
}

void FUN_140dba020(Actor* actor, TESForm* item, bool silent, bool quiet)
{
    ResourceScope scope;
    FUN_140ec2130(&scope, actor == DAT_1459d6fd0 && quiet, false);

    bool add = true;
    uint32_t count = 1;
    if (actor->inventory)
    {
        bool found = false;
        bool equipped = false;
        uint16_t heldCount = 0;
        FindItemFunctor functor = { &item, &found, &equipped, &heldCount };
        actor->inventory->ForEachItem(&functor);
        if (found)
        {
            if (equipped)
            {
                actor->UnequipItem(item, silent);
                add = false;
            }
            if (item->formType == 0x2c)
                count = heldCount;
        }
        else
        {
            void* extraList = 0;
            FUN_1403fbb00(actor, item, &extraList, count, 0, 0, 0);
        }
    }

    if (add)
    {
        ItemHandle handle;
        FUN_1402f7b50(&handle, item, 0);
        FUN_140e1bcd0(DAT_1459d75c8, actor, &handle, 0, count, 0, true, silent, !quiet, false, silent);
        RefCounted* extra = handle.extra;
        if (extra && _InterlockedDecrement(&extra->refCount) == 0)
            extra->Destroy(1);

        if (actor == DAT_1459d6fd0 && !quiet)
        {
            BSString text;
            text.data = 0;
            text.size = 0;
            text.capacity = 0;
            FormatBSString(&text, "%s %s", FUN_1401599b0(item), DAT_14372e558);
            char* data = text.data;
            FUN_140ae1e90(data ? data : DAT_142c4bb83, 0, true, true);
            FUN_140ea0630(DAT_145aa4388);
            if (data)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, data, false);
            }
        }
    }

    FUN_140ec2180(&scope);
}
}   // namespace f4m_140dba020

// @f4 0x140dba630
namespace f4m_140dba630 {
extern const void *DAT_142c49db8[];
extern const void *DAT_142c496c8[];

struct ScrapArrayFunctor {
  const void *const *vtable;
  void *allocator;
};

class BSScrapArrayAllocator {
public:
  void *allocator;
  void *data;
  uint32_t capacity;
};

template <class T> struct BSTArrayIterator {
  BSTArrayIterator(T *p) : m_ptr(p) {}
  BSTArrayIterator &operator++() {
    ++m_ptr;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return m_ptr != other.m_ptr;
  }
  T &operator*() const { return *m_ptr; }

  T *m_ptr;
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  __forceinline T *Data() const { return static_cast<T *>(this->data); }
  __forceinline BSTArrayIterator<T> begin() {
    return this->size == 0 ? 0 : Data();
  }
  __forceinline BSTArrayIterator<T> end() {
    return this->size == 0 ? 0 : Data() + this->size;
  }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

enum DAYS_OF_THE_WEEK {
  Sunday,
  Monday,
  Tuesday,
  Wednesday,
  Thursday,
  Friday,
  Saturday
};
struct PackageDating {
  int iHour, iDay, iMonth, iYear;
};
struct PACK_SCHED_DATA {
  char eMonth, eDayOfWeek, cDate, cHour, cMin;
  int iDuration;
};
class PackageSchedule {
public:
  PACK_SCHED_DATA PSData;
  float GetPackageStartTime();
};
class TESObjectREFR;
class TESPackage {
public:
  char formData[32];
  struct PackageData {
    unsigned iPackFlags;
    char settings[12];
  } PackData;
  void *pPackData;
  void *pPackLoc;
  void *pPackTarg;
  void *pIdleCollection;
  PackageSchedule packSched;
  bool hasFlag(unsigned bit) const {
    return ((PackData.iPackFlags >> bit) & 1) != 0;
  }
  void RebuildProcedureTypeIfNecessary(TESObjectREFR *);
};
extern unsigned short FUN_1401ce7c0(int);
class Actor {
protected:
  void FindMissedPackages(BSScrapArray<TESPackage *> &,
                          BSScrapArray<TESPackage *> &, PackageDating,
                          const PackageDating &, DAYS_OF_THE_WEEK,
                          TESObjectREFR *) const;
};

// src: PC_PDB_2019 0x140dba630
void Actor::FindMissedPackages(BSScrapArray<TESPackage *> &arInput,
                               BSScrapArray<TESPackage *> &arReturn,
                               PackageDating aStartDate,
                               const PackageDating &arEndDate,
                               DAYS_OF_THE_WEEK aeDay,
                               TESObjectREFR *apLinkedRef) const {
  bool counted = false;
  unsigned count = 0;
  bool complete = false;
  while (!complete) {
    if (aStartDate.iDay == arEndDate.iDay &&
        aStartDate.iMonth == arEndDate.iMonth &&
        aStartDate.iYear == arEndDate.iYear)
      aStartDate.iHour = arEndDate.iHour;
    else
      aStartDate.iHour = 24;
    for (auto it = arInput.begin(), end = arInput.end(); it != end; ++it) {
      TESPackage *package = *it;
      if (!package->hasFlag(2))
        continue;
      if (!counted)
        ++count;
      PackageSchedule *schedule = &package->packSched;
      if (!schedule ||
          (schedule->PSData.eMonth &&
           schedule->PSData.eMonth > aStartDate.iMonth) ||
          (schedule->PSData.cDate &&
           schedule->PSData.cDate > aStartDate.iDay) ||
          (schedule->PSData.eDayOfWeek != -1 &&
           schedule->PSData.eDayOfWeek > aeDay) ||
          (schedule->PSData.cHour != -1 &&
           schedule->GetPackageStartTime() > aStartDate.iHour))
        continue;
      unsigned found = ~0u;
      for (unsigned i = 0; i < arReturn.size && found == ~0u; ++i) {
        if (arReturn.Data()[i] == package)
          found = i;
      }
      if (found != ~0u)
        continue;
      package->RebuildProcedureTypeIfNecessary(apLinkedRef);
      unsigned capacity = arReturn.capacity;
      ScrapArrayFunctor functor;
      functor.vtable = DAT_142c49db8;
      functor.allocator = &arReturn;
      unsigned index = arReturn.AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
          capacity, sizeof(TESPackage *));
      functor.vtable = DAT_142c496c8;
      if (index != ~0u)
        new (&arReturn.Data()[index]) TESPackage *(package);
    }
    counted = true;
    complete = arReturn.size == count;
    ++aStartDate.iDay;
    if (aStartDate.iDay > FUN_1401ce7c0(aStartDate.iMonth)) {
      ++aStartDate.iMonth;
      aStartDate.iDay = 0;
      if (aStartDate.iMonth >= 13) {
        ++aStartDate.iYear;
        aStartDate.iMonth = 1;
      }
    }
    aStartDate.iHour = 0;
    if (complete || !(aStartDate.iDay < arEndDate.iDay ||
                      aStartDate.iMonth < arEndDate.iMonth ||
                      aStartDate.iYear < arEndDate.iYear ||
                      (aStartDate.iDay <= arEndDate.iDay &&
                       aStartDate.iMonth <= arEndDate.iMonth &&
                       aStartDate.iYear <= arEndDate.iYear &&
                       aStartDate.iHour != arEndDate.iHour)))
      break;
  }
}
}   // namespace f4m_140dba630

// @f4 0x140dba8b0
namespace f4m_140dba8b0 {
extern "C" void* FUN_14008a430(void* self);
extern "C" bool FUN_1404120b0(void* self, void* a, void* b);

struct Cls_140dba8b0 {
    uint8_t unk00[0x100];
    void* unk100;
    uint8_t unk108[0x310];
    void* unk418;
};

extern "C" bool FUN_140dba8b0(Cls_140dba8b0* self, void* a, void* b)
{
    void* rdi = b;
    if (b == nullptr) {
        rdi = FUN_14008a430(self->unk100);
    }
    bool result = FUN_1404120b0(self, a, rdi);
    if (a != nullptr && !result) {
        void* p = self->unk418;
        if (p != nullptr) {
            void* obj = reinterpret_cast<uint8_t*>(p) + 0x80;
            void** vtbl = *reinterpret_cast<void***>(obj);
            bool r = reinterpret_cast<bool(*)(void*, void*, void*)>(vtbl[1])(obj, a, rdi);
            if (r) {
                result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140dba8b0

// @f4 0x140dba950
namespace f4m_140dba950 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1409c8880(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140dba950(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[132]);
    if (ptr != nullptr) {
        FUN_1409c8880(ptr);
        HeapFree(ptr);
        self[132] = nullptr;
        return;
    }
    self[132] = nullptr;
}
}   // namespace f4m_140dba950
