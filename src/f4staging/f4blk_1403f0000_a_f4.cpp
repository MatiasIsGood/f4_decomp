// src/f4staging/f4blk_1403f0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x1403fa2b0
namespace f4m_1403fa2b0 {
class BSTSmallArrayHeapAllocatorCore;
extern void FUN_141b11be0(void *self) throw();
extern void FUN_141b10d00(BSTArrayBase *self) throw();
extern void FUN_141b10fc0(BSTArrayBase *self) throw();

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock *apLock) throw() : lock(apLock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw() {
        if (lock)
            lock->UnlockWrite();
    }
    BSReadWriteLock *lock;
};

struct SmallAllocator16 {
    SmallAllocator16() throw() { capacity = 0; local = 1; }
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void *heap;
        unsigned char buffer[16];
    };
    void *GetData() throw() { return local ? static_cast<void *>(buffer) : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
    SmallUIntArray() throw() { FUN_141b10d00(this); }
    ~SmallUIntArray() throw() {
        if (GetData()) {
            FUN_141b11be0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class TESForm {
public:
    virtual void Unk00();
    char pad08[0x12];
    unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESNPC : public TESForm {};
class TESFaction : public TESForm {};

class BGSInventoryItem {
public:
    TESBoundObject *pObject;
    void *spStackData;
    TESForm *GetOwnerForm() const throw();
};

class BGSInventoryList {
public:
    char pad00[0x58];
    BGSInventoryItem *pItems;
    unsigned int uiCapacity;
    char pad64[4];
    unsigned int uiSize;
    char pad6c[0x78 - 0x6c];
    BSReadWriteLock lock;
};

class TESObjectREFR;
struct ObjectRefHandle {
    unsigned int iBits;
};

struct RemoveItemData {
    RemoveItemData(TESBoundObject *apObject, int aiCount, TESObjectREFR *apOtherContainer) throw()
        : pObject(apObject), iCount(aiCount), eReason(0), pOtherContainer(apOtherContainer), pDropLoc(0), pRotate(0) {}
    SmallUIntArray StackData;
    TESBoundObject *pObject;
    int iCount;
    unsigned int eReason;
    TESObjectREFR *pOtherContainer;
    void *pDropLoc;
    void *pRotate;
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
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
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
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
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);

    char padRefr[0xf8 - 0x20];
    BGSInventoryList *pInventoryList;

    bool MakeInventoryChanges() throw();
    TESForm *GetOwner() const throw();
    void RemoveStolenItems(TESObjectREFR *apOtherContainer);
};

class Actor : public TESObjectREFR {
public:
    virtual void ActorUnk06E();
    virtual void ActorUnk06F();
    virtual void ActorUnk070();
    virtual void ActorUnk071();
    virtual void ActorUnk072();
    virtual void ActorUnk073();
    virtual void ActorUnk074();
    virtual void ActorUnk075();
    virtual void ActorUnk076();
    virtual void ActorUnk077();
    virtual void ActorUnk078();
    virtual void ActorUnk079();
    virtual void ActorUnk07A();
    virtual void ActorUnk07B();
    virtual void ActorUnk07C();
    virtual void ActorUnk07D();
    virtual void ActorUnk07E();
    virtual void ActorUnk07F();
    virtual void ActorUnk080();
    virtual void ActorUnk081();
    virtual void ActorUnk082();
    virtual void ActorUnk083();
    virtual void ActorUnk084();
    virtual void ActorUnk085();
    virtual void ActorUnk086();
    virtual void ActorUnk087();
    virtual void ActorUnk088();
    virtual void ActorUnk089();
    virtual void ActorUnk08A();
    virtual void ActorUnk08B();
    virtual void ActorUnk08C();
    virtual void ActorUnk08D();
    virtual void ActorUnk08E();
    virtual void ActorUnk08F();
    virtual void ActorUnk090();
    virtual void ActorUnk091();
    virtual void ActorUnk092();
    virtual void ActorUnk093();
    virtual void ActorUnk094();
    virtual void ActorUnk095();
    virtual void ActorUnk096();
    virtual void ActorUnk097();
    virtual void ActorUnk098();
    virtual void ActorUnk099();
    virtual void ActorUnk09A();
    virtual void ActorUnk09B();
    virtual void ActorUnk09C();
    virtual void ActorUnk09D();
    virtual void ActorUnk09E();
    virtual void ActorUnk09F();
    virtual void ActorUnk0A0();
    virtual void ActorUnk0A1();
    virtual void ActorUnk0A2();
    virtual void ActorUnk0A3();
    virtual void ActorUnk0A4();
    virtual void ActorUnk0A5();
    virtual void ActorUnk0A6();
    virtual void ActorUnk0A7();
    virtual void ActorUnk0A8();
    virtual void ActorUnk0A9();
    virtual void ActorUnk0AA();
    virtual void ActorUnk0AB();
    virtual void ActorUnk0AC();
    virtual void ActorUnk0AD();
    virtual void ActorUnk0AE();
    virtual void ActorUnk0AF();
    virtual void ActorUnk0B0();
    virtual void ActorUnk0B1();
    virtual void ActorUnk0B2();
    virtual void ActorUnk0B3();
    virtual void ActorUnk0B4();
    virtual void ActorUnk0B5();
    virtual void ActorUnk0B6();
    virtual void ActorUnk0B7();
    virtual void ActorUnk0B8();
    virtual void ActorUnk0B9();
    virtual void ActorUnk0BA();
    virtual void ActorUnk0BB();
    virtual void ActorUnk0BC();
    virtual void ActorUnk0BD();
    virtual void ActorUnk0BE();
    virtual void ActorUnk0BF();
    virtual void ActorUnk0C0();
    virtual void ActorUnk0C1();
    virtual void ActorUnk0C2();
    virtual void ActorUnk0C3();
    virtual void ActorUnk0C4();
    virtual void ActorUnk0C5();
    virtual void ActorUnk0C6();
    virtual void ActorUnk0C7();
    virtual void ActorUnk0C8();
    virtual void ActorUnk0C9();
    virtual void ActorUnk0CA();
    virtual void ActorUnk0CB();
    virtual void ActorUnk0CC();
    virtual void ActorUnk0CD();
    virtual void ActorUnk0CE();
    virtual void ActorUnk0CF();
    virtual void ActorUnk0D0();
    virtual void ActorUnk0D1();
    virtual void ActorUnk0D2();
    virtual void ActorUnk0D3();
    virtual void ActorUnk0D4();
    virtual void ActorUnk0D5();
    virtual void ActorUnk0D6();
    virtual void ActorUnk0D7();
    virtual void ActorUnk0D8();
    virtual void ActorUnk0D9();
    virtual void ActorUnk0DA();
    virtual void ActorUnk0DB();
    virtual void ActorUnk0DC();
    virtual void ActorUnk0DD();
    virtual void ActorUnk0DE();
    virtual void ActorUnk0DF();
    virtual void ActorUnk0E0();
    virtual void ActorUnk0E1();
    virtual void ActorUnk0E2();
    virtual void ActorUnk0E3();
    virtual void ActorUnk0E4();
    virtual void ActorUnk0E5();
    virtual void ActorUnk0E6();
    virtual void ActorUnk0E7();
    virtual void ActorUnk0E8();
    virtual void ActorUnk0E9();
    virtual void ActorUnk0EA();
    virtual void ActorUnk0EB();
    virtual void ActorUnk0EC();
    virtual void ActorUnk0ED();
    virtual void ActorUnk0EE();
    virtual void ActorUnk0EF();
    virtual void ActorUnk0F0();
    virtual void ActorUnk0F1();
    virtual void ActorUnk0F2();
    virtual void ActorUnk0F3();
    virtual void ActorUnk0F4();
    virtual void ActorUnk0F5();
    virtual void ActorUnk0F6();
    virtual void ActorUnk0F7();
    virtual void ActorUnk0F8();
    virtual void ActorUnk0F9();
    virtual void ActorUnk0FA();
    virtual void ActorUnk0FB();
    virtual void ActorUnk0FC();
    virtual void ActorUnk0FD();
    virtual void ActorUnk0FE();
    virtual void ActorUnk0FF();
    virtual void ActorUnk100();
    virtual void ActorUnk101();
    virtual void ActorUnk102();
    virtual void ActorUnk103();
    virtual void ActorUnk104();
    virtual void ActorUnk105();
    virtual void ActorUnk106();
    virtual void ActorUnk107();
    virtual void ActorUnk108();
    virtual void ActorUnk109();
    virtual bool IsInFaction(const TESFaction *apFaction) const;
    TESNPC *GetNPC() const throw();
};

static __forceinline bool IsFactionOrContainerOwner(TESForm *owner, Actor *actor, TESObjectREFR *apOtherContainer) {
    return (actor && actor->IsInFaction(static_cast<TESFaction *>(owner))) || apOtherContainer->GetOwner() == owner;
}
static __forceinline bool IsStolen(TESForm *owner, Actor *actor, TESObjectREFR *apOtherContainer) {
    if (owner->formType == 0x2d) {
        if (actor)
            return owner == actor->GetNPC();
        return IsFactionOrContainerOwner(owner, actor, apOtherContainer);
    }
    return IsFactionOrContainerOwner(owner, actor, apOtherContainer);
}

// src: PC_PDB_2019 0x1403fa2b0
void TESObjectREFR::RemoveStolenItems(TESObjectREFR *apOtherContainer) {
    if (this == apOtherContainer)
        return;
    if (!apOtherContainer || !MakeInventoryChanges())
        return;
    BSAutoWriteLock lock(&pInventoryList->lock);
    unsigned int i = 0;
    BGSInventoryList *list = pInventoryList;
    BGSInventoryItem *item = i < list->uiSize ? &list->pItems[i] : 0;
    Actor *actor = apOtherContainer->formType == 0x41 ? static_cast<Actor *>(apOtherContainer) : 0;
    while (item) {
        TESForm *owner = item->GetOwnerForm();
        if (owner && IsStolen(owner, actor, apOtherContainer)) {
            RemoveItemData rem(item->pObject, 0x7fffffff, apOtherContainer);
            RemoveItem(rem);
        } else {
            ++i;
        }
        list = pInventoryList;
        item = i < list->uiSize ? &list->pItems[i] : 0;
    }
}
}   // namespace f4m_1403fa2b0

// @f4 0x1403fa580
namespace f4m_1403fa580 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    void operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
    void operator+=(const NiPoint3& p) { x += p.x; y += p.y; z += p.z; }
};
struct __declspec(align(16)) NiMatrix3 {
    float m_pEntry[3][4];
    NiPoint3 operator*(const NiPoint3& p) const {
        return NiPoint3(m_pEntry[0][0]*p.x + m_pEntry[1][0]*p.y + m_pEntry[2][0]*p.z,
                        m_pEntry[0][1]*p.x + m_pEntry[1][1]*p.y + m_pEntry[2][1]*p.z,
                        m_pEntry[0][2]*p.x + m_pEntry[1][2]*p.y + m_pEntry[2][2]*p.z);
    }
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char*, unsigned*);
class ExtraDataList;
extern void FUN_140080790(ExtraDataList*);
class ExtraDataList {
public:
    long refCount;
    void release() {
        if (!_InterlockedDecrement(&refCount)) {
            FUN_140080790(this);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
            DAT_1438cc980.Deallocate(this, false);
        }
    }
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Storage> class BSPointerHandle : public Storage {
public:
    BSPointerHandle() {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class TESBoundObject;
class TESDataHandler;
class TESObjectREFR;
class PlayerCharacter;
struct TESWorldSpace;
struct TESObjectCELL {
    char form[64];
    unsigned short sCellFlags;
    char cellData[134];
    TESWorldSpace* pWorldSpace;
};
struct RefCount {
    virtual void destroy();
    virtual void DeleteThis();
    long count;
    void release() {
        long remaining = _InterlockedDecrement(&count);
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};
struct ReferenceMethods {
    void* formOperations[13];
    void (*AddChange)(TESObjectREFR*, unsigned);
    void* refOperations[176];
    TESObjectCELL* (*GetSaveParentCell)(TESObjectREFR*);
};
class TESObjectREFR {
public:
    ReferenceMethods* methods;
    char form[24];
    RefCount references;
    char services[136];
    TESObjectCELL* pParentCell;
    struct Placement { NiPoint3 angle; float angleW; NiPoint3 location; } data;
    char loadedData[36];
    ExtraDataList* spExtraList;
    TESWorldSpace* GetWorldSpace() {
        TESWorldSpace* world = 0;
        TESObjectCELL* cell = pParentCell;
        if (!cell) cell = methods->GetSaveParentCell(this);
        if (cell && !(cell->sCellFlags & 1)) world = cell->pWorldSpace;
        return world;
    }
    ObjectRefHandle DropItemIntoWorld(TESBoundObject*, int, TESObjectREFR*, const NiPoint3*, const NiPoint3*, ExtraDataList*);
};
struct NEW_REFR_DATA {
    virtual void HandlePre3D(TESObjectREFR*) {}
    NiPoint3 location, direction;
    TESBoundObject* object;
    TESObjectCELL* interior;
    TESWorldSpace* world;
    TESObjectREFR* reference;
    void* addPrimitive;
    void* additionalData;
    struct ExtraOwner { ExtraDataList* ptr; ~ExtraOwner() { if (ptr) ptr->release(); } } extra;
    void* instanceFilter;
    void* modExtra;
    unsigned short maxLevel;
    bool forcePersist, clearStillLoadingFlag, initializeScripts, initiallyDisabled;

};
extern TESObjectREFR* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
extern TESDataHandler* DAT_1458cf080;

extern bool FUN_140eae070(PlayerCharacter*, TESBoundObject*, NiPoint3&, bool, bool);
extern void FUN_141b90da0(NiMatrix3*, float, float, float);
class TESDataHandler { public: ObjectRefHandle FUN_1401140b0(NEW_REFR_DATA&); };
extern bool FUN_14000ab60(void*, void*);
extern void FUN_140086fb0(ExtraDataList*, short);

// src: PC_PDB_2019 0x1403fa580
ObjectRefHandle TESObjectREFR::DropItemIntoWorld(TESBoundObject* apObject, int ainumber, TESObjectREFR* apCreatedRef,
                                        const NiPoint3* apPoint, const NiPoint3* apRotate, ExtraDataList* apExtra) {
    NiPoint3 point;
    if (apPoint) point = *apPoint;
    else {
        point = data.location;
        if (this != DAT_1459d6fd0 || !FUN_140eae070(DAT_145aa4388, apObject, point, true, true)) {
            NiMatrix3 rotation;
            FUN_141b90da0(&rotation, data.angle.x, data.angle.y, data.angle.z);
            point += rotation * NiPoint3(0.0f, 50.0f, 30.0f);
        }
    }
    NiPoint3 rot = apRotate ? *apRotate : data.angle;
    TESWorldSpace* world = GetWorldSpace();
    NEW_REFR_DATA refData;
    refData.location = point;
    refData.direction = rot;
    refData.object = apObject;
    refData.interior = pParentCell;
    refData.world = world;
    refData.reference = apCreatedRef;
    refData.addPrimitive = 0;
    refData.additionalData = 0;
    refData.extra.ptr = apExtra;
    if (apExtra) _InterlockedIncrement(&apExtra->refCount);
    refData.instanceFilter = 0;
    refData.modExtra = 0;
    refData.maxLevel = 0;
    refData.forcePersist = false;
    refData.clearStillLoadingFlag = true;
    refData.initializeScripts = true;
    refData.initiallyDisabled = false;
    ObjectRefHandle result = DAT_1458cf080->FUN_1401140b0(refData);
    TESObjectREFR* retained = 0;
    FUN_14000ab60(&result, &retained);
    TESObjectREFR* spref = retained;
    if (spref) {
        if (ainumber > 1) FUN_140086fb0(spref->spExtraList, static_cast<short>(ainumber));
        spref->methods->AddChange(spref, 0x400);
        spref->references.release();
    }
    return result;
}
}   // namespace f4m_1403fa580

// @f4 0x1403fa8d0
namespace f4m_1403fa8d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

class TESContainer;
class TESObject;
class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();
    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESContainer::IsGold)
class TESContainer
{
public:
    static bool IsGold(const TESObject* apObject);
};

enum
{
    FORM_COMPONENT_CONTAINER = 0x544e4343,   // the container component's type, 'CCNT'
};

TESContainer* FUN_140154b60(const TESBoundObject* apForm, unsigned int auiComponentType);   // TESForm::GetFormComponent

// The lambda in TESObjectREFR.cpp that finds the gold item: what it captures, in order.
struct GoldAmountFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (TESContainer::IsGold(reinterpret_cast<const TESObject*>(arItem.pObject)))
        {
            ruiAmount = arItem.SumStackCounts();
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    unsigned int& ruiAmount;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    const GoldAmountFunctor& rFunctor;
};

void FUN_14041f080(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: data.objectReference at 0xe0, pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    unsigned int GetGoldAmount() const;

    char cTESForm[0xe0];
    TESBoundObject* pObjectReference;
    char cOBJ_REFR[0x10];
    BGSInventoryList* pInventoryList;
};

// The number of gold coins in the reference's inventory (or its base container).
// src: PC_PDB_2019 0x1403fa8d0
unsigned int TESObjectREFR::GetGoldAmount() const
{
    unsigned int uiamount = 0;
    const GoldAmountFunctor func = { uiamount };
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (func(*it) != BSContainer::Continue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = pObjectReference ? FUN_140154b60(pObjectReference, FORM_COMPONENT_CONTAINER) : 0;
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
            FUN_14041f080(pContainer, kVisitor);
        }
    }
    return uiamount;
}
}   // namespace f4m_1403fa8d0

// @f4 0x1403fa9c0
namespace f4m_1403fa9c0 {
class TESBoundObject; // src: PDB 1.10.155
class NiPoint3; // src: PDB 1.10.155

// src: PDB 1.10.155
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
    IRR_DROP = 1,
    IRR_STEAL = 2,
    IRR_SELL = 3,
    IRR_STORE_IN_CONTAINER = 4
};

// src: PDB 1.10.155
struct BSPointerHandle
{
    uint32_t handle;
};

// src: PDB 1.10.155
class TESForm
{
public:
    virtual ~TESForm();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc0A();
    virtual void vfunc0B();
    virtual void vfunc0C();
    virtual void vfunc0D();
    virtual void vfunc0E();
    virtual void vfunc0F();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc1A();
    virtual void vfunc1B();
    virtual void vfunc1C();
    virtual void vfunc1D();
    virtual void vfunc1E();
    virtual void vfunc1F();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc2A();
    virtual void vfunc2B();
    virtual void vfunc2C();
    virtual void vfunc2D();
    virtual bool IsBoundObject();
};

extern "C" TESForm* FUN_140152c90(uint32_t formID);
extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);
extern "C" void FUN_141b11be0(void* core);

