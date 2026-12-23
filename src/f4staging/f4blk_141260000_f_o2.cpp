// src/f4staging/f4blk_141260000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>

// @f4 0x14126f220
namespace f4m_14126f220 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14126f220(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126f220

// @f4 0x14126f270
namespace f4m_14126f270 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14126f270(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14126f270

// @f4 0x14126f2c0
namespace f4m_14126f2c0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
void FUN_141b10d00(BSTArrayBase* apBase);
bool FUN_141b10d50(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCount, uint32_t auiItemSize);

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { FUN_141b10fd0(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { FUN_141b10d00(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocatorPart, BSTArrayBasePart {
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiAllocSize;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

    BSTSmallArray(uint32_t auiCount)
    {
        this->uiAllocSize = 0x80000000;
        FUN_141b10d00(this);
        size = 0;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        if (FUN_141b10d50(this, functor, auiCount, sizeof(T)))
            size = auiCount;
    }

    T* data() { return (this->uiAllocSize & 0x80000000) ? (T*)this->Data.cBuffer : (T*)this->Data.pHeap; }
    T* begin() { return !size ? 0 : data(); }
    T* end() { return size ? data() + size : 0; }
};

struct EventSourceLock : BSSpinLock {
    EventSourceLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class Event>
class BSTEventSink {
public:
    virtual int ProcessEvent(const Event& arEvent, void* apSource);
};

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* apSink);

    __forceinline BSTEventSource() : bNotifying(false) {}

    EventSourceLock Lock;                    // 00
    BSTArray<BSTEventSink<Event>*> Sinks;    // 08
    BSTArray<BSTEventSink<Event>*> PendingRegisters;     // 20
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;   // 38
    bool bNotifying;                         // 50
};

class BSInputEventReceiver {
public:
    BSInputEventReceiver() : uiCurrInputTimeCount(0xffffffff) {}
    virtual void PerformInputProcessing(const void* apQueueHead);

    uint32_t uiCurrInputTimeCount;
};

class BSInputEventUser {
public:
    BSInputEventUser() : bInputEventHandlingEnabled(true) {}
    virtual bool ShouldHandleEvent(const void* apEvent);

    bool bInputEventHandlingEnabled;
};

class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser {
public:
    virtual void PerformInputProcessing(const void* apQueueHead);
};

class FavoritesManager;
extern FavoritesManager* DAT_145a5fc90;

struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Op>
class BSTSingletonSDM {
public:
    BSTSingletonSDM() { DAT_145a5fc90 = static_cast<T*>(this); }

    uint32_t uiPad;
};

extern char DAT_143806390;
extern char DAT_143806394;

struct ScatterTableHeader {
    ScatterTableHeader(const void* apEmptyChain)
    {
        uiCapacity = 0;
        uiSize = 0;
        uiFree = 0;
        pEntries = 0;
        pSentinel = apEmptyChain;
    }

    uint32_t uiPad00[3];
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint32_t uiFree;
    const void* pSentinel;
    uint64_t uiPad20;
    uint64_t pEntries;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

class QueuedFile;
class TESBoundObject;
class QuickContainerStateEvent;

template <class T>
class BSTValueEventSink {
public:
    BSTValueEventSink();

    char cData[0xd8];
};

namespace BGSInventoryListEvent { struct Event; }
namespace InventoryInterface { struct FavoriteChangedEvent; }
namespace FavoriteMgr_Events { struct ComponentFavoriteEvent; }

class BGSInventoryInterface {
public:
    char pad00[0x60];
    BSTEventSource<InventoryInterface::FavoriteChangedEvent> FavoriteChangedSource;   // 60
};

extern BGSInventoryInterface* DAT_1458d4980;

class FavoritesManager : public BSTSingletonSDM<FavoritesManager, BSTSingletonSDMOpStaticBuffer>,
                         public BSInputEventSingleUser,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,
                         public BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent> {
public:
    FavoritesManager();

    virtual int ProcessEvent(const BGSInventoryListEvent::Event& arEvent, void* apSource);
    virtual int ProcessEvent(const InventoryInterface::FavoriteChangedEvent& arEvent, void* apSource);

    TESBoundObject* StoredFavTypes[12];                     // 090
    NiPointer<QueuedFile> spBufferedFavGeometryA[12];       // 0f0
    ScatterTableHeader FavoriteModsA;                       // 150
    ScatterTableHeader FavoritedComponents;                 // 180
    BSTSmallArray<int, 12> WeaponLoadedAmmo;                // 1b0
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerMode;   // 1f0
    bool AllowStimpakUse;                                   // 2c8
};

// src: PC_PDB_2019 0x14126f2c0
FavoritesManager::FavoritesManager()
    : FavoriteModsA(&DAT_143806390), FavoritedComponents(&DAT_143806394), WeaponLoadedAmmo(12), AllowStimpakUse(true)
{
    memset(StoredFavTypes, 0, sizeof(StoredFavTypes));
    memset(spBufferedFavGeometryA, 0, sizeof(spBufferedFavGeometryA));
    DAT_1458d4980->FavoriteChangedSource.RegisterSink(this);

    for (int& ammo : WeaponLoadedAmmo)
        ammo = -1;

}
}   // namespace f4m_14126f2c0

// @f4 0x14126f510
namespace f4m_14126f510 {
extern char DAT_142d874e8;
extern char DAT_142d874f8;
extern char DAT_142d87548;
extern char DAT_142d87560;
extern char DAT_142d2a1e8;
extern char DAT_142c87ab0;
extern char DAT_142c5fba8;
extern void* DAT_145a5fc90;

struct EventSource_14126f510 {
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    uint64_t unk40;             
    uint64_t unk48;             
    uint64_t unk50;             
    uint64_t unk58;             
    void* sink;                 
};

extern EventSource_14126f510* DAT_1458d4980;
extern void* DAT_145aa4388;

struct RefObject_14126f510 {
    virtual void Release(int flags) = 0; 
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    long refCount;                       
};

struct Buffer_14126f510 {
    uint32_t flags;                      
    void* storage;                       
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint32_t count;                      
};

struct Manager_14126f510 {
    void* typeInfo;                          
    void* unk08;                             
    void* inputVtable;                       
    void* unk18;                             
    void* inventoryVtable;                   
    void* favoriteVtable;                    
    void* unk30;                             
    uint64_t unk38;                          
    uint64_t unk40;                          
    uint64_t unk48;                          
    uint64_t unk50;                          
    uint64_t unk58;                          
    uint64_t unk60;                          
    uint64_t unk68;                          
    uint64_t unk70;                          
    uint64_t unk78;                          
    uint64_t unk80;                          
    uint64_t unk88;                          
    uint64_t unk90;                          
    uint64_t unk98;                          
    uint64_t unka0;                          
    uint64_t unka8;                          
    uint64_t unkb0;                          
    uint64_t unkb8;                          
    uint64_t unkc0;                          
    uint64_t unkc8;                          
    uint64_t unkd0;                          
    uint64_t unkd8;                          
    uint64_t unke0;                          
    uint64_t unke8;                          
    RefObject_14126f510* handlers[12];       
    uint64_t unk150;                         
    uint64_t unk158;                         
    uint64_t unk160;                         
    uint64_t unk168;                         
    uint64_t unk170;                         
    uint64_t unk178;                         
    uint64_t unk180;                         
    uint64_t unk188;                         
    uint64_t unk190;                         
    uint64_t unk198;                         
    uint64_t unk1a0;                         
    uint64_t unk1a8;                         
    Buffer_14126f510 buffer;                 
    uint64_t unk1f0;                         
};

void FUN_140c1d260(void* source, void* sink);
void FUN_1403fb3f0(void* source, void* sink);
void FUN_140a8cca0(void* object);
void FUN_141b11be0(void* buffer);
void FUN_141b10fc0(void* object);
void FUN_141274690(void* object);
void FUN_1412745d0(void* object);
void FUN_1412744f0(void* object);

// FUN_14126f510: FavoritesManager::~FavoritesManager  // src: PC_PDB_2019 0x14126f510
void FUN_14126f510(Manager_14126f510* manager)
{
    manager->typeInfo = &DAT_142d874e8;
    manager->inputVtable = &DAT_142d874f8;
    manager->inventoryVtable = &DAT_142d87548;
    manager->favoriteVtable = &DAT_142d87560;

    EventSource_14126f510* source = DAT_1458d4980;
    if (source)
        FUN_140c1d260(&source->sink, &manager->favoriteVtable);

    void* context = DAT_145aa4388;
    if (context)
        FUN_1403fb3f0(context, &manager->inventoryVtable);

    FUN_140a8cca0(&manager->unk1f0);

    Buffer_14126f510* buffer = &manager->buffer;
    void* data = (buffer->flags & 0x80000000u) ? static_cast<void*>(&buffer->storage) : buffer->storage;
    if (data) {
        FUN_141b11be0(buffer);
        buffer->count = 0;
    }
    FUN_141b10fc0(&buffer->count);

    FUN_141274690(&manager->unk188);
    FUN_1412745d0(&manager->unk158);

    RefObject_14126f510** entry = manager->handlers + 12;
    for (int index = 11; index >= 0; --index) {
        RefObject_14126f510* ref = *--entry;
        if (ref) {
            long remaining = _InterlockedDecrement(&ref->refCount);
            if (remaining == 0)
                ref->Release(1);
        }
    }

    FUN_1412744f0(&manager->unk38);

    manager->favoriteVtable = &DAT_142d2a1e8;
    manager->inventoryVtable = &DAT_142c87ab0;
    manager->inputVtable = &DAT_142c5fba8;
    DAT_145a5fc90 = 0;
}
}   // namespace f4m_14126f510

// @f4 0x14126f660
namespace f4m_14126f660 {
struct FUN_14126f660_Manager;
struct FUN_14126f660_Part
{
    uint8_t data[8];
};
extern FUN_14126f660_Manager* DAT_145aa4388;
void FUN_1403fb380(FUN_14126f660_Manager* manager, FUN_14126f660_Part* part);

struct FUN_14126f660_Object
{
    uint8_t            unk00[0x20];
    FUN_14126f660_Part part; // 0x20
};

// Reasoned: hands the object's part (0x20), or none, to the manager.
void FUN_14126f660(FUN_14126f660_Object* object)
{
    FUN_1403fb380(DAT_145aa4388, object ? &object->part : NULL);
}
}   // namespace f4m_14126f660

// @f4 0x14126f690
namespace f4m_14126f690 {
// src: PC_PDB_2019 0x14126f690 (declaration types; members are read and written at byte offsets)

namespace BGSInventoryListEvent {
    struct Event;
}

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class TESObjectREFR {
public:
    void UnregisterInventoryEventSink(BSTEventSink<BGSInventoryListEvent::Event>* sink);
};

class PlayerCharacter : public TESObjectREFR {
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern NiPointer<PlayerCharacter> DAT_145aa4388;  // the player

class FavoritesManagerBase14126f690 {
public:
    virtual ~FavoritesManagerBase14126f690();
    uint8_t unk08[0x18];
};

class FavoritesManager : public FavoritesManagerBase14126f690, public BSTEventSink<BGSInventoryListEvent::Event> {
public:
    void UnregisterPlayer();
};

void FavoritesManager::UnregisterPlayer()
{
    if (DAT_145aa4388) {
        DAT_145aa4388->UnregisterInventoryEventSink(this);
    }
}
}   // namespace f4m_14126f690

// @f4 0x14126fa80
namespace f4m_14126fa80 {
class TESObjectREFR;
class TESBoundObject;
class PipboyObject;

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& r) const { return uiHandle == r.uiHandle; }
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& r) { this->uiHandle = r.uiHandle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace InventoryInterface
{
    class Handle
    {
    public:
        Handle(ObjectRefHandle ahOwner, TESBoundObject* apObject) throw();
        ~Handle();
        uint32_t uiId;
    };
}

enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

namespace BGSInventoryListEvent
{
    enum Type { kAdd = 0, kChange = 1, kRemove = 2 };
    struct Event
    {
        uint16_t ChangeType;
        ObjectRefHandle hOwner;
        TESBoundObject* pObjAffected;
        uint32_t uiCount;
        uint32_t uiStackId;
    };
}

template <class T> class BSTEventSource;
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

class BSInputEventSingleUser
{
public:
    virtual ~BSInputEventSingleUser();
    char pad08[0x18];
};

class UI
{
public:
    bool QFlag1() const { return (uiFlags >> 1) & 1; }
    char pad000[0x360];
    uint32_t uiFlags;
};

extern ObjectRefHandle DAT_145aa4390;   // the player's handle
extern UI* DAT_145a73360;

class FavoritesManager : public BSInputEventSingleUser, public BSTEventSink<BGSInventoryListEvent::Event>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& arEvent, BSTEventSource<BGSInventoryListEvent::Event>*);
    void SetQuickkeyItem(const InventoryInterface::Handle& arItem, uint32_t auiStackId, int aiQuickkey) throw();
    uint32_t GetQuickkeyIndex(const TESBoundObject* apObject) const
    {
        uint32_t uiIndex = 12;
        for (uint32_t i = 0; apObject && uiIndex == 12 && i < 12; ++i)
            if (StoredFavTypes[i] == apObject) uiIndex = i;
        return uiIndex;
    }
private:
    const PipboyObject* GetQuickkeyInvEntry(int aiQuickkey);

    char pad28[0x68];
    TESBoundObject* StoredFavTypes[12];
};

// src: PC_PDB_2019 0x14126fa80
// When the player loses the last of an object that is bound to a quick key and the slot has no inventory entry left,
// re-bind the slot to the object's handle so the favourite is kept.
BSEventNotifyControl FavoritesManager::ProcessEvent(const BGSInventoryListEvent::Event& arEvent, BSTEventSource<BGSInventoryListEvent::Event>*)
{
    if (arEvent.hOwner == DAT_145aa4390)
    {
        if (!(DAT_145a73360 && DAT_145a73360->QFlag1()))
        {
            if (arEvent.ChangeType == BGSInventoryListEvent::kRemove)
            {
                uint32_t uiQuickkey = GetQuickkeyIndex(arEvent.pObjAffected);
                if (uiQuickkey != 12 && !GetQuickkeyInvEntry(uiQuickkey))
                    SetQuickkeyItem(InventoryInterface::Handle(DAT_145aa4390, arEvent.pObjAffected), arEvent.uiStackId, uiQuickkey);
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_14126fa80

// @f4 0x14126fb70
namespace f4m_14126fb70 {
struct Entry
{
    void* form;
};

struct Player
{
    uint8_t pad[0x360];
    uint32_t flags;
    bool IsFlagged() const { return (flags >> 1) & 1; }
};

extern Player* DAT_145a73360;

char FUN_1401a7190(Entry* entry, int arg);

class FavoritesManager
{
public:
    virtual void Slot0();
    virtual int SetFavorite(Entry** item);
    uint8_t pad[0x60];
    void* favorites[12];    // 0x68
    void Set(int64_t index, void* form) { if ((uint32_t)index <= 11) favorites[index] = form; }
    void Clear(void* form) { for (int i = 0; i < 12; ++i) if (favorites[i] == form) favorites[i] = 0; }
};

int FavoritesManager::SetFavorite(Entry** item)
{
    if (!DAT_145a73360 || !DAT_145a73360->IsFlagged())
    {
        char slot = FUN_1401a7190(*item, -1);
        if ((uint8_t)slot <= 11)
        {
            Entry* entry = *item;
            void* form = entry->form;
            int64_t index = slot;
            Clear(form);
            Set(index, form);
        }
    }
    return 0;
}
}   // namespace f4m_14126fb70

// @f4 0x14126fc00
namespace f4m_14126fc00 {
class BGSKeyword;
class TBO_InstanceData;
BGSKeyword* FUN_1401e29b0() throw();    // PowerArmor::GetBatteryKeyword

enum ENUM_FORM_ID
{
    ENUM_FORM_ID_NONE = 0
};

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)formType; }

    char pad08[0x1a - 0x08];
    uint8_t formType;               // 0x1a
    char pad1b[0x68 - 0x1b];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    void* fullName;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    void* keywords;
    uint32_t numKeywords;
};

class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
};

class AlchemyItem : public MagicItem
{
};

class FavoritesManager
{
public:
    bool CanFavorite(const TESBoundObject* apObj);
};

// src: PC_PDB_2019 0x14126fc00
bool FavoritesManager::CanFavorite(const TESBoundObject* apObj)
{
    ENUM_FORM_ID eFormType = apObj ? apObj->GetFormType() : ENUM_FORM_ID_NONE;
    bool result = false;
    switch (eFormType)
    {
    case 0x1a:
    case 0x1d:
    case 0x21:
    case 0x22:
    case 0x2b:
    case 0x33:
        result = true;
        break;
    case 0x30:
        result = !static_cast<const AlchemyItem*>(apObj)->HasKeyword(FUN_1401e29b0(), 0);
        break;
    }
    return result;
}
}   // namespace f4m_14126fc00

// @f4 0x14126fec0
namespace f4m_14126fec0 {
// The allocator of a BSTSmallArray: inline storage while bit 31 of the capacity is set.  src: modding community (BSTSmallArrayHeapAllocator)
template <uint32_t N>
struct BSTSmallArrayHeapAllocator {
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        char local[N];
    };
};

struct SlotOwner {
    void FUN_14126fec0();

    uint8_t unk00[0x1b0];
    BSTSmallArrayHeapAllocator<48> slots;
};

uint32_t FUN_141272060(SlotOwner* owner);

// Clears the owner's current slot (one of twelve).
void SlotOwner::FUN_14126fec0() {
    uint32_t index = FUN_141272060(this);
    if (index <= 11) {
        static_cast<uint32_t*>(slots.GetData())[index] = 0xffffffff;
    }
}
}   // namespace f4m_14126fec0

// @f4 0x14126ff20
namespace f4m_14126ff20 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct IDArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventTarget;

struct EventSender {
    void FUN_14126ff20(EventTarget* target, uint32_t id, uint32_t flags);
    void FUN_141270000(EventTarget* target, IDArray* ids, uint32_t flags);
};

// Sends the event for a single ID.
void EventSender::FUN_14126ff20(EventTarget* target, uint32_t id, uint32_t flags) {
    IDArray ids;
    FUN_141b10fd0(&ids.allocator);
    FUN_141b10d00(&ids.base);
    uint32_t index = ids.base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&ids.allocator), ids.allocator.capacity, sizeof(uint32_t));
    if (index != 0xffffffff) {
        uint32_t* slot = static_cast<uint32_t*>(ids.allocator.data) + index;
        if (slot) {
            *slot = id;
        }
    }
    FUN_141270000(target, &ids, flags);
    if (ids.allocator.data) {
        ids.allocator.Deallocate();
        ids.base.size = 0;
    }
    FUN_141b10fc0(&ids.base);
    FUN_141b11250(&ids.allocator);
}
}   // namespace f4m_14126ff20
