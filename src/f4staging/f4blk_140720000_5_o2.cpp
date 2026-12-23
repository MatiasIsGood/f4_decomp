// src/f4staging/f4blk_140720000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140725000
namespace f4m_140725000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407241c0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140725000(void* apArg1, int apArg2)
{
    FUN_1407241c0(apArg1, apArg2);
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
}   // namespace f4m_140725000

// @f4 0x140725060
namespace f4m_140725060 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140e228d0(void* object);

// src: RTTI (UseWeaponActorPackageData, vtable slot 0 is its scalar deleting destructor)
class UseWeaponActorPackageData
{
public:
	virtual ~UseWeaponActorPackageData() { FUN_140e228d0(this); }

	void* FUN_140725060(unsigned int flags);
};

void* UseWeaponActorPackageData::FUN_140725060(unsigned int flags)
{
	this->UseWeaponActorPackageData::~UseWeaponActorPackageData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140725060

// @f4 0x1407250c0
namespace f4m_1407250c0 {
// src: RTTI .?AVActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorPackageData {
public:
    virtual void FUN_140725110();  // vtable slot 3
    virtual void FUN_1407250c0();  // vtable slot 4
    virtual void FUN_1407250f0();  // vtable slot 7
    virtual void FUN_140725100();  // vtable slot 8
};

// Does nothing in this class.
void ActorPackageData::FUN_1407250c0()
{
}
}   // namespace f4m_1407250c0

// @f4 0x1407250d0
namespace f4m_1407250d0 {
// src: RTTI .?AVUseWeaponActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class UseWeaponActorPackageData {
public:
    virtual uint32_t FUN_1407250d0();  // vtable slot 1
    virtual void FUN_140724b70();  // vtable slot 5
    virtual void FUN_140724b60();  // vtable slot 9
};

// Returns the constant 16 for this class.
uint32_t UseWeaponActorPackageData::FUN_1407250d0()
{
    return 16;
}
}   // namespace f4m_1407250d0

// @f4 0x1407250e0
namespace f4m_1407250e0 {
class ActorPackageData;

int FUN_1407250e0(const ActorPackageData*)
{
    return 0;
}
}   // namespace f4m_1407250e0

// @f4 0x1407250f0
namespace f4m_1407250f0 {
// src: RTTI .?AVActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorPackageData {
public:
    virtual void FUN_140725110();  // vtable slot 3
    virtual void FUN_1407250c0();  // vtable slot 4
    virtual void FUN_1407250f0();  // vtable slot 7
    virtual void FUN_140725100();  // vtable slot 8
};

// Does nothing in this class.
void ActorPackageData::FUN_1407250f0()
{
}
}   // namespace f4m_1407250f0

// @f4 0x140725100
namespace f4m_140725100 {
// src: RTTI .?AVActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorPackageData {
public:
    virtual void FUN_140725110();  // vtable slot 3
    virtual void FUN_1407250c0();  // vtable slot 4
    virtual void FUN_1407250f0();  // vtable slot 7
    virtual void FUN_140725100();  // vtable slot 8
};

// Does nothing in this class.
void ActorPackageData::FUN_140725100()
{
}
}   // namespace f4m_140725100

// @f4 0x140725110
namespace f4m_140725110 {
// src: RTTI .?AVActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorPackageData {
public:
    virtual void FUN_140725110();  // vtable slot 3
    virtual void FUN_1407250c0();  // vtable slot 4
    virtual void FUN_1407250f0();  // vtable slot 7
    virtual void FUN_140725100();  // vtable slot 8
};

// Does nothing in this class.
void ActorPackageData::FUN_140725110()
{
}
}   // namespace f4m_140725110

// @f4 0x140725120
namespace f4m_140725120 {
struct Memberc
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	Memberc kc;
};
void FUN_1405a0e50(void* apThis);

Object* FUN_140725120(Object* apThis)
{
	FUN_1405a0e50(&apThis->kc);
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_140725120

// @f4 0x140725150
namespace f4m_140725150 {
struct Object;

struct Memberc_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x4];
	Memberc_Object kc;
};

void FUN_1405a0f50(void*, unsigned int);
void FUN_1405a0e60(void*);

