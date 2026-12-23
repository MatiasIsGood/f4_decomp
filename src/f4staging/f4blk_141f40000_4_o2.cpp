// src/f4staging/f4blk_141f40000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141f44000
namespace f4m_141f44000 {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e66840[];
void FUN_141a8eff0(void*, void*);

void FUN_141f44000(Object* apArg1)
{
    StackObj20 tmp;
    tmp.m8 = 0xffff0001;
    tmp.m10 = 1;
    tmp.m0 = DAT_142e66840;
    FUN_141a8eff0(&apArg1->m10, &tmp);
}
}   // namespace f4m_141f44000

// @f4 0x141f44040
namespace f4m_141f44040 {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e66840[];
void FUN_141a8eff0(void*, void*);

void FUN_141f44040(Object* apArg1)
{
    StackObj20 tmp;
    tmp.m8 = 0xffff0001;
    tmp.m10 = 3;
    tmp.m0 = DAT_142e66840;
    FUN_141a8eff0(&apArg1->m10, &tmp);
}
}   // namespace f4m_141f44040

// @f4 0x141f44090
namespace f4m_141f44090 {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e66840[];
void FUN_141a8eff0(void*, void*);

void FUN_141f44090(Object* apArg1, unsigned char apArg2)
{
    StackObj20 tmp;
    tmp.m0 = DAT_142e66840;
    tmp.m8 = 0xffff0001;
    tmp.m10 = (apArg2 == 0) + 4;
    FUN_141a8eff0(&apArg1->m10, &tmp);
}
}   // namespace f4m_141f44090

// @f4 0x141f440f0
namespace f4m_141f440f0 {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x3];
    int m1c; // +0x1c
};

struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e66890[];
void FUN_141a8eff0(void*, void*, Object*);

void FUN_141f440f0(Object2* apArg1, void* apArg2, Object* apArg3)
{
    StackObj20 tmp;
    tmp.m10 = apArg2;
    tmp.m0 = DAT_142e66890;
    int value = apArg3->m0;
    tmp.m8 = 0xffff0001;
    tmp.m18 = 0;
    tmp.m1c = value;
    FUN_141a8eff0(&apArg1->m10, &tmp, apArg3);
}
}   // namespace f4m_141f440f0

// @f4 0x141f44140
namespace f4m_141f44140 {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x3];
    int m1c; // +0x1c
};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char DAT_142e66890[];
void FUN_141a8eff0(void*, void*);

void FUN_141f44140(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    tmp.m8 = 0xffff0001;
    tmp.m0 = DAT_142e66890;
    int value = apArg2->m0;
    tmp.m10 = 0;
    tmp.m18 = 1;
    tmp.m1c = value;
    FUN_141a8eff0(&apArg1->m10, &tmp);
}
}   // namespace f4m_141f44140

// @f4 0x141f441b0
namespace f4m_141f441b0 {
struct hkbNameArrayData {
    char pad[0x30];
    hkStringPtr* m_data;
    int m_size;
};
struct hkbCharacterDataHolder {
    char pad[0x68];
    hkbNameArrayData* m_data;
};
class hkbClientCharacterState {
public:
    char pad[0xa0];
    hkbCharacterDataHolder* m_holder;
};
class hkbBehaviorClient {
public:
    hkbClientCharacterState* getCharacterStateById(hkUint64 id) const;
    int getVariableIdFromName(hkUint64 characterId, const char* variableName) const;
};

struct NamePtr {
    hkUint64 m_stringAndFlag;
    const char* cString() const { return (const char*)(m_stringAndFlag & ~(hkUint64)1); }
};

static inline int namesCompare(const char* a, const char* b)
{
    if (a) {
        if (!b) return 1;
        return hkString::strCmp(a, b);
    }
    return b ? -1 : 0;
}

// src: PC_PDB_2019 0x141f441b0
int hkbBehaviorClient::getVariableIdFromName(hkUint64 characterId, const char* variableName) const
{
    hkbClientCharacterState* state = getCharacterStateById(characterId);
    if (!state || !state->m_holder) return -1;
    for (int i = 0; i < state->m_holder->m_data->m_size; ++i) {
        const NamePtr* names = (const NamePtr*)state->m_holder->m_data->m_data;
        if (namesCompare(names[i].cString(), variableName) == 0) return i;
    }
    return -1;
}
}   // namespace f4m_141f441b0

