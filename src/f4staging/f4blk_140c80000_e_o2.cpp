// src/f4staging/f4blk_140c80000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"

// @f4 0x140c8e010
namespace f4m_140c8e010 {
struct SoundDebugString {
    char* text;
    unsigned short length;
    unsigned short capacity;

    const char* c_str() const { return text ? text : ""; }
};

struct SoundDebugLine {
    char storage[128];
    SoundDebugString string;
};

struct VoiceStateEntry {
    unsigned key;
    VoiceStateEntry* next;
};

extern unsigned DAT_14378819c;
extern VoiceStateEntry* DAT_1437881a8;
extern VoiceStateEntry* DAT_1437881b8;
extern BSSpinLock DAT_145a6b408;
extern unsigned short DAT_143787e96;
extern unsigned short DAT_143787e76;

extern void FUN_141b107a0(unsigned*, unsigned, unsigned);
extern void FUN_141b10930(BSSpinLock*);
extern void FUN_141b10bf0(BSSpinLock*);
extern void FUN_140044040(SoundDebugString*, const char*, unsigned);
extern void FUN_14006e150(SoundDebugString*, const char*);
extern void FUN_140c9ea30(SoundDebugLine*, const char*, ...);

struct AudioCategoryInterface {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual unsigned short getAttenuation(unsigned);
};

struct AudioCategory {
    unsigned char form[0x30];
    AudioCategoryInterface category;
};

extern AudioCategory* FUN_14082fbf0();
extern AudioCategory* FUN_14082fc50();

template<unsigned key>
static bool hasVoiceState()
{
    unsigned hash;
    FUN_141b107a0(&hash, key, 0);
    if (DAT_1437881b8) {
        VoiceStateEntry* entry = &DAT_1437881b8[hash & (DAT_14378819c - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key)
                    return true;
                entry = entry->next;
            } while (entry && entry != DAT_1437881a8);
        }
    }
    return false;
}

SoundDebugString FUN_140c8e010()
{
    SoundDebugString result;
    result.text = 0;
    result.length = result.capacity = 0;
    FUN_140044040(&result, "", 0);

    bool dialogue = false;
    bool interrupt = false;
    bool highlighted = false;
    bool holotape = false;
    FUN_141b10930(&DAT_145a6b408);
    if (hasVoiceState<2>() || hasVoiceState<3>() || hasVoiceState<4>())
        dialogue = true;
    if (hasVoiceState<5>())
        interrupt = true;
    if (hasVoiceState<6>())
        highlighted = true;
    if (hasVoiceState<0>() || hasVoiceState<1>())
        holotape = true;
    FUN_141b10bf0(&DAT_145a6b408);

    FUN_14006e150(&result, dialogue ? "Dia " : "--- ");
    FUN_14006e150(&result, interrupt ? "Int " : "--- ");
    FUN_14006e150(&result, highlighted ? "HiLi " : "--- ");
    FUN_14006e150(&result, holotape ? "Holo " : "--- ");
    FUN_14006e150(&result, "\n");

    AudioCategory* music = FUN_14082fbf0();
    int musicLevel = music ? music->category.getAttenuation(3) : 0;
    AudioCategory* tape = FUN_14082fc50();
    int tapeLevel = tape ? tape->category.getAttenuation(3) : 0;
    unsigned normalLevel = DAT_143787e96;
    unsigned highlightedLevel = DAT_143787e76;
    if (normalLevel > 10000u)
        normalLevel = 10000;
    if (highlightedLevel > 10000u)
        highlightedLevel = 10000;

    SoundDebugLine line;
    line.string.text = 0;
    line.string.length = line.string.capacity = 0;
    FUN_140c9ea30(&line, "BGFX/Mus\t-%0.1f\n", musicLevel * 0.01f);
    FUN_14006e150(&result, line.string.c_str());
    FUN_140c9ea30(&line, "Holotape\t\t-%0.1f\n", tapeLevel * 0.01f);
    FUN_14006e150(&result, line.string.c_str());
    FUN_140c9ea30(&line, "NHLVoices\t-%0.1f\n", static_cast<unsigned short>(normalLevel) * 0.01f);
    FUN_14006e150(&result, line.string.c_str());
    FUN_140c9ea30(&line, "HLVoices\t\t-%0.1f\n", static_cast<unsigned short>(highlightedLevel) * 0.01f);
    FUN_14006e150(&result, line.string.c_str());
    return result;
}
}   // namespace f4m_140c8e010

