// src/f4staging/f4blk_140340000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14034b360
namespace f4m_14034b360 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContextScope {
    unsigned previous;
public:
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};
struct WeaponEntry {
    unsigned formID;
    WeaponEntry* next;
};
extern WeaponEntry* DAT_1436e57b8;
extern WeaponEntry* DAT_1436e57a8;
extern unsigned DAT_1436e579c, DAT_1436e57a0;
extern void FUN_141b107a0(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void FUN_140349070(void *self);
class BGSModelMaterialSwap {
public:
    virtual ~BGSModelMaterialSwap();
};
class TESObjectWEAP {
public:
    char formHeader[8];
    unsigned formFlags, formID;
    char components[0x180];
    struct InstanceData {
        void* virtuals;
        long refCount;
        char soundAndAmmo[124];
        void* pAimModel;
        void* pZoomData;
        char additionalData[160];
    } WeaponData;
    BGSModelMaterialSwap* p1stPersonModel;
    bool IsInitialized() const { return ((formFlags >> 3) & 1) != 0; }
    virtual void ClearData();
};

// src: PC_PDB_2019 0x14034b360
void TESObjectWEAP::ClearData()
{
    MemoryContextScope context(0x62);
    if (!IsInitialized()) {
        WeaponData.pAimModel = 0;
        WeaponData.pZoomData = 0;
    }
    FUN_140349070(&WeaponData);
    if (WeaponData.refCount)
        _InterlockedDecrement(&WeaponData.refCount);
    delete p1stPersonModel;
    p1stPersonModel = 0;
    unsigned key = formID;
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    if (DAT_1436e57b8) {
        WeaponEntry* entry = &DAT_1436e57b8[hash & (DAT_1436e579c - 1)];
        if (entry->next) {
            WeaponEntry* previous = 0;
            do {
                if (entry->formID == key) {
                    WeaponEntry* next = entry->next;
                    if (next == DAT_1436e57a8) {
                        if (previous)
                            previous->next = DAT_1436e57a8;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++DAT_1436e57a0;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != DAT_1436e57a8);
        }
    }
}
}   // namespace f4m_14034b360
