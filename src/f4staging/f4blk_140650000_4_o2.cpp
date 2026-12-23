// src/f4staging/f4blk_140650000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140654160
namespace f4m_140654160 {
uint64_t FUN_1403b5240(uint64_t);

extern uint64_t DAT_145aa4288;
extern uint64_t DAT_1458d3300;

uint64_t FUN_140654160()
{
    const uint64_t value1 = DAT_145aa4288;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x58);
    if (value2 == 0) {
        const uint64_t value3 = DAT_1458d3300;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x48);
        return value4;
    }
    const uint64_t callResult1 = FUN_1403b5240(value2);
    if (callResult1 != 0) {
        return callResult1;
    }
    const uint64_t value4 = DAT_1458d3300;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x48);
    return value5;
}
}   // namespace f4m_140654160

// @f4 0x1406541a0
namespace f4m_1406541a0 {
struct Controller;
struct Channel;
struct Mixer;
struct Output;

// Object owning a set of sub-systems that are each shut down when present.
struct SubsystemOwner
{
    uint8_t header[0x78];
    Output* output;      // 0x78
    Mixer* mixer;        // 0x80
    Controller* controller;  // 0x88
    Channel* primary;    // 0x90
    Channel* secondary;  // 0x98

    void FUN_1406541a0();
};

void FUN_140646520(Controller* controller);
void FUN_140646600(Controller* controller);
void FUN_1406483a0(Channel* channel);
void FUN_14065b9d0(Mixer* mixer);
void FUN_140659480(Output* output);

// Shuts down each present sub-system in turn.
void SubsystemOwner::FUN_1406541a0()
{
    if (controller)
    {
        FUN_140646520(controller);
        FUN_140646600(controller);
    }
    if (primary)
        FUN_1406483a0(primary);
    if (secondary)
        FUN_1406483a0(secondary);
    if (mixer)
        FUN_14065b9d0(mixer);
    if (output)
        FUN_140659480(output);
}
}   // namespace f4m_1406541a0

