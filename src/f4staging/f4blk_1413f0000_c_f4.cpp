// src/f4staging/f4blk_1413f0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1413fc1e0
namespace f4m_1413fc1e0 {
// Moves an item out of another reference into this container reference, or reports that this reference is not a
// container.

// src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

// src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}

    Handle handle;
};

// src: PC_PDB_2019 (class name)
class BSTSmallArrayHeapAllocatorCore
{
public:
    // src: PC_PDB_2019 0x141b11be0
    void Deallocate();

    uint32_t capacity : 31;
    uint32_t local : 1;
};

// src: PC_PDB_2019 (class name)
template <uint32_t LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    union {
        void* heapData;
        char localData[LOCAL_SIZE];
    };
};

void FUN_141b10fc0(BSTArrayBase* array);

// src: PC_PDB_2019 (class name)
template <class T, uint32_t LOCAL_COUNT>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * LOCAL_COUNT>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class TESBoundObject;
class ExtraDataList;
class NiPoint3;
class TESContainer;

// src: PC_PDB_2019 (class name)
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PC_PDB_2019 (class name)
enum ITEM_REMOVE_REASON
{
    kItemRemoveReason_Unk4 = 4
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm
{
public:
    // src: PC_PDB_2019 (class name)
    struct RemoveItemData
    {
        // src: PC_PDB_2019 0x140236510
        RemoveItemData(TESBoundObject* object, int count, ITEM_REMOVE_REASON reason, uint32_t stackCount,
            TESObjectREFR* otherContainer, const NiPoint3* dropLocation, const NiPoint3* rotation);

        BSTSmallArray<ExtraDataList*, 2> extraLists;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
    };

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
    // Removes an item from this reference; Actor overrides it (0x140dadd90).  src: reasoned name
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& data);

    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: PC_PDB_2019 (class name)
class PlayerCharacter
{
public:
    // src: PC_PDB_2019 (class name)
    class ScopedInventoryChangeMessageContext
    {
    public:
        // src: PC_PDB_2019 0x140ec2130
        ScopedInventoryChangeMessageContext(bool unk00, bool unk01);
        // src: PC_PDB_2019 0x140ec2180
        ~ScopedInventoryChangeMessageContext();

        bool unk00;
        bool unk01;
    };
};

namespace SendUIMessage
{
    // src: PC_PDB_2019 0x1412b9820
    void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR>& handle, const TESBoundObject* object);
}

namespace BSScript
{
    class IVirtualMachine;
}

namespace BSScript
{
    namespace ErrorLogger
    {
        // src: PC_PDB_2019 (enum name)
        enum Severity
        {
            kInfo,
            kWarning,
            kError
        };
    }
}

namespace GameScript
{
    // src: PC_PDB_2019 0x141359110
    void LogFormError(const TESForm* form, const char* message, BSScript::IVirtualMachine* vm, uint32_t stackID,
        BSScript::ErrorLogger::Severity severity);
}

TESContainer* FUN_1404011f0(TESObjectREFR* ref);
bool FUN_1413fb7e0(TESObjectREFR* ref, uint16_t itemIndex, TESBoundObject** object, uint32_t* count);

void FUN_1413fc1e0(TESObjectREFR* container, TESObjectREFR* source, uint16_t itemIndex, bool unk2, uint32_t stackID,
    BSScript::IVirtualMachine* vm)
{
    if (FUN_1404011f0(container)) {
        PlayerCharacter::ScopedInventoryChangeMessageContext context(unk2, false);
        if (source != container) {
            TESBoundObject* object = 0;
            uint32_t count = 0;
            if (FUN_1413fb7e0(source, itemIndex, &object, &count)) {
                TESObjectREFR::RemoveItemData data(object, 1, kItemRemoveReason_Unk4, count, container, 0, 0);
                source->RemoveItem(data);
                SendUIMessage::SendInventoryUpdateMessage(container->GetHandle(), 0);
            }
        }
    } else {
        GameScript::LogFormError(container, "is not a container", vm, stackID, BSScript::ErrorLogger::kError);
    }
}
}   // namespace f4m_1413fc1e0

