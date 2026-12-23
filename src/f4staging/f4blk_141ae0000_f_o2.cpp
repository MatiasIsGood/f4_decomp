// src/f4staging/f4blk_141ae0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_24.h"
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141aef030
namespace f4m_141aef030 {
class BSGameSound;

void FUN_141aef030(BSGameSound*)
{
}
}   // namespace f4m_141aef030

// @f4 0x141aef0a0
namespace f4m_141aef0a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    char padc[0x1c];
    bool m28; // +0x28
    bool pad29[0x7];
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    uint8_t pad3c[0xc];
    uint32_t m48; // +0x48
    uint32_t m4c; // +0x4c
    int32_t m50; // +0x50
    uint8_t pad54[0x4];
    void* __restrict m58; // +0x58
    void* m60; // +0x60
    void* __restrict m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* __restrict m80; // +0x80
    void* __restrict m88; // +0x88
    void* m90; // +0x90
    __int64 m98; // +0x98
    int ma0; // +0xa0
    int32_t ma4; // +0xa4
    uint32_t ma8; // +0xa8
    uint32_t mac; // +0xac
    __int64 mb0; // +0xb0
    uint32_t mb8; // +0xb8
    uint32_t mbc; // +0xbc
    uint8_t mc0; // +0xc0
};

struct Object2
{
    int32_t m0; // +0x0
    uint32_t m4; // +0x4
    int m8; // +0x8
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern uint32_t DAT_142e09768[];
void FUN_141b10d00(void*, void*) throw();
void* FUN_141aef0a0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142e09768;
    (&apArg1->m8)[0] = 0x80000000;
    FUN_141b10d00(&apArg1->m28, apArg2);
    apArg1->m30 = DAT_145c08da0;
    (&apArg1->m34)[0] = DAT_145c08da4;
    (&apArg1->m38)[0] = DAT_145c08da8;
    (&apArg1->m48)[0] = (&apArg2->m0)[0];
    (&apArg1->m4c)[0] = (&apArg2->m4)[0];
    (&apArg1->m50)[0] = (&apArg2->m8)[0];
    (&apArg1->m58)[0] = 0;
    (&apArg1->m60)[0] = 0;
    apArg1->m68 = 0;
    (&apArg1->m70)[0] = 0;
    apArg1->m78 = 0;
    (&apArg1->m80)[0] = 0;
    (&apArg1->m88)[0] = 0;
    (&apArg1->m90)[0] = 0;
    (&apArg1->ma0)[0] = 0;
    (&apArg1->mb8)[0] = 0;
    (&apArg1->mc0)[0] = 0;
    (&apArg1->m98)[0] = 8u;
    (&apArg1->ma4)[0] = 0x3f800000;
    (&apArg1->ma8)[0] = 0x7f7fffff;
    (&apArg1->mac)[0] = 0x3f800000;
    (&apArg1->mb0)[0] = 0x3f800000;
    (&apArg1->mbc)[0] = 0x64800064u;
    return apArg1;
}
}   // namespace f4m_141aef0a0

// @f4 0x141aef240
namespace f4m_141aef240 {
// src: PC_PDB_2019 0x141aef240
class BSSoundMessage {
public:
    char pad00[0x28];
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

struct SoundMessageList {
    BSSoundMessage* pHead;
    BSSoundMessage* pTail;
    void AddHead(BSSoundMessage* m);
    void AddTail(BSSoundMessage* m);
};

class BSGameSound {
public:
    char pad[0x58];
    SoundMessageList QueuedMessages;
    void QueueMessage(BSSoundMessage* apMsgToQueue);
};

void BSGameSound::QueueMessage(BSSoundMessage* apMsgToQueue)
{
    unsigned int type = apMsgToQueue->uiMessage;
    if (type == 0x13 || type - 0x2a <= 1) {
        BSSoundMessage* p = QueuedMessages.pHead;
        int result;
        do {
            if (!p)
                break;
            result = 1;
            if (p->uiMessage == apMsgToQueue->uiMessage) {
                p->uiMessage = 0;
                result = 0;
            }
            p = p->pNext;
        } while (result == 1);
        QueuedMessages.AddHead(apMsgToQueue);
    } else {
        QueuedMessages.AddTail(apMsgToQueue);
    }
}
}   // namespace f4m_141aef240

// @f4 0x141aef2b0
namespace f4m_141aef2b0 {
class ReadyCheck141aef2b0 {
public:
    virtual void Slot00();
    virtual bool IsReady();
    virtual void Slot02();
    virtual void Slot03();
    virtual bool IsActive();
};

struct ReadyOwner141aef2b0 {
    char pad[0x78];
    ReadyCheck141aef2b0* check;
    char pad80[0x94 - 0x80];
    uint8_t flags;
};

// src: reasoned name (ready when the delegate is active and ready, else the owner's own flag)
bool FUN_141aef2b0(ReadyOwner141aef2b0* owner)
{
    bool result = (owner->flags & 1) != 0;
    if (owner->check) {
        result = owner->check->IsActive() && owner->check->IsReady();
    }
    return result;
}
}   // namespace f4m_141aef2b0

// @f4 0x141aef300
namespace f4m_141aef300 {
class StateProvider141aef300
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool IsReady();
    virtual void Slot3();
    virtual bool IsEnabled();
};

struct StateOwner141aef300 {
    char header[0x78];
    StateProvider141aef300* provider;
    char pad80[0x14];
    uint32_t flags;
};

// src: reasoned name (asks the provider when present, otherwise reads flag bit 2)
bool FUN_141aef300(StateOwner141aef300* owner)
{
    bool result = (owner->flags >> 2) & 1;
    if (owner->provider)
        result = owner->provider->IsEnabled() && owner->provider->IsReady();
    return result;
}
}   // namespace f4m_141aef300

