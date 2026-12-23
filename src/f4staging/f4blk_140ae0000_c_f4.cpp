// src/f4staging/f4blk_140ae0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140aec980
namespace f4m_140aec980 {
class HandleManager;
class TESForm;

// src: PC_PDB_2019 (EQUIP_TYPE)
// src: reasoned name (the enumerators: 0 is not equipped, 1 is equipped)
enum EQUIP_TYPE
{
    EQUIP_TYPE_NONE = 0,
    EQUIP_TYPE_EQUIPPED = 1
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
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
    virtual ~TESForm();         // 00

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

class Actor;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: reasoned name (the reference as an actor, or null when it is no actor; 41 is the actor form type)
    Actor* AsActor();
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : 0;
}

// src: PC_PDB_2019 (TBO_InstanceData)
// src: reasoned name (a virtual destructor, the count at 08)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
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

// src: reasoned name (owns the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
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

// src: PC_PDB_2019 (BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>)
// Drops its reference when it goes out of scope; the last reference deletes the object.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        // Q14: the pointer is read into a local once; testing and deleting through the member reads it again
        // after the count is dropped and is 10 bytes longer.
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->m_uiRefCount) == 0)
            delete pObj;
    }

    T* pObject;                 // 00
};

// src: PC_PDB_2019 (BGSObjectInstance: the object, then a counted pointer to its instance data)
class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7b50
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                   // 00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 08
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack;

    // src: PC_PDB_2019 0x1401a7c70
    const Stack* GetStackAt(unsigned int auiIndex) const;
};

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    // src: PC_PDB_2019 (BGSInventoryInterface::EquippedItemData, 0x20 bytes)
    // src: reasoned name (the members after the instance: a count, the equipped slots and two flags)
    struct EquippedItemData
    {
        EquippedItemData() : Instance(0, 0), uiCount(0), uiSlots(0), bEquipLocked(false), bTempUnequipped(false) {}

        BGSObjectInstance Instance;     // 00
        uint32_t uiCount;               // 10
        uint32_t uiSlots;               // 14
        bool bEquipLocked;              // 18
        bool bTempUnequipped;           // 19
    };

    // src: PC_PDB_2019 0x1401a3650
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
    // src: PC_PDB_2019 0x1401a3b70
    void GetEquippedItemData(const unsigned int& arHandleID, unsigned int auiStackIndex,
        EquippedItemData& arData);
};

// src: PC_PDB_2019 (BGSInventoryInterface* BGSInventoryInterface::pinstanceS)
extern BGSInventoryInterface* DAT_1458d4980;

// src: PC_PDB_2019 (PipboyInventoryUtils)
namespace PipboyInventoryUtils
{
    // src: PC_PDB_2019 0x140c0b4a0
    EQUIP_TYPE GetEquipState(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack);
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: the allocation size and the internal-buffer flag at 00,
// the external block or the internal elements at 08)
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    // src: reasoned name (the elements, inside the object or on the heap)
    const T* QBuffer() const
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return static_cast<const T*>(Buffer.pExternal);
    }

    uint32_t uiAllocSize : 31;              // 00
    uint32_t uiUsingInternalBuffer : 1;     // 00, bit 31
    union BufferUnion
    {
        void* pExternal;                    // 08
        T InternalA[N];                     // 08
    } Buffer;
};

// src: PC_PDB_2019 (BSTSmallArray<unsigned short,4>: the allocator at 00, the element count at 10)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase
{
public:
    // src: reasoned name (the element at an index)
    const T& operator[](uint32_t auiIndex) const { return this->QBuffer()[auiIndex]; }
};

// src: PC_PDB_2019 (InventoryInterface::Handle)
namespace InventoryInterface
{
    struct Handle
    {
        unsigned int id;        // 00
    };
}

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, 0x20 bytes)
class InventoryUserUIInterfaceEntry
{
public:
    EQUIP_TYPE GetEquipState(const BSPointerHandle<TESObjectREFR>& ahInventoryRef,
        bool aCheckTempUnequippedItems) const;

    InventoryInterface::Handle hInvHandle;              // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;     // 08
};

// src: PC_PDB_2019 0x140aec980
// Tells whether the item of this entry is equipped by the reference whose inventory is shown. Only actors equip
// items; with aCheckTempUnequippedItems an item that is unequipped for the moment counts as equipped.
EQUIP_TYPE InventoryUserUIInterfaceEntry::GetEquipState(const BSPointerHandle<TESObjectREFR>& ahInventoryRef,
    bool aCheckTempUnequippedItems) const
{
    EQUIP_TYPE eState = EQUIP_TYPE_NONE;
    // Look the inventory owner up; the reference is dropped on the way out.
    // Q14: the lookup goes through an inline helper into a second holder; one owning holder handed straight to
    // the lookup is re-read from the stack at the end and keeps one saved register less (333 bytes).
    BSScopedHandleRef<TESObjectREFR> spInventoryRef(LookupRefByHandle(ahInventoryRef));
    // The item of the entry and its first stack.
    const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(hInvHandle.id);
    if (pItem) {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(usStackIndexA[0]);
        if (pStack && spInventoryRef) {
            Actor* pActor = spInventoryRef->AsActor();
            if (pActor) {
                if (aCheckTempUnequippedItems) {
                    // An item taken off for the moment still counts as equipped.
                    BGSInventoryInterface::EquippedItemData equippedItemData;
                    DAT_1458d4980->GetEquippedItemData(hInvHandle.id, usStackIndexA[0], equippedItemData);
                    if (equippedItemData.bTempUnequipped)
                        eState = EQUIP_TYPE_EQUIPPED;
                }
                // Otherwise the stack itself tells.
                if (eState == EQUIP_TYPE_NONE)
                    eState = PipboyInventoryUtils::GetEquipState(pItem, pStack);
            }
        }
    }
    return eState;
}
}   // namespace f4m_140aec980