// src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        uint8_t InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155
template <uint32_t N>
struct BSTSmallArrayHeapAllocator
{
    BSTSmallArrayHeapAllocator()
    {
        ExtendedBuffer.Core.uiAllocSize = 0;
        ExtendedBuffer.Core.uiUsingInternalBuffer = 1;
    }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t BufferSpaceExtension[N + 8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155
template <class T, uint32_t N>
struct BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
    BSTSmallArray()
    {
        FUN_141b10d00(this);
    }

    ~BSTSmallArray()
    {
        if (this->ExtendedBuffer.Core.uiUsingInternalBuffer != 0 ||
            this->ExtendedBuffer.Core.Buffer.pExternal != 0)
        {
            FUN_141b11be0(&this->ExtendedBuffer.Core);
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

// src: PDB 1.10.155
class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData
    {
        BSTSmallArray<uint32_t, 4> StackDataA;
        TESBoundObject* pObject;
        int iNumber;
        ITEM_REMOVE_REASON eReason;
        TESObjectREFR* pOtherContainer;
        const NiPoint3* pDropLoc;
        const NiPoint3* pRotate;
    };

    virtual void vfunc2F();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc3A();
    virtual void vfunc3B();
    virtual void vfunc3C();
    virtual void vfunc3D();
    virtual void vfunc3E();
    virtual void vfunc3F();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual void vfunc47();
    virtual void vfunc48();
    virtual void vfunc49();
    virtual void vfunc4A();
    virtual void vfunc4B();
    virtual void vfunc4C();
    virtual void vfunc4D();
    virtual void vfunc4E();
    virtual void vfunc4F();
    virtual void vfunc50();
    virtual void vfunc51();
    virtual void vfunc52();
    virtual void vfunc53();
    virtual void vfunc54();
    virtual void vfunc55();
    virtual void vfunc56();
    virtual void vfunc57();
    virtual void vfunc58();
    virtual void vfunc59();
    virtual void vfunc5A();
    virtual void vfunc5B();
    virtual void vfunc5C();
    virtual void vfunc5D();
    virtual void vfunc5E();
    virtual void vfunc5F();
    virtual void vfunc60();
    virtual void vfunc61();
    virtual void vfunc62();
    virtual void vfunc63();
    virtual void vfunc64();
    virtual void vfunc65();
    virtual void vfunc66();
    virtual void vfunc67();
    virtual void vfunc68();
    virtual void vfunc69();
    virtual void vfunc6A();
    virtual void vfunc6B();
    virtual void vfunc6C();
    virtual BSPointerHandle* RemoveItem(BSPointerHandle* outHandle, RemoveItemData* data);

    void PayGoldToContainer(TESObjectREFR* apRef, int aiAmount);
};

// src: PC_PDB_2019 0x1403fa9c0
void TESObjectREFR::PayGoldToContainer(TESObjectREFR* apRef, int aiAmount)
{
    TESBoundObject* gold = (TESBoundObject*)FUN_140152c90(0xF);
    if (((TESForm*)gold)->IsBoundObject())
    {
        RemoveItemData data;
        data.pObject = gold;
        data.iNumber = aiAmount;
        data.eReason = IRR_STORE_IN_CONTAINER;
        data.pOtherContainer = apRef;
        data.pDropLoc = 0;
        data.pRotate = 0;
        BSPointerHandle handle;
        RemoveItem(&handle, &data);
    }
}
}   // namespace f4m_1403fa9c0

// @f4 0x1403faaa0
namespace f4m_1403faaa0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b11250(BSTArrayHeapAllocator *);

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  BSTArray() {
    FUN_141b10fd0(this);
    FUN_141b10d00(this);
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *current;
    Iterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    Iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const Iterator &other) const { return current != other.current; }
  };
  Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(this->data)); }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(this->data) + size); }
  template <class F> void ForEach(F &f) {
    for (T &item : *this)
      if (f(item) != 1)
        break;
  }
};

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};
struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESBoundObject;
class ExtraDataList;
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *pStackData;
  static BGSInventoryItem &GetScratchItem();
};
class BGSInventoryList {
public:
  char pad00[0x58];
  BSTArray<BGSInventoryItem> Data;
  char pad70[0x8];
  BSReadWriteLock Lock;
};
class BaseFormComponent;
class TESContainer;
class TESForm {
public:
  virtual ~TESForm();
  char pad08[0xc];
  unsigned formID;
};
class BGSOutfit : public TESForm {};
extern BaseFormComponent *FUN_140154b60(TESForm *self, unsigned auiComponentType);