// @f4 0x141aef350
namespace f4m_141aef350 {
struct SoundDescriptor;

struct PlaybackRange
{
    uint32_t start;
    uint32_t end;

    uint64_t Pack() const
    {
        return (static_cast<uint64_t>(end) << 32) | start;
    }

    void Unpack(uint64_t range)
    {
        start = static_cast<uint32_t>(range);
        end = static_cast<uint32_t>(range >> 32);
    }
};

struct BSGameSound
{
    void* dispatch;
    uint8_t descriptorState[0x40];
    PlaybackRange playbackRange;
    uint32_t playbackRate;
    uint8_t bufferState[0x1c];
    uint64_t position;
    uint64_t velocity;
    uint64_t orientation;
    uint8_t spatialState[0x10];
    volatile uint32_t flags;
    uint32_t mode;
    uint32_t output;
    uint32_t priority;
    uint8_t routingState[0xc];
    uint16_t volume;
    uint16_t attenuation;
    uint16_t balance;
    uint16_t channelCount;
    uint8_t category;
    uint8_t channel;

    SoundDescriptor* Descriptor()
    {
        return reinterpret_cast<SoundDescriptor*>(descriptorState);
    }

    void FUN_141aef350(BSGameSound& source);
};

void FUN_1402cedc0(SoundDescriptor* source, SoundDescriptor* destination);

void BSGameSound::FUN_141aef350(BSGameSound& source)
{
    mode = source.mode;
    output = source.output;
    playbackRate = source.playbackRate;
    playbackRange.Unpack(source.playbackRange.Pack());

    const bool preserveSpatialMode = static_cast<uint8_t>(flags >> 6) & 1;
    uint32_t playbackFlags = source.flags & 0xc;
    flags = playbackFlags;
    if (preserveSpatialMode)
        playbackFlags |= 0x40;
    else
        playbackFlags &= ~0x40u;
    flags = playbackFlags;

    volume = source.volume;
    attenuation = source.attenuation;
    balance = source.balance;
    priority = source.priority;
    category = source.category;
    channel = source.channel;
    position = source.position;
    velocity = source.velocity;
    orientation = source.orientation;
    FUN_1402cedc0(source.Descriptor(), Descriptor());
}
}   // namespace f4m_141aef350

// @f4 0x141aef440
namespace f4m_141aef440 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
};


void FUN_141aef440(Object* apArg1)
{
    apArg1->vf18();
}
}   // namespace f4m_141aef440

// @f4 0x141aef450
namespace f4m_141aef450 {
class DispatchInterface141aef450_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_141aef450(uint64_t arg1, uint64_t arg2)
{
    if (static_cast<uint8_t>(arg2) != 0) {
        const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x98);
        if ((static_cast<uint8_t>((value1 >> 7)) & 1) == 0) {
            return;
        }
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        reinterpret_cast<DispatchInterface141aef450_1e*>(arg1)->Invoke();
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x98) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x98) | 0x80000);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x98);
    if ((static_cast<uint8_t>((value2 >> 7)) & 1) == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface141aef450_1e*>(arg1)->Invoke();
    return;
}
}   // namespace f4m_141aef450