// @f4 0x141f44300
namespace f4m_141f44300 {
struct CommandBuffer_141f449a0;
struct CommandData_141f449a0;

struct StringHolder_141f44300
{
    void* unk00;                        
};

struct Object_141f44300
{
    void* vtable;                       
    uint32_t flags;                     
    uint32_t unk0c;                     
    uint64_t unk10;                     
    StringHolder_141f44300 variableName; 
    uint32_t value;                     
    uint32_t unk24;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
    uint8_t flag;                       
    uint8_t unk41;                      
};

struct Target_141f44300
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t field10;                   
};

extern uint8_t DAT_142e668e0;

void FUN_1414b0100(StringHolder_141f44300* holder);
void FUN_1414b01e0(StringHolder_141f44300* holder, void* name);
void FUN_1414b01c0(void*);
void FUN_141a8eff0(CommandBuffer_141f449a0*,CommandData_141f449a0*);

void FUN_141f44300(Target_141f44300* target, void* name, const uint32_t* value, uint32_t flag)
{
    Object_141f44300 command;
    command.vtable = &DAT_142e668e0;
    command.flags = 0xffff0001;
    FUN_1414b0100(&command.variableName);
    command.unk10 = 0;
    command.unk41 = 1;
    FUN_1414b01e0(&command.variableName, name);
    command.value = *value;
    command.flag = (uint8_t)flag;
    FUN_141a8eff0((CommandBuffer_141f449a0*)&target->field10, (CommandData_141f449a0*)&command);
    FUN_1414b01c0((void*)&command.variableName);
}
}   // namespace f4m_141f44300

// @f4 0x141f443a0
namespace f4m_141f443a0 {
struct CommandBuffer_141f449a0;
struct CommandData_141f449a0;
struct StringHolder_141f44300;

extern uint8_t DAT_142e668e0;

struct Target_141f443a0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
};

struct Sub_141f443a0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
};

struct Object_141f443a0
{
    void* vtable;        
    uint32_t flags;      
    uint32_t unk0c;      
    void* variable;      
    Sub_141f443a0 sub;   
    __m128 data;         
    uint8_t flag40;      
    uint8_t flag41;      

    Object_141f443a0() : vtable(reinterpret_cast<uint8_t*>(&DAT_142e668e0)), flags(0xffff0001) {}
};
void FUN_1414b0100(StringHolder_141f44300*);
void FUN_1414b01e0(StringHolder_141f44300*, void*);
void FUN_1414b01c0(void*);
void FUN_141a8eff0(CommandBuffer_141f449a0*, CommandData_141f449a0*);

void FUN_141f443a0(Target_141f443a0* target, void* variable, void* context, const __m128* data, uint8_t flag)
{
    Object_141f443a0 command;
    FUN_1414b0100(reinterpret_cast<StringHolder_141f44300*>(&command.sub));
    command.variable = variable;
    command.flag41 = 0;
    FUN_1414b01e0(reinterpret_cast<StringHolder_141f44300*>(&command.sub), context);
    command.data = *data;
    command.flag40 = flag;
    FUN_141a8eff0(reinterpret_cast<CommandBuffer_141f449a0*>(&target->unk10), reinterpret_cast<CommandData_141f449a0*>(&command));
    FUN_1414b01c0(&command.sub);
}
}   // namespace f4m_141f443a0

// @f4 0x141f449a0
namespace f4m_141f449a0 {
struct CommandBuffer_141f449a0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct CommandData_141f449a0
{
    void* vtable;              
    uint32_t unk08;            
    uint32_t unk0c;            
    void* generator;           
    float time;                
    uint16_t clipIndex;        
    uint16_t unk1e;            
};

extern void* DAT_142e66908;

void FUN_141a8eff0(CommandBuffer_141f449a0* buffer, CommandData_141f449a0* data);

void FUN_141f449a0(CommandBuffer_141f449a0* buffer, void* generator, uint16_t clipIndex, float time)
{
    CommandData_141f449a0 data;
    data.vtable = &DAT_142e66908;
    data.unk08 = 0xffff0001;
    data.generator = generator;
    data.time = time;
    data.clipIndex = clipIndex;
    FUN_141a8eff0(buffer + 1, &data);
}
}   // namespace f4m_141f449a0