// @f4 0x140aecc40
namespace f4m_140aecc40 {
class Unknown140aecc40Key {
public:
    void FUN_140aecc40(int32_t value);
};

// The entry found for a key; its first field is handed on.
struct Unknown1401a3650Entry {
    uint64_t unk00;
};

class Unknown1458d4980;
extern Unknown1458d4980* DAT_1458d4980;
Unknown1401a3650Entry* FUN_1401a3650(Unknown1458d4980* table, Unknown140aecc40Key* key);

// A reference-counted object whose count sits at 0x08.
class Unknown140aecc40Object {
public:
    virtual void DeleteThis(uint32_t flags);

    int32_t refCount;
};

// A value built from an entry; holds a reference at 0x08.
struct Unknown1402f7b50 {
    ~Unknown1402f7b50()
    {
        Unknown140aecc40Object* held = unk08;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount))) {
            held->DeleteThis(1);
        }
    }

    uint64_t unk00;
    Unknown140aecc40Object* unk08;
};

void FUN_1402f7b50(Unknown1402f7b50* value, uint64_t source, int32_t flags);

// The heap block of a small array: kept inline while the local bit is set.
struct Unknown140aecc40Allocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    void* data;
    uint64_t unk10;
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11be0(Unknown140aecc40Allocator* allocator);

// A small array kept on the stack.
struct Unknown140aecc40Array {
    Unknown140aecc40Array()
    {
        allocator.capacity = 0;
        allocator.local = 1;
        FUN_141b10d00(&base);
    }
    ~Unknown140aecc40Array()
    {
        if (allocator.local || allocator.data) {
            FUN_141b11be0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    Unknown140aecc40Allocator allocator;
    BSTArrayBase base;
};

// Points at the array being collected into.
struct Unknown140aecc40Collector {
    Unknown140aecc40Array* array;
};

// The arguments of the visit at 0x140af6c80.
struct Unknown140aecc40Visit {
    Unknown140aecc40Key* key;
    int32_t* unk08;
    int32_t* unk10;
    Unknown140aecc40Collector* collector;
};

void FUN_140af6c80(Unknown1401a3650Entry* entry, Unknown140aecc40Visit* visit);

// The object at DAT_145aa4388; the class is not identified yet.
class Unknown145aa4388 {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4a0();
    virtual void Unk4a8();
    virtual void Unk4b0();
    virtual void Unk4b8();
    virtual void Unk4c0();
    virtual void Unk4c8();
    virtual void Unk4d0();
    virtual void Unk4d8();
    virtual void Unk4e0();
    virtual void Unk4e8();
    virtual void Unk4f0();
    virtual void Unk4f8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void Unk550();
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void Unk588();
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5a0();
    virtual void Unk5a8();
    virtual void Unk5b0();
    virtual void Unk5b8();
    virtual void Unk5c0();
    virtual void Unk5c8();
    virtual void Unk5d0();
    virtual void Unk5d8();
    virtual void Unk5e0();
    virtual void Unk5e8();
    virtual void Unk5f0();
    virtual void Unk5f8();
    virtual void Unk600();
    virtual void Unk608();
    virtual void Unk610();
    virtual void Unk618();
    virtual void Unk620();
    virtual void Unk628();
    virtual void Unk630();
    virtual void Unk638();
    virtual void Unk640();
    virtual void Unk648();
    virtual void Unk650();
    virtual void Unk658();
    virtual void Unk660();
    virtual void Unk668();
    virtual void Unk670();
    virtual void Unk678();
    virtual void Unk680();
    virtual void Unk688();
    virtual void Unk690();
    virtual void Unk698();
    virtual void Unk6a0();
    virtual void Unk6a8();
    virtual void Unk6b0();
    virtual void Unk6b8();
    virtual void Unk6c0();
    virtual void Unk6c8();
    virtual void Unk6d0();
    virtual void Unk6d8();
    virtual void Unk6e0();
    virtual void Unk6e8();
    virtual void Unk6f0();
    virtual void Unk6f8();
    virtual void Unk700();
    virtual void Unk708();
    virtual void Unk710();
    virtual void Unk718();
    virtual void Unk720();
    virtual void Unk728();
    virtual void Unk730();
    virtual void Unk738();
    virtual void Unk740();
    virtual void Unk748();
    virtual void Unk750();
    virtual void Unk758(uint32_t* result, Unknown1402f7b50* value, Unknown140aecc40Array* array, int32_t unk20, void* unk28, void* unk30);
};

extern Unknown145aa4388* DAT_145aa4388;

// Collects what the key's entry holds into a small array and hands it to the object at DAT_145aa4388.
void Unknown140aecc40Key::FUN_140aecc40(int32_t value)
{
    Unknown140aecc40Key* key = this;
    int32_t first;
    int32_t second;
    Unknown1401a3650Entry* entry = FUN_1401a3650(DAT_1458d4980, key);
    if (entry) {
        Unknown140aecc40Array array;
        Unknown140aecc40Collector collector;
        collector.array = &array;
        Unknown1401a3650Entry* found = FUN_1401a3650(DAT_1458d4980, key);
        if (found) {
            first = 0;
            second = 0;
            Unknown140aecc40Visit visit;
            visit.key = key;
            visit.unk08 = &first;
            visit.unk10 = &second;
            visit.collector = &collector;
            FUN_140af6c80(found, &visit);
        }
        Unknown1402f7b50 built;
        FUN_1402f7b50(&built, entry->unk00, 0);
        uint32_t result;
        DAT_145aa4388->Unk758(&result, &built, &array, value, nullptr, nullptr);
    }
}
}   // namespace f4m_140aecc40