struct OutfitEntry {
  void *pObject;
  void *pData;
};

class TESObjectREFR : public TESForm {
public:
  class HandleOutfitItemsFunctor {
  public:
    union SecondData;
    HandleOutfitItemsFunctor(TESObjectREFR *apRef, unsigned auiOutfitID)
        : uiCount(0), uiOutfitID(auiOutfitID), pList(0), pRef(apRef),
          pSetSecondData(SetSecondDataAsStackIndex) {}
    virtual BSContainer::ForEachResult HandleEntry(OutfitEntry &arEntry) = 0;
    virtual BSContainer::ForEachResult operator()(BGSInventoryItem &arItem);
    void HandleEntries() {
      for (OutfitEntry &entry : EntryA)
        if (HandleEntry(entry) != BSContainer::kContinue)
          break;
    }
    static void SetSecondDataAsStackIndex(ExtraDataList &arList, unsigned auiIndex, SecondData &arData);
    BSTArray<OutfitEntry> EntryA;
    unsigned uiCount;
    unsigned uiOutfitID;
    void *pList;
    TESObjectREFR *pRef;
    void (*pSetSecondData)(ExtraDataList &, unsigned, SecondData &);
  };
  char pad18[0xe0 - 0x18];
  TESForm *pObjectReference;
  char padE8[0xf8 - 0xe8];
  BGSInventoryList *pInventoryList;
  void RemoveOutfitItems(BGSOutfit *apOutfit);
};