// @f4 0x141aef480
namespace f4m_141aef480 {
class DispatchInterface141aef480_50 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141aef480_3e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_141aef480(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) != 0)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x98) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x98) & 0xfff7ffffu);
    }
    const uint32_t value231 = *reinterpret_cast<const uint32_t*>(arg1 + 0x98);
    if (!((static_cast<uint8_t>((value231 >> 9)) & 1) == 0)) {
        if (static_cast<uint8_t>(arg2) == 0) {
            const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
            if (value501 == 0) {
                const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1);
                reinterpret_cast<DispatchInterface141aef480_50*>(arg1)->Invoke();
            } else {
                const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value501);
                const uint64_t callResult621 = reinterpret_cast<DispatchInterface141aef480_3e*>(value501)->Invoke();
                if (!(static_cast<uint8_t>(callResult621) != 0)) {
                    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1);
                    reinterpret_cast<DispatchInterface141aef480_50*>(arg1)->Invoke();
                }
            }
        } else {
            if (!((static_cast<uint8_t>((value231 >> 0x13)) & 1) != 0)) {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
                if (value501 == 0) {
                    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1);
                    reinterpret_cast<DispatchInterface141aef480_50*>(arg1)->Invoke();
                } else {
                    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value501);
                    const uint64_t callResult621 = reinterpret_cast<DispatchInterface141aef480_3e*>(value501)->Invoke();
                    if (!(static_cast<uint8_t>(callResult621) != 0)) {
                        const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1);
                        reinterpret_cast<DispatchInterface141aef480_50*>(arg1)->Invoke();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_141aef480

// @f4 0x141aef4f0
namespace f4m_141aef4f0 {
class Sound_141aef4f0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    char unk08[0x90];
    unsigned int flags;  // 98
};

// src: reasoned; clears flag 0x2000 and calls vtable slot 20. Name unknown.
void FUN_141aef4f0(Sound_141aef4f0* sound)
{
    sound->flags &= ~0x2000u;
    sound->Slot20();
}
}   // namespace f4m_141aef4f0

// @f4 0x141aef510
namespace f4m_141aef510 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
};


void FUN_141aef510(Object* apArg1)
{
    apArg1->vf21();
}
}   // namespace f4m_141aef510

// @f4 0x141aef520
namespace f4m_141aef520 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
};


void FUN_141aef520(Object* apArg1)
{
    apArg1->vf22();
}
}   // namespace f4m_141aef520

// @f4 0x141aef570
namespace f4m_141aef570 {
extern float DAT_142c48d68;

struct ValueSource_141aef570
{
    virtual void unk00();
    virtual float unk08();
};

struct Controller_141aef570
{
    virtual void unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual void unk18();
    virtual bool unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual ValueSource_141aef570* unk48();
};

struct State_141aef570
{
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
    virtual void unka0(bool flag);

    uint8_t unk08Bytes[0x70];             
    Controller_141aef570* controller;     
    uint8_t unk80Bytes[0x14];             
    uint32_t flagsA;                      
    uint32_t flagsB;                      
    uint8_t unk9cBytes[0xc];              
    float limit;                          
};

bool FUN_141aef570(State_141aef570* state)
{
    if ((uint8_t)(state->flagsB >> 15) & 1)
    {
        state->unk70();
        state->flagsB &= 0xffff7fff;
    }

    float value = DAT_142c48d68;
    if (state->controller && state->controller->unk20())
        value = state->controller->unk48()->unk08();

    bool alt = (state->flagsA & 1) != 0;
    if (state->controller)
        alt = state->controller->unk20() && state->controller->unk08();
    if (alt)
        goto altBlock;

    alt = ((uint8_t)(state->flagsA >> 2) & 1) != 0;
    if (state->controller)
        alt = state->controller->unk20() && state->controller->unk10();
    if (alt)
        goto altBlock;

normalBlock:
    {
        if (((uint8_t)(state->flagsB >> 13) & 1) &&
            !((uint8_t)(state->flagsB >> 9) & 1) &&
            value > state->limit)
        {
            state->flagsB &= ~(1u << 13);
            state->unk90();
        }
        return true;
    }

altBlock:
    {
        uint32_t flagsA = state->flagsA;
        if ((uint8_t)(flagsA >> 4) & 1)
            goto normalBlock;
        uint32_t flagsB = state->flagsB;
        if (!((uint8_t)(flagsB >> 7) & 1))
            goto normalBlock;
        if (!((flagsA & (1u << 11)) || (flagsA & (1u << 13)) || (flagsA & (1u << 12))))
            goto normalBlock;
        if ((uint8_t)(flagsA >> 12) & 1)
            goto normalBlock;
        if (value >= state->limit)
            goto normalBlock;
        state->flagsB = flagsB & ~(1u << 13);
        state->unka0(true);
        state->flagsB |= (1u << 13);
        return true;
    }
}
}   // namespace f4m_141aef570

