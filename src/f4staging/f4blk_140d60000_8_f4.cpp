// src/f4staging/f4blk_140d60000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d68b30
namespace f4m_140d68b30 {
class HandleManager;
class BGSKeyword;
class TBO_InstanceData;
class BSFixedString;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void Unk0C();
    // src: reasoned name (virtual slot 0d; called with 1 right after a flag of the form is set)
    virtual void SetFormFlagChanged(uint32_t auiValue);

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;     // src: PC_PDB_2019 0x14008a430
};

// src: PC_PDB_2019 (BGSKeywordForm)
// src: RTTI (HasKeyword in virtual slot 1)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30
    void* animationGraphEventSink;          // 38
    void* inventoryListEventSink;           // 40
    void* animationGraphManagerHolder;      // 48
    void* keywordFormBase;                  // 50
    void* actorValueOwner;                  // 58
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    void* parentCell;                       // b8
    float angle[4];                         // c0
    float location[4];                      // d0
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    ExtraDataList* spExtraList;             // 100
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// it is only made from a pointer that was found, so it drops the reference without a null test)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (MiscStatManager)
namespace MiscStatManager
{
    int Increment(const BSFixedString& arStatName, bool abShowNotification);    // src: PC_PDB_2019 0x1401e1320
}

// src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

// src: PC_PDB_2019 (ChestLooted::Event)
namespace ChestLooted
{
    struct Event
    {
        BSPointerHandle<TESObjectREFR> hChest;     // 00
    };
}

template <class Event>
class BSTEventSource;

// src: PC_PDB_2019 (BSTEventSink<ChestLooted::Event>)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

// src: reasoned name (the keyword a container needs for its looting to count)
extern BGSKeyword* DAT_1458e3a38;
// src: reasoned name (the name of the misc stat counted here)
extern BSFixedString DAT_1458df1b8;

namespace
{
    // src: RTTI (ChestLootedToMiscStatHandler, a sink of ChestLooted events)
    struct ChestLootedToMiscStatHandler : public BSTEventSink<ChestLooted::Event>
    {
        virtual BSEventNotifyControl ProcessEvent(const ChestLooted::Event& arEvent,
                                                  BSTEventSource<ChestLooted::Event>*);
    };

    // src: PC_PDB_2019 0x140d68b30
    BSEventNotifyControl ChestLootedToMiscStatHandler::ProcessEvent(const ChestLooted::Event& arEvent,
                                                                    BSTEventSource<ChestLooted::Event>*)
    {
        // Find the chest that was looted.
        BSScopedHandleRef<TESObjectREFR> spchest(LookupRefByHandle(arEvent.hChest));

        // Q14: the flag bit is read as a byte shifted down; the plain mask (formFlags & 0x10000) tests the
        // whole flag word instead.
        // Only a chest that has not been counted yet.
        if (!((uint8_t)(spchest->formFlags >> 16) & 1))
        {
            // Its base object must be a container (form type 1f).
            TESForm* pBase = spchest->pObjectReference;
            if (pBase->formType == 0x1f)
            {
                // Q14: the keyword is read into a local first; passed directly, the keyword form and the
                // keyword trade saved registers.
                BGSKeyword* pKeyword = DAT_1458e3a38;
                // The container's keyword form sits at 100.
                BGSKeywordForm* pKeywords = reinterpret_cast<BGSKeywordForm*>((char*)pBase + 0x100);
                if (pKeywords->HasKeyword(pKeyword, spchest->spExtraList->GetInstanceData()))
                {
                    // Count it in the misc stats once and mark the chest as counted.
                    MiscStatManager::Increment(DAT_1458df1b8, true);
                    spchest->formFlags |= 0x10000;
                    spchest->SetFormFlagChanged(1);
                }
            }
        }
        return BSEventNotifyControl_Continue;
    }
}
}   // namespace f4m_140d68b30
