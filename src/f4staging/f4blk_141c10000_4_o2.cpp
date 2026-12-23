// src/f4staging/f4blk_141c10000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <float.h>
#include <intrin.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x141c14300
namespace f4m_141c14300 {
// src: PC_PDB_2019 (class and member names)
class NiTextKeyMatch {
public:
    virtual ~NiTextKeyMatch();
    virtual void VirtualFunction01();
    virtual bool IsKeyMatch(const BSFixedString& kText);   // slot 2
};

// src: PC_PDB_2019 (class and member names)
class NiTextKey {
public:
    float GetTime() const { return m_fTime; }
    const BSFixedString& GetText() const { return m_kText; }

    float m_fTime;
    BSFixedString m_kText;
};

// src: PC_PDB_2019 (class and member names)
class NiTextKeyExtraData {
public:
    NiTextKey* GetKeys(unsigned int& uiNumKeys) const
    {
        uiNumKeys = m_uiNumKeys;
        return m_pKeys;
    }

    uint8_t unk00[0x18];
    unsigned int m_uiNumKeys;
    NiTextKey* m_pKeys;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class and member names)
class NiControllerSequence {
public:
    enum CycleType {
        LOOP,
        REVERSE,
        CLAMP
    };

    float GetTimeAt(NiTextKeyMatch* pkMatchObject, float fCurrentTime);
    float ComputeScaledTime(float fTime, bool bStoreLastTime);

    uint8_t unk00[0x38];
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    uint8_t unk50[0x6c - 0x50];
    float m_fOffset;
};

// src: PC_PDB_2019 0x141c14300
float NiControllerSequence::GetTimeAt(NiTextKeyMatch* pkMatchObject, float fCurrentTime)
{
    float fMatchTime = m_fBeginKeyTime;
    const float fScaledTime = ComputeScaledTime(fCurrentTime + m_fOffset, false);
    bool bFirstMatch = m_eCycleType == LOOP;
    bool bFound = false;
    if (m_spTextKeys) {
        unsigned int uiNumKeys;
        NiTextKey* pkKeys = m_spTextKeys->GetKeys(uiNumKeys);
        bool bAhead = false;
        for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
            if (pkMatchObject->IsKeyMatch(pkKeys[ui].GetText())) {
                const float fKeyTime = pkKeys[ui].GetTime();
                bFound = true;
                if (fKeyTime >= fScaledTime) {
                    fMatchTime = fKeyTime;
                    bAhead = true;
                    break;
                }
                if (bFirstMatch) {
                    fMatchTime = fKeyTime;
                    bFirstMatch = false;
                }
            }
        }
        if (bFound) {
            if (!bAhead && m_eCycleType == LOOP) {
                fMatchTime += m_fEndKeyTime - m_fBeginKeyTime;
            }
            return (fMatchTime - fScaledTime) / m_fFrequency + fCurrentTime;
        }
    }
    return -FLT_MAX;
}
}   // namespace f4m_141c14300