// @f4 0x141aef6f0
namespace f4m_141aef6f0 {
// src: reasoned; three floats copied as one value
struct Point_141aef6f0 {
    float x;
    float y;
    float z;
};

class Sound_141aef6f0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    char unk08[0x34];
    Point_141aef6f0 position;  // 3c
};

// src: reasoned; stores the position and calls vtable slot 27 to apply it. Name unknown.
void FUN_141aef6f0(Sound_141aef6f0* sound, const Point_141aef6f0* position)
{
    sound->position = *position;
    sound->Slot27();
}
}   // namespace f4m_141aef6f0

// @f4 0x141aef720
namespace f4m_141aef720 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
};


void FUN_141aef720(Object* apArg1)
{
    apArg1->vf28();
}
}   // namespace f4m_141aef720

// @f4 0x141aef730
namespace f4m_141aef730 {
struct Result
{
    virtual void unknown000();
    virtual float unknown008();
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual bool unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual Result* unknown048();
};

struct Object
{
    uint8_t unknown000[0x78];
    Handler* unknown078;
};

extern float DAT_142c48d68;

float FUN_141aef730(Object* object)
{
    if (object->unknown078 != NULL && object->unknown078->unknown020())
        return object->unknown078->unknown048()->unknown008();
    return DAT_142c48d68;
}
}   // namespace f4m_141aef730

// @f4 0x141aef780
namespace f4m_141aef780 {
// src: PC_PDB_2019 0x141aef780

namespace BSRandom {
float Float(float fMin, float fMax);
}

class BSGameSound
{
public:
    void CalcInitialFrequency();

private:
    char m_pad0[172];
    float fInitialFrequencyMult;
    float fCurrentFreqModifier;
    unsigned short usStaticAttenuation;
    unsigned short usSystemAttenuation;
    unsigned short usDistanceAttenuation;
    unsigned short usFaderAttenuation;
    unsigned char ucFreqBase;
    unsigned char ucFreqVariance;
    unsigned char ucPriority;
    unsigned char ucMaxDistCoeff;
    unsigned char ucReverbIndex;
    char m_pad1[7];
};

// Randomize the playback frequency by a small percentage around the base value.
void BSGameSound::CalcInitialFrequency()
{
    float fBase = ucFreqBase * 0.01f;
    float fVariance = ucFreqVariance * 0.01f;

    if (fVariance > 0.0f)
        fBase += BSRandom::Float(0.0f, fVariance * 2.0f) - fVariance;
    fInitialFrequencyMult = fBase;
}
}   // namespace f4m_141aef780

// @f4 0x141aef820
namespace f4m_141aef820 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual bool Check() = 0;  // vtable +0x8
};

// An object with an optional part at +0x70.  src: reasoned name
struct Owner {
    char unknown000[0x70];
    Part* part;

    bool FUN_141aef820() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_141aef820() const
{
    return part && part->Check();
}
}   // namespace f4m_141aef820

// @f4 0x141aef850
namespace f4m_141aef850 {
class BSIAudioEffectChain;
class BSAudioDataSrcBase;
class BSISoundCategory;
class BSSoundMessage;

namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
}

class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();                                 // 0x00
    virtual bool DoGetUsesHRTF() const = 0;                         // 0x08
    virtual bool DoGetHasSpeakerBias() const = 0;                   // 0x10
    virtual void unresolved_vfunc_03() const = 0;                   // 0x18
    virtual bool DoGetAttenuatesWithDistance() const = 0;           // 0x20
    virtual void unresolved_vfunc_05() const = 0;                   // 0x28
    virtual void unresolved_vfunc_06() const = 0;                   // 0x30
    virtual bool DoGetAudibility(float afDistance) const = 0;       // 0x38
    virtual void unresolved_vfunc_08() const = 0;                   // 0x40
    virtual void unresolved_vfunc_09() const = 0;                   // 0x48
    virtual float DoGetReverbSendLevel() const = 0;                 // 0x50
    virtual void unresolved_vfunc_11() const = 0;                   // 0x58
    virtual void unresolved_vfunc_12() const = 0;                   // 0x60
    virtual const BSIAudioEffectChain* DoGetEffectChain() const = 0;// 0x68
};