class RemoveOutfitItemsFunctor : public TESObjectREFR::HandleOutfitItemsFunctor {
public:
  RemoveOutfitItemsFunctor(TESObjectREFR *apRef, unsigned auiOutfitID)
      : TESObjectREFR::HandleOutfitItemsFunctor(apRef, auiOutfitID) {}
  virtual BSContainer::ForEachResult HandleEntry(OutfitEntry &arEntry);
};

struct ContainerVisitor {
  BGSInventoryItem &rItem;
  TESObjectREFR::HandleOutfitItemsFunctor &rFunctor;
};
extern void FUN_14041efe0(TESContainer *apContainer, ContainerVisitor &arVisitor);
extern bool DAT_1459d6ee1;

// src: PC_PDB_2019 0x1403faaa0
void TESObjectREFR::RemoveOutfitItems(BGSOutfit *apOutfit) {
  if (apOutfit) {
    DAT_1459d6ee1 = true;
    RemoveOutfitItemsFunctor visit(this, apOutfit->formID);
    BGSInventoryList *list = pInventoryList;
    if (list) {
      BSAutoReadLock lock(&list->Lock);
      list->Data.ForEach(static_cast<TESObjectREFR::HandleOutfitItemsFunctor &>(visit));
    } else if (pObjectReference) {
      TESContainer *container = (TESContainer *)FUN_140154b60(pObjectReference, 'TNCC');
      if (container) {
        ContainerVisitor visitor = {BGSInventoryItem::GetScratchItem(), visit};
        FUN_14041efe0(container, visitor);
      }
    }
    visit.HandleEntries();
    DAT_1459d6ee1 = false;
  }
}
}   // namespace f4m_1403faaa0