// @f4 0x141f449f0
namespace f4m_141f449f0 {
// src: PC_PDB_2019 0x141f449f0 (hkbBehaviorClient::setNodeProperty, 2019 development symbols).
// src: executable data/rtti: 0x142e66958 (command vftable), 0x142ea27c0 ("m_"), 0x14382a4c8 (temp allocator).
extern "C" char DAT_142e66958[];
extern "C" const char DAT_142ea27c0[];
extern "C" void FUN_1414b0100(void* self);
extern "C" void FUN_1414b01c0(void* self);
extern "C" void FUN_1414b01e0(void* self, char const* text);
extern "C" void FUN_14175b850(void* self, char const* text);
extern "C" unsigned int FUN_14175be70(void* self, char const* prefix);
extern "C" void FUN_14175c6b0(void* self, int count);
extern "C" void FUN_141a8eff0(void* self, void* object);

class hkbVariableValue {
public:
    int m_value;
};

struct StringBufStorage {
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    unsigned char m_inline[0x80];
};

struct TempAllocatorVTable {
    void* reserved[4];
    void (*bufFree)(void* self, void* block, int size);
};

struct TempAllocatorObject {
    TempAllocatorVTable* vtable;
};

extern "C" TempAllocatorObject DAT_14382a4c8;

struct CommandStorage {
    void* m_vtable;
    unsigned int m_refCount;
    unsigned __int64 m_characterId;
    void* m_nodeName;
    void* m_propertyName;
    int m_propertyValue;
};

struct ListenerSlot {
    unsigned char m_unused;
};

class hkbBehaviorClient {
public:
    // src: PC_PDB_2019 0x141f449f0
    void setNodeProperty(unsigned __int64 characterId, char const* nodeName, char const* propertyName, hkbVariableValue propertyValue);

private:
    unsigned char m_padding[0x10];
    ListenerSlot m_listener;
};

void hkbBehaviorClient::setNodeProperty(unsigned __int64 characterId, char const* nodeName, char const* propertyName, hkbVariableValue propertyValue)
{
    CommandStorage cmd;
    cmd.m_vtable = DAT_142e66958;
    cmd.m_refCount = 0xffff0001u;

    StringBufStorage trimmedPropertyName;
    FUN_1414b0100(&cmd.m_nodeName);
    FUN_1414b0100(&cmd.m_propertyName);
    FUN_14175b850(&trimmedPropertyName, propertyName);
    if (FUN_14175be70(&trimmedPropertyName, DAT_142ea27c0))
        FUN_14175c6b0(&trimmedPropertyName, 2);

    cmd.m_characterId = characterId;
    FUN_1414b01e0(&cmd.m_nodeName, nodeName);
    FUN_1414b01e0(&cmd.m_propertyName, trimmedPropertyName.m_data);
    int trimmedCapacity = trimmedPropertyName.m_capacityAndFlags;
    cmd.m_propertyValue = propertyValue.m_value;
    trimmedPropertyName.m_size = 0;
    if (trimmedCapacity >= 0)
        DAT_14382a4c8.vtable->bufFree(&DAT_14382a4c8, trimmedPropertyName.m_data, trimmedCapacity & 0x3fffffff);

    FUN_141a8eff0(&m_listener, &cmd);
    FUN_1414b01c0(&cmd.m_propertyName);
    FUN_1414b01c0(&cmd.m_nodeName);
}
}   // namespace f4m_141f449f0