class BSGameSound
{
public:
    virtual void OutputModelChangedImpl() = 0;                      // 0x00
    virtual ~BSGameSound();                                         // 0x08
    virtual void unresolved_vfunc_02() = 0;                         // 0x10
    virtual void unresolved_vfunc_03() = 0;                         // 0x18
    virtual void unresolved_vfunc_04() = 0;                         // 0x20
    virtual void unresolved_vfunc_05() = 0;                         // 0x28
    virtual bool StartAsyncOpen() = 0;                              // 0x30
    virtual void unresolved_vfunc_07() = 0;                         // 0x38
    virtual void unresolved_vfunc_08() = 0;                         // 0x40
    virtual bool HandleExternalOpen() = 0;                          // 0x48
    virtual bool Prepare() = 0;                                     // 0x50
    virtual void Copy(BSGameSound* apTarget, bool abForClone);      // 0x58
    virtual void UpdateEmitterPosition() = 0;                       // 0x60
    virtual bool Update();                                          // 0x68
    virtual void UpdateFrequency() = 0;                             // 0x70
    virtual void unresolved_vfunc_15() = 0;                         // 0x78
    virtual void unresolved_vfunc_16() = 0;                         // 0x80
    virtual void SeekForClone(const BSGameSound& arOther) = 0;      // 0x88
    virtual void PlayImpl() = 0;                                    // 0x90
    virtual void unresolved_vfunc_19() = 0;                         // 0x98
    virtual void StopImpl(bool abFade) = 0;                         // 0xa0
    virtual void StartSyncedPlaybackImpl(BSGameSound& arOther) = 0; // 0xa8
    virtual void unresolved_vfunc_22() = 0;                         // 0xb0
    virtual void unresolved_vfunc_23() = 0;                         // 0xb8
    virtual void RecalcAttenuationCurveImpl() = 0;                  // 0xc0
    virtual void DoApplyEffectChain() = 0;                          // 0xc8
    virtual void DoApplyReverbIndex() = 0;                          // 0xd0
    virtual void SetEmitterPositionImpl(const NiPoint3& arPos) = 0; // 0xd8

    enum SoundTypeFlag
    {
        kTypeFlag_3D = 1u << 0,
        kTypeFlag_2D = 1u << 1,
        kTypeFlag_2DRadius = 1u << 2,
        kTypeFlag_SpatialMask = kTypeFlag_3D | kTypeFlag_2D | kTypeFlag_2DRadius
    };

    enum StateBit
    {
        kStateBit_HasPosition = 5
    };

    BSTSmallArrayHeapAllocator<24> MonitorsAAlloc;      // 0x08
    BSTArrayBase MonitorsABase;                         // 0x28
    uint32_t uiMonitorsATailPad;                        // 0x2c (BSTSmallArray<...,3> 8-byte alignment tail)
    NiPoint3 vBeamEnd;                                  // 0x30
    NiPoint3 BackupPosition;                            // 0x3c
    BSResource::ID File;                                // 0x48
    BSSimpleList<BSSoundMessage*> QueuedMessages;       // 0x58
    BSAudioDataSrcBase* spSource;                       // 0x68
    const BSISoundCategory* pCategory;                  // 0x70
    const BSISoundOutputModel* pOutputModel;            // 0x78
    const BSIAudioEffectChain* pEffectChain;            // 0x80
    uint64_t uiLastPositionSetTime;                     // 0x88
    uint32_t uiSoundID;                                 // 0x90
    uint32_t uiSoundTypeFlags;                          // 0x94
    uint32_t uiStateFlags;                              // 0x98
    uint32_t uiSourceID;                                // 0x9c
    uint32_t uiAlternateID;                             // 0xa0
    float fCurrentVolume;                               // 0xa4
    float fDistanceToListener;                          // 0xa8
    float fInitialFrequencyMult;                        // 0xac
    float fCurrentFreqModifier;                         // 0xb0
    uint16_t usStaticAttenuation;                       // 0xb4
    uint16_t usSystemAttenuation;                       // 0xb6
    uint16_t usDistanceAttenuation;                     // 0xb8
    uint16_t usFaderAttenuation;                        // 0xba
    uint8_t ucFreqBase;                                 // 0xbc
    uint8_t ucFreqVariance;                             // 0xbd
    uint8_t ucPriority;                                 // 0xbe
    uint8_t ucMaxDistCoeff;                             // 0xbf
    uint8_t ucReverbIndex;                              // 0xc0