void FUN_140725150(Object* apThis)
{
	apThis->u0 = 0;
	FUN_1405a0f50(&apThis->kc, 0);
	FUN_1405a0e60(&apThis->kc);
}
}   // namespace f4m_140725150

// @f4 0x140725180
namespace f4m_140725180 {
extern "C" void FUN_1405a0e70(void* param_rcx, void* param_rdx, uint32_t param_r8, void* param_r9);

void FUN_140725180(void* param_rcx, void* param_rdx)
{
    void* stack_buffer_r9;
    FUN_1405a0e70((uint8_t*)param_rcx + 0xC, param_rdx, 0, &stack_buffer_r9);
}
}   // namespace f4m_140725180

// @f4 0x1407251b0
namespace f4m_1407251b0 {
struct TESFile;
struct TESIdleForm;
struct TESTopic;
struct BGSTopicSubtypeUnion;

// src: PDB 1.10.155
void FUN_1405a0f50(BGSTopicSubtypeUnion* aUnion, TESTopic* aTopic);
void FUN_1405a1020(BGSTopicSubtypeUnion* aUnion, TESFile* aFile);
int FUN_1401316e0(TESFile* aFile);
void FUN_140131730(TESFile* aFile);
void FUN_1401317f0(TESFile* aFile, unsigned int* outData, unsigned int aSize);

// src: PDB 1.10.155
struct BGSTopicSubtypeUnion
{
  unsigned int value;
};

// src: PDB 1.10.155
struct PackageEventAction
{
  TESIdleForm* pIdle;
  int eType;
  BGSTopicSubtypeUnion topicSubtype;
};

// PackageEventAction::Load  // src: PDB 1.10.155
void FUN_1407251b0(PackageEventAction* aAction, TESFile* apFile)
{
  unsigned int iid;
  aAction->pIdle = nullptr;
  FUN_1405a0f50(&aAction->topicSubtype, nullptr);

  while (true)
  {
    int chunk = FUN_1401316e0(apFile);
    switch (chunk)
    {
    case 0x4d414e49:
      FUN_1401317f0(apFile, &iid, 4);
      aAction->pIdle = reinterpret_cast<TESIdleForm*>(static_cast<size_t>(iid));
      break;
    case 0x4d414e54:
      FUN_1401317f0(apFile, &iid, 4);
      FUN_1405a0f50(&aAction->topicSubtype, reinterpret_cast<TESTopic*>(static_cast<size_t>(iid)));
      return;
    case 0x4f544450:
      FUN_1405a1020(&aAction->topicSubtype, apFile);
      return;
    }
    FUN_140131730(apFile);
  }
}
}   // namespace f4m_1407251b0

// @f4 0x140725270
namespace f4m_140725270 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_1405a1010(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback140725270_6e)(uint64_t);

extern unsigned char DAT_1436cbc98[];
extern unsigned char DAT_1436cb140[];

uint64_t FUN_140725270(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg1);
    outputValue1 = value101;
    const uint64_t callResult281 = FUN_140153690(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult281);
    const uint32_t value461 = outputValue1;
    const uint64_t callResult501 = FUN_140152c90(value461);
    const uint64_t callResult821 = FUN_142936c62(callResult501, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cbc98), 0);
    if (!(callResult821 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1) = callResult821;
    } else {
        const uint32_t value971 = outputValue1;
        if (!(value971 == 0)) {
            const uint64_t value1041 = *reinterpret_cast<const uint64_t*>(arg2);
            (*reinterpret_cast<const MemberCallback140725270_6e*>(value1041 + 0x1c8))(arg2);
            *reinterpret_cast<uint64_t*>(arg1) = 0;
        }
    }
    const uint64_t callResult1301 = FUN_1405a1010(arg1 + 0xc, arg2);
    return callResult1301;
}
}   // namespace f4m_140725270

// @f4 0x140725310
namespace f4m_140725310 {
uint64_t FUN_1405a1100(uint64_t, uint64_t);

bool FUN_140725310(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value2 == value1)) {
        return static_cast<bool>(1);
    }
    const uint64_t callResult1 = FUN_1405a1100((arg1 + 12), (arg2 + 12));
    return static_cast<uint8_t>(callResult1) != 0;
}
}   // namespace f4m_140725310