// @f4 0x141c14430
namespace f4m_141c14430 {
extern unsigned char DAT_142b57d10[];
extern unsigned char DAT_142c4b1f4[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e1c958[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_1458d4178[];
extern unsigned char DAT_145c08e70[];
void FUN_141b41ca0(__int64);
void FUN_141b41d40(__int64, __int64);
void FUN_141b41e60(__int64);
void FUN_141b41ed0(__int64, __int64);
void FUN_142936bcc(__int64);

struct StackPair1_141c14430
{
    __int64 v_l40;
    __int64 v_l32;
};

float FUN_141c14430(__int64 a0, __int64 a1)
{
    struct { __int64 q[2]; } lframe;
    unsigned int v1007;
    __int64 v1008;
    
    unsigned int v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1040;
    float v1041;
    __int64 v1044;
    unsigned int v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1061;
    __int64 v1075;
    __int64 v1076;
    __int64 v1090;
    unsigned int v1091;
    __int64 v1092;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    __int64 v1097;
    __int64 v1098;
    unsigned char v1103;
    float v1112;
    __int64 v1113;
    __int64 v1127;
    float v1143;
    __int64 v1148;
    __int64 v1149;
    StackPair1_141c14430 pair1;
    unsigned char t1;
    __int64 t7;
    __int64 t22;
    v1007 = (unsigned int)((int)(*(int*)DAT_1458d4178));
    v1008 = (__int64)((__int64)(a1));
    
    t1 = (unsigned char)((unsigned char)(v1007) & (unsigned char)1);
    if (t1 == (unsigned char)0) {
        v1010 = (unsigned int)(v1007 | (unsigned int)1);
        v1011 = (__int64)((__int64)DAT_142c4bb83);
        v1012 = (__int64)((__int64)DAT_1458d4170);
        *(int*)DAT_1458d4178 = (int)(v1010);
        FUN_141b41d40((__int64)(v1012), (__int64)(v1011));
        v1026 = (__int64)((__int64)DAT_142b57d10);
        FUN_142936bcc((__int64)(v1026));
    }
    v1040 = (__int64)((__int64)(*(__int64*)DAT_1458d4170));
    if ((__int64)*(__int64*)((char*)(v1008)) == v1040) {
        v1041 = (float)((float)(*(float*)DAT_142c4b1f4));
        return (float)(v1041);
    }
    v1044 = (__int64)((__int64)DAT_142c4cc38);
    v1045 = (unsigned int)((unsigned int)0);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1044);
    *(int*)((char*)((__int64)&lframe) + 8) = (int)(v1045);
    t7 = (__int64)((__int64)DAT_145c08e70);
    _InterlockedIncrement((long*)(t7));
    v1046 = (__int64)((__int64)DAT_142e1c958);
    v1047 = (__int64)((__int64)&pair1.v_l40);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1046);
    FUN_141b41ca0((__int64)(v1047));
    v1061 = (__int64)((__int64)&pair1.v_l32);
    FUN_141b41ca0((__int64)(v1061));
    v1075 = (__int64)((__int64)&pair1.v_l32);
    v1076 = (__int64)(v1008);
    FUN_141b41ed0((__int64)(v1075), (__int64)(v1076));
    v1090 = (__int64)(*(__int64*)((char*)(a0) + 56));
    if (v1090 != (__int64)0) {
        v1091 = (unsigned int)(*(int*)((char*)(v1090) + 24));
        v1092 = (__int64)(*(__int64*)((char*)(v1090) + 32));
        if (v1091 != (unsigned int)0) {
            do {
                v1093 = (unsigned int)(v1045);
                v1094 = (__int64)(v1092 + (__int64)8);
                v1095 = (__int64)((__int64)&lframe);
                v1096 = (__int64)(v1093 << (unsigned char)4);
                v1097 = (__int64)(v1094 + v1096);
                v1098 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
                v1103 = (unsigned char)((unsigned char (*)(__int64, __int64))(*(__int64*)((char*)(v1098) + 16)))((__int64)(v1095), (__int64)(v1097));
                if (v1103 != (unsigned char)0) goto L141c14573;
                v1045 = (unsigned int)(v1045 + (unsigned int)1);
            } while (v1045 < v1091);
        }
    }
    v1112 = (float)((float)(*(float*)DAT_142c4b1f4));
    L141c1452c:;
    v1113 = (__int64)((__int64)&pair1.v_l32);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1046);
    FUN_141b41e60((__int64)(v1113));
    v1127 = (__int64)((__int64)&pair1.v_l40);
    FUN_141b41e60((__int64)(v1127));
    v1143 = (float)(v1112);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1044);
    t22 = (__int64)((__int64)DAT_145c08e70);
    _InterlockedDecrement((long*)(t22));
    return (float)(v1143);
    L141c14573:;
    v1148 = (unsigned int)(v1045);
    v1149 = (__int64)(v1148 + v1148);
    v1112 = (float)(*(float*)((char*)(v1092) + (v1149)*8));
    goto L141c1452c;
}
}   // namespace f4m_141c14430

// @f4 0x141c14590
namespace f4m_141c14590 {
extern float DAT_142c4b1f4;

struct Matcher_FUN_141c14590 {
	virtual void unk00();
	virtual void unk08();
	virtual bool Matches(void* entry);
};

struct Pair_FUN_141c14590 {
	float value;
	uint32_t unk04;
	uint8_t key[8];
};

struct Table_FUN_141c14590 {
	uint8_t unk00[0x18];
	uint32_t count;
	uint32_t unk1c;
	Pair_FUN_141c14590* pairs;
};

struct Owner_FUN_141c14590 {
	uint8_t unk00[0x38];
	Table_FUN_141c14590* table;

	float FUN_141c14590(Matcher_FUN_141c14590* matcher);
};

float Owner_FUN_141c14590::FUN_141c14590(Matcher_FUN_141c14590* matcher)
{
	if (matcher && table) {
		Pair_FUN_141c14590* pairs = table->pairs;
		uint32_t count = table->count;
		for (uint32_t i = 0; i < count; ++i) {
			if (matcher->Matches(pairs[i].key))
				return pairs[i].value;
		}
		return DAT_142c4b1f4;
	}
	return DAT_142c4b1f4;
}
}   // namespace f4m_141c14590

// @f4 0x141c14670
namespace f4m_141c14670 {
char* FUN_141b41fe0(void* entry);
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);
extern char DAT_142e1c988[];
extern char DAT_142e1c990[];