    void SetOutputModel(BSISoundOutputModel const* apNewModel);

    bool Is3DSound() const
    {
        bool bResult = (uiSoundTypeFlags & kTypeFlag_3D) != 0;
        if (pOutputModel)
            bResult = pOutputModel->DoGetAttenuatesWithDistance() && pOutputModel->DoGetUsesHRTF();
        return bResult;
    }

    bool Is2DRadiusSound() const
    {
        bool bResult = ((uiSoundTypeFlags >> 2) & 1) != 0;
        if (pOutputModel)
            bResult = pOutputModel->DoGetAttenuatesWithDistance() && pOutputModel->DoGetHasSpeakerBias();
        return bResult;
    }

    bool HasStateFlag(uint32_t uiBit) const
    {
        return ((uiStateFlags >> uiBit) & 1) != 0;
    }
};

static_assert(sizeof(BSGameSound) == 200, "BSGameSound size");
static_assert(offsetof(BSGameSound, vBeamEnd) == 48, "vBeamEnd");
static_assert(offsetof(BSGameSound, BackupPosition) == 60, "BackupPosition");
static_assert(offsetof(BSGameSound, File) == 72, "File");
static_assert(offsetof(BSGameSound, QueuedMessages) == 88, "QueuedMessages");
static_assert(offsetof(BSGameSound, pOutputModel) == 120, "pOutputModel");
static_assert(offsetof(BSGameSound, pEffectChain) == 128, "pEffectChain");
static_assert(offsetof(BSGameSound, uiSoundTypeFlags) == 148, "uiSoundTypeFlags");
static_assert(offsetof(BSGameSound, uiStateFlags) == 152, "uiStateFlags");

// src: PC_PDB_2019 0x141aef850
void BSGameSound::SetOutputModel(BSISoundOutputModel const* apNewModel)
{
    pOutputModel = apNewModel;
    if (apNewModel)
    {
        if (apNewModel->DoGetAttenuatesWithDistance())
            RecalcAttenuationCurveImpl();

        uiSoundTypeFlags &= ~kTypeFlag_SpatialMask;

        // Q14: two-branch read of bit 0 (CSE'd with Is3DSound's bit 0 load) reserves the
        // first caller home slot [rsp+8] so rbx is saved at [rsp+0x10]/[rsp+0x38].
        const bool bBit0 = (uiSoundTypeFlags & kTypeFlag_3D) != 0;
        uint32_t ui3DFlag = kTypeFlag_3D;
        if (bBit0)
            ui3DFlag = kTypeFlag_3D;
        if (!bBit0)
            ui3DFlag = kTypeFlag_3D;

        uint32_t uiNewTypeFlags;
        if (Is3DSound())
            uiNewTypeFlags = ui3DFlag;
        else
            uiNewTypeFlags = (Is2DRadiusSound() ? kTypeFlag_2DRadius : 0u) | kTypeFlag_2D;
        uiSoundTypeFlags |= uiNewTypeFlags;

        const BSIAudioEffectChain* pChain = apNewModel->DoGetEffectChain();
        if (pEffectChain != pChain)
        {
            pEffectChain = pChain;
            DoApplyEffectChain();
        }
    }

    OutputModelChangedImpl();

    if (apNewModel && apNewModel->DoGetAttenuatesWithDistance() && HasStateFlag(kStateBit_HasPosition))
        SetEmitterPositionImpl(BackupPosition);
}
}   // namespace f4m_141aef850

// @f4 0x141aef980
namespace f4m_141aef980 {
extern float DAT_142c48d68;
extern float DAT_142c89518;

namespace BSAudioUtil {
    short AmplitudeToMillibels(float amplitude);
}

class SoundCurve_141aef980 {
public:
    virtual void v0();
    virtual float GetMax();                 // 0x08
    virtual void v2();
    virtual float Evaluate(float distance); // 0x18
};

class BSISoundOutputModel {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool HasAttenuation() const;    // 0x20
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual SoundCurve_141aef980* GetCurve() const; // 0x48
};

class BSGameSound {
public:
    unsigned short Calc2DAttenuation() const;

