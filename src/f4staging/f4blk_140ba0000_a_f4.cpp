// src/f4staging/f4blk_140ba0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140baa5b0
namespace f4m_140baa5b0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long uiRefCount;
    void DecRefCount() throw() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESForm {
public:
    virtual ~TESForm();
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
    virtual void SetDelete(bool abDeleted);
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();
};
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    void Set(T* value) throw() {
        T* old = m_pObject;
        if (old != value) {
            if (value)
                _InterlockedIncrement(&value->uiRefCount);
            m_pObject = value;
            if (old)
                old->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};
struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry DAT_1438cd030[];
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out) throw() {
        if (handle.value) {
            unsigned index = handle.value & 0x1fffff;
            unsigned age = handle.value & 0x3e00000;
            HandleEntry& entry = DAT_1438cd030[index];
            out.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
                (static_cast<unsigned>(out.m_pObject->uiRefCount) >> 11) != index) {
                out.Set(0);
            }
        } else
            out.Set(0);
        return out.m_pObject != 0;
    }
    static NiPointer<T> GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle) throw() {
        NiPointer<T> sp;
        GetSmartPointer(handle, sp);
        return sp;
    }
};
struct ActorCPMEvent;
template <class E> class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
};
template <class E> class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<E>* pSink) throw();
};
class Actor : public TESObjectREFR {
public:
    char pad[0x130 - 0x30];
    unsigned flags0 : 31;
    unsigned bHeadTrack : 1;
    char pad2[0x278 - 0x134];
    BSTEventSource<ActorCPMEvent> cpmEvents;
};
inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->formType == 0x41 ? static_cast<Actor*>(apRef) : 0; }

class ControlMap;
class TaskQueueInterface;
extern ControlMap* DAT_1459da210;
extern TaskQueueInterface* DAT_145ac64f0;
extern bool FUN_141b28690(ControlMap* self, int aeContext) throw();
extern ObjectRefHandle FUN_1409e7980() throw();
extern void FUN_140d8c870(Actor* self, bool abFlags, bool abStopVoice) throw();
extern void FUN_1409e6e20(bool abEnabled) throw();
extern bool FUN_140153cc0(const TESForm* self) throw();
extern void FUN_140d5b420(TaskQueueInterface* self, TESObjectREFR* apRef) throw();
extern void FUN_1404115c0(TESObjectREFR* self, bool abVal) throw();
extern void FUN_140d241c0(const ObjectRefHandle& ahRef) throw();
extern void FUN_140d74000(Actor* self, bool abflag) throw();
extern void FUN_141b10fc0(BSTArrayBase* self) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator* self) throw();
extern void FUN_140bb4c40(void* self) throw();

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    void* movie;
};
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
};
class ExamineMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    char state[0x810 - 0x18];
    virtual ~ExamineMenu();
};
struct SlotTable {
    char policy[8];
    char table[40];
    ~SlotTable() { FUN_140bb4c40(table); }
};
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HeapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};
struct ResistInfo { unsigned id; float value; };

class RobotModMenu : public ExamineMenu, public BSTEventSink<ActorCPMEvent> {
public:
    SlotTable SlotIndexMap;
    HeapArray<ResistInfo> CachedResistInfo;
    NiPointer<TESObjectREFR> spWorkbenchRef;
    bool bHeadTracking, bBotInitialized, bBaseBotBuilt;
    virtual ~RobotModMenu();
};

// src: PC_PDB_2019 0x140baa5b0
RobotModMenu::~RobotModMenu()
{
    FUN_141b28690(DAT_1459da210, 31);
    NiPointer<TESObjectREFR> sprobot = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(FUN_1409e7980());
    if (sprobot) {
        Actor* pbot = AsActor(sprobot);
        FUN_140d8c870(pbot, true, false);
        pbot->bHeadTrack = bHeadTracking;
        pbot->cpmEvents.UnregisterSink(this);
        FUN_1409e6e20(false);
        if (!bBaseBotBuilt && FUN_140153cc0(sprobot)) {
            FUN_140d5b420(DAT_145ac64f0, sprobot);
            FUN_1404115c0(sprobot, true);
            if (AsActor(sprobot))
                sprobot->SetDelete(true);
            else
                FUN_140d241c0(sprobot->GetHandle());
        }
        FUN_140d74000(pbot, false);
    } else {
        FUN_1409e6e20(false);
    }
}
}   // namespace f4m_140baa5b0

