#include "f4_common.h"

class Actor;
class BGSLoadFormBuffer;
class BGSLoadFormData;
class BGSLoadGameBuffer;
class EquippedItem;
class EquippedWeaponData;
class MemoryManager;
class TESForm;
class BGSLoadFormData {
public:
    ::Actor * GetActor();
};
class BGSLoadGameBuffer {
public:
    bool LoadFormID(unsigned int &);
    void LoadDataEndian(void *, unsigned int, unsigned int);
};
class EquippedWeaponData {
public:
    virtual void LoadGame(::BGSLoadFormBuffer * apLoadGameBuffer, ::EquippedItem const & arEquippedItem);
};
class MemoryManager {
    friend class ::EquippedWeaponData;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESForm {
public:
    static ::TESForm * GetFormByNumericID(unsigned int);
};

extern uint8_t DAT_1436cb140;
extern uint8_t DAT_1436e2c80;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

uint64_t FUN_140842230(uint8_t *, uint8_t *, uint8_t *);

uint64_t FUN_142936c62(uint8_t *, uint64_t, uint8_t * *, uint8_t * *, uint32_t);

// src: PC_PDB_2019 0x140e6f770
void EquippedWeaponData::LoadGame(::BGSLoadFormBuffer * apLoadGameBuffer, ::EquippedItem const & arEquippedItem)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apLoadGameBuffer;
    uint8_t * a2 = (uint8_t *)&arEquippedItem;
    uint8_t *v1;
    uint64_t v2;
    uint8_t *this_00;
    uint8_t *v3;
    int64_t v4;
    uint32_t home_8 [2];

    home_8[0] = 0;
    ((::BGSLoadGameBuffer *)((uint8_t *)a1))->LoadFormID(*(unsigned int *)(home_8));
    v1 = ((uint8_t *)(::TESForm::GetFormByNumericID(home_8[0])));
    v2 = FUN_142936c62(v1,0,(uint8_t **)(&DAT_1436cb140), (uint8_t **)(&DAT_1436e2c80),0);
    *(uint64_t *)(self + 0x10) = v2;
    ((::BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)(self + 0x18), 4, 4);
    ((::BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)(self + 0x38), 4, 4);
    if (*(int64_t *)a2 != 0) {
        if (*(int64_t *)(a2 + 8) != 0) {
            v4 = *(int64_t *)(*(int64_t *)(a2 + 8) + 0x88);
        }
        else {
            v4 = *(int64_t *)(*(int64_t *)a2 + 0x220);
        }
        if (v4 != 0) {
            if (DAT_1438cce00 != 2) {
                ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0xa0, 0, false)));
            if (this_00 != (uint8_t *)0x0) {
                v3 = ((uint8_t *)(((::BGSLoadFormData *)((uint8_t *)(a1 + 0x28)))->GetActor()));
                v2 = FUN_140842230(this_00,v3,(uint8_t *)(v4 + 0x20));
                *(uint64_t *)(self + 0x20) = v2;
            }
            else {
                *(uint64_t *)(self + 0x20) = 0;
            }
            return;
        }
    }
    *(uint64_t *)(self + 0x20) = 0;
    return;
}