    virtual ~BSGameSound();
    char pad08[0x70];
    const BSISoundOutputModel* pOutputModel;    // 0x78
    char pad80[0x28];
    float fDistanceToListener;                  // 0xa8
};

// src: PC_PDB_2019 0x141aef980
unsigned short BSGameSound::Calc2DAttenuation() const
{
    float maxDistance = DAT_142c48d68;
    float volume = DAT_142c89518;
    if (pOutputModel && pOutputModel->HasAttenuation())
        maxDistance = pOutputModel->GetCurve()->GetMax();
    if (maxDistance > fDistanceToListener && pOutputModel && pOutputModel->HasAttenuation())
        volume = pOutputModel->GetCurve()->Evaluate(fDistanceToListener);
    return -BSAudioUtil::AmplitudeToMillibels(volume);
}
}   // namespace f4m_141aef980

// @f4 0x141aefa70
namespace f4m_141aefa70 {
// src: PC_PDB_2019 0x141aefa70
// FindFirstGreaterThanSorted<unsigned int,ArrayQuickSortFunctor<unsigned int>,BSTArrayHeapAllocator,unsigned int>
// (BSAudio/BSGameSound.cpp)

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(Allocator::data)[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& arLeft, const T& arRight) const { return arLeft > arRight; }
};

template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterThanSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor)
{
    if (arArray.size != 0) {
        unsigned int uiLow = 0;
        unsigned int uiHigh = arArray.size - 1;
        while (uiLow != uiHigh) {
            unsigned int uiMid = uiLow + ((uiHigh - uiLow) >> 1);
            if (arFunctor(arValue, arArray[uiMid]) || !arFunctor(arArray[uiMid], arValue)) {
                uiLow = uiMid + 1;
            } else {
                if (uiMid <= uiLow)
                    break;
                uiHigh = uiMid - 1;
            }
        }
        if (!arFunctor(arValue, arArray[uiLow]) && arFunctor(arArray[uiLow], arValue))
            return uiLow;
        if (uiLow == arArray.size - 1)
            return 0xFFFFFFFF;
        return uiLow + 1;
    }
    return 0xFFFFFFFF;
}

template unsigned int FindFirstGreaterThanSorted<unsigned int, ArrayQuickSortFunctor<unsigned int>, BSTArrayHeapAllocator, unsigned int>(const BSTArray<unsigned int, BSTArrayHeapAllocator>&, const unsigned int&, const ArrayQuickSortFunctor<unsigned int>&);
}   // namespace f4m_141aefa70

// @f4 0x141aefb10
namespace f4m_141aefb10 {
// src: reasoned name unknown; kept as the placeholder.
// Binary search in a sorted key array: the index of the first key greater than *key, or -1 when there is none.

struct SortedKeys141aefb10
{
    uint32_t* keys;
    void* unk08;
    uint32_t count;

    static int Compare(const uint32_t& a, const uint32_t& b)
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }

    int32_t FUN_141aefb10(const uint32_t* key) const;
};

int32_t SortedKeys141aefb10::FUN_141aefb10(const uint32_t* key) const
{
    if (count != 0)
    {
        uint32_t lo = 0;
        uint32_t hi = count - 1;
        while (lo != hi)
        {
            uint32_t mid = lo + (hi - lo) / 2;
            if (Compare(*key, keys[mid]) < 0)
            {
                if (mid <= lo)
                    break;
                hi = mid - 1;
            }
            else
            {
                lo = mid + 1;
            }
        }
        if (Compare(*key, keys[lo]) < 0)
            return lo;
        if (lo == count - 1)
            return -1;
        return lo + 1;
    }
    return -1;
}
}   // namespace f4m_141aefb10

// @f4 0x141aefc20
namespace f4m_141aefc20 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_141aefc20(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_141aefc20(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_141aefc20

// @f4 0x141aefc60
namespace f4m_141aefc60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141aef1a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141aefc60(void* apArg1, int apArg2)
{
    FUN_141aef1a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141aefc60

// @f4 0x141aefcd0
namespace f4m_141aefcd0 {
class BSGameSound;

void FUN_141aefcd0(BSGameSound*)
{
}
}   // namespace f4m_141aefcd0

// @f4 0x141aefce0
namespace f4m_141aefce0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void FUN_141aefce0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_141aefce0

// @f4 0x141aefcf0
namespace f4m_141aefcf0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};


void FUN_141aefcf0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s13();
    return;
}
}   // namespace f4m_141aefcf0