// @f4 0x140c8e730
namespace f4m_140c8e730 {
class TESBoundObject {
public:
    enum FormType { kSoundMarker = 0x12 };

    uint8_t formData[0x1a];
    uint8_t formType;
};

struct OBJ_REFR {
    float angle[3];
    float position[3];
    void* parent;
    TESBoundObject* objectReference;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();

    uint8_t referenceData[0xc0];
    OBJ_REFR data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

namespace TESAudio {
namespace {
class RepeaterData;
}
}

struct RepeaterEntry {
    ObjectRefHandle key;
    TESAudio::RepeaterData* value;
    RepeaterEntry* next;
};

extern "C" unsigned DAT_1437881cc;
extern "C" unsigned DAT_1437881d0;
extern "C" RepeaterEntry* DAT_1437881d8;
extern "C" RepeaterEntry* DAT_1437881e8;
extern "C" void FUN_140c98790(RepeaterEntry* entry);

namespace TESAudio {
// src: PC_PDB_2019 0x140c8e730
void UnregisterRepeaterRef(TESObjectREFR& arMarkerRef)
{
    if (arMarkerRef.data.objectReference && arMarkerRef.data.objectReference->formType == TESBoundObject::kSoundMarker) {
        const ObjectRefHandle markerHndl = arMarkerRef.GetHandle();
        unsigned hash;
        BSCRC32::GenerateCRC(hash, markerHndl.value, 0);
        RepeaterEntry* table = DAT_1437881e8;
        if (table) {
            RepeaterEntry* entry = table + (hash & (DAT_1437881cc - 1));
            if (entry->next) {
                RepeaterEntry* previous = nullptr;
                do {
                    if (entry->key.value == markerHndl.value) {
                        RepeaterEntry* next = entry->next;
                        if (next == DAT_1437881d8) {
                            if (previous)
                                previous->next = DAT_1437881d8;
                            FUN_140c98790(entry);
                        } else {
                            FUN_140c98790(entry);
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = nullptr;
                        }
                        ++DAT_1437881d0;
                        break;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != DAT_1437881d8);
            }
        }
    }
}
}
}   // namespace f4m_140c8e730

// @f4 0x140c8e830
namespace f4m_140c8e830 {
struct Player_140c8e830
{
    char pad00[0x2a];
    bool flag2a;                      // 0x2a
    char pad2b[0x1d0 - 0x2b];
    bool flag1d0;                     // 0x1d0
};

struct Manager_140c8e830;

extern Player_140c8e830* DAT_145aa4278;
extern Manager_140c8e830* DAT_1458d0898;
extern float DAT_145b5b6d0;
extern char DAT_1437881c8;

void* FUN_14204bd30();
bool FUN_142042160(Manager_140c8e830* self, void* arg);

struct FloatRef_140c8e830
{
    float* value;
};

void FUN_140c93710(void* target, FloatRef_140c8e830* ref);

static bool IsAvailable()
{
    Manager_140c8e830* manager = DAT_1458d0898;
    return FUN_142042160(manager, FUN_14204bd30());
}
static bool IsActive()
{
    Player_140c8e830* player = DAT_145aa4278;
    if (!player->flag2a && (!player->flag1d0 || IsAvailable()))
        return true;
    return false;
}
void FUN_140c8e830()
{
    bool active = IsActive();
    float amount = DAT_145b5b6d0;
    if (active && amount > 0.0f)
    {
        FloatRef_140c8e830 ref;
        ref.value = &amount;
        FUN_140c93710(&DAT_1437881c8, &ref);
    }
}
}   // namespace f4m_140c8e830

// @f4 0x140c8e8c0
namespace f4m_140c8e8c0 {
// The global task owner.  src: reasoned name
extern "C" void* DAT_145a6b0c8;

// The task owner getter.  src: traced callee
extern "C" void* FUN_141ac9a70();

// The task registration.  src: traced callee
extern "C" void FUN_141acd290(void* a1, void* a2, float a3, uint32_t a4, void* a5);

// The task owner.  src: reasoned name
struct TaskOwner {
    uint8_t m_pad000[0x20];
    uint8_t m_field20[4];   // +0x20
};

// Registers the owner with the task system.  src: reasoned name
void FUN_140c8e8c0(TaskOwner* self)
{
    DAT_145a6b0c8 = self;
    if (!self)
        return;

    FUN_141acd290(FUN_141ac9a70(), &self->m_field20, 0.0f, 0x10, 0);
}
}   // namespace f4m_140c8e8c0

// @f4 0x140c8e910
namespace f4m_140c8e910 {
// Returns the cached object (DAT_145a6b0c8), fetching it on first use from +0x5c0 of the object FUN_14006b2a0
// returns and registering its member at +0x20 with the manager from FUN_141ac9a70 (FUN_141acd290). Real names
// unknown.

struct Cached140c8e910
{
    char unk00[0x20];
    char registered[0x10];   // 20
};

struct Source140c8e910
{
    char unk000[0x5c0];
    Cached140c8e910* cached;   // 5c0
};

struct Manager140c8e910;

extern Cached140c8e910* DAT_145a6b0c8;
Source140c8e910* FUN_14006b2a0();
Manager140c8e910* FUN_141ac9a70();
void FUN_141acd290(Manager140c8e910* manager, void* entry, float delay, uint32_t flags, void* context);

Cached140c8e910* GetCached140c8e910()
{
    if (!DAT_145a6b0c8) {
        DAT_145a6b0c8 = FUN_14006b2a0()->cached;
        if (DAT_145a6b0c8)
            FUN_141acd290(FUN_141ac9a70(), DAT_145a6b0c8->registered, 0.0f, 0x10, 0);
    }
    return DAT_145a6b0c8;
}
}   // namespace f4m_140c8e910

// @f4 0x140c8e980
namespace f4m_140c8e980 {
extern unsigned char DAT_143787ea0[];
void FUN_140ca0340(void*, void*);

void FUN_140c8e980(void* apArg1)
{
    FUN_140ca0340(apArg1, DAT_143787ea0);
}
}   // namespace f4m_140c8e980

// @f4 0x140c8e9a0
namespace f4m_140c8e9a0 {
extern uint32_t DAT_14372a7a0;
extern unsigned char DAT_143787ea0[];

void FUN_141ac8a60(void*, uint32_t);
uint16_t FUN_141aedec0(uint32_t);

void FUN_140c8e9a0()
{
    FUN_141ac8a60(DAT_143787ea0, FUN_141aedec0(DAT_14372a7a0));
}
}   // namespace f4m_140c8e9a0

// @f4 0x140c8e9d0
namespace f4m_140c8e9d0 {
extern void* DAT_1459da110;
extern void* DAT_145a6b0c8;

void FUN_140c8f170(void*, void*);
void FUN_140c90680(void*);
void* FUN_140c9ce60();
void FUN_140d09aa0(void*, void*, int);
void FUN_140d12410(void*);
void FUN_140e90170(void*, void*);

void FUN_140c8e9d0(void* object)
{
    FUN_140d09aa0(object, DAT_145a6b0c8, 0);
    FUN_140c8f170(DAT_1459da110, object);
    FUN_140e90170(FUN_140c9ce60(), object);
    FUN_140c90680(object);
    FUN_140d12410(object);
}
}   // namespace f4m_140c8e9d0

// @f4 0x140c8ea30
namespace f4m_140c8ea30 {
extern "C" {
    extern uint8_t DAT_143787ea0;
    extern uint8_t DAT_1436e0428;
    extern uint8_t DAT_1436cb140;
    extern void* DAT_1459da110;
    extern void* DAT_145a6b0c8;

    void FUN_141ac8110(void* allocator);
    void FUN_141ac88c0(void* allocator, bool flag);
    void FUN_140d06bc0(void* reader, uint32_t* value);
    void* FUN_140152c90(uint32_t formID);
    void* FUN_142936c62(void* object, int add, void* sourceType, void* targetType, int flags);
    void FUN_140c8f200(void* target, void* reader);
    void* FUN_140c9ce60();
    void FUN_140e90190(void* value, void* reader);
    void FUN_140c90730(void* reader);
    int FUN_140d12630(void* reader);
}

inline void* ReadForm_140c8ea30(void* reader)
{
    uint32_t formID = 0;
    FUN_140d06bc0(reader, &formID);
    return FUN_140152c90(formID);
}

extern "C" int FUN_140c8ea30(void* reader)
{
    FUN_141ac8110(&DAT_143787ea0);
    FUN_141ac88c0(&DAT_143787ea0, true);

    void* form = ReadForm_140c8ea30(reader);
    void* castResult = FUN_142936c62(form, 0, &DAT_1436cb140, &DAT_1436e0428, 0);

    void* target = DAT_1459da110;
    DAT_145a6b0c8 = castResult;
    FUN_140c8f200(target, reader);

    void* value = FUN_140c9ce60();
    FUN_140e90190(value, reader);

    FUN_140c90730(reader);
    return FUN_140d12630(reader);
}
}   // namespace f4m_140c8ea30

// @f4 0x140c8eae0
namespace f4m_140c8eae0 {
struct EntryC8EAE0 {
    uint64_t m00;
    void* ptr;
    uint64_t flag;
};

struct Obj5A6B3C8 {
    void* ptr;
    uint64_t m08;
    uint32_t m10;
};

extern "C" {
    void FUN_141ac8a60(void* p, uint32_t a2);
    void FUN_141b0f450(void* a1, uint32_t* a2);
    void FUN_141b0f2e0(void* a1, void* p, uint64_t a3);
    void FUN_140c8f330(void* p);
    void* FUN_140c9ce60();
    void FUN_140e90120(void* p);
    void FUN_141b111f0(Obj5A6B3C8* p);
    void FUN_140c911c0();
    void FUN_140d127a0();
    void FUN_140c8d3f0(uint32_t a1);
    void FUN_140413180();
    void FUN_14016c1b0();
    void FUN_1402e1e70();
    extern EntryC8EAE0* DAT_143787cb8;
    extern uint32_t DAT_143787c9c;
    extern uint32_t DAT_143787ca0;
    extern uint32_t DAT_143787ca4;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_1459da110;
    extern BSSpinLock DAT_145a6b3c0;
    extern Obj5A6B3C8 DAT_145a6b3c8;
    extern uint32_t DAT_1438cce04;
    extern uint32_t DAT_145a6b10c;
}

void Match_140c8eae0() {
    EntryC8EAE0* arr = DAT_143787cb8;
    if (arr) {
        uint32_t n = DAT_143787c9c;
        if (n != 0) {
            EntryC8EAE0* e = arr;
            do {
                --n;
                if (e->flag != 0) {
                    void* p = e->ptr;
                    if (p) {
                        FUN_141ac8a60(p, 300);
                        if (DAT_1438cce00 != 2) {
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(DAT_1438cc980, p, 0);
                    }
                    e->flag = 0;
                }
                ++e;
            } while (n != 0);
        }
    } else {
        DAT_143787c9c = 0;
    }
    DAT_143787ca0 = DAT_143787c9c;
    DAT_143787ca4 = DAT_143787c9c;
    FUN_140c8f330(DAT_1459da110);
    FUN_140e90120(FUN_140c9ce60());
    DAT_145a6b3c0.Lock();
    if (DAT_145a6b3c8.ptr != 0) {
        FUN_141b111f0(&DAT_145a6b3c8);
        DAT_145a6b3c8.m10 = 0;
    }
    DAT_145a6b3c0.Unlock();
    FUN_140c911c0();
    FUN_140d127a0();
    DAT_145a6b10c = DAT_1438cce04;
    FUN_140c8d3f0(0);
    FUN_140413180();
    FUN_14016c1b0();
    FUN_1402e1e70();
}
}   // namespace f4m_140c8eae0

// @f4 0x140c8ec40
namespace f4m_140c8ec40 {
extern char DAT_143787f98;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140c8ec40() const;
};

const void* BGSProcedureRangeExecState::FUN_140c8ec40() const
{
    return &DAT_143787f98;
}
}   // namespace f4m_140c8ec40

// @f4 0x140c8ec50
namespace f4m_140c8ec50 {
class BGSSoundCategory;

struct FormArrayIterator
{
    BGSSoundCategory** pCurrent;