// @f4 0x140725340
namespace f4m_140725340 {
struct Arg1;
struct Object;

struct Memberc_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	Memberc_Arg1 kc;
};

struct Memberc_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	Memberc_Object kc;
};

void FUN_1405a10a0(void*, void*);

void FUN_140725340(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	FUN_1405a10a0(&apThis->kc, &apArg1->kc);
	unsigned int v0 = apArg1->u8;
	apThis->u8 = v0;
}
}   // namespace f4m_140725340

// @f4 0x1407253a0
namespace f4m_1407253a0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_1407253a0(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_1407253a0

// @f4 0x1407253c0
namespace f4m_1407253c0 {
void FUN_140725950(void*);
void FUN_140725e70(void*);

void FUN_1407253c0(void* apArg1)
{
    FUN_140725950(apArg1);
    FUN_140725e70(apArg1);
}
}   // namespace f4m_1407253c0

// @f4 0x1407253f0
namespace f4m_1407253f0 {
struct Node
{
    uint64_t value;
    Node* next;
};

bool FUN_1407253f0(Node* node, uint64_t value)
{
    while (node != NULL && node->value != value)
        node = node->next;
    return node != NULL;
}
}   // namespace f4m_1407253f0

// @f4 0x140725410
namespace f4m_140725410 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
struct Node{void* item;Node* next;Node(void* p):item(p),next(0){}static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,0,false);}void FUN_140725410(void*);};
void Node::FUN_140725410(void* value){if(!value)return;Node* last=this;while(last->next)last=last->next;if(last->item)last->next=new Node(value);else last->item=value;}
}   // namespace f4m_140725410