// @f4 0x141aefd00
namespace f4m_141aefd00 {
// src: PC_PDB_2019 0x141aefd00
class BSISoundOutputModel
{
public:
    unsigned short GetStaticAttenuation() const;

private:
    // src: reasoned from the virtual dispatch in GetStaticAttenuation
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual unsigned short DoGetStaticAttenuation() const = 0;
};

// src: PC_PDB_2019 0x141aefd00
unsigned short BSISoundOutputModel::GetStaticAttenuation() const
{
    return DoGetStaticAttenuation();
}
}   // namespace f4m_141aefd00

// @f4 0x141aefd10
namespace f4m_141aefd10 {
// Reasoned: a BSTArray of 32-bit values; its last entry.
struct FUN_141aefd10_Array
{
    uint32_t* FUN_141aefd10();

    uint32_t* data;     // 0x00
    uint64_t  capacity; // 0x08
    uint32_t  size;     // 0x10
};

uint32_t* FUN_141aefd10_Array::FUN_141aefd10()
{
    return &data[size - 1];
}
}   // namespace f4m_141aefd10

// @f4 0x141aefd20
namespace f4m_141aefd20 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void FUN_141aefd20(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s12();
    return;
}
}   // namespace f4m_141aefd20

// @f4 0x141aefd30
namespace f4m_141aefd30 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void FUN_141aefd30(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_141aefd30

// @f4 0x141aefd40
namespace f4m_141aefd40 {
struct Obj {
    char m_pad_0x0[0x94];
    unsigned m_value;
};

unsigned FUN_141aefd40(Obj* self) { return (self->m_value >> 12) & 1; }
}   // namespace f4m_141aefd40

// @f4 0x141aefd50
namespace f4m_141aefd50 {
// Reasoned: whether any of flags 11, 13 or 12 (0x94) is set.
struct FUN_141aefd50_Object
{
    bool FUN_141aefd50() const;

    uint8_t  unk00[0x94];
    uint32_t flags; // 0x94
};

bool FUN_141aefd50_Object::FUN_141aefd50() const
{
    return (flags & 0x800) || (flags & 0x2000) || (flags & 0x1000);
}
}   // namespace f4m_141aefd50

// @f4 0x141aefd70
namespace f4m_141aefd70 {
// Reasoned: orders two objects by the priority byte at 0xbe.
struct FUN_141aefd70_Object
{
    bool FUN_141aefd70(const FUN_141aefd70_Object* other) const;

    uint8_t unk00[0xbe];
    uint8_t priority; // 0xbe
};

bool FUN_141aefd70_Object::FUN_141aefd70(const FUN_141aefd70_Object* other) const
{
    return priority < other->priority;
}
}   // namespace f4m_141aefd70

// @f4 0x141aefd90
namespace f4m_141aefd90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3C;
};

void* FUN_141aefd90(UnkObject* self) {
    return &self->unk3C;
}
}   // namespace f4m_141aefd90

// @f4 0x141aefda0
namespace f4m_141aefda0 {
struct Obj {
    char m_pad_0x0[0x98];
    unsigned m_value;
};

unsigned FUN_141aefda0(Obj* self) { return (self->m_value >> 15) & 1; }
}   // namespace f4m_141aefda0

// @f4 0x141aefdb0
namespace f4m_141aefdb0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
};


void FUN_141aefdb0(Object* apArg1)
{
    apArg1->vf24();
}
}   // namespace f4m_141aefdb0

// @f4 0x141aefdc0
namespace f4m_141aefdc0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141aefdc0(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_141aefdc0

// @f4 0x141aefde0
namespace f4m_141aefde0 {
// src: REASONED copies the observed fields in order.
void CopyDword0To3CAnd4To40And8To44_141aefde0(uint32_t* dest, const uint32_t* src) {
    dest[15] = src[0];
    dest[16] = src[1];
    dest[17] = src[2];
}
}   // namespace f4m_141aefde0

// @f4 0x141aefe00
namespace f4m_141aefe00 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt98Mask2000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[38] |= 0x2000;
    } else {
        fields[38] &= ~0x2000;
    }
}
}   // namespace f4m_141aefe00

// @f4 0x141aefe20
namespace f4m_141aefe20 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt98Mask4(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[38] |= 0x4;
    } else {
        fields[38] &= ~0x4;
    }
}
}   // namespace f4m_141aefe20

// @f4 0x141aefe40
namespace f4m_141aefe40 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt98Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[38] |= 0x8;
    } else {
        fields[38] &= ~0x8;
    }
}
}   // namespace f4m_141aefe40
