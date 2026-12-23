// src/f4staging/f4blk_140ec0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140ec2230
namespace f4m_140ec2230 {
extern __declspec(thread) unsigned int DAT_146a8c8d4;

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) throw() : lock(apLock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw() {
        if (lock)
            lock->UnlockWrite();
    }
    BSReadWriteLock* lock;
};

struct ScopedRemoveCounter {
    ScopedRemoveCounter() throw() { ++DAT_146a8c8d4; }
    ~ScopedRemoveCounter() throw() { --DAT_146a8c8d4; }
};

extern void FUN_141b10d00(BSTArrayBase*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern void FUN_141b11be0(void*) throw();

struct SmallAllocator16 {
    SmallAllocator16() throw() {
        capacity = 0;
        local = 1;
    }
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heap;
        unsigned char buffer[16];
    };
    void* GetData() throw() { return local ? static_cast<void*>(buffer) : heap; }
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
    void* vtable;
    char formData[0x1a - 8];
    unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESAmmo : public TESBoundObject {
public:
    static bool GetReloadsWithAmmoRef(const TESAmmo* apAmmo) throw();
};
class TESObjectWEAP : public TESBoundObject {
public:
    char weaponData[0x200 - 0x20];
    TESAmmo* ammo;
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    void* stack;
};

class BGSInventoryList {
public:
    char listData[0x78];
    BSReadWriteLock rwLock;
};

class TESObjectREFR;
struct ObjectRefHandle {
    unsigned int value;
    ObjectRefHandle() throw() {}
};

class TESObjectREFR {
public:
    struct RemoveItemData {
        RemoveItemData(TESBoundObject* apObject, int aiCount, unsigned int aeReason, TESObjectREFR* apOtherContainer) throw()
            : object(apObject), count(aiCount), reason(aeReason), pOtherContainer(apOtherContainer), pDropLoc(0), pRotate(0) {}
        SmallUIntArray stackData;
        TESBoundObject* object;
        int count;
        unsigned int reason;
        TESObjectREFR* pOtherContainer;
        void* pDropLoc;
        void* pRotate;
    };
    struct Methods {
        void* precedingMethods[109];
        void (*RemoveItem)(TESObjectREFR*, ObjectRefHandle*, RemoveItemData&);
    };
    Methods* methods;
    char referenceData[0xf8 - 8];
    BGSInventoryList* inventoryList;

    unsigned int GetInventoryItemCount() const throw();
    const BGSInventoryItem* GetInventoryItemAt(unsigned int auiIndex) const throw();
};

class PlayerCharacter : public TESObjectREFR {
public:
    char playerData[0xd80 - 0x100];
    TESObjectREFR* ammoContainer;

    void OnInventoryItemRemoved(TESObjectREFR::RemoveItemData& arData);
};
extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x140ec2230
void PlayerCharacter::OnInventoryItemRemoved(TESObjectREFR::RemoveItemData& arData)
{
    TESBoundObject* object = arData.object;
    if (object && object->formType == 43 && ammoContainer && ammoContainer->inventoryList &&
        TESAmmo::GetReloadsWithAmmoRef(static_cast<TESObjectWEAP*>(object)->ammo)) {
        ScopedRemoveCounter counter;
        BSAutoWriteLock lock(&ammoContainer->inventoryList->rwLock);
        unsigned int count = ammoContainer->GetInventoryItemCount();
        while (count) {
            TESBoundObject* item = ammoContainer->GetInventoryItemAt(count - 1)->object;
            RemoveItemData removeData(item, 0x7fffffff, 4, DAT_145aa4388);
            ObjectRefHandle removed;
            ammoContainer->methods->RemoveItem(ammoContainer, &removed, removeData);
            count = ammoContainer->GetInventoryItemCount();
        }
    }
}
}   // namespace f4m_140ec2230