// @f4 0x1403fadc0
namespace f4m_1403fadc0 {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *current;
    Iterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    Iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const Iterator &other) const { return current != other.current; }
  };
  Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(this->data)); }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(this->data) + size); }
  template <class F> __forceinline void ForEach(F &f) {
    for (T &item : *this)
      if (f(item) != 1)
        break;
  }
};

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};
struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BaseFormComponent;
class TESContainer;
class TESForm {
public:
  virtual ~TESForm();
  char pad08[0xc];
  unsigned formID;
};
class TESBoundObject : public TESForm {};
class BGSOutfit : public TESForm {};

class BaseExtraList {
public:
  bool HasExtra(unsigned char acType) const;
};
class ExtraOutfitItem {
public:
  char pad00[0x18];
  unsigned uiOutfitID;
};
class ExtraDataList {
public:
  void *vtable;
  BaseExtraList kExtraData;
  char pad10[0x20 - 0x8 - sizeof(BaseExtraList)];
  BSReadWriteLock kExtraRWLock;
};
extern ExtraOutfitItem *FUN_14008b230(const ExtraDataList *self);

class BGSInventoryItem {
public:
  class Stack {
  public:
    void *vtable;
    unsigned refCount;
    Stack *spNextStack;
    ExtraDataList *spExtra;
  };
  TESBoundObject *pObject;
  Stack *pStackDataHead;
  static BGSInventoryItem &GetScratchItem();
};
class BGSInventoryList {
public:
  char pad00[0x58];
  BSTArray<BGSInventoryItem> Data;
  char pad70[0x8];
  BSReadWriteLock Lock;
};
extern BaseFormComponent *FUN_140154b60(TESForm *self, unsigned auiComponentType);