    FormArrayIterator() : pCurrent(0) {}
    FormArrayIterator(BGSSoundCategory** apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const FormArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    FormArrayIterator& operator++() { ++pCurrent; return *this; }
    BGSSoundCategory*& operator*() const { return *pCurrent; }
};

struct FormPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    FormArrayIterator begin()
    {
        return FormArrayIterator(size == 0 ? 0 : static_cast<BGSSoundCategory**>(data));
    }

    FormArrayIterator end()
    {
        return FormArrayIterator(size == 0 ? 0 : static_cast<BGSSoundCategory**>(data) + size);
    }
};

struct TESDataHandler
{
    uint64_t uiHandlerState[12];
    void* pObjectList;
    FormPointerArray pFormArrayA[159];
};

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
    virtual bool Matches(const BSISoundCategory* apOther, bool abRecursive) const;
    virtual float GetCategoryVolume() const;
    virtual void SetCategoryVolume(float afVolume);
};

class TESFullName : public BaseFormComponent
{
public:
    void* pFullName;
};

class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory
{
public:
    void LoadVolumeFromSettings(float afVolume);

    bool IsInMenu() const { return ((uiAppFlags >> 1) & 1) != 0; }
    bool IsDeletedForm() const { return ((iFormFlags >> 5) & 1) != 0; }
    float GetDefaultMenuVolume() const { return static_cast<float>(usDefaultMenuValue) * (1.0f / 65535.0f); }