// @f4 0x140baa7a0
namespace f4m_140baa7a0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arRHS) : m_pObject(arRHS.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    long uiLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;

    unsigned char pad00[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aeType)
    {
        BSAutoReadLock lock(&ExtraRWLock);
        return BaseList.GetExtraData(aeType);
    }

    void* pVTable;
    BaseExtraList BaseList;
    BSReadWriteLock ExtraRWLock;
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x12];
    unsigned char formType;
};

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const char* GetDisplayFullName();

    unsigned char pad30[0xd0];
    ExtraDataList* pExtraList;
};

class Actor;

class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

class ObjectRefHandle
{
public:
    ObjectRefHandle(const ObjectRefHandle& arRHS) : raw(arRHS.raw) {}
    const unsigned int* GetBits() const { return &raw.iHandle; }

    BSUntypedPointerHandle raw;
};

__declspec(noalias) bool FUN_14000ac90(const unsigned int* apHandle, NiPointer<TESObjectREFR>& arSmartPointer);

namespace BuildABot {
ObjectRefHandle FUN_1409e7980();
}

class PlayerCharacter
{
public:
    class ScopedInventoryChangeMessageContext
    {
    public:
        ScopedInventoryChangeMessageContext(bool abSuppressMessages, bool abSuppressSounds);
        ~ScopedInventoryChangeMessageContext();

        unsigned char data[1];
    };
};

namespace BSRandom {
unsigned int UnsignedInt(unsigned int auiMin, unsigned int auiMax);
}

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

namespace UIUtils {
void PlayMenuSound(const char* apSoundName);
}

namespace TESObjectREFR_Events {
void SendOnPlayerCreateRobot(const NiPointer<TESObjectREFR>& arRobot);
}