// @f4 0x140654800
namespace f4m_140654800 {
extern unsigned char DAT_143718ee8[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_1459db988[];
__int64 FUN_141ac9a70();
void FUN_141aca5d0(__int64, __int64, __int64, float, int, __int64);
__int64 FUN_141b0efd0(__int64, int, int, int);
void FUN_141b0f450(__int64, __int64);

void FUN_140654800(__int64 a0, __int64 a1)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    unsigned int v1015;
    unsigned int v1016;
    unsigned char v1004; __int64 v1004s;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    struct S_v_lh1 { int f0; unsigned short f4; } v_lh1;

    __int64 v1025;
    float v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1051;
    __int64 v1052;
    unsigned int v1066;
    __int64 v1067;
    unsigned int v1068;
    unsigned int v1069;
    __int64 v1082;
    __int64 v1083;
    unsigned int v1084;
    __int64 v1085;
    __int64 v1086;
    __int64 v1087;
    __int64 v1088;
    unsigned int v1102;
    __int64 v1103;
    unsigned int v1104;
    unsigned int v1105;
    __int64 v1110;
    __int64 v1119;
    __int64 v1120;
    if ((__int64)(a1) != (__int64)0) {
        v1009 = (__int64)((__int64)(a1) + (__int64)3528);
        v1010 = (__int64)((__int64)(a1));
        v1011 = (__int64)((__int64)(a0));
        if (v1009 != (__int64)0) {
            v1012 = (unsigned int)((unsigned int)0);
            L140654842:;
            v1013 = (__int64)(*(__int64*)((char*)(v1009)));
            if (v1013 != (__int64)0) {
                v1014 = (__int64)(*(__int64*)((char*)(v1013)));
                if (v1014 != (__int64)0) {
                    v1015 = (unsigned int)(*(int*)((char*)(v1013) + 8));
                    v1016 = (unsigned int)(*(int*)((char*)(v1014) + 20));
                    if (v1015 == (unsigned int)1) {
                        if ((unsigned char)(*(unsigned char*)DAT_143718ee8) == (unsigned char)(v1012)) {
                            std::atomic_signal_fence(std::memory_order_seq_cst); v1004 = (unsigned char)((unsigned char)0);
                            goto L140654877;
                        }
                    }
                    v1004 = (unsigned char)((unsigned char)1);
                    L140654877:;
                    if ((__int64)(v1004) & 1) { v1017 = (__int64)(*(__int64*)((char*)(v1011) + 880)); } else { v1017 = (__int64)(*(__int64*)((char*)(v1011) + 880)); }
                    if ((unsigned char)(v1004) != (unsigned char)0) {
                        L140654886:;
                        if (v1017 != (__int64)0) {
                            v1018 = (__int64)(*(__int64*)((char*)(v1017)));
                            if (v1018 != (__int64)0) {
                                v1019 = (__int64)(*(__int64*)((char*)(v1018) + 16));
                                if (v1019 != (__int64)0) {
                                    v1020 = (unsigned int)(*(int*)((char*)(v1019) + 20));
                                } else {
                                    v1020 = (unsigned int)((unsigned int)(v1012));
                                }
                                if (v1020 == v1016) {
                                    if ((__int64)*(__int64*)((char*)(v1018) + 8) == v1010) {
                                        if ((int)*(int*)((char*)(v1018) + 24) == (int)(v1015)) {
                                            std::atomic_signal_fence(std::memory_order_seq_cst); v1004 = (unsigned char)((unsigned char)0);
                                            goto L1406548bb;
                                        }
                                    }
                                }
                                v1004 = (unsigned char)((unsigned char)1);
                                L1406548bb:;
                                v1017 = (__int64)(*(__int64*)((char*)(v1017) + 8));
                                if ((unsigned char)(v1004) != (unsigned char)0) goto L140654886;
                                goto L1406549d2;
                            }
                        }
                        if ((unsigned char)(v1004) != (unsigned char)0) {
                            v_lh1.f0 = (int)((int)(-1));
                            v_lh1.f4 = (unsigned short)((unsigned short)(v1012));
                            v1025 = (__int64)FUN_141ac9a70();
                            v1034 = (float)((float)0);
                            v1035 = (__int64)(v1014 + (__int64)32);
                            v1036 = (__int64)((__int64)&v_lh1);
                            v1037 = (__int64)(v1025);
                            FUN_141aca5d0((__int64)(v1037), (__int64)(v1036), (__int64)(v1035), (float)(v1034), (int)((int)(v1012)), (__int64)(v1012));
                            if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                                v1051 = (__int64)((__int64)DAT_1438cce00);
                                v1052 = (__int64)((__int64)DAT_1438cc980);
                                FUN_141b0f450((__int64)(v1052), (__int64)(v1051));
                            }
                            v1066 = (unsigned int)((unsigned int)0);
                            v1067 = (__int64)((__int64)DAT_1438cc980);
                            v1068 = (unsigned int)((unsigned int)0);
                            v1069 = (unsigned int)(v1066 + (unsigned int)32);
                            v1004s = (__int64)FUN_141b0efd0((__int64)(v1067), (int)((int)(v1069)), (int)((int)(v1068)), (int)((int)(v1066)));
                            v1082 = (__int64)(v1004s);
                            if (v1004s != (__int64)0) {
                                v1083 = (__int64)(*(__int64*)((char*)(v1013)));
                                std::atomic_signal_fence(std::memory_order_seq_cst); v1084 = (unsigned int)(*(int*)((char*)(v1013) + 8));
                                v1085 = (__int64)((*(__int64*)&v_lh1));
                                std::atomic_signal_fence(std::memory_order_seq_cst); *(__int64*)((char*)(v1004s)) = (__int64)(v1085);
                                *(__int64*)((char*)(v1004s) + 16) = (__int64)(v1083);
                                *(int*)((char*)(v1004s) + 24) = (int)(v1084);
                                *(__int64*)((char*)(v1004s) + 8) = (__int64)(v1010);
                                *(int*)((char*)(v1004s) + 28) = (int)((unsigned int)(v1012));
                            } else {
                                v1082 = (__int64)(v1012);
                            }
                            v1086 = (__int64)(*(__int64*)((char*)(v1011) + 880));
                            if (v1082 != (__int64)0) {
                                if ((__int64)*(__int64*)((char*)(v1086)) != v1012) {
                                    if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                                        v1087 = (__int64)((__int64)DAT_1438cce00);
                                        v1088 = (__int64)((__int64)DAT_1438cc980);
                                        FUN_141b0f450((__int64)(v1088), (__int64)(v1087));
                                    }
                                    v1102 = (unsigned int)((unsigned int)0);
                                    v1103 = (__int64)((__int64)DAT_1438cc980);
                                    v1104 = (unsigned int)((unsigned int)0);
                                    v1105 = (unsigned int)(v1102 + (unsigned int)16);
                                    v1110 = (__int64)FUN_141b0efd0((__int64)(v1103), (int)((int)(v1105)), (int)((int)(v1104)), (int)((int)(v1102)));
                                    v1119 = (__int64)(v1110);
                                    if (v1110 != (__int64)0) {
                                        v1120 = (__int64)(*(__int64*)((char*)(v1086)));
                                        *(__int64*)((char*)(v1110) + 8) = (__int64)(v1012);
                                        *(__int64*)((char*)(v1110)) = (__int64)(v1120);
                                    } else {
                                        v1119 = (__int64)(v1012);
                                    }
                                    v1004s = (__int64)(*(__int64*)((char*)(v1086) + 8));
                                    *(__int64*)((char*)(v1119) + 8) = (__int64)(v1004s);
                                    *(__int64*)((char*)(v1086) + 8) = (__int64)(v1119);
                                }
                                *(__int64*)((char*)(v1086)) = (__int64)(v1082);
                            }
                            if ((int)*(int*)((char*)(v1013) + 8) == (int)3) {
                                *(unsigned char*)DAT_1459db988 = (unsigned char)((unsigned char)(*(unsigned char*)DAT_1459db988) + (unsigned char)1);
                            }
                        }
                    }
                }
                L1406549d2:;
                v1009 = (__int64)(*(__int64*)((char*)(v1009) + 8));
                if (v1009 != (__int64)0) goto L140654842;
            }
        }
    }
    return;
}
}   // namespace f4m_140654800