// One 32-byte record in the table that marks which entries are present.
struct PresenceRecord {
    uint64_t present;
    char reserved[0x18];
};

// One 40-byte text entry: two string references followed by unused fields.
struct TextEntry {
    void* first;
    void* second;
    char reserved[0x18];
};

struct TextTable {
    char reserved0[0x20];
    PresenceRecord* presence;
    TextEntry* entries;
};

// Builds the display text for the indexed entry into the caller's buffer.
// src: Fallout 4 PC 1.10.163 executable, layout from the access pattern
void FUN_141c14670(TextTable* self, uint32_t index, char* out)
{
    if (out == nullptr) {
        return;
    }

    if (self->presence[index].present == 0) {
        *out = 0;
        return;
    }

    TextEntry* entry = &self->entries[index];
    size_t size = strlen(FUN_141b41fe0(&entry->first)) + 1;

    if (FUN_141b41fe0(&entry->second) != nullptr) {
        size += (uint32_t)strlen(FUN_141b41fe0(&entry->second)) + 6;
        FormatTextBuffer(out, size, DAT_142e1c990,
                         FUN_141b41fe0(&entry->first), DAT_142e1c988,
                         FUN_141b41fe0(&entry->second));
    } else {
        strcpy_s(out, size, FUN_141b41fe0(&entry->first));
    }
}
}   // namespace f4m_141c14670

// @f4 0x141c14840
namespace f4m_141c14840 {
class DispatchInterface141c14840_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c14840_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c14840_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c14840_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c14840_57 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_141c14840(uint64_t arg1, uint64_t arg2)
{
    reinterpret_cast<DispatchInterface141c14840_19*>(arg2)->Invoke(arg1);
    reinterpret_cast<DispatchInterface141c14840_26*>(arg2)->Invoke(arg1 + 0x8);
    reinterpret_cast<DispatchInterface141c14840_33*>(arg2)->Invoke(arg1 + 0x10);
    reinterpret_cast<DispatchInterface141c14840_40*>(arg2)->Invoke(arg1 + 0x18);
    return reinterpret_cast<DispatchInterface141c14840_57*>(arg2)->Invoke(arg1 + 0x20);
}
}   // namespace f4m_141c14840

// @f4 0x141c148b0
namespace f4m_141c148b0 {
struct Fields_141c148b0
{
    uint64_t field00;           // 0x00
    uint64_t field08;           // 0x08
    uint64_t field10;           // 0x10
    uint64_t field18;           // 0x18
    uint64_t field20;           // 0x20
};

void FUN_141bb9af0(void* stream, uint64_t* value);

// Streams the five 64-bit fields in order.
void FUN_141c148b0(Fields_141c148b0* fields, void* stream)
{
    FUN_141bb9af0(stream, &fields->field00);
    FUN_141bb9af0(stream, &fields->field08);
    FUN_141bb9af0(stream, &fields->field10);
    FUN_141bb9af0(stream, &fields->field18);
    FUN_141bb9af0(stream, &fields->field20);
}
}   // namespace f4m_141c148b0

// @f4 0x141c14910
namespace f4m_141c14910 {
uint64_t FUN_141bb9a50(uint64_t, uint64_t);

uint64_t FUN_141c14910(uint64_t arg1, uint64_t arg2)
{
    FUN_141bb9a50(arg2, arg1);
    FUN_141bb9a50(arg2, arg1 + 0x8);
    FUN_141bb9a50(arg2, arg1 + 0x10);
    FUN_141bb9a50(arg2, arg1 + 0x18);
    return FUN_141bb9a50(arg2, arg1 + 0x20);
}
}   // namespace f4m_141c14910

