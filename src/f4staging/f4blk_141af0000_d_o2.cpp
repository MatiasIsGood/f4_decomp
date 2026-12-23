// src/f4staging/f4blk_141af0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141afd060
namespace f4m_141afd060 {
float FUN_141aeeb30();

struct Sound_141afd060
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void SetVolume(float volume, void* extra); // slot 12
};

struct Object_141afd060
{
    void FUN_141afd060();

    uint8_t          unk000[0x220];
    Sound_141afd060* sound; // 0x220
};

void Object_141afd060::FUN_141afd060()
{
    if (sound)
    {
        sound->SetVolume(FUN_141aeeb30(), NULL);
    }
}
}   // namespace f4m_141afd060

// @f4 0x141afd7e0
namespace f4m_141afd7e0 {
struct SubObject_141afd7e0 {
    uint64_t unk00;                           
};

struct WordContainer_141afd7e0 {
    uint8_t unk00[0x22];                      
    uint16_t value;                           
};

struct Source_141afd7e0 {
    virtual void unk000();                    
    virtual void unk008();                    
    virtual void unk010();                    
    virtual void unk018();                    
    virtual void unk020();                    
    virtual void unk028();                    
    virtual void unk030();                    
    virtual void unk038();                    
    virtual void unk040();                    
    virtual void unk048();                    
    virtual float unk50();            
};

struct Object_141afd7e0 {
    uint64_t unk00;                                
    SubObject_141afd7e0 subObject;                 
    uint8_t unk010[0x58];                          
    WordContainer_141afd7e0* wordContainer;        
    uint8_t unk070[8];                             
    Source_141afd7e0* source;                      
    uint8_t unk080[0x14];                          
    uint32_t flags;                                
    uint8_t unk098[0x28];                          
    uint8_t byteC0;                                
    uint8_t unk0c1[0xa3];                          
    float baseValue;                               
    uint8_t unk168[0xb8];                          
    void* ptr220;                                  
};

extern float DAT_142c48d60;
extern void* DAT_145b0d738;

bool FUN_141aef2b0(Object_141afd7e0* obj);
void FUN_141af1420(void* context, void* ptr, uint16_t value, SubObject_141afd7e0* sub, uint8_t byte, float amount, bool flag);

void FUN_141afd7e0(Object_141afd7e0* obj)
{
    if (obj->ptr220 == 0)
        return;

    float multiplier = obj->source ? obj->source->unk50() : 0.0f;
    float base = FUN_141aef2b0(obj) ? obj->baseValue : DAT_142c48d60;
    float amount = base * multiplier;

    FUN_141af1420(DAT_145b0d738, obj->ptr220, obj->wordContainer->value,
                  &obj->subObject, obj->byteC0, amount, (obj->flags >> 15) & 1);
}
}   // namespace f4m_141afd7e0

// @f4 0x141afda90
namespace f4m_141afda90 {
// src: REASONED copies the observed fields in order.
void CopyDword19CTo0And1A4To4And1A0To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[103];
    dest[1] = src[105];
    dest[2] = src[104];
}
}   // namespace f4m_141afda90

// @f4 0x141afdac0
namespace f4m_141afdac0 {
struct PlayerInterface;

struct PlaybackInfo
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t position;
    uint64_t unk10;
    uint64_t unk18;
};

// Function table of the playback interface, listed up to the entries this routine uses.
struct PlayerTable
{
    void* slot00;
    void* slot01;
    void* slot02;
    void* slot03;
    void* slot04;
    void* slot05;
    void* slot06;
    void* slot07;
    void* slot08;
    void* slot09;
    void* slot10;
    void* slot11;
    void* slot12;
    void* slot13;
    void* slot14;
    void* slot15;
    void* slot16;
    void* slot17;
    void* slot18;
    int32_t (*SetPosition)(PlayerInterface* player, int32_t position, int32_t flags);
    void* slot20;
    void* slot21;
    void* slot22;
    void* slot23;
    void* slot24;
    int32_t (*GetInfo)(PlayerInterface* player, PlaybackInfo* info);
};

struct PlayerInterface
{
    const PlayerTable* vtable;
};

