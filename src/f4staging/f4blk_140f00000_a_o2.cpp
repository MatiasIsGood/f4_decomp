// src/f4staging/f4blk_140f00000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x140f0a2d0
namespace f4m_140f0a2d0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern uint32_t DAT_145aa4390;

void FUN_141b0f450(void* manager, int* state) throw();

void* AllocateDefaultAlignedBytes(uint64_t size) throw();

struct Item_140f0a2d0
{
    char pad00[4];
    int32_t slot;                   // 0x04
    char pad08[4];
    uint32_t generation;            // 0x0c
};

struct ListNode_140f0a2d0
{
    Item_140f0a2d0* item;           // 0x00
    ListNode_140f0a2d0* next;       // 0x08

    ListNode_140f0a2d0() throw() { item = 0; next = 0; }
    explicit ListNode_140f0a2d0(Item_140f0a2d0* i) throw() { next = 0; item = i; }
};


struct Registry_140f0a2d0
{
    char padc0[0xc0];
    ListNode_140f0a2d0* lists[7];   // 0xc0

    void FUN_140f0a2d0(Item_140f0a2d0* item);
};

void Registry_140f0a2d0::FUN_140f0a2d0(Item_140f0a2d0* item)
{
    if (!item)
        return;
    if (item->generation != DAT_145aa4390)
        return;
    int32_t slot = item->slot;
    if ((uint32_t)slot > 6)
        return;

    ListNode_140f0a2d0* head = lists[slot];
    if (!head)
    {
        void* memory = AllocateDefaultAlignedBytes(sizeof(ListNode_140f0a2d0));
        head = memory ? new (memory) ListNode_140f0a2d0() : 0;
    }
    for (ListNode_140f0a2d0* node = head; node; node = node->next)
    {
        if (node->item == item)
        {
            lists[item->slot] = head;
            return;
        }
    }
    if (head->item)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(sizeof(ListNode_140f0a2d0), 0, false);
        ListNode_140f0a2d0* node = memory ? new (memory) ListNode_140f0a2d0(head->item) : 0;
        node->next = head->next;
        head->next = node;
    }
    head->item = item;
    lists[item->slot] = head;
}
}   // namespace f4m_140f0a2d0

// @f4 0x140f0a9b0
namespace f4m_140f0a9b0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
extern const ActorHandle DAT_1438cce04;
inline ActorHandle GetActorHandle(Actor *actor) {
  if (actor && !(actor->refCount & 0x3ff))
    return DAT_1438cce04;
  return ActorManager::CreateHandle(actor);
}

namespace PackageNS {
enum CRIME_TYPE { CRIME_TYPE_NONE = -1 };
}

class Crime {
public:
  unsigned iRefCount;
  PackageNS::CRIME_TYPE eCrimeType;
  RefHandle hCrimetarget;
  ActorHandle hCriminal;
  char crimeData[0x48 - 0x10];
  unsigned iCrimeNumber;
  bool DoesActorKnowaboutCrime(ActorHandle) const throw();
};

class ProcessLists {
public:
  char processState[0xc0];
  BSSimpleList<Crime *> *GlobalCrimeListArray[7];
  bool IsCrimeinGlobalCrimeList(Actor *apTarget, Actor *apCriminal,
                                Actor *apAwareCrime,
                                PackageNS::CRIME_TYPE aeType, TESForm *,
                                unsigned int aiCrimeNumber);
};