// @f4 0x1413fc950
namespace f4m_1413fc950 {
class TESBoundObject;
class TESFile;
class NiPoint3;
class TESObjectREFR;
class HandleManager;

// src: PC_PDB_2019 0x140411410
template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019 0x140236510
enum ITEM_REMOVE_REASON {
    kRemove = 0,
    kTransfer = 4
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate(); // src: PC_PDB_2019 0x141b11be0
};

void FUN_141b10fc0(BSTArrayBase* array);

// src: reasoned from the inline stack ID storage and array cleanup.
class RemoveItemStackAllocator : public BSTSmallArrayHeapAllocatorCore {
protected:
    enum { kInlineStorage = 0x80000000u };
    unsigned int capacityAndFlags;
    union {
        unsigned int* allocatedStackIDs;
        unsigned int inlineStackIDs[4];
    };
};

class RemoveItemStackIDs : private RemoveItemStackAllocator, public BSTArrayBase {
public:
    ~RemoveItemStackIDs()
    {
        if ((capacityAndFlags & kInlineStorage) || allocatedStackIDs) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

// src: reasoned from the reference-count release and handle mask.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

private:
    volatile long refCount;
};

// src: PC_PDB_2019 0x140153690
class TESForm {
public:
    virtual ~TESForm();

    // Unidentified virtual slots preceding SetDelete.
    virtual void ReservedVirtual1();
    virtual void ReservedVirtual2();
    virtual void ReservedVirtual3();
    virtual void ReservedVirtual4();
    virtual void ReservedVirtual5();
    virtual void ReservedVirtual6();
    virtual void ReservedVirtual7();
    virtual void ReservedVirtual8();
    virtual void ReservedVirtual9();
    virtual void ReservedVirtual10();
    virtual void ReservedVirtual11();
    virtual void ReservedVirtual12();
    virtual void ReservedVirtual13();
    virtual void ReservedVirtual14();
    virtual void ReservedVirtual15();
    virtual void ReservedVirtual16();
    virtual void ReservedVirtual17();
    virtual void ReservedVirtual18();
    virtual void ReservedVirtual19();
    virtual void ReservedVirtual20();
    virtual void ReservedVirtual21();
    virtual void ReservedVirtual22();
    virtual void ReservedVirtual23();
    virtual void ReservedVirtual24();
    virtual void ReservedVirtual25();
    virtual void ReservedVirtual26();
    virtual void ReservedVirtual27();
    virtual void ReservedVirtual28();
    virtual void ReservedVirtual29();
    virtual void ReservedVirtual30();
    virtual void ReservedVirtual31();
    virtual void ReservedVirtual32();
    virtual void ReservedVirtual33();
    virtual void ReservedVirtual34();
    virtual void ReservedVirtual35();
    virtual void ReservedVirtual36();
    virtual void ReservedVirtual37();
    virtual void ReservedVirtual38();
    virtual void ReservedVirtual39();

    virtual void SetDelete(bool deleted);
    TESFile* GetFile(int index);

    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }

private:
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

// src: PC_PDB_2019 0x1413fc950
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    struct RemoveItemData {
        RemoveItemData(TESBoundObject* object, int count, ITEM_REMOVE_REASON reason, unsigned int stackID,
            TESObjectREFR* destination, const NiPoint3* dropLocation, const NiPoint3* rotation);

        RemoveItemStackIDs stackIDs;
        TESBoundObject* object;
        int count;
        ITEM_REMOVE_REASON reason;
        TESObjectREFR* destination;
        const NiPoint3* dropLocation;
        const NiPoint3* rotation;
    };

    // Unidentified virtual slots preceding RemoveItem.
    virtual void ReservedVirtual41();
    virtual void ReservedVirtual42();
    virtual void ReservedVirtual43();
    virtual void ReservedVirtual44();
    virtual void ReservedVirtual45();
    virtual void ReservedVirtual46();
    virtual void ReservedVirtual47();
    virtual void ReservedVirtual48();
    virtual void ReservedVirtual49();
    virtual void ReservedVirtual50();
    virtual void ReservedVirtual51();
    virtual void ReservedVirtual52();
    virtual void ReservedVirtual53();
    virtual void ReservedVirtual54();
    virtual void ReservedVirtual55();
    virtual void ReservedVirtual56();
    virtual void ReservedVirtual57();
    virtual void ReservedVirtual58();
    virtual void ReservedVirtual59();
    virtual void ReservedVirtual60();
    virtual void ReservedVirtual61();
    virtual void ReservedVirtual62();
    virtual void ReservedVirtual63();
    virtual void ReservedVirtual64();
    virtual void ReservedVirtual65();
    virtual void ReservedVirtual66();
    virtual void ReservedVirtual67();
    virtual void ReservedVirtual68();
    virtual void ReservedVirtual69();
    virtual void ReservedVirtual70();
    virtual void ReservedVirtual71();
    virtual void ReservedVirtual72();
    virtual void ReservedVirtual73();
    virtual void ReservedVirtual74();
    virtual void ReservedVirtual75();
    virtual void ReservedVirtual76();
    virtual void ReservedVirtual77();
    virtual void ReservedVirtual78();
    virtual void ReservedVirtual79();
    virtual void ReservedVirtual80();
    virtual void ReservedVirtual81();
    virtual void ReservedVirtual82();
    virtual void ReservedVirtual83();
    virtual void ReservedVirtual84();
    virtual void ReservedVirtual85();
    virtual void ReservedVirtual86();
    virtual void ReservedVirtual87();
    virtual void ReservedVirtual88();
    virtual void ReservedVirtual89();
    virtual void ReservedVirtual90();
    virtual void ReservedVirtual91();
    virtual void ReservedVirtual92();
    virtual void ReservedVirtual93();
    virtual void ReservedVirtual94();
    virtual void ReservedVirtual95();
    virtual void ReservedVirtual96();
    virtual void ReservedVirtual97();
    virtual void ReservedVirtual98();
    virtual void ReservedVirtual99();
    virtual void ReservedVirtual100();
    virtual void ReservedVirtual101();
    virtual void ReservedVirtual102();
    virtual void ReservedVirtual103();
    virtual void ReservedVirtual104();
    virtual void ReservedVirtual105();
    virtual void ReservedVirtual106();
    virtual void ReservedVirtual107();
    virtual void ReservedVirtual108();

