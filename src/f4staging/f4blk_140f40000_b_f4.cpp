// src/f4staging/f4blk_140f40000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f4baf0
namespace f4m_140f4baf0 {
struct Event_140f4baf0;
struct Object_140f4baf0;
struct Object3_140f4baf0;

struct RefCounted_140f4baf0
{
    virtual void unk00(int flags);

    long refCount;                  
};

struct HandleGuard_140f4baf0
{
    void* object;                   
    RefCounted_140f4baf0* owner;    

    ~HandleGuard_140f4baf0()
    {
        RefCounted_140f4baf0* held = owner;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->unk00(1);
    }
};

struct Object3_140f4baf0
{
    void* unk00;                    
};

struct Event_140f4baf0
{
    void* vtable;                   
    int32_t field08;                
    int32_t field0c;                
    int32_t field10;                
    uint64_t field18;               
    uint32_t field20;               
    int32_t field24;                
    Object3_140f4baf0 name;     
    int32_t field30;                
    uint8_t field34;                
    uint64_t field38;               
};

struct Object_140f4baf0
{
    virtual void unk00();
    virtual bool unk08(Event_140f4baf0* event);

    uint8_t unknown08[0x48];        
    float threshold;                
    uint8_t unknown54[0x20];        
    uint8_t flag74;                 
    uint8_t flag75;                 
    uint8_t unknown76;              
    uint8_t flag77;                 
    uint8_t flag78;                 
};

extern void* DAT_145aa4388;
extern uint32_t DAT_1458e2998;
extern uint32_t DAT_1458d4178;
extern Object3_140f4baf0 DAT_1458d4170;
extern char DAT_142c4bb83;
extern char DAT_142b57d10;

extern "C" {
extern char DAT_142d1e218[];
extern char DAT_142d1e238[];

void FUN_140f4cec0(Object_140f4baf0* object);
void FUN_140dff9a0(void* context, HandleGuard_140f4baf0* handle, uint32_t mode);
bool FUN_140db87e0(void* context);
uint16_t FUN_14013f770(void* object);
void FUN_141b41d40(Object3_140f4baf0* string, const char* text);
void FUN_141b41d70(Object3_140f4baf0* destination, const Object3_140f4baf0* source);
void FUN_142936bcc(char* data);
uint64_t FUN_140f4bf90();
void FUN_141b41ed0(Object3_140f4baf0* name, uint64_t eventId);
void FUN_140f48d00(Object_140f4baf0* object);
void FUN_141b41e60(Object3_140f4baf0* string);
uint8_t FUN_140e00c10(void* context);
uint8_t FUN_140f4b390(Object_140f4baf0* object);
}

void FUN_140f4baf0(Object_140f4baf0* object)
{
    object->flag75 = 0;
    FUN_140f4cec0(object);

    HandleGuard_140f4baf0 handle;
    FUN_140dff9a0(DAT_145aa4388, &handle, DAT_1458e2998);

    int invalidIndex = -1;
    if (object->flag74 && 0.0f >= object->threshold)
    {
        if (!FUN_140db87e0(DAT_145aa4388) || FUN_14013f770(handle.object) != 9)
        {
            Event_140f4baf0 event;
            void* ideVtable = &DAT_142d1e218;
            uint64_t zero = 0;
            event.vtable = ideVtable;
            event.field08 = invalidIndex;
            event.field0c = static_cast<int32_t>(zero);
            event.field10 = 7;
            event.field18 = zero;
            event.field20 = 0xFFFFFFFFu;
            event.field24 = static_cast<int32_t>(zero);

            uint32_t flags = DAT_1458d4178;
            if ((flags & 1) == 0)
            {
                DAT_1458d4178 = flags | 1;
                FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
                FUN_142936bcc(&DAT_142b57d10);
            }
            FUN_141b41d70(&event.name, &DAT_1458d4170);

            void* buttonVtable = &DAT_142d1e238;
            event.field30 = invalidIndex;
            event.vtable = buttonVtable;
            event.field34 = static_cast<uint8_t>(zero);
            event.field38 = zero;
            event.field10 = static_cast<int32_t>(zero);

            uint64_t eventId = FUN_140f4bf90();
            FUN_141b41ed0(&event.name, eventId);
            if (object->unk08(&event))
                FUN_140f48d00(object);
            object->flag74 = 0;
            FUN_141b41e60(&event.name);
        }
    }

    object->flag77 = FUN_140e00c10(DAT_145aa4388);
    object->flag78 = FUN_140f4b390(object);
}
}   // namespace f4m_140f4baf0

// @f4 0x140f4bd00
namespace f4m_140f4bd00 {
struct RefObject_140f4bd00
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
};

struct Item_140f4bd00
{
    void* handle;
};

struct Result_140f4bd00
{
    ~Result_140f4bd00() throw()
    {
        RefObject_140f4bd00* o = owner;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Destroy(1);
    }
    Item_140f4bd00* item;
    RefObject_140f4bd00* owner;
};

extern void* DAT_145aa4388;

Item_140f4bd00** FUN_140dff9a0(void* manager, Result_140f4bd00* out, int flag);
int16_t FUN_14013f770(Item_140f4bd00* item);
bool FUN_140e13a30(void* manager);

class Owner_140f4bd00
{
public:
    bool FUN_140f4bd00();

    char pad00[0x28];
    void* field28;      // 0x28
};

bool Owner_140f4bd00::FUN_140f4bd00()
{
    int a;
    {
        Result_140f4bd00 first;
        a = FUN_14013f770(*FUN_140dff9a0(DAT_145aa4388, &first, 1));
    }
    int b;
    {
        Result_140f4bd00 second;
        b = FUN_14013f770(*FUN_140dff9a0(DAT_145aa4388, &second, 0));
    }
    if (FUN_140e13a30(DAT_145aa4388) || ((uint32_t)(a + 1) <= 7 && (uint32_t)(b + 1) <= 7) || field28)
        return true;
    return false;
}
}   // namespace f4m_140f4bd00