    BGSSoundCategory* pParentCategory;
    BGSSoundCategory* pSliderCategory;
    float fVolumeMult;
    float fSnapshotMult;
    float fCurrCompressionMult;
    float fFullyCompressedMult;
    float fFrequencyMult;
    float fMinFrequencyMult;
    uint32_t uiAppFlags;
    uint16_t usAttenuation[6];
    uint16_t usStateFlags;
    uint16_t usStaticMult;
    uint16_t usDefaultMenuValue;
};

struct AudioPrefSetting
{
    SettingT<INIPrefSettingCollection> uIDSetting;
    SettingT<INIPrefSettingCollection> fValueSetting;
};

extern TESDataHandler* DAT_1458cf080;

bool FUN_140c90440(uint32_t auiFormID, AudioPrefSetting*& arpSetting);

namespace TESAudio
{
    // src: PC_PDB_2019 0x140c8ec50
    void ApplyAllCategoryPrefSettings()
    {
        TESDataHandler* pHandler = DAT_1458cf080;
        if (!pHandler)
        {
            return;
        }

        FormPointerArray& rCategories = pHandler->pFormArrayA[134];
        for (BGSSoundCategory* pCategory : rCategories)
        {
            if (pCategory && !pCategory->IsDeletedForm() && pCategory->IsInMenu())
            {
                AudioPrefSetting* pSetting = 0;
                if (!FUN_140c90440(pCategory->iFormID, pSetting))
                {
                    pCategory->SetCategoryVolume(pCategory->GetDefaultMenuVolume());
                }
                else if (pSetting)
                {
                    pCategory->LoadVolumeFromSettings(pSetting->fValueSetting.uValue.f);
                }
            }
        }
    }
}
}   // namespace f4m_140c8ec50

// @f4 0x140c8ed50
namespace f4m_140c8ed50 {
extern uint32_t DAT_145a6b070;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c8ed50()
{
    uint32_t value1 = DAT_145a6b070;
    bool value2 = value1 > 0;
    return value2;
}
}   // namespace f4m_140c8ed50

// @f4 0x140c8ee70
namespace f4m_140c8ee70 {
extern void* DAT_1459da110;
extern const void* const DAT_142d33eb8[];

extern "C" void FUN_141b10d00(void* a_array);

namespace TESAudio
{
class ScriptedMusicState
{
public:
	ScriptedMusicState();