struct Playback
{
    uint8_t unk00[0x220];
    PlayerInterface* player;
    uint8_t unk228[0x10];
    int32_t offset;

    int32_t FUN_141afdac0(int32_t base);
};

// Rebases the offset on the player's current position and restarts the player; fails when no player is attached.
int32_t Playback::FUN_141afdac0(int32_t base)
{
    if (player)
    {
        PlaybackInfo info;
        player->vtable->GetInfo(player, &info);
        offset = info.position - base;
        return player->vtable->SetPosition(player, 0, 0);
    }
    return 0x80004005;
}
}   // namespace f4m_141afdac0

// @f4 0x141afdb30
namespace f4m_141afdb30 {
class BSXAudio2GameSound;

void FUN_141afdb30(BSXAudio2GameSound*)
{
}
}   // namespace f4m_141afdb30

// @f4 0x141afdb40
namespace f4m_141afdb40 {
class BSXAudio2GameSound;

void FUN_141afdb40(BSXAudio2GameSound*)
{
}
}   // namespace f4m_141afdb40

// @f4 0x141afdb50
namespace f4m_141afdb50 {
class BSXAudio2GameSound;

void FUN_141afdb50(BSXAudio2GameSound*)
{
}
}   // namespace f4m_141afdb50

// @f4 0x141afdb60
namespace f4m_141afdb60 {
class BSXAudio2GameSound;

void FUN_141afdb60(BSXAudio2GameSound*)
{
}
}   // namespace f4m_141afdb60

// @f4 0x141afdb70
namespace f4m_141afdb70 {
struct FUN_141afdb70_Data
{
    uint8_t  unk00[0xc];
    uint32_t unkLow : 25; // 0x0c
    uint32_t bit25 : 1;
    uint32_t unkHigh : 6;
    bool IsBit25() const { return bit25 ? true : false; }
};

struct FUN_141afdb70_Object
{
    uint8_t       unk00[0x10];
    volatile long refCount; // 0x10
};

// Reasoned: the record holding this part at 0x60; its data pointer is at 0x00.
struct FUN_141afdb70_Outer
{
    FUN_141afdb70_Data* data;
};

struct FUN_141afdb70_Inner
{
    void FUN_141afdb70(FUN_141afdb70_Object* object);
};

// Adds a reference to the object when the record's data has bit 25 set.
void FUN_141afdb70_Inner::FUN_141afdb70(FUN_141afdb70_Object* object)
{
    const FUN_141afdb70_Outer* outer = reinterpret_cast<const FUN_141afdb70_Outer*>(reinterpret_cast<const char*>(this) - 0x60);
    if (outer->data->IsBit25() && object)
        _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_141afdb70

// @f4 0x141afdb90
namespace f4m_141afdb90 {
class BSXAudio2GameSound;

void FUN_141afdb90(BSXAudio2GameSound*)
{
}
}   // namespace f4m_141afdb90

// @f4 0x141afdba0
namespace f4m_141afdba0 {
class BSXAudio2GameSound;

void FUN_141afdba0(BSXAudio2GameSound*)
{
}
}   // namespace f4m_141afdba0

// @f4 0x141afdbb0
namespace f4m_141afdbb0 {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And8To4And4To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[0];
    dest[1] = src[2];
    dest[2] = src[1];
}
}   // namespace f4m_141afdbb0

// @f4 0x141afdbd0
namespace f4m_141afdbd0 {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And8To4And4To8_141afdbd0(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[0];
    dest[1] = src[2];
    dest[2] = src[1];
}
}   // namespace f4m_141afdbd0

// @f4 0x141afdc10
namespace f4m_141afdc10 {
void FUN_141afdc10(const float (&arLevelA)[8], float *apOutLevels)
{
    float center = arLevelA[2];
    float maxLevel = 1.0f;
    float scaled = center * 0.708f;
    float left = scaled + arLevelA[0];
    float right = scaled + arLevelA[1];

    if (left > maxLevel)
        left = maxLevel;
    if (right > maxLevel)
        right = maxLevel;

    apOutLevels[0] = left;
    apOutLevels[1] = right;
}
}   // namespace f4m_141afdc10