// @f4 0x140654a10
namespace f4m_140654a10 {
// Applies the node's record.  src: reasoned name
extern "C" void FUN_141ac8110(void* aRecord);

// A list node.  src: reasoned name
struct Node
{
    void* m_pFirst;   // 0x00
    Node* m_pNext;    // 0x08
};

// The object holding the list.  src: reasoned name
struct Self
{
    char pad000[0x370];
    Node* m_pList;  // 0x370
};

// Applies every record in the list, stopping at the first empty node.
// src: reasoned name
void FUN_140654a10(Self* self)
{
    Node* node = self->m_pList;
    while (node != NULL)
    {
        if (node->m_pFirst == NULL)
            break;
        FUN_141ac8110(node->m_pFirst);
        node = node->m_pNext;
    }
}
}   // namespace f4m_140654a10

// @f4 0x140654a90
namespace f4m_140654a90 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

class TESClimate : public TESForm
{
};

class TESWeather : public TESForm
{
};

class TESRegion : public TESForm
{
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (NiColor)
struct NiColor
{
    float r, g, b;
};

// src: RTTI (ReferenceEffect)
class ReferenceEffect
{
public:
    virtual ~ReferenceEffect();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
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
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 48
};

// src: symbol map (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (Sky)
class Sky
{
public:
    // src: PC_PDB_2019 (Sky::SKY_MODE)
    enum SKY_MODE
    {
    };

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad00[0x40];
    TESClimate* pCurrentClimate;        // 40
    TESWeather* pCurrentWeather;        // 48
    TESWeather* pLastWeather;           // 50
    TESWeather* pDefaultWeather;        // 58
    TESWeather* pOverrideWeather;       // 60
    TESRegion* pCurrentRegion;          // 68
    uint8_t pad70[0x304 - 0x70];
    NiColor WaterFogColor;              // 304
    uint8_t pad310[0x348 - 0x310];
    float fFogHeight;                   // 348
    float fFogPower;                    // 34c
    uint8_t pad350[0x358 - 0x350];
    float fCurrentGameHour;             // 358
    float fLastWeatherUpdate;           // 35c
    float fCurrentWeatherPct;           // 360
    uint8_t pad364[0x36c - 0x364];
    SKY_MODE eMode;                     // 36c
    uint8_t pad370[0x390 - 0x370];
    float fAccelBeginPct;               // 390
    uint32_t uiFlags;                   // 394
    uint8_t pad398[0x420 - 0x398];
    NiPointer<ReferenceEffect> spCurrentReferenceEffect;    // 420
    NiPointer<ReferenceEffect> spLastReferenceEffect;       // 428
    uint8_t pad430[0x480 - 0x430];
};

// src: PC_PDB_2019 0x140654a90
void Sky::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveFormID(pCurrentClimate, 0);
    apSaveGameBuffer->SaveFormID(pCurrentWeather, 0);
    apSaveGameBuffer->SaveFormID(pLastWeather, 0);
    apSaveGameBuffer->SaveFormID(pDefaultWeather, 0);
    apSaveGameBuffer->SaveFormID(pOverrideWeather, 0);
    apSaveGameBuffer->SaveFormID(pCurrentRegion, 0);
    apSaveGameBuffer->Write(fCurrentGameHour);
    apSaveGameBuffer->Write(fLastWeatherUpdate);
    apSaveGameBuffer->Write(fCurrentWeatherPct);
    apSaveGameBuffer->Write(uiFlags);
    apSaveGameBuffer->Write(fAccelBeginPct);
    apSaveGameBuffer->Write(WaterFogColor.r);
    apSaveGameBuffer->Write(WaterFogColor.g);
    apSaveGameBuffer->Write(WaterFogColor.b);
    apSaveGameBuffer->Write(fFogHeight);
    apSaveGameBuffer->Write(fFogPower);
    apSaveGameBuffer->SaveDataEndian(&eMode, 4, 4, 0);
    uint8_t ucwhich = 0;
    if (spCurrentReferenceEffect)
        ucwhich = 1;
    if (spLastReferenceEffect)
        ucwhich |= 2;
    apSaveGameBuffer->Write(ucwhich);
    if (spCurrentReferenceEffect)
        spCurrentReferenceEffect->SaveGame(apSaveGameBuffer);
    if (spLastReferenceEffect)
        spLastReferenceEffect->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140654a90

// @f4 0x140654d70
namespace f4m_140654d70 {
class TESClimate : public TESForm
{
};

class TESWeather : public TESForm
{
};

class TESRegion : public TESForm
{
};

struct BGSLoadGameBuffer;

struct BGSSaveLoadGame
{
    char header[0x360];
    uint32_t flags;