	void* m_vtable;
	unsigned int m_header;
	unsigned int m_pad14;
	unsigned int m_pad18;
	unsigned int m_pad1c;
	void* m_array0;
	void* m_array1;
	unsigned int m_arraySize;
	unsigned int m_pad2c;
};
}

// src: PC_PDB_2019 0x140c8ee70
TESAudio::ScriptedMusicState::ScriptedMusicState()
{
	char* self = (char*)this;
	char* instance = self + 8;
	if (instance) {
		DAT_1459da110 = instance - 8;
	} else {
		DAT_1459da110 = 0;
	}
	((void**)self)[0] = (void*)DAT_142d33eb8;
	char* base = self + 0x28;
	*(unsigned int*)(base - 0x18) = 0x80000000;
	FUN_141b10d00(base);
}
}   // namespace f4m_140c8ee70

// @f4 0x140c8ef70
namespace f4m_140c8ef70 {
enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

struct TESLoadGameEvent { };

template <class T> class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apEventSource);
};

class BGSMusicType
{
public:
    char pad00[0x20];
    char musicEvent[1];     // 0x20
};

struct BSMusicEvent
{
    const void* pMusicType;     // 0x00
    int iFlags;                 // 0x08
    const char* pName;          // 0x10

    BSMusicEvent(const void* apType, int aiFlags, const char* apName) : pMusicType(apType), iFlags(aiFlags), pName(apName) {}
    static void ProcessEvent(const BSMusicEvent& arEvent);
};

