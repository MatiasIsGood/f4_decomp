// src/f4staging/f4blk_140b90000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b90690
namespace f4m_140b90690 {

class Unknown140b90690Interface;

// A script value with a type tag; managed values hold a reference through the interface.
class Unknown140b90690Value {
public:
    Unknown140b90690Value(bool value) : objectInterface(nullptr), type(2) { data.boolValue = value; }
    ~Unknown140b90690Value();
    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    Unknown140b90690Interface* objectInterface;
    uint32_t type;
    union {
        void* pointer;
        bool boolValue;
    } data;
};

class Unknown140b90690Interface {
public:
    void FUN_1420c74f0(void* data, uint32_t index, int count);
    void FUN_1420c2970(void* data, const Unknown140b90690Value& value);
    void FUN_1420b9c80(Unknown140b90690Value* value, void* data);
};

inline Unknown140b90690Value::~Unknown140b90690Value()
{
    if (IsManaged()) {
        objectInterface->FUN_1420b9c80(this, data.pointer);
    }
}

struct Unknown140b90690Entry {
    void* unk00;
    void* unk08;
    void* unk10;
    bool unk18;
};

struct ObjectWithValue28 {
    void* unk00;
    void* unk08;
    void* unk10;
    Unknown140b90690Entry** unk18;
    uint32_t unk20;
    uint32_t unk28;
};
unsigned int ReadValue28(const ObjectWithValue28* object);

struct Unknown140b90690State {
    void* unk00;
    void* unk08;
    void* unk10;
    bool unk18;
};

class Unknown140b90690Owner;
class Unknown140b90690Key;
class Unknown1409cc980;
extern Unknown140b90690Key DAT_145a69440;
extern Unknown140b90690Key DAT_145a69490;
extern Unknown1409cc980* DAT_145aa4388;
ObjectWithValue28* FUN_140b85640(Unknown140b90690Owner* owner, Unknown140b90690Key* key);
Unknown140b90690State* FUN_140b92770(Unknown140b90690Owner* owner, Unknown140b90690Key* key);
bool FUN_1409cc980(Unknown1409cc980* object);

class Unknown140b90690 {
public:
    void FUN_140b90690(Unknown140b90690Owner* owner, Unknown140b90690Value* list);
};

// Refills the list with one flag per entry of the owner's collection.
void Unknown140b90690::FUN_140b90690(Unknown140b90690Owner* owner, Unknown140b90690Value* list)
{
    list->objectInterface->FUN_1420c74f0(list->data.pointer, 0, -1);
    if (owner) {
        ObjectWithValue28* entries = FUN_140b85640(owner, &DAT_145a69440);
        Unknown140b90690State* state = FUN_140b92770(owner, &DAT_145a69490);
        bool inverted = state->unk18;
        bool blocked = (!inverted && FUN_1409cc980(DAT_145aa4388)) || (inverted && !FUN_1409cc980(DAT_145aa4388));
        if (entries) {
            for (uint32_t i = 0; i < ReadValue28(entries); ++i) {
                Unknown140b90690Value value(entries->unk18[i]->unk18 && !blocked);
                list->objectInterface->FUN_1420c2970(list->data.pointer, value);
            }
        }
    }
}
}   // namespace f4m_140b90690