    bool GetPlayerLocationInvalid() const { return (flags >> 6) & 1; }
};

struct ReferenceEffect
{
    virtual ~ReferenceEffect();
    virtual void DeleteThis();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual void vfunc_40();
    virtual void vfunc_48();
    virtual void vfunc_50();
    virtual void vfunc_58();
    virtual void vfunc_60();
    virtual void vfunc_68();
    virtual void vfunc_70();
    virtual void vfunc_78();
    virtual void vfunc_80();
    virtual void vfunc_88();
    virtual void vfunc_90();
    virtual void vfunc_98();
    virtual void vfunc_a0();
    virtual void vfunc_a8();
    virtual void vfunc_b0();
    virtual void vfunc_b8();
    virtual void vfunc_c0();
    virtual void vfunc_c8();
    virtual void vfunc_d0();
    virtual void vfunc_d8();
    virtual void vfunc_e0();
    virtual void vfunc_e8();
    virtual void vfunc_f0();
    virtual void vfunc_f8();
    virtual void vfunc_100();
    virtual void vfunc_108();
    virtual void vfunc_110();
    virtual void vfunc_118();
    virtual void vfunc_120();
    virtual void vfunc_128();
    virtual void vfunc_130();
    virtual void vfunc_138();
    virtual void vfunc_140();
    virtual void vfunc_148();
    virtual void vfunc_150();
    virtual void vfunc_158();
    virtual void vfunc_160();
    virtual void vfunc_168();
    virtual void vfunc_170();
    virtual void vfunc_178();
    virtual void vfunc_180();
    virtual void LoadGame(BGSLoadGameBuffer* buffer);

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0)
        {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct EffectTarget
{
    char data[0x10];
};

extern BGSSaveLoadGame* DAT_145a73360;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140d06bc0(BGSLoadGameBuffer* buffer, uint32_t* formID);
void FUN_140d06e20(BGSLoadGameBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);
TESForm* FUN_140152c90(uint32_t formID);
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
ReferenceEffect* FUN_140c74950(void* memory, EffectTarget* owner);

inline void AssignEffect(ReferenceEffect*& slot, ReferenceEffect* effect)
{
    ReferenceEffect* previous = slot;
    if (previous != effect)
    {
        if (effect)
        {
            effect->IncRefCount();
        }
        slot = effect;
        if (previous)
        {
            previous->DecRefCount();
        }
    }
}

struct Sky
{
    char header[0x40];
    TESClimate* currentClimate;
    TESWeather* currentWeather;
    TESWeather* lastWeather;
    TESWeather* defaultWeather;
    TESWeather* overrideWeather;
    TESRegion* currentRegion;
    char body[0x304 - 0x70];
    float field_304;
    float field_308;
    float field_30c;
    char body2[0x348 - 0x310];
    float field_348;
    float field_34c;
    char body3[0x358 - 0x350];
    float currentGameHour;
    float lastWeatherUpdate;
    float currentWeatherPct;
    char body4[0x36c - 0x364];
    uint32_t field_36c;
    char body5[0x390 - 0x370];
    float field_390;
    float field_394;
    char body6[0x420 - 0x398];
    ReferenceEffect* firstEffect;
    ReferenceEffect* secondEffect;
    EffectTarget effectOwner;

    void LoadGame(BGSLoadGameBuffer* buffer);
};

// src: New Vegas twin (Sky::LoadGame)
void Sky::LoadGame(BGSLoadGameBuffer* buffer)
{
    if (DAT_145a73360->GetPlayerLocationInvalid())
    {
        return;
    }

    uint32_t climateID = 0;
    FUN_140d06bc0(buffer, &climateID);
    currentClimate = dynamic_cast<TESClimate*>(FUN_140152c90(climateID));
    uint32_t currentWeatherID = 0;
    FUN_140d06bc0(buffer, &currentWeatherID);
    currentWeather = dynamic_cast<TESWeather*>(FUN_140152c90(currentWeatherID));
    uint32_t lastWeatherID = 0;
    FUN_140d06bc0(buffer, &lastWeatherID);
    lastWeather = dynamic_cast<TESWeather*>(FUN_140152c90(lastWeatherID));
    uint32_t defaultWeatherID = 0;
    FUN_140d06bc0(buffer, &defaultWeatherID);
    defaultWeather = dynamic_cast<TESWeather*>(FUN_140152c90(defaultWeatherID));
    uint32_t overrideWeatherID = 0;
    FUN_140d06bc0(buffer, &overrideWeatherID);
    overrideWeather = dynamic_cast<TESWeather*>(FUN_140152c90(overrideWeatherID));
    uint32_t regionID = 0;
    FUN_140d06bc0(buffer, &regionID);
    currentRegion = dynamic_cast<TESRegion*>(FUN_140152c90(regionID));

    FUN_140d06e20(buffer, &currentGameHour, 4, 4);
    FUN_140d06e20(buffer, &lastWeatherUpdate, 4, 4);
    FUN_140d06e20(buffer, &currentWeatherPct, 4, 4);
    FUN_140d06e20(buffer, &field_394, 4, 4);
    FUN_140d06e20(buffer, &field_390, 4, 4);
    FUN_140d06e20(buffer, &field_304, 4, 4);
    FUN_140d06e20(buffer, &field_308, 4, 4);
    FUN_140d06e20(buffer, &field_30c, 4, 4);
    FUN_140d06e20(buffer, &field_348, 4, 4);
    FUN_140d06e20(buffer, &field_34c, 4, 4);
    FUN_140d06e20(buffer, &field_36c, 4, 4);

    uint8_t effectFlags;
    FUN_140d06e20(buffer, &effectFlags, 1, 1);

    if (effectFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xd8, 0, false);
        ReferenceEffect* effect = memory ? FUN_140c74950(memory, &effectOwner) : 0;
        AssignEffect(firstEffect, effect);
        firstEffect->LoadGame(buffer);
    }
    if (effectFlags & 2)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xd8, 0, false);
        ReferenceEffect* effect = memory ? FUN_140c74950(memory, &effectOwner) : 0;
        AssignEffect(secondEffect, effect);
        secondEffect->LoadGame(buffer);
    }
}
}   // namespace f4m_140654d70