    virtual ObjectRefHandle RemoveItem(RemoveItemData& data);
    bool RemoveInventoryRef(TESObjectREFR* item, TESObjectREFR* destination, bool deleteItem);
    ObjectRefHandle GetHandle();
};

bool FUN_14000ac90(const ObjectRefHandle& handle, TESObjectREFR*& result);

// src: PC_PDB_2019 0x140ec2130
class PlayerCharacter {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        ScopedInventoryChangeMessageContext(bool silent, bool suppressSound);
        ~ScopedInventoryChangeMessageContext();

    private:
        bool previousSilent;
        bool previousSuppressSound;
    };
};

namespace BSScript {
    // src: PC_PDB_2019 0x141394560
    class ErrorLogger {
    public:
        enum Severity { kError = 2 };
    };

    class IVirtualMachine {
    public:
        template <class T>
        void PostErrorToLogger(T& message, unsigned int stackID, ErrorLogger::Severity severity) const;
    };
}

extern TESObjectREFR* DAT_1459d6fd0;
bool FUN_1413fb7e0(TESObjectREFR* container, unsigned short uniqueID, TESBoundObject*& object,
    unsigned int& stackID);
void FUN_1413fb7a0(TESObjectREFR* item);

namespace GameScript {
    // src: PC_PDB_2019 0x1413fc950
    void RemoveRefItem(TESObjectREFR* apContainer, TESObjectREFR* apItem, unsigned short ausUniqueID,
        bool abSilent, TESObjectREFR* apDestContainer, unsigned int auiStackID,
        BSScript::IVirtualMachine* apVM)
    {
        PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(abSilent, false);
        ObjectRefHandle removedHandle;
        if (ausUniqueID) {
            TESBoundObject* pboundObj = 0;
            unsigned int uifoundStackID = 0;
            if (!FUN_1413fb7e0(apContainer, ausUniqueID, pboundObj, uifoundStackID)) {
                return;
            }
            TESObjectREFR::RemoveItemData removeData(pboundObj, 1, apDestContainer ? kTransfer : kRemove,
                uifoundStackID, apDestContainer, 0, 0);
            removedHandle = apContainer->RemoveItem(removeData);
        } else {
            bool removed = apContainer->RemoveInventoryRef(apItem, apDestContainer, false);
            removedHandle = apItem->GetHandle();
            if (!removed) {
                return;
            }
        }
        const ObjectRefHandle handle = removedHandle;
        TESObjectREFR* premovedItemPtr = 0;
        FUN_14000ac90(handle, premovedItemPtr);
        TESObjectREFR* const removedItem = premovedItemPtr;
        if (!removedItem) {
            return;
        }
        if (!removedItem->IsDeleted()) {
            if (removedItem != DAT_1459d6fd0) {
                removedItem->SetDelete(true);
                if (!removedItem->GetFile(0)) {
                    FUN_1413fb7a0(removedItem);
                }
            } else {
                apVM->PostErrorToLogger("Cannot remove and delete the player", auiStackID,
                    BSScript::ErrorLogger::kError);
            }
        }
        removedItem->DecRefCount();
    }
}
}   // namespace f4m_1413fc950