// @f4 0x1407254d0
namespace f4m_1407254d0 {
void FUN_141b0f450(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class TESPackage;
typedef BSSimpleList<TESPackage*> PackageNode;

void FUN_140726010(PackageNode* apList, TESPackage* const& arItem, void* apfnCreate, void* apData);   // BSSimpleList::AddTail
void FUN_140726140(PackageNode* apList, TESPackage* const& arItem, void* apfnDelete, void* apData);   // BSSimpleList::Remove
void FUN_140726340(PackageNode* apList, void* apfnDelete, void* apData);                             // BSSimpleList::RemoveHead

// The node constructor, inlined.  src: reasoned name
template <class T>
__forceinline BSSimpleList<T>* Construct(BSSimpleList<T>* apNode, const T& arItem)
{
    apNode->m_item = arItem;
    apNode->m_pkNext = 0;
    return apNode;
}

// BSSimpleList::AddHead, inlined: puts an item in front of the list's first item.  src: reasoned name
template <class T>
__forceinline void AddHead(BSSimpleList<T>* apList, T arItem)
{
    if (arItem) {
        if (apList->m_item) {
            void* pMemory = GetMemoryManager().Allocate(sizeof(BSSimpleList<T>), 0, false);
            BSSimpleList<T>* pNode = pMemory ? Construct((BSSimpleList<T>*)pMemory, apList->m_item) : 0;
            pNode->m_pkNext = apList->m_pkNext;
            apList->m_pkNext = pNode;
            apList->m_item = arItem;
        } else {
            apList->m_item = arItem;
        }
    }
}

// src: PC_PDB_2019
class PackageList {
public:
    bool MovePackage(TESPackage* apPack, bool abDown);

    BSSimpleList<TESPackage*> listPackages;
};

// src: PC_PDB_2019 0x1407254d0
bool PackageList::MovePackage(TESPackage* apPack, bool abDown)
{
    PackageNode* pPrev = 0;
    PackageNode* pNext = 0;
    PackageNode* pNode = &listPackages;
    while (pNode) {
        pNext = pNode->m_pkNext;
        if (!pNext && !pNode->m_item) break;
        if (pNode->m_item == apPack) break;
        pPrev = pNode;
        pNode = pNext;
    }
    if (!pNode) return false;

    if (abDown) {
        if (!pNext) return false;
        PackageNode* pAfter = pNext->m_pkNext;
        if (pAfter) AddHead(pAfter, apPack);
        else FUN_140726010(pNext, apPack, 0, 0);
        if (pPrev) FUN_140726140(pPrev, apPack, 0, 0);
        else FUN_140726340(pNode, 0, 0);
        return true;
    }

    if (!pPrev) return false;
    AddHead(pPrev, apPack);
    FUN_140726140(pPrev->m_pkNext, apPack, 0, 0);
    return true;
}
}   // namespace f4m_1407254d0

// @f4 0x1407256d0
namespace f4m_1407256d0 {
class TESPackage;
struct MemoryManager {
  void FUN_141b0f450(int *);
  void *FUN_141b0efd0(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

struct PackageNode {
  TESPackage *value;
  PackageNode *next;
  PackageNode(TESPackage *package) : value(package), next(0) {}
  void FUN_140726010(TESPackage *const &, void *, void *);
  void FUN_140726140(TESPackage *const &, void *, void *);
};
struct PackageList : PackageNode {
  void InsertPackageAt(TESPackage *, TESPackage *, bool);
};
// src: PDB, package-list insertion relative to an existing package.
void PackageList::InsertPackageAt(TESPackage *package, TESPackage *anchor,
                                  bool after) {
  if (package && package != anchor) {
    TESPackage *const inserted = package;
    TESPackage *removed = package;
    FUN_140726140(removed, 0, 0);
    if (!anchor) {
      if (after)
        FUN_140726010(package, 0, 0);
      else {
        PackageNode *head = this;
        if (head->value) {
          if (DAT_1438cce00 != 2)
            DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
          void *storage =
              DAT_1438cc980.FUN_141b0efd0(sizeof(PackageNode), 0, false);
          PackageNode *old = new (storage) PackageNode(head->value);
          old->next = head->next;
          head->next = old;
        }
        head->value = inserted;
      }
    } else {
      PackageNode *found = 0;
      for (PackageNode *node = this; node && node->value && !found;
           node = node->next)
        if (node->value == anchor)
          found = node;
      if (found) {
        if (after) {
          if (found->next) {
            PackageNode *head = found->next;
            if (head->value) {
              if (DAT_1438cce00 != 2)
                DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
              void *storage =
                  DAT_1438cc980.FUN_141b0efd0(sizeof(PackageNode), 0, false);
              PackageNode *old = new (storage) PackageNode(head->value);
              old->next = head->next;
              head->next = old;
            }
            head->value = inserted;
          } else
            found->FUN_140726010(package, 0, 0);
        } else {
          {
            PackageNode *head = found;
            if (head->value) {
              if (DAT_1438cce00 != 2)
                DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
              void *storage =
                  DAT_1438cc980.FUN_141b0efd0(sizeof(PackageNode), 0, false);
              PackageNode *old = new (storage) PackageNode(head->value);
              old->next = head->next;
              head->next = old;
            }
            head->value = inserted;
          }
        }
      }
    }
  }
}
}   // namespace f4m_1407256d0

// @f4 0x140725920
namespace f4m_140725920 {
struct Object;
struct Arg;
void FUN_140726140(Object* object, Arg** arg, void* first, void* second);

// Forwards the argument by address with no extras.
void FUN_140725920(Object* object, Arg* arg)
{
    FUN_140726140(object, &arg, 0, 0);
}
}   // namespace f4m_140725920

// @f4 0x140725950
namespace f4m_140725950 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* heap, int32_t* state);

struct ListNode {
    ListNode* head;
    ListNode* next;
};

void FUN_140726270(ListNode* list, void* callback, void* context);

static inline void HeapFree(void* p)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(p, false);
}

void FUN_140725950(ListNode* list)
{
    if (list->next) {
        ListNode* rest;
        do {
            ListNode* first = list->next;
            rest = first->next;
            first->next = 0;
            ListNode* dead = list->next;
            if (dead) {
                FUN_140726270(dead, 0, 0);
                HeapFree(dead);
            }
            list->next = rest;
        } while (rest);
    }
    list->head = 0;
}
}   // namespace f4m_140725950