// @f4 0x141f44b10
namespace f4m_141f44b10 {
struct PtrArray_141f44b10 {
    void** data;        
    uint32_t size;      
    uint32_t capacity;  
};

struct PtrArrayOwner_141f44b10 {
    uint8_t unk00[0x30];
    PtrArray_141f44b10 array;  
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, PtrArray_141f44b10* array, uint32_t allocatorTag);

void FUN_141f44b10(PtrArrayOwner_141f44b10* owner, void* value)
{
    PtrArray_141f44b10* array = &owner->array;

    if (array->size == (array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 8);

    array->data[(int64_t)(int32_t)array->size] = value;
    array->size++;
}
}   // namespace f4m_141f44b10

// @f4 0x141f44be0
namespace f4m_141f44be0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbClientCharacterState;

class hkbBehaviorClient
{
public:
    hkbClientCharacterState* FUN_141f44be0(int index) const;

    uint8_t unknown000[0x20];
    hkbClientCharacterState** characterStates;
    int characterStateCount;
};

hkbClientCharacterState* hkbBehaviorClient::FUN_141f44be0(int index) const
{
    if (characterStateCount > index)
        return characterStates[index];
    return nullptr;
}
}   // namespace f4m_141f44be0

// @f4 0x141f44c00
namespace f4m_141f44c00 {
struct Object_141f44c00 {
    uint8_t unk00[0x70];
    void* key;             
};

struct Table_141f44c00 {
    uint8_t unk00[0x20];
    Object_141f44c00** entries;  
    int32_t count;              
};

Object_141f44c00* FUN_141f44c00(Table_141f44c00* table, void* key)
{
    int64_t count = table->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0)
    {
        Object_141f44c00** entry = table->entries;
        do
        {
            if ((*entry)->key == key)
                return table->entries[index];
            ++i;
            ++index;
            ++entry;
        } while (i < count);
    }
    return 0;
}
}   // namespace f4m_141f44c00

// @f4 0x141f44c40
namespace f4m_141f44c40 {
struct HkRefObject {
    void* vtable;
    uint32_t refCount;
    uint32_t reserved;
};

struct HkCharacter {
    void* vtable;
    uint32_t refCount;
    uint32_t reserved;
    unsigned char pad[0x70 - 0x10];
    uint64_t characterId;
    uint64_t selectedId;
};

struct HkListener {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void characterRemoved(void* client, uint64_t id, uint64_t selected) = 0;
    virtual void slot3() = 0;
};

class hkbBehaviorClient {
public:
    void clearCharacters();
private:
    unsigned char base[0x20];
    HkCharacter** m_characters;
    int m_charCount;
    int m_charCapacity;
    HkListener** m_listeners;
    int m_listenerCount;
    int m_listenerCapacity;
    unsigned char tail[0x88 - 0x40];
};

// src: PC_PDB_2019 0x141f44c40
void hkbBehaviorClient::clearCharacters()
{
    const intptr_t numCharacters = m_charCount;
    intptr_t i;
    int j;
    HkCharacter* character;
    HkListener* listener;

    for (i = 0; i < numCharacters; ++i) {
        character = m_characters[i];
        int* const countPtr = &m_listenerCount;
        for (j = 0; j < *countPtr; ++j) {
            listener = m_listeners[j];
            listener->characterRemoved(this, character->characterId, character->selectedId & ~1ull);
        }
    }

    HkCharacter** const slots = m_characters;
    const int lastIndex = m_charCount - 1;
    intptr_t k = lastIndex;
    for (; k >= 0; --k) {
        HkCharacter** const slot = &slots[k];
        character = *slot;
        if (character != nullptr && *(uint16_t*)((char*)character + 0xA) != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = *(uint32_t*)&character->refCount;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while ((uint32_t)_InterlockedCompareExchange((long*)&character->refCount,
                                                          (long)newValue, (long)oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                void** vtable = *(void***)character;
                ((void (*)(void*))vtable[3])(character);
            }
        }
        *slot = nullptr;
    }
    m_charCount = 0;
}
}   // namespace f4m_141f44c40

// @f4 0x141f44d60
namespace f4m_141f44d60 {
struct CommandBuffer_141f449a0;
struct CommandData_141f449a0;

struct CharacterControlCommand141f44d60_141f44d60 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
};

struct ControlCommandSource141f44d60_141f44d60 {
    char unk00[16];
    uint64_t unk10;
};

struct CommandDescriptor141f44d60_141f44d60 {
    void* vtable;
    int32_t type;
    void* target;
    bool enabled;
};

extern uint8_t DAT_142e66868;
void FUN_141a8eff0(CommandBuffer_141f449a0*,CommandData_141f449a0*);

void FUN_141f44d60(ControlCommandSource141f44d60_141f44d60* source, void* out)
{
    CommandDescriptor141f44d60_141f44d60 descriptor;
    descriptor.vtable = &DAT_142e66868;
    descriptor.type = -65535;
    descriptor.target = out;
    descriptor.enabled = true;
    FUN_141a8eff0((CommandBuffer_141f449a0*)&source->unk10, (CommandData_141f449a0*)&descriptor);
}
}   // namespace f4m_141f44d60