// @f4 0x141c14970
namespace f4m_141c14970 {
uint8_t FUN_141b41ca0(uint8_t *);
uint64_t FUN_141b41d40(uint8_t *, char *);
void FUN_141b41e60(uint8_t *);
uint8_t * FUN_141b41fc0(uint8_t *, uint8_t *);

void FUN_141c14970(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t v4;
    uint8_t *v5;
    uint32_t home_8 [2];
    uint8_t home_20[8];

    home_8[0] = *(uint32_t *)self;
    v1 = *(uint32_t *)(self + 8);
    v2 = *(uint32_t *)(self + 0x10);
    v3 = *(uint32_t *)(self + 0x18);
    v4 = *(uint32_t *)(self + 0x20);
    FUN_141b41ca0(home_20);
    memcpy_s(self,8,home_20,8);
    memcpy_s(self + 8,8,home_20,8);
    memcpy_s(self + 0x10,8,home_20,8);
    memcpy_s(self + 0x18,8,home_20,8);
    memcpy_s(self + 0x20,8,home_20,8);
    if (home_8[0] != 0xffffffff) {
        v5 = (uint8_t *) FUN_141b41d40((uint8_t *)home_8, (char *)((uint64_t)home_8[0] + *(int64_t *)(a1 + 0x10)));
        FUN_141b41fc0((uint8_t *)self,v5);
        FUN_141b41e60((uint8_t *)home_8);
    }
    if (v1 != 0xffffffff) {
        v5 = (uint8_t *) FUN_141b41d40((uint8_t *)home_8, (char *)((uint64_t)v1 + *(int64_t *)(a1 + 0x10)));
        FUN_141b41fc0((uint8_t *)(self + 8),v5);
        FUN_141b41e60((uint8_t *)home_8);
    }
    if (v2 != 0xffffffff) {
        v5 = (uint8_t *) FUN_141b41d40((uint8_t *)home_8, (char *)((uint64_t)v2 + *(int64_t *)(a1 + 0x10)));
        FUN_141b41fc0((uint8_t *)(self + 0x10),v5);
        FUN_141b41e60((uint8_t *)home_8);
    }
    if (v3 != 0xffffffff) {
        v5 = (uint8_t *) FUN_141b41d40((uint8_t *)home_8, (char *)((uint64_t)v3 + *(int64_t *)(a1 + 0x10)));
        FUN_141b41fc0((uint8_t *)(self + 0x18),v5);
        FUN_141b41e60((uint8_t *)home_8);
    }
    if (v4 != 0xffffffff) {
        v5 = (uint8_t *) FUN_141b41d40((uint8_t *)home_8, (char *)((uint64_t)v4 + *(int64_t *)(a1 + 0x10)));
        FUN_141b41fc0((uint8_t *)(self + 0x20),v5);
        FUN_141b41e60((uint8_t *)home_8);
    }
    FUN_141b41e60(home_20);
    return;
}
}   // namespace f4m_141c14970

// @f4 0x141c14b70
namespace f4m_141c14b70 {
struct Slot_141c18c50;

struct Object_141c14b70 {
    void* data; 
};

struct Interpolator_141c14b70 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount; 
};

struct Object2_141c14b70 {
    Interpolator_141c14b70* interpolator; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint8_t unk18; 
    uint8_t priority; 
};

struct IDTag_141c14b70 {
    Object_141c14b70 name; 
    Object_141c14b70 unk08; 
    Object_141c14b70 unk10; 
    Object_141c14b70 unk18; 
    Object_141c14b70 unk20; 
};

struct Object3_141c14b70 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint32_t arraySize; 
    uint32_t growBy; 
    Object2_141c14b70* interpArray; 
    IDTag_141c14b70* idTagArray; 
};

extern "C" bool FUN_141c17f40(Object3_141c14b70* sequence);
void FUN_141b41ed0(Slot_141c18c50*,const Slot_141c18c50*);

static inline void DecRefCount_141c14b70(Interpolator_141c14b70* object)
{
    long remaining = _InterlockedDecrement(&object->refCount);
    if (remaining == 0)
        object->unk08();
}

// src: PC_PDB_2019 0x141c14b70
int FUN_141c14b70(Object3_141c14b70* sequence, Interpolator_141c14b70* interpolator, IDTag_141c14b70* tag, uint8_t priority)
{
    uint32_t count = sequence->arraySize;
    uint32_t index = 0;

    while (index < count && sequence->interpArray[index].interpolator != 0)
        ++index;

    if (index == count)
    {
        if (!FUN_141c17f40(sequence))
            return -1;
    }

    Object2_141c14b70* items = sequence->interpArray;
    Interpolator_141c14b70* previous = items[index].interpolator;
    if (previous != interpolator)
    {
        if (interpolator != 0)
            _InterlockedIncrement(&interpolator->refCount);
        items[index].interpolator = interpolator;
        if (previous != 0)
            DecRefCount_141c14b70(previous);
    }

    IDTag_141c14b70* destTag = &sequence->idTagArray[index];
    FUN_141b41ed0((Slot_141c18c50*)&destTag->name, (const Slot_141c18c50*)&tag->name);
    FUN_141b41ed0((Slot_141c18c50*)&destTag->unk08, (const Slot_141c18c50*)&tag->unk08);
    FUN_141b41ed0((Slot_141c18c50*)&destTag->unk10, (const Slot_141c18c50*)&tag->unk10);
    FUN_141b41ed0((Slot_141c18c50*)&destTag->unk18, (const Slot_141c18c50*)&tag->unk18);
    FUN_141b41ed0((Slot_141c18c50*)&destTag->unk20, (const Slot_141c18c50*)&tag->unk20);

    sequence->interpArray[index].priority = priority;
    return (int)index;
}
}   // namespace f4m_141c14b70