// @f4 0x140725a00
namespace f4m_140725a00 {
void FUN_141b0f450(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class TESFile;

// src: PC_PDB_2019 (layout); virtual functions: modding community
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019
class TESForm : public BaseFormComponent {
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019
class TESPackage : public TESForm {
};

class DynamicMemoryManagementPol;

// src: modding community
template <class T, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    // The inlined destructor.
    void Free()
    {
        if (pString) {
            GetMemoryManager().Deallocate(pString, false);
            pString = 0;
        }
    }

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSSimpleList<TESPackage*> PackageNode;

void FUN_140726270(PackageNode* apList, void* apfnDelete, void* apData);   // BSSimpleList::RemoveAll

// Deletes a node taken out of a list (BSSimpleList destructor and operator delete, inlined).  src: reasoned name
__forceinline void DeleteNode(PackageNode* apNode)
{
    apNode->m_pkNext = 0;
    FUN_140726270(apNode, 0, 0);
    GetMemoryManager().Deallocate(apNode, false);
}

// BSSimpleList::RemoveHead, inlined.  src: reasoned name
__forceinline void RemoveHead(PackageNode* apList)
{
    PackageNode* pNext = apList->m_pkNext;
    if (pNext) {
        apList->m_pkNext = pNext->m_pkNext;
        apList->m_item = pNext->m_item;
        DeleteNode(pNext);
    } else {
        apList->m_item = 0;
    }
}

// BSSimpleList::Remove, inlined.  src: reasoned name
__forceinline void Remove(PackageNode* apList, TESPackage* const& arItem)
{
    if (!arItem) return;
    if (!apList->m_pkNext && !apList->m_item) return;
    PackageNode* pNode = apList;
    PackageNode* pPrev = apList;
    for (; pNode; pNode = pNode->m_pkNext) {
        if (pNode->m_item == arItem) {
            if (pNode == apList) {
                RemoveHead(apList);
            } else {
                pPrev->m_pkNext = pNode->m_pkNext;
                DeleteNode(pNode);
            }
            return;
        }
        pPrev = pNode;
    }
}

// src: PC_PDB_2019
class PackageList {
public:
    void InitItem(TESForm* apOwner);
    static bool GetIsValidPackage(TESPackage* apPackage, BSStringT<char, -1, DynamicMemoryManagementPol>& arWarning, TESForm* apOwner);

    BSSimpleList<TESPackage*> listPackages;
};

// src: PC_PDB_2019 0x140725a00
void PackageList::InitItem(TESForm* apOwner)
{
    PackageNode* pPrev = 0;
    TESFile* pFile = apOwner ? apOwner->GetFile(-1) : 0;
    PackageNode* pNode = &listPackages;
    while (pNode && !(!pNode->m_pkNext && !pNode->m_item)) {
        uint32_t tempint = (uint32_t)(uintptr_t)pNode->m_item;
        if (apOwner) TESForm::AddCompileIndex(tempint, pFile);
        TESPackage* pPackage = dynamic_cast<TESPackage*>(TESForm::GetFormByNumericID(tempint));
        bool bValid = false;
        char* pWarn = 0;
        BSStringT<char, -1, DynamicMemoryManagementPol> cwarnBuf;
        if (pPackage) { bValid = GetIsValidPackage(pPackage, cwarnBuf, apOwner); pWarn = cwarnBuf.pString; }
        if (bValid) {
            pNode->m_item = pPackage;
            pPrev = pNode;
            pNode = pNode->m_pkNext;
        } else if (pPrev) {
            Remove(pPrev, (TESPackage*)(uintptr_t)tempint);
            pNode = pPrev->m_pkNext;
        } else {
            RemoveHead(pNode);
        }
        if (pWarn) {
            GetMemoryManager().Deallocate(pWarn, false);
            cwarnBuf.pString = 0;
        }
    }
}
}   // namespace f4m_140725a00

// @f4 0x140725c90
namespace f4m_140725c90 {
extern "C" void FUN_140725950(void* self);
extern "C" void FUN_140725410(void* self, void* item);

struct Node_140725c90 {
    void* unk00;
    Node_140725c90* unk08;
};

extern "C" void FUN_140725c90(void* self, Node_140725c90* node)
{
    FUN_140725950(self);
    if (node->unk08 != nullptr || node->unk00 != nullptr) {
        do {
            FUN_140725410(self, node->unk00);
            node = node->unk08;
        } while (node != nullptr);
    }
}
}   // namespace f4m_140725c90

// @f4 0x140725ce0
namespace f4m_140725ce0 {
class TESPackage;
class BSString;

// A form's virtual functions up to slot 58 (vtable offset 0x1D0), which gives its editor id.
class PackageCheckFormVirtuals58 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// A reference's virtual functions up to slot 26 (vtable offset 0xD0), which writes its display name.
class PackageCheckRefVirtuals26 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void GetDisplayName(char* buffer, uint32_t size);  // 26
};

void FUN_140044040(BSString* text, const char* value, uint32_t unk);   // sets the text
void FUN_14006e490(BSString* text, const char* format, ...);          // formats into the text
void FUN_14006e150(BSString* text, const char* value);                // appends to the text
uint32_t FUN_140718fa0(TESPackage* package);                          // the package's type

// A form's id (+0x14).
inline uint32_t PackageCheckFormID(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

// src: STRING "Combat override package '%s' (%08X) is invalid" (this check's messages); reasoned name (the real name
// is not known yet).
// Whether a package can be run: a missing package, a template package (procedure type 0x13), a combat override
// package (type 4) or a quest-owned package (+0x70) is not, and the reason is written to the message, followed by
// " on <reference name>" when a reference is given and a final ".".
bool FUN_140725ce0(TESPackage* package, BSString* message, PackageCheckRefVirtuals26* ref)
{
    if (!package) {
        FUN_140044040(message, "Package is null.", 0);
    } else if (reinterpret_cast<const uint8_t*>(package)[0x24] == 0x13) {
        const uint32_t formID = PackageCheckFormID(package);
        FUN_14006e490(message, "Template package '%s' (%08X) is invalid",
                      reinterpret_cast<PackageCheckFormVirtuals58*>(package)->GetFormEditorID(), formID);
    } else if (FUN_140718fa0(package) == 4) {
        const uint32_t formID = PackageCheckFormID(package);
        FUN_14006e490(message, "Combat override package '%s' (%08X) is invalid",
                      reinterpret_cast<PackageCheckFormVirtuals58*>(package)->GetFormEditorID(), formID);
    } else if (*reinterpret_cast<void**>(reinterpret_cast<char*>(package) + 0x70)) {
        const uint32_t formID = PackageCheckFormID(package);
        FUN_14006e490(message, "Quest owned package '%s' (%08X) is invalid",
                      reinterpret_cast<PackageCheckFormVirtuals58*>(package)->GetFormEditorID(), formID);
    } else {
        return true;
    }
    if (ref) {
        char name[512];
        ref->GetDisplayName(name, 0x200);
        FUN_14006e150(message, " on ");
        FUN_14006e150(message, name);
    }
    FUN_14006e150(message, ".");
    return false;
}
}   // namespace f4m_140725ce0

// @f4 0x140725df0
namespace f4m_140725df0 {
class TESPackage;

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

class PackageList {
public:
    struct IPackageVisitor {
        virtual BSContainer::ForEachResult Visit(TESPackage* package) = 0;
    };

    void VisitPackages(IPackageVisitor& visitor) const;

private:
    BSSimpleList<TESPackage*> listPackages;
};

// src: PC_PDB_2019 0x140725df0
void PackageList::VisitPackages(IPackageVisitor& visitor) const
{
    const BSSimpleList<TESPackage*>* node = &listPackages;
    TESPackage* package;
    do {
        if (!node || !(package = node->m_item))
            return;
        node = node->m_pkNext;
    } while (visitor.Visit(package) == BSContainer::kContinue);
}
}   // namespace f4m_140725df0

// @f4 0x140725e70
namespace f4m_140725e70 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_140725e70(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_140725e70(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140725e70

// @f4 0x140725f10
namespace f4m_140725f10 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_140726270(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140725f10 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140725f10* FUN_140725f10(int flags);
};

Cls140725f10* Cls140725f10::FUN_140725f10(int flags)
{
    FUN_140726270(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140725f10

// @f4 0x140725f70
namespace f4m_140725f70 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140725f70(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140725f70
