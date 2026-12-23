// src/f4staging/f4blk_140c40000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140c4bb20
namespace f4m_140c4bb20 {
namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint64_t auiData, uint32_t auiSeed);
}

class BSFixedStringCS {
public:
    __declspec(nothrow) BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    __declspec(nothrow) BSFixedStringCS& operator=(const BSFixedStringCS& arRHS);
    bool operator==(const BSFixedStringCS& arRHS) const { return data == arRHS.data; }
    bool operator!=(const BSFixedStringCS& arRHS) const { return data != arRHS.data; }
    const char* data;
};

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    __declspec(nothrow) virtual void SetDirty();

    uint32_t uiID;
    PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    __declspec(nothrow) void SetValue(const T& aValue)
    {
        if (!(Value == aValue)) {
            Value = aValue;
            SetDirty();
        }
    }

    T Value;
};

template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    Entry* Find(const K& key) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, (uint64_t)key.data, 0);
        if (!pTable)
            return 0;
        Entry* entry = pTable + (uiHash & (uiSize - 1));
        if (!entry || !entry->pNext)
            return 0;
        Entry* result = 0;
        do {
            if (entry->key == key) {
                result = entry;
                break;
            }
            entry = entry->pNext;
            if (!entry)
                break;
        } while (entry != pSentinel);
        return result;
    }

    bool GetValue(const K& key, V& value) const
    {
        Entry* entry = Find(key);
        if (entry) {
            value = entry->value;
            return true;
        }
        return false;
    }

    const V* FindValue(const K& key) const
    {
        Entry* entry = Find(key);
        return entry ? &entry->value : 0;
    }

    uint64_t pad0;
    uint32_t pad8;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t pad20;
    Entry* pTable;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    T* GetMember(const BSFixedStringCS& name) const
    {
        PipboyValue* value = 0;
        mMemberMap.GetValue(name, value);
        return static_cast<T*>(value);
    }

    BSTHashMap<BSFixedStringCS, PipboyValue*> mMemberMap;
};

uint32_t ReadValue28(const struct ObjectWithValue28*);

class PipboyArray : public PipboyValue {
public:
    uint32_t GetSize() const { return ReadValue28((const ObjectWithValue28*)this); }

    struct Elements : BSTArrayHeapAllocator, BSTArrayBase {
        PipboyValue*& operator[](uint32_t i) { return ((PipboyValue**)data)[i]; }
    } mElements;
};

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();
    void LockDataGroup();
    void UnlockDataGroup();
    unsigned char pad[0x90];
};

enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0, BSEventNotifyControl_Stop = 1 };

template <class T> class BSTEventSource;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

namespace RadioManager {
    struct PipboyFrequencyDetectionEvent {
        float fFrequency;
        bool bDetected;
    };
    struct PipboyRadioTuningEvent;
    const char* GetRadioStationName(float afFrequency);
}

__declspec(nothrow) inline BSFixedStringCS* ConstructString(void* apBuffer, const char* apString) { return new (apBuffer) BSFixedStringCS(apString); }
extern BSFixedStringCS DAT_145a69e00;
extern BSFixedStringCS DAT_145a69e08;
extern BSFixedStringCS DAT_145a69e18;

class PipboyRadioData : public PipboyDataGroup,
                        public BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>,
                        public BSTEventSink<RadioManager::PipboyRadioTuningEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const RadioManager::PipboyFrequencyDetectionEvent& evt, BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>*);
private:
    void AddStation(float afFrequency);
    PipboyArray& rRadioStations;
};

class FUN_140c05110_Group : public PipboyDataGroup {
public:
    void FUN_140c05110();
    void FUN_140c05130();
};