// @f4 0x141f44da0
namespace f4m_141f44da0 {
struct CommandBuffer_141f449a0;
struct CommandData_141f449a0;

struct CommandObject_141f44da0 {
    char pad00[0x10];
    void* unk10;
};

extern uint8_t DAT_142e66868;
void FUN_141a8eff0(CommandBuffer_141f449a0*,CommandData_141f449a0*);

void FUN_141f44da0(CommandObject_141f44da0* obj, void* arg)
{
    struct Local_141f44da0 {
        void* vtable;
        uint32_t field08;
        uint32_t field0c;
        void* arg;
        uint8_t field18;
    } local;

    local.vtable = &DAT_142e66868;
    local.field08 = 0xffff0001;
    local.arg = arg;
    local.field18 = 0;

    void* target = (char*)obj + 0x10;
    FUN_141a8eff0((CommandBuffer_141f449a0*)target, (CommandData_141f449a0*)&local);
}
}   // namespace f4m_141f44da0

// @f4 0x141f44de0
namespace f4m_141f44de0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkReferencedObject
{
public:
    virtual void unknown000();
};

class hkbSetSelectedCharacterCommand : public hkReferencedObject
{
public:
    uint32_t unknown008;
    uint8_t unknown00c[0x4];
    uint64_t characterId;
};

class hkRemoteObjectClientSideListener
{
public:
    uint8_t unknown000[0x10];
    void sendObject(hkReferencedObject* object);
};

class hkbBehaviorClient
{
public:
    uint8_t unknown000[0x10];
    hkRemoteObjectClientSideListener listener;
};

void FUN_141f44de0(hkbBehaviorClient* object, uint64_t characterId)
{
    hkbSetSelectedCharacterCommand command;
    command.unknown008 = 0xffff0001;
    command.characterId = characterId;
    object->listener.sendObject(&command);
}
}   // namespace f4m_141f44de0

// @f4 0x141f44e20
namespace f4m_141f44e20 {
extern uint64_t FUN_141f44be0(uint64_t, uint32_t);
extern void FUN_141f44e70(uint64_t, uint64_t);

void FUN_141f44e20(int64_t argument1)
{
  int64_t value1;
  int value2;

  value2 = 0;
  if (0 < *(int *)(argument1 + 0x28)) {
    do {
      value1 = FUN_141f44be0((uint64_t)(argument1), (uint32_t)(value2));
      FUN_141f44e70((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(value1 + 0x70)));
      value2 = value2 + 1;
    } while (value2 < *(int *)(argument1 + 0x28));
  }
  return;
}
}   // namespace f4m_141f44e20

// @f4 0x141f44e70
namespace f4m_141f44e70 {
// src: PC_PDB_2019 0x141f44e70 hkbBehaviorClient::rebuildScripts
class hkReferencedObject {
public:
  virtual void vf0();
  unsigned int m_memSizeAndRefCount;
  hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
};
class hkRemoteObjectClientSideListener {
public:
  void sendObject(hkReferencedObject* obj);
};
class hkbRebuildScriptsCommand : public hkReferencedObject {
public:
  virtual void vf0();
  unsigned long long m_characterId;
  hkbRebuildScriptsCommand(unsigned long long id) : m_characterId(id) {}
};
class hkbBehaviorClient {
public:
  char pad[0x10];
  hkRemoteObjectClientSideListener m_listener; // 0x10
  void rebuildScripts(unsigned long long characterId);
};
void hkbBehaviorClient::rebuildScripts(unsigned long long characterId)
{
  hkbRebuildScriptsCommand cmd(characterId);
  m_listener.sendObject(&cmd);
}
}   // namespace f4m_141f44e70