extern const char DAT_142c4bb83[];

class TESAudio
{
public:
    class ScriptedMusicState : public BSTEventSink<TESLoadGameEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESLoadGameEvent&, BSTEventSource<TESLoadGameEvent>*);

        char pad08[8];                  // BSTSingletonSDM
        unsigned int uiCapacity;        // 0x10 (bit 31: local storage)
        unsigned int pad14;
        union
        {
            BGSMusicType* local[2];
            BGSMusicType** pData;
        };                              // 0x18
        unsigned int uiSize;            // 0x28

        BGSMusicType** begin()
        {
            if (!uiSize)
                return 0;
            return (uiCapacity & 0x80000000) ? local : pData;
        }
        BGSMusicType** end()
        {
            if (!uiSize)
                return 0;
            BGSMusicType** base = (uiCapacity & 0x80000000) ? local : pData;
            return base + uiSize;
        }
    };
};

// src: PC_PDB_2019 0x140c8ef70
BSEventNotifyControl TESAudio::ScriptedMusicState::ProcessEvent(const TESLoadGameEvent&, BSTEventSource<TESLoadGameEvent>*)
{
    BGSMusicType** it = begin();
    BGSMusicType** last = end();
    for (; it != last; ++it)
    {
        BGSMusicType* pType = *it;
        BSMusicEvent ev(pType ? pType->musicEvent : 0, 0, DAT_142c4bb83);
        BSMusicEvent::ProcessEvent(ev);
    }
    return kContinue;
}
}   // namespace f4m_140c8ef70