BSEventNotifyControl PipboyRadioData::ProcessEvent(const RadioManager::PipboyFrequencyDetectionEvent& evt, BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>*)
{
    static_cast<FUN_140c05110_Group*>(static_cast<PipboyDataGroup*>(this))->FUN_140c05110();
    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < rRadioStations.GetSize(); ++i) {
        PipboyObject* pStation = static_cast<PipboyObject*>(rRadioStations.mElements[i]);
        if (pStation->GetMember<PipboyPrimitiveValue<float> >(DAT_145a69e08)->Value == evt.fFrequency) {
            PipboyPrimitiveValue<BSFixedStringCS>* pName = pStation->GetMember<PipboyPrimitiveValue<BSFixedStringCS> >(DAT_145a69e00);
            {
                uint64_t buf;
                BSFixedStringCS* p = ConstructString(&buf, RadioManager::GetRadioStationName(evt.fFrequency));
                pName->SetValue(*p);
                p->~BSFixedStringCS();
            }
            pStation->GetMember<PipboyPrimitiveValue<bool> >(DAT_145a69e18)->SetValue(evt.bDetected);
            bFound = true;
        }
    }
    if (!bFound)
        AddStation(evt.fFrequency);
    static_cast<FUN_140c05110_Group*>(static_cast<PipboyDataGroup*>(this))->FUN_140c05130();
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140c4bb20

// @f4 0x140c4bd50
namespace f4m_140c4bd50 {
// src: PC_PDB_2019 0x140c4bd50
// PipboyRadioData::ProcessEvent(const RadioManager::PipboyRadioTuningEvent&, BSTEventSource<...>*)

struct ObjectWithValue28;
uint32_t ReadValue28(const ObjectWithValue28* array);

namespace BSCRC32
{
    void GenerateCRC(uint32_t& checksum, uint64_t value, uint32_t seed);
}

namespace RadioManager
{
    bool QPlayerRadioEnabled();
}

struct PipboyValue
{
    virtual ~PipboyValue();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void SetDirty();

    uint64_t parentAndId;
    uint64_t flags;
};

struct PipboyFloatValue : PipboyValue
{
    float value;
};

struct PipboyBoolValue : PipboyValue
{
    bool value;
};

struct FixedString
{
    const char* data;
};

struct PipboyMemberEntry
{
    const char* key;
    PipboyValue* value;
    PipboyMemberEntry* next;
};

struct PipboyObject : PipboyValue
{
    uint64_t memberMapHeader;
    uint32_t memberMapPadding;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    PipboyMemberEntry* sentinel;
    uint64_t allocatorState;
    PipboyMemberEntry* entries;

    PipboyMemberEntry* FindMember(const FixedString& key)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.data), 0);
        if (!entries)
            return 0;
        PipboyMemberEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        PipboyMemberEntry* found = 0;
        do
        {
            if (entry->key == key.data)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return found;
    }

    PipboyValue* GetMember(const FixedString& key)
    {
        PipboyValue* result = 0;
        PipboyMemberEntry* entry = FindMember(key);
        if (entry)
            result = entry->value;
        return result;
    }
};

struct PipboyArray
{
    uint8_t header[0x18];
    PipboyObject** elements;
};

extern FixedString DAT_145a69e08;  // station frequency member name
extern FixedString DAT_145a69e10;  // station active-flag member name

struct PipboyRadioTuningEvent
{
    float frequency;
    bool temporary;
};

struct PipboyDataGroup
{
    virtual ~PipboyDataGroup();
    uint8_t eventSourceState[0x90];
};

struct FrequencyDetectionSink
{
    virtual ~FrequencyDetectionSink();
    virtual int32_t ProcessFrequencyEvent(const void* event, void* source) = 0;
};

struct RadioTuningSink
{
    virtual ~RadioTuningSink();
    virtual int32_t FUN_140c4bd50(const PipboyRadioTuningEvent& event, void* source) = 0;
};

struct PipboyRadioData;
void FUN_140c05110(PipboyRadioData* data);
void FUN_140c05130(PipboyRadioData* data);

struct PipboyRadioData : PipboyDataGroup, FrequencyDetectionSink, RadioTuningSink
{
    PipboyArray* radioStations;

    int32_t FUN_140c4bd50(const PipboyRadioTuningEvent& event, void* source);
};