static inline bool IsOutfitItemOf(const ExtraDataList &arList, unsigned auiOutfitID) {
  return FUN_14008b230(&arList)->uiOutfitID == auiOutfitID;
}

struct FindOutfitFunctor {
  BGSOutfit *pOutfit;
  TESBoundObject *pObject;
  bool bFound;
  FindOutfitFunctor(BGSOutfit *apOutfit) : pOutfit(apOutfit), pObject(0), bFound(false) {}
  __forceinline BSContainer::ForEachResult operator()(BGSInventoryItem &arItem) {
    if (!pObject || pObject == arItem.pObject) {
      BGSInventoryItem::Stack *stack = arItem.pStackDataHead;
      do {
        if (!stack)
          break;
        ExtraDataList *extra = stack->spExtra;
        bool hasOutfit;
        {
          BSAutoReadLock lock(&extra->kExtraRWLock);
          hasOutfit = extra->kExtraData.HasExtra(0x8e);
        }
        bFound = hasOutfit && IsOutfitItemOf(*extra, pOutfit->formID);
        stack = stack->spNextStack;
      } while (!bFound);
    }
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
  }
};

struct ContainerVisitor {
  BGSInventoryItem &rItem;
  FindOutfitFunctor &rFunctor;
};
extern void FUN_14041e520(TESContainer *apContainer, ContainerVisitor &arVisitor);

class TESObjectREFR : public TESForm {
public:
  char pad18[0xe0 - 0x18];
  TESForm *pObjectReference;
  char padE8[0xf8 - 0xe8];
  BGSInventoryList *pInventoryList;
  bool HasOutfitItems(BGSOutfit *apOutfit);
};

// src: PC_PDB_2019 0x1403fadc0
bool TESObjectREFR::HasOutfitItems(BGSOutfit *apOutfit) {
  if (!apOutfit)
    return false;
  FindOutfitFunctor findOutfit(apOutfit);
  BGSInventoryList *list = pInventoryList;
  if (list) {
    BSAutoReadLock lock(&list->Lock);
    list->Data.ForEach(findOutfit);
  } else if (pObjectReference) {
    TESContainer *container = (TESContainer *)FUN_140154b60(pObjectReference, 'TNCC');
    if (container) {
      ContainerVisitor visitor = {BGSInventoryItem::GetScratchItem(), findOutfit};
      FUN_14041e520(container, visitor);
    }
  }
  return findOutfit.bFound;
}
}   // namespace f4m_1403fadc0
