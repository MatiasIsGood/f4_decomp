// src/f4staging/f4blk_140400000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14040a190
namespace f4m_14040a190 {
class Actor;
class NiAVObject;
class TESObjectREFR;

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" TESObjectREFR* DAT_1459d6fd0;
extern "C" __declspec(thread) NiAVObject* DAT_146a8c718;
extern "C" __declspec(thread) const TESObjectREFR* DAT_146a8c720;

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BipedAnim {
public:
    ~BipedAnim();
    void RemoveBipedAmmo();

    static void operator delete(void* allocation) {
        MemoryManager::GetSingleton()->Deallocate(allocation, false);
    }

private:
    long refCount;

    template <class, class>
    friend class BSTSmartPointer;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer() {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0) {
            delete pointer;
        }
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* incoming = other.pointer;
        if (incoming != pointer) {
            T* outgoing = pointer;
            pointer = incoming;
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            if (outgoing && _InterlockedDecrement(&outgoing->refCount) == 0) {
                delete outgoing;
            }
        }
        return *this;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BGSEquipIndex {
    uint32_t index;
};

struct LOADED_REF_DATA {
    void* loadedState;
    NiAVObject* root;
};

class TESObjectREFR {
public:
    void RemoveAmmo(BGSEquipIndex equipIndex);

    NiAVObject* Get3D() const {
        if (this == DAT_146a8c720) {
            return DAT_146a8c718;
        }
        return loadedData ? loadedData->root : nullptr;
    }

    const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const {
        return vtable->getBipedForView(this, firstPerson);
    }
    const BSTSmartPointer<BipedAnim>& GetCurrentBiped() const { return vtable->getCurrentBiped(this); }

private:
    struct VTable {
        void* precedingBiped[0x508 / sizeof(void*)];
        const BSTSmartPointer<BipedAnim>& (*getBipedForView)(const TESObjectREFR*, bool);
        const BSTSmartPointer<BipedAnim>& (*getCurrentBiped)(const TESObjectREFR*);
    };

    const VTable* vtable;
    char beforeFormType[0x12];
    uint8_t formType;
    char beforeLoadedData[0xf0 - 0x1b];
    LOADED_REF_DATA* loadedData;
};

class Actor : public TESObjectREFR {
public:
    void InitLightingPropertyPtr(NiAVObject* object);
};

namespace TESAudio {
void LockAcousticSpace(bool lock);
}

// src: PC_PDB_2019 0x14040a190
void TESObjectREFR::RemoveAmmo(BGSEquipIndex) {
    if (!Get3D()) {
        return;
    }

    BSTSmartPointer<BipedAnim> biped;
    TESAudio::LockAcousticSpace(true);
    if (this == DAT_1459d6fd0) {
        biped = GetBiped(true);
        if (biped.get()) {
            biped->RemoveBipedAmmo();
        }
        biped = GetBiped(false);
    } else {
        biped = GetCurrentBiped();
    }
    if (biped.get()) {
        biped->RemoveBipedAmmo();
    }
    Actor* actor = formType == 0x41 ? static_cast<Actor*>(this) : nullptr;
    if (actor) {
        actor->InitLightingPropertyPtr(Get3D());
    }
    TESAudio::LockAcousticSpace(false);
}
}   // namespace f4m_14040a190