// src: PC_PDB_2019 0x140f0a9b0
bool ProcessLists::IsCrimeinGlobalCrimeList(Actor *apTarget, Actor *apCriminal,
                                            Actor *apAwareCrime,
                                            PackageNS::CRIME_TYPE aeType,
                                            TESForm *,
                                            unsigned int aiCrimeNumber) {
  if (aeType < 0 || aeType > 7)
    return false;
  BSSimpleList<Crime *> *node = GlobalCrimeListArray[aeType];
  while (node) {
    Crime *crime = node->m_item;
    if (!crime)
      break;
    node = node->m_pkNext;
    if (crime->eCrimeType == aeType) {
      NiPointer<Actor> spcriminal;
      ActorManager::GetSmartPointer(ActorHandle(crime->hCriminal), spcriminal);
      NiPointer<TESObjectREFR> spcrimeRef;
      RefManager::GetSmartPointer(RefHandle(crime->hCrimetarget), spcrimeRef);
      if (spcriminal.ptr == apCriminal &&
          (spcrimeRef.ptr == apTarget || !apTarget) &&
          (aiCrimeNumber == -1 || aiCrimeNumber == crime->iCrimeNumber)) {
        if (!apAwareCrime ||
            crime->DoesActorKnowaboutCrime(GetActorHandle(apAwareCrime)))
          return true;
      }
    }
  }
  return false;
}
}   // namespace f4m_140f0a9b0

// @f4 0x140f0abb0
namespace f4m_140f0abb0 {
struct Item_140f0abb0
{
    uint32_t unk00;
    int32_t  type; // 0x04
};

struct Handler_140f0abb0;
void FUN_140e6d710(Handler_140f0abb0* handler, Item_140f0abb0*& item, void* a, void* b);

struct Object_140f0abb0
{
    void FUN_140f0abb0(Item_140f0abb0* item);

    uint8_t            unk00[0xc0];
    Handler_140f0abb0* handlers[8]; // 0xc0
};

// Hands the item to the handler registered for its type.
void Object_140f0abb0::FUN_140f0abb0(Item_140f0abb0* item)
{
    if (item)
    {
        int32_t type = item->type;
        if (type >= 0 && type < 8)
        {
            Handler_140f0abb0* handler = handlers[type];
            if (handler)
            {
                FUN_140e6d710(handler, item, NULL, NULL);
            }
        }
    }
}
}   // namespace f4m_140f0abb0

// @f4 0x140f0af10
namespace f4m_140f0af10 {
class TESFaction;

class Crime {
public:
    unsigned int iRefCount;
    int ecrime;
    unsigned int hCrimetarget;
    unsigned int hCriminal;
    bool breported;
    void* pObjectStolen;
    unsigned int iNumberstolen;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pOwnership;
    unsigned int iCrimeNumber;
    bool bguardrespond;
    unsigned int iCrimeStamp;
    float fCrimeTimeStamp;
    unsigned int iCrimeGoldAdded;
    TESFaction* pCrimeFaction;
};

class ProcessLists {
public:
    virtual void VirtualSlot00();

    bool IsEnemyFactionofOtherCrime(TESFaction* apFaction, Crime* apCrime);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];
};

// src: PC_PDB_2019 0x140f0af10
bool ProcessLists::IsEnemyFactionofOtherCrime(TESFaction* apFaction, Crime* apCrime) {
    bool bEnemy = false;
    BSSimpleList<Crime*>* pList = GlobalCrimeListArray[3];
    if (pList) {
        for (BSSimpleList<Crime*>* pNode = pList; pNode; pNode = pNode->m_pkNext) {
            if (!pNode->m_pkNext && !pNode->m_item) {
                break;
            }
            if (bEnemy) {
                break;
            }
            Crime* pCrime = pNode->m_item;
            if (pCrime != apCrime && pCrime->pCrimeFaction == apFaction) {
                bEnemy = true;
            }
        }
    }
    if (!bEnemy) {
        pList = GlobalCrimeListArray[4];
        if (pList) {
            for (BSSimpleList<Crime*>* pNode = pList; pNode; pNode = pNode->m_pkNext) {
                if (!pNode->m_pkNext && !pNode->m_item) {
                    break;
                }
                if (bEnemy) {
                    break;
                }
                Crime* pCrime = pNode->m_item;
                if (pCrime != apCrime && pCrime->pCrimeFaction == apFaction) {
                    bEnemy = true;
                }
            }
        }
    }
    return bEnemy;
}
}   // namespace f4m_140f0af10