int32_t PipboyRadioData::FUN_140c4bd50(const PipboyRadioTuningEvent& event, void*)
{
    FUN_140c05110(this);
    for (uint32_t index = 0; index < ReadValue28(reinterpret_cast<const ObjectWithValue28*>(radioStations)); ++index)
    {
        PipboyObject* station = radioStations->elements[index];
        PipboyFloatValue* frequency = static_cast<PipboyFloatValue*>(station->GetMember(DAT_145a69e08));
        float stationFrequency = frequency->value;
        PipboyBoolValue* active = static_cast<PipboyBoolValue*>(station->GetMember(DAT_145a69e10));
        bool tuned = !event.temporary && RadioManager::QPlayerRadioEnabled() && stationFrequency == event.frequency;
        if (active->value != tuned)
        {
            active->value = tuned;
            active->SetDirty();
        }
    }
    FUN_140c05130(this);
    return 0;
}
}   // namespace f4m_140c4bd50

// @f4 0x140c4bee0
namespace f4m_140c4bee0 {
extern unsigned char DAT_142d2a618[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_145a69e00[];
extern unsigned char DAT_145a69e08[];
extern unsigned char DAT_145a69e10[];
extern unsigned char DAT_145a69e18[];
__int64 FUN_140c152f0(__int64);
void FUN_140c155f0(__int64, __int64, __int64);
void FUN_140c156a0(__int64, __int64, __int64);
void FUN_140c31a60(__int64, __int64, __int64);
void FUN_140c47ac0(__int64, __int64);
__int64 FUN_140cc1950(float);
float FUN_140cc1a60();
unsigned char FUN_140cc1ab0(float);
unsigned char FUN_140cc1cf0();
__int64 FUN_141b0efd0(__int64, int, int, int);
void FUN_141b0f450(__int64, __int64);
__int64 FUN_141b42740(__int64, __int64);
void FUN_141b427e0(__int64);

void FUN_140c4bee0(__int64 a0, float a1)
{
    float v1006;
    float v1008;
    __int64 v1013;
    __int64 v1022;
    __int64 v1023;
    __int64 v1028;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1044;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1069;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    unsigned char v1103;
    float v1119;
    unsigned char v1125;
    __int64 v1126;
    __int64 v1127;
    unsigned int v1141;
    __int64 v1142;
    unsigned int v1143;
    unsigned int v1144;
    __int64 v1149;
    __int64 v1158;
    __int64 v1159;
    __int64 v1160;
    __int64 v1161;
    __int64 v1175;
    __int64 v1176;
    __int64 v1177;
    float v1191;
    unsigned char v1196;
    unsigned int v1205;
    __int64 v1206;
    __int64 v1207;
    unsigned int v1221;
    __int64 v1222;
    unsigned int v1223;
    unsigned int v1224;
    __int64 v1229;
    __int64 v1238;
    __int64 v1239;
    __int64 v1240;
    __int64 v1254;
    __int64 v1255;
    __int64 v1256;
    __int64 v_lh2;
    a1 = (float)((float)(a1));
    v1006 = (float)((float)(a1));
    v1008 = (float)((float)(a1));
    v1013 = (__int64)FUN_140cc1950((float)(v1006));
    v1022 = (__int64)(v1013);
    if (v1013 != (__int64)0) {
        v1023 = (__int64)(*(__int64*)((char*)(a0) + 168));
        v1028 = (__int64)FUN_140c152f0((__int64)(v1023));
        v1037 = (__int64)((__int64)&v_lh2);
        v1038 = (__int64)(v1022);
        v1039 = (__int64)(v1028);
        v1044 = (__int64)FUN_141b42740((__int64)(v1037), (__int64)(v1038));
        v1053 = (__int64)((__int64)DAT_145a69e00);
        v1054 = (__int64)(v1044);
        v1055 = (__int64)(v1039);
        FUN_140c156a0((__int64)(v1055), (__int64)(v1053), (__int64)(v1054));
        v1069 = (__int64)((__int64)&v_lh2);
        FUN_141b427e0((__int64)(v1069));
        v1083 = (__int64)((__int64)&a1);
        v1084 = (__int64)((__int64)DAT_145a69e08);
        v1085 = (__int64)(v1039);
        FUN_140c155f0((__int64)(v1085), (__int64)(v1084), (__int64)(v1083));
        v1103 = (unsigned char)FUN_140cc1cf0();
        if (v1103 != (unsigned char)0) {
            v1119 = (float)FUN_140cc1a60();
            if (!(v1008 != v1119)) {
                v1125 = (unsigned char)((unsigned char)1);
                goto L140c4bf7c;
            }
        }
        v1125 = (unsigned char)((unsigned char)0);
        L140c4bf7c:;
        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
            v1126 = (__int64)((__int64)DAT_1438cce00);
            v1127 = (__int64)((__int64)DAT_1438cc980);
            FUN_141b0f450((__int64)(v1127), (__int64)(v1126));
        }
        v1141 = (unsigned int)((unsigned int)0);
        v1142 = (__int64)((__int64)DAT_1438cc980);
        v1143 = (unsigned int)((unsigned int)0);
        v1144 = (unsigned int)(v1141 + (unsigned int)32);
        v1149 = (__int64)FUN_141b0efd0((__int64)(v1142), (int)((int)(v1144)), (int)((int)(v1143)), (int)((int)(v1141)));
        v1158 = (__int64)((__int64)DAT_142d2a618);
        v1159 = (__int64)(v1149);
        if (v1149 != (__int64)0) {
            v1160 = (__int64)(v1039);
            v1161 = (__int64)(v1149);
            FUN_140c47ac0((__int64)(v1161), (__int64)(v1160));
            *(__int64*)((char*)(v1159)) = (__int64)(v1158);
            *(unsigned char*)((char*)(v1159) + 24) = (unsigned char)(v1125);
        } else {
            v1159 = (unsigned int)((unsigned int)0);
        }
        v1175 = (__int64)((__int64)DAT_145a69e10);
        v1176 = (__int64)(v1159);
        v1177 = (__int64)(v1039);
        FUN_140c31a60((__int64)(v1177), (__int64)(v1175), (__int64)(v1176));
        v1191 = (float)(v1008);
        v1196 = (unsigned char)FUN_140cc1ab0((float)(v1191));
        v1205 = (unsigned int)(v1196);
        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
            v1206 = (__int64)((__int64)DAT_1438cce00);
            v1207 = (__int64)((__int64)DAT_1438cc980);
            FUN_141b0f450((__int64)(v1207), (__int64)(v1206));
        }
        v1221 = (unsigned int)((unsigned int)0);
        v1222 = (__int64)((__int64)DAT_1438cc980);
        v1223 = (unsigned int)((unsigned int)0);
        v1224 = (unsigned int)(v1221 + (unsigned int)32);
        v1229 = (__int64)FUN_141b0efd0((__int64)(v1222), (int)((int)(v1224)), (int)((int)(v1223)), (int)((int)(v1221)));
        v1238 = (__int64)(v1229);
        if (v1229 != (__int64)0) {
            v1239 = (__int64)(v1039);
            v1240 = (__int64)(v1229);
            FUN_140c47ac0((__int64)(v1240), (__int64)(v1239));
            *(__int64*)((char*)(v1238)) = (__int64)(v1158);
            *(unsigned char*)((char*)(v1238) + 24) = (unsigned char)((unsigned char)(v1205));
        } else {
            v1238 = (unsigned int)((unsigned int)0);
        }
        v1254 = (__int64)((__int64)DAT_145a69e18);
        v1255 = (__int64)(v1238);
        v1256 = (__int64)(v1039);
        FUN_140c31a60((__int64)(v1256), (__int64)(v1254), (__int64)(v1255));
    }
    return;
}
}   // namespace f4m_140c4bee0
