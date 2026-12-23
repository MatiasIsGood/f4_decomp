// src/f4staging/f4blk_140c10000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c18df0
namespace f4m_140c18df0 {
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& other);
    BSFixedStringCS(BSFixedStringCS&& other);
    ~BSFixedStringCS();
    const char* QString() const;

    const char* data;
};

struct TESBoundObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& handleId) const;
};

struct PipboyValue {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct PipboyPrimitiveUInt32 : PipboyValue {
    uint32_t value;
};

struct PipboyPrimitiveFloat : PipboyValue {
    float value;
};

struct PipboyPrimitiveString : PipboyValue {
    BSFixedStringCS value;

    BSFixedStringCS GetValue() const {
        return value;
    }
};

struct PipboyArray : PipboyValue {
    PipboyPrimitiveUInt32** data;
};

struct PipboyObject {
    uint64_t unk00;
};

namespace InventoryUserUIUtils {
    uint32_t GetNumDamagePositions();
}

extern BGSInventoryInterface* DAT_1458d4980;
extern uint64_t DAT_145a69338;
extern uint64_t DAT_145a69378;
extern uint64_t DAT_145a69380;
extern uint64_t DAT_145a693a8;
extern uint64_t DAT_145a693e0;
extern uint64_t DAT_145a693e8;
extern uint64_t DAT_145a693f0;
extern uint64_t DAT_145a693f8;
extern uint64_t DAT_145a69408;

PipboyPrimitiveUInt32* FUN_140b8acf0(PipboyObject* obj, const uint64_t& key);
PipboyArray* FUN_140b99210(PipboyObject* obj, const uint64_t& key);
PipboyPrimitiveString* FUN_140b992a0(PipboyObject* obj, const uint64_t& key);
PipboyPrimitiveFloat* FUN_140b9bf90(PipboyObject* obj, const uint64_t& key);
PipboyObject* FUN_140c12fd0(PipboyObject* obj, uint32_t index);

struct ItemEntrySorter {
    int32_t sortMode;

    int FUN_140c18df0(PipboyObject* apP0, PipboyObject* apP1) const;
};

int FUN_140c1a7e0(const ItemEntrySorter* self, const BGSInventoryItem* item0, uint32_t stack0,
                  const BGSInventoryItem* item1, uint32_t stack1);
int FUN_140c1a9b0(const ItemEntrySorter* self, PipboyObject* apP0, PipboyObject* apP1, const uint64_t& key);
int FUN_140c1cce0(const ItemEntrySorter* self, const BGSInventoryItem* item0, uint32_t stack0,
                  const BGSInventoryItem* item1, uint32_t stack1);

inline int ComparePtrPresence(const void* a, const void* b) {
    int res = 0;
    if (a && !b) {
        res = -1;
    } else if (!a && b) {
        res = 1;
    }
    return res;
}

inline int CompareFormID(const BGSInventoryItem* item0, const BGSInventoryItem* item1) {
    int res = 0;
    uint32_t formId0 = item0->object->formID;
    uint32_t formId1 = item1->object->formID;
    if (formId0 < formId1) {
        res = -1;
    } else if (formId0 > formId1) {
        res = 1;
    }
    return res;
}

// src: PC_PDB_2019 0x140c18df0
int ItemEntrySorter::FUN_140c18df0(PipboyObject* apP0, PipboyObject* apP1) const
{
    int result = ComparePtrPresence(apP0, apP1);

    if (apP0 && apP1) {
        switch (sortMode) {
        case 6:
            result = FUN_140c1a9b0(this, apP0, apP1, DAT_145a693e0);
            break;
        case 5:
            result = FUN_140c1a9b0(this, apP0, apP1, DAT_145a693e8);
            break;
        case 2:
            result = FUN_140c1a9b0(this, apP0, apP1, DAT_145a69408);
            break;
        case 3:
            result = FUN_140c1a9b0(this, apP0, apP1, DAT_145a693f8);
            break;
        case 4:
            result = FUN_140c1a9b0(this, apP0, apP1, DAT_145a693f0);
            break;
        case 1:
            {
                float dmg0 = 0.0f;
                float dmg1 = 0.0f;
                for (uint32_t i = 0; i < InventoryUserUIUtils::GetNumDamagePositions(); ++i) {
                    PipboyObject* entry0 = FUN_140c12fd0(apP0, i + 1);
                    if (entry0) {
                        dmg0 += FUN_140b9bf90(entry0, DAT_145a693a8)->value;
                    }
                    PipboyObject* entry1 = FUN_140c12fd0(apP1, i + 1);
                    if (entry1) {
                        dmg1 += FUN_140b9bf90(entry1, DAT_145a693a8)->value;
                    }
                }
                if (!(dmg0 >= dmg1)) {
                    result = 1;
                } else if (dmg0 > dmg1) {
                    result = -1;
                }
            }
            break;
        default:
            break;
        }

        if (result == 0) {
            PipboyPrimitiveString* name0 = FUN_140b992a0(apP0, DAT_145a69338);
            PipboyPrimitiveString* name1 = FUN_140b992a0(apP1, DAT_145a69338);
            result = ComparePtrPresence(name0, name1);
            if (name0 && name1) {
                BSFixedStringCS s1 = name1->GetValue();
                BSFixedStringCS s0 = name0->GetValue();
                result = strcmp(BSFixedStringCS(static_cast<BSFixedStringCS&&>(s0)).QString(),
                                BSFixedStringCS(static_cast<BSFixedStringCS&&>(s1)).QString());
            }
        }

        if (result == 0) {
            result = FUN_140c1a9b0(this, apP0, apP1, DAT_145a693e8);
        }
        if (result == 0) {
            result = FUN_140c1a9b0(this, apP0, apP1, DAT_145a693e8);
        }

        if (result == 0) {
            PipboyPrimitiveUInt32* handle0 = FUN_140b8acf0(apP0, DAT_145a69378);
            PipboyPrimitiveUInt32* handle1 = FUN_140b8acf0(apP1, DAT_145a69378);
            PipboyArray* stackIds0 = FUN_140b99210(apP0, DAT_145a69380);
            PipboyPrimitiveUInt32* stackId0 = stackIds0->data[0];
            PipboyArray* stackIds1 = FUN_140b99210(apP1, DAT_145a69380);
            PipboyPrimitiveUInt32* stackId1 = stackIds1->data[0];

            uint32_t handleId = handle0->value;
            const BGSInventoryItem* item0 = DAT_1458d4980->RequestInventoryItem(handleId);
            handleId = handle1->value;
            const BGSInventoryItem* item1 = DAT_1458d4980->RequestInventoryItem(handleId);

            result = FUN_140c1cce0(this, item0, stackId0->value, item1, stackId1->value);
            if (result == 0) {
                result = CompareFormID(item0, item1);
                if (result == 0) {
                    result = FUN_140c1a7e0(this, item0, stackId0->value, item1, stackId1->value);
                }
            }
        }
    }

    return result;
}
}   // namespace f4m_140c18df0