namespace Scaleform {
namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool SetMember(void* apData, const char* apName, const Value& arValue, bool abIsDisplayObj);
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs,
                    bool abIsDisplayObj);
        void ObjectRelease(Value* apValue, void* apData);
    };

    Value(bool abValue) : pObjectInterface(0), Type(2) { mValue.BValue = abValue; }
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }
    bool IsManagedValue() const { return (Type >> 6) & 1; }

    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool SetMember(const char* apName, const Value& arValue)
    {
        return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
    }
    bool Invoke(const char* apName)
    {
        return pObjectInterface->Invoke(mValue.pData, 0, apName, 0, 0, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union {
        bool BValue;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}
}

class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class ArrayIterator : public BSTArrayIteratorBase
{
public:
    ArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const ArrayIterator& arRHS) const { return pItem != arRHS.pItem; }
    void operator++() { ++pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

template <class T>
struct PlainIterator
{
    PlainIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const PlainIterator& arRHS) const { return pItem != arRHS.pItem; }
    void operator++() { ++pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

struct FormValuePair : public BSTArrayIteratorBase
{
    FormValuePair(const FormValuePair& arRHS) : pForm(arRHS.pForm), uiValue(arRHS.uiValue) {}

    TESForm* const& GetForm() const { return pForm; }
    const unsigned int& GetValue() const { return uiValue; }

    TESForm* pForm;
    unsigned int uiValue;
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* data;
    unsigned int capacity;
};

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ScrapArray()
    {
        pScrapHeap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
    }
    ~ScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    ArrayIterator<T> begin() { T* first = (T*)data; if (!size) first = 0; return ArrayIterator<T>(first); }
    ArrayIterator<T> end() { return ArrayIterator<T>(!size ? 0 : (T*)data + size); }
};

template <class T>
class HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    HeapArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
    ~HeapArray()
    {
        T* p = (T*)data;
        if (p) {
            unsigned int n = size;
            if (n) {
                unsigned __int64 count = n;
                do {
                    p->~T();
                    ++p;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
    PlainIterator<T> begin() { T* first = 0; if (size) first = (T*)data; return PlainIterator<T>(first); }
    PlainIterator<T> end() { return PlainIterator<T>(!size ? 0 : (T*)data + size); }
};

class WorkbenchMenuBase
{
public:
    struct ModChoiceData
    {
        ~ModChoiceData();
        unsigned char data[0x38];
    };

    bool FUN_140beb170(HeapArray<FormValuePair>* apRecipe, const void* arFilter, ScrapArray<FormValuePair>* apConsumed);
    void QueueCraftingComponent(TESForm* apForm);
    virtual ~WorkbenchMenuBase();

protected:
    void RemoveItemFromWorkshopContainers(TESBoundObject* apObject, unsigned int auiCount);
};

namespace nsWorkbenchUtils {
void FUN_140b25af0(HeapArray<FormValuePair>* apRecipe, ScrapArray<FormValuePair>& arConsumed,
                             TESObjectREFR* apContainer, bool abSilent);
}

struct WorkbenchRecipeData
{
    unsigned char pad00[0x50];
    HeapArray<FormValuePair>* pRecipe;
};
extern WorkbenchRecipeData* DAT_1459de2e0;
extern TESObjectREFR* DAT_145aa4388;

struct ModsCollector
{
    HeapArray<WorkbenchMenuBase::ModChoiceData>* pMods;
};

struct ModsVisitor
{
    bool* pTmp;
    ModsCollector* pCollector;
};

struct ModsVisitorRef
{
    ModsVisitor* pVisitor;
};

void FUN_140bb3540(BSExtraData* apInstanceData, ModsVisitorRef* apVisitor);

class RobotModMenu : public WorkbenchMenuBase
{
public:
    void BaseBotBuildConfirmed();
    void SetName(const char* apName)
    {
        typedef void (*Fn)(RobotModMenu*, const char*);
        (*(Fn*)(*(char**)this + 0x168))(this, apName);
    }

    unsigned char pad08[0x18];
    Scaleform::GFx::Value menuObj;
    unsigned char pad40[0xa8];
    TESObjectREFR* pContainer;
    unsigned char padf0[0x160];
    unsigned char Filter[0x10];
    unsigned char pad260[0x60a];
    bool bBaseBotBuilt;
};

// src: PC_PDB_2019 0x140baa7a0
void RobotModMenu::BaseBotBuildConfirmed()
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    const unsigned int* pHandle = BuildABot::FUN_1409e7980().GetBits();
    NiPointer<TESObjectREFR> sprobot;
    FUN_14000ac90(pHandle, sprobot);
    TESObjectREFR* obj = sprobot;
    BSExtraData* pInstanceData = obj->pExtraList->GetByType(0x35);

    HeapArray<WorkbenchMenuBase::ModChoiceData> Mods;
    bool tmp = false;
    ModsCollector collector = { &Mods };
    ModsVisitor visitor = { &tmp, &collector };
    ModsVisitorRef visitorRef = { &visitor };
    FUN_140bb3540(pInstanceData, &visitorRef);

    ScrapArray<FormValuePair> totalConsumedItems;
    WorkbenchRecipeData* pData = DAT_1459de2e0;
    if (pData) {
        FUN_140beb170(pData->pRecipe, Filter, &totalConsumedItems);
        nsWorkbenchUtils::FUN_140b25af0(pData->pRecipe, totalConsumedItems,
                                                  pContainer ? pContainer : DAT_145aa4388, false);
    }
    for (FormValuePair item : totalConsumedItems)
        RemoveItemFromWorkshopContainers((TESBoundObject*)item.GetForm(), item.GetValue());
    if (pData && pData->pRecipe) {
        for (FormValuePair& component : *pData->pRecipe)
            QueueCraftingComponent(component.pForm);
    }

    Actor* pActor = obj->formType == 0x41 ? (Actor*)obj : 0;
    char name[260] = { 0, 0 };
    unsigned int suffix = BSRandom::UnsignedInt(0, 999);
    FormatTextBuffer(name, 260, "%s-%u", ((TESObjectREFR*)pActor)->GetDisplayFullName(), suffix);
    SetName(name);
    bBaseBotBuilt = true;
    menuObj.SetMember("alternateTextEnabled", Scaleform::GFx::Value(false));
    menuObj.Invoke("UpdateButtons");
    NiPointer<TESObjectREFR> spRobot(obj);
    spRobot.m_pObject = sprobot.m_pObject;
    TESObjectREFR_Events::SendOnPlayerCreateRobot(spRobot);
    UIUtils::PlayMenuSound("DLC01UIWorkshopRobotBuilderBuildTorso");
}
}   // namespace f4m_140baa7a0

// @f4 0x140baad50
namespace f4m_140baad50 {
// Refills a menu's Scaleform entry list: clears the "entryList" array of the
// given object, converts every stored entry into it, resets the item filter
// and stores the list and its count back on the object.

struct GFxValue;
bool FUN_1420a8060(void* objInterface, void* data, const char* name, GFxValue* val, bool isDisplayObject);
bool FUN_1420d05e0(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void FUN_1420b9c80(void* objInterface, GFxValue* val, void* data);
bool FUN_1420c74f0(void* objInterface, void* data, uint32_t index, int32_t count);
uint32_t FUN_1420a1e60(void* objInterface, void* data);

struct GFxValue
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        int32_t iValue;
        void*   pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            FUN_1420b9c80(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (bool)((type >> 6) & 1); }
    bool IsUndefined() const { return (type & 0x8f) == 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool GetMember(const char* name, GFxValue* val)
    {
        return FUN_1420a8060(pObjectInterface, value.pData, name, val, IsDisplayObject());
    }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return FUN_1420d05e0(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool ClearElements()
    {
        return FUN_1420c74f0(pObjectInterface, value.pData, 0, -1);
    }

    uint32_t GetArraySize()
    {
        return FUN_1420a1e60(pObjectInterface, value.pData);
    }
};

struct MenuEntry
{
    void* object;
    void* owner;

    MenuEntry(const MenuEntry& source) : object(source.object), owner(source.owner) {}
};

struct MenuEntryArray
{
    MenuEntry* data;             // 00
    uint64_t   capacity;         // 08
    uint32_t   size;             // 10

    MenuEntry* begin() { return size == 0 ? 0 : data; }
    MenuEntry* end() { return size == 0 ? 0 : data + size; }
};

struct EntryMenu
{
    uint8_t        pad000[0x440];
    MenuEntryArray entries;      // 440
};

struct EntryVisitor
{
    EntryMenu* menu;
    GFxValue*  list;
};

int FUN_140baf800(EntryVisitor* visitor, MenuEntry entry);

void FUN_140baad50(EntryMenu* menu, GFxValue* object)
{
    GFxValue entryList;
    if (!object->IsUndefined() && object->GetMember("entryList", &entryList)) {
        entryList.ClearElements();
        {
            EntryVisitor visitor;
            visitor.menu = menu;
            visitor.list = &entryList;
            MenuEntry* it = menu->entries.begin();
            MenuEntry* end = menu->entries.end();
            for (; it != end; ++it) {
                if (FUN_140baf800(&visitor, *it) != 1)
                    break;
            }
        }
        GFxValue filterer;
        object->GetMember("filterer", &filterer);
        filterer.SetMember("itemFilter", 1);
        object->SetMember("entryList", entryList);
        object->SetMember("entryListCount", (int32_t)entryList.GetArraySize());
    }
}
}   // namespace f4m_140baad50