// @f4 0x141f44eb0
namespace f4m_141f44eb0 {
// Havok types used by this function. The shared headers do not define them yet.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern "C" unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter slot

struct hkVector4f
{
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
        return *this;
    }

    void setNeg4(const hkVector4f& v)
    {
        __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
        mask = _mm_shuffle_epi32(mask, _MM_SHUFFLE(0, 0, 0, 0));
        m_quad = _mm_xor_ps(v.m_quad, _mm_castsi128_ps(mask));
    }

    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }
};

// Largest positive float in every lane.
extern "C" const hkVector4f DAT_143828660;

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    __m128 m_rotation;
    hkVector4f m_scale;
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;

    void setEmpty()
    {
        m_min = DAT_143828660;
        m_max.setNeg4(m_min);
    }

    void includePoint(const hkVector4f& point)
    {
        m_min.setMin(m_min, point);
        m_max.setMax(m_max, point);
    }
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Slab allocator behind the thread local memory router; the two slow paths are
// out of line in the shipped build.
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        char* next = (char*)m_cur + numBytes;
        if (numBytes <= m_slabSize && next <= (char*)m_end)
        {
            void* oldCur = m_cur;
            m_cur = next;
            return oldCur;
        }
        return allocateFromNewSlab(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == (char*)m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

protected:
    void* allocateFromNewSlab(int nbytes);
    void slowBlockFree(void* p, int numBytesIn);

private:
    void* m_vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    void* m_slabAllocator;
    void* m_largeAllocator;
    void* m_internalAllocator;
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter* getInstancePtr() { return (hkMemoryRouter*)TlsGetValue(DAT_145b02960); }

    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

template <typename T>
T* hkAllocateStack(int numObjects)
{
    hkMemoryRouter* memoryRouter = hkMemoryRouter::getInstancePtr();
    return (T*)memoryRouter->stack().fastBlockAlloc(((numObjects * (int)sizeof(T)) + 127) & ~127);
}

template <typename T>
void hkDeallocateStack(T* p, int numObjects)
{
    hkMemoryRouter::getInstancePtr()->stack().fastBlockFree(p, ((numObjects * (int)sizeof(T)) + 127) & ~127);
}

class hkaSkeletonUtils
{
public:
    static void transformModelPoseToWorldPose(int numTransforms, const hkQsTransformf& worldFromModel,
                                              const hkQsTransformf* __restrict poseModelSpace,
                                              hkQsTransformf* __restrict poseWorldSpace);
};

class hkbClientCharacterState
{
public:
    // State this call does not look at, up to the transform block.
    char m_unusedState[0xd0];

    hkQsTransformf m_worldFromModel;
    hkArray<hkQsTransformf> m_poseModelSpace;
};

class hkbBehaviorClient
{
public:
    void computeAabb(unsigned __int64 id, hkAabb& aabb);
    hkbClientCharacterState* getCharacterStateById(unsigned __int64 id) const;
};

// Bounds of the character's pose in world space.
// src: PC_PDB_2019 0x141f44eb0
void hkbBehaviorClient::computeAabb(unsigned __int64 id, hkAabb& aabb)
{
    hkbClientCharacterState* characterState = getCharacterStateById(id);

    aabb.setEmpty();
    if (characterState != nullptr)
    {
        aabb.includePoint(characterState->m_worldFromModel.m_translation);

        const int numTransforms = characterState->m_poseModelSpace.m_size;
        hkQsTransformf* poseWorldSpace = hkAllocateStack<hkQsTransformf>(numTransforms);

        hkaSkeletonUtils::transformModelPoseToWorldPose(characterState->m_poseModelSpace.m_size,
                                                        characterState->m_worldFromModel,
                                                        characterState->m_poseModelSpace.m_data,
                                                        poseWorldSpace);

        for (int i = 0; i < characterState->m_poseModelSpace.m_size; ++i)
            aabb.includePoint(poseWorldSpace[i].m_translation);

        hkDeallocateStack(poseWorldSpace, numTransforms);
    }
}
}   // namespace f4m_141f44eb0
