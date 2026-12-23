// src/f4staging/f4blk_141400000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x141407020
namespace f4m_141407020 {
// FUN_141407020: handle visitor: resolves the handle to a reference and, when the key matches
// the one being collected, adds the reference to the output list; then drops the lookup's
// reference. Always continues (returns 1).

struct HandleRefCount
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

struct HandleTarget
{
    unsigned char pad00[0x20];
    HandleRefCount handleRef;
};

void FUN_14000ab60(void* a_handle, HandleTarget** a_out);

struct HandleTargetList
{
    void FUN_14021ee80(HandleTarget** a_item);
};

struct HandleCollector
{
    unsigned int FUN_141407020(void* a_key, void* a_handle);

    void** key;
    HandleTargetList* list;
};

unsigned int HandleCollector::FUN_141407020(void* a_key, void* a_handle)
{
    HandleTarget* target = 0;
    FUN_14000ab60(a_handle, &target);
    HandleTarget* found = target;
    if (found) {
        if (a_key == *key) {
            HandleTarget* item = found;
            list->FUN_14021ee80(&item);
        }
        HandleRefCount* ref = &found->handleRef;
        if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0) {
            ref->DeleteThis();
        }
    }
    return 1;
}
}   // namespace f4m_141407020

// @f4 0x1414070b0
namespace f4m_1414070b0 {
void FUN_1400b7db0(void*, void*);
void* FUN_14047fee0(void*);

void FUN_1414070b0(void*, void*, void* object)
{
    void* result = FUN_14047fee0(object);
    if (result != 0) {
        FUN_1400b7db0(result, object);
    }
}
}   // namespace f4m_1414070b0

// @f4 0x141407250
namespace f4m_141407250 {
void FUN_14063b860(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141407250(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg2))[140](arg2);
    FUN_14063b860(result2);
}
}   // namespace f4m_141407250

// @f4 0x141407280
namespace f4m_141407280 {
// Stand-in for the script VM; this function does not use it.
struct VirtualMachine;
struct ObjectReference;
struct BGSKeyword;

ObjectReference* FUN_140481000(ObjectReference* object, BGSKeyword* keyword);

// Papyrus native: follows the given number of links from the reference, optionally filtered by keyword, and
// returns the last reference found (or the starting reference when no link is found).
ObjectReference* FUN_141407280(VirtualMachine* virtualMachine, uint32_t stackId, ObjectReference* object, uint32_t linkCount, BGSKeyword* keyword)
{
    ObjectReference* result = object;
    ObjectReference* current = object;
    for (uint32_t index = 0; index < linkCount; index++) {
        if (current == 0) {
            break;
        }
        current = FUN_140481000(current, keyword);
        if (current != 0) {
            result = current;
        }
    }
    return result;
}
}   // namespace f4m_141407280

// @f4 0x1414072f0
namespace f4m_1414072f0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1401439b0(void*, void*, void*);

void FUN_1414072f0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1401439b0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1414072f0

// @f4 0x141407300
namespace f4m_141407300 {
struct Record_141407300
{
    unsigned char unknown[0xd0];
    float value;
};

float FUN_141407300(void*, void*, const Record_141407300* self)
{
    return self->value;
}
}   // namespace f4m_141407300

// @f4 0x141407310
namespace f4m_141407310 {
struct Record_141407310
{
    unsigned char unknown[0xd4];
    float value;
};

float FUN_141407310(void*, void*, const Record_141407310* self)
{
    return self->value;
}
}   // namespace f4m_141407310

// @f4 0x141407320
namespace f4m_141407320 {
struct Record_141407320
{
    unsigned char unknown[0xd8];
    float value;
};

float FUN_141407320(void*, void*, const Record_141407320* self)
{
    return self->value;
}
}   // namespace f4m_141407320

// @f4 0x141407330
namespace f4m_141407330 {
struct ScriptVM;
struct ObjectReference;
struct RadioStation;

struct RadioSettings
{
    RadioStation* station;
    float frequency;
    float volume;
    bool enabled;
    bool hasCustomFrequency;
};

float FUN_140cc1860();
bool FUN_14047d3b0(ObjectReference* receiver, RadioSettings* settings);
void FUN_141359110(ObjectReference* receiver, const char* error, ScriptVM* vm,
                   uint32_t stackId, uint32_t severity);

float FUN_141407330(ScriptVM* vm, uint32_t stackId, ObjectReference* receiver)
{
    const float fallback = FUN_140cc1860();
    RadioSettings settings;
    settings.station = 0;
    settings.frequency = 0.0f;
    settings.volume = 1.0f;
    settings.enabled = true;
    settings.hasCustomFrequency = false;
    if (FUN_14047d3b0(receiver, &settings))
        return settings.frequency;

    FUN_141359110(receiver, "is not a radio receiver", vm, stackId, 2);
    return fallback;
}
}   // namespace f4m_141407330

// @f4 0x1414073d0
namespace f4m_1414073d0 {
// src: PC_PDB_2019 0x1414073d0

namespace BSScript
{
	class ErrorLogger
	{
	public:
		enum Severity
		{
			kInfo = 0,
			kWarning = 1,
			kError = 2,
			kFatal = 3
		};
	};

	class IVirtualMachine;
}

namespace TESObjectACTIDefs
{
	struct RadioReceiverData
	{
		void*		pTalkingActivator;	// 00
		float		unk08;				// 08
		float		frequency;			// 0C
		bool		bTuned;				// 10
		bool		bUnk11;				// 11
	};
}

struct TESObjectREFR : TESForm
{
	bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& aReceiverData) const;
};

namespace GameScript
{
	void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, uint32_t auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

	namespace
	{
		float mem_ObjectReference_GetRadioVolume(BSScript::IVirtualMachine* apVM, uint32_t auiStackID, TESObjectREFR* apSelf)
		{
			TESObjectACTIDefs::RadioReceiverData receiverData;
			receiverData.pTalkingActivator = nullptr;
			receiverData.unk08 = 0;
			receiverData.frequency = 1.0f;
			receiverData.bTuned = true;
			receiverData.bUnk11 = false;
			if (apSelf->GetCurrentReceiverData(receiverData)) {
				return receiverData.frequency;
			}
			LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::kError);
			return 0.0f;
		}
	}
}
}   // namespace f4m_1414073d0

// @f4 0x141407470
namespace f4m_141407470 {
class ActorValueInfo
{
public:
    char pad00[0x16c];
    unsigned int uFlags;            // 0x16c
    bool GetIsDeleted() const { return (uFlags >> 1) & 1; }
    int eAVType;                    // 0x170 (ActorValue::AVType)
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

class TESObjectREFR
{
public:
    char pad00[0x58];
    ActorValueOwner kActorValueOwner;   // 0x58
};

struct ActorValueInfoArray_141407470
{
    ActorValueInfo** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    ActorValueInfo** begin() { return size == 0 ? 0 : data; }
    ActorValueInfo** end() { return size == 0 ? 0 : data + size; }
};

class TESDataHandler
{
public:
    char pad00[0x998];
    ActorValueInfoArray_141407470 ActorValueInfoA;  // 0x998
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstance

namespace BSScript { class IVirtualMachine; }

// The by-reference lambda of the original; its operator() is FUN_141407580.
struct ResourceDamageLambda_141407470
{
    float* pfresult;
    TESObjectREFR** ppSelf;

    int FUN_141407580(ActorValueInfo* apInfo);
};

// src: PC_PDB_2019 0x141407470 (GameScript::`anonymous namespace'::mem_ObjectReference_GetResourceDamage)
float FUN_141407470(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, const ActorValueInfo* arg1)
{
    float fresult = 0.0f;
    if (arg1)
    {
        fresult = apSelf->kActorValueOwner.GetBaseActorValue(*arg1) - apSelf->kActorValueOwner.GetActorValue(*arg1);
    }
    else
    {
        ResourceDamageLambda_141407470 kLambda = { &fresult, &apSelf };
        ActorValueInfoArray_141407470& kArray = DAT_1458cf080->ActorValueInfoA;
        ActorValueInfo** it = kArray.begin();
        ActorValueInfo** last = kArray.end();
        for (; it != last; ++it)
        {
            ActorValueInfo* pInfo = *it;
            if (pInfo && pInfo->eAVType == 9 && !pInfo->GetIsDeleted())
            {
                if (!kLambda.FUN_141407580(pInfo))
                    break;
            }
        }
    }
    return fresult;
}
}   // namespace f4m_141407470

// @f4 0x141407580
namespace f4m_141407580 {
class ActorValueInfo;

// The interface an actor's values are read through.
class ActorValueOwner {
public:
    virtual void Slot00() throw();
    virtual float GetValue(ActorValueInfo* info) throw();
    virtual void Slot02() throw();
    virtual float GetBaseValue(ActorValueInfo* info) throw();
};

struct Actor {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ActorValueOwner valueOwner;
};

// Adds up, over the actor values it is run on, how far each base value is above the current one.
struct ValueGapFunctor {
    uint32_t FUN_141407580(ActorValueInfo* info) throw();

    float* total;
    Actor** actor;
};

uint32_t ValueGapFunctor::FUN_141407580(ActorValueInfo* info) throw()
{
    *total += (*actor)->valueOwner.GetBaseValue(info) - (*actor)->valueOwner.GetValue(info);
    return 1;
}
}   // namespace f4m_141407580

// @f4 0x141407880
namespace f4m_141407880 {
struct FixedString_141407880
{
    const char* data;
};

void FUN_141b41ca0(FixedString_141407880* self) throw();
void FUN_141b41e60(FixedString_141407880* self) throw();
void FUN_14270a140(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_FUN_14270a120
{
public:
    ErrorMessageBase_FUN_14270a120() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_FUN_14270a120
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { FUN_141b41ca0(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString_141407880 text;
};

template class CachedErrorMessageImpl<const char*>;

}

}

class VM_141407880
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

class Target_141407880
{
public:
    virtual void Unk00();
    virtual float GetValue(void* arg);      // slot 1
};

struct Object_141407880
{
    char pad00[0x10];
    uint32_t flags;             // 0x10
    char pad14[0x1a - 0x14];
    uint8_t type;               // 0x1a
    char pad1b[0x58 - 0x1b];
    Target_141407880 source;    // 0x58

    bool IsBit11() const { return (uint8_t)(flags >> 11) & 1; }
};

struct Holder_141407880
{
    char pad00[0x130];
    Target_141407880 target;    // 0x130
};

Holder_141407880* FUN_140d702a0(Object_141407880* obj);

float FUN_141407880(VM_141407880* vm, uint32_t stackId, Object_141407880* obj, void* arg)
{
    if (arg)
    {
        if (!obj->IsBit11())
            return obj->source.GetValue(arg);
        Object_141407880* form = obj->type == 0x41 ? obj : 0;
        if (form)
            return FUN_140d702a0(form)->target.GetValue(arg);
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> message("Cannot GetValue with None ActorValue");
        vm->Log(&message, stackId, 2);
        FUN_141b41e60(&message.text);
        FUN_14270a140(&message);
    }
    return 0.0f;
}
}   // namespace f4m_141407880

// @f4 0x141407a50
namespace f4m_141407a50 {
bool FUN_1401f2ce0(void*);  // Workshop::IsWorkshopActi (src: PDB 1.10.155)
float FUN_1401f6490(void*, void*);  // Workshop::GetWorkshopResourceDamage (src: PDB 1.10.155)
void FUN_1412c7a00(void*, char*, uint32_t, int);
void FUN_141359110(void*, char*, void*, uint32_t, int);

float FUN_141407a50(void* object, uint32_t value, void* entry, void* node)
{
    bool flag;
    float amount;

    flag = FUN_1401f2ce0(entry);
    if (flag)
    {
        if (node != NULL)
        {
            amount = FUN_1401f6490(entry, node);
            return amount;
        }
        FUN_1412c7a00(object, "No Resource Actor Value passed to GetWorkshopResourceDamage", value, 2);
    }
    else
    {
        FUN_141359110(entry, "is not Workshop activator", object, value, 2);
    }
    return 0.0f;
}
}   // namespace f4m_141407a50

// @f4 0x141407af0
namespace f4m_141407af0 {
extern const char DAT_142da8528[];
extern const char DAT_142da8560[];
extern const unsigned char DAT_142d8dce0[];

extern void* FUN_141444030(void* out, void* vm);
extern void FUN_1426f0960(void* var);
extern bool FUN_1401f2ce0(void* refr);
extern void FUN_141b10d00(void* base);
extern void* FUN_1401f6570(void);
extern void FUN_14141e070(void* list, void* visitor, void* keyword);
extern void FUN_14141ff50(void* result, void* array, void* vm);
extern void FUN_141b114b0(void* array);
extern void FUN_141b10fc0(void* base);
extern void FUN_1413ddff0(void* vm, const char* msg, unsigned id, int severity);
extern void FUN_14270a120(void* err);
extern void FUN_141b41ca0(void* str);
extern void FUN_141b41e60(void* str);
extern void FUN_14270a140(void* err);

// The wrapped script value: a type union followed by the value.
struct WrappedVar_141407af0 {
    union {
        void* pComplexTypeInfo;
        unsigned int eRawType;
    };
    void* uiValue;
};

// Shared scratch slot: script variable, visitor and cached error all use 16 bytes.
struct ScrapArray_141407af0;
struct Actor_141407af0;

struct WorkSlot_141407af0 {
    ScrapArray_141407af0* rArray;
    Actor_141407af0* rOwner;
};

struct BSFixedString_141407af0 {
    void* data;
};

struct ScrapArray_141407af0 {
    void* buffer;
    uint64_t countAndCapacity;
    uint32_t reserved;
    uint32_t padding;
    BSTArrayBase base;
};

struct TempHolder_141407af0 {
    union {
        uint64_t lead;
        BSFixedString_141407af0 fixedString;
    };
    ScrapArray_141407af0 arr;
};

WrappedVar_141407af0* FUN_141407af0(WrappedVar_141407af0* result,
                                     void* apVM, unsigned int auiStackID,
                                     void* apSelf, void* arg1)
{
    WorkSlot_141407af0 work;
    TempHolder_141407af0 holder;
    char typeInfo[8];

    result->pComplexTypeInfo = nullptr;
    result->eRawType = 0;
    result->uiValue = nullptr;

    struct UData { uint64_t value; };
    UData uData = *(UData*)FUN_141444030(typeInfo, apVM);
    work.rArray = (ScrapArray_141407af0*)result->pComplexTypeInfo;
    *(UData*)result = uData;
    work.rOwner = (Actor_141407af0*)result->uiValue;
    result->uiValue = nullptr;
    FUN_1426f0960(&work);

    if (FUN_1401f2ce0(apSelf)) {
        if (arg1 != nullptr) {
            holder.arr.buffer = nullptr;
            holder.arr.countAndCapacity = 0;
            holder.arr.reserved = 0;
            FUN_141b10d00(&holder.arr.base);

            work.rOwner = (Actor_141407af0*)arg1;
            void* extraList = *(void**)((char*)apSelf + 0x100);
            work.rArray = &holder.arr;
            void* keyword = FUN_1401f6570();
            FUN_14141e070(extraList, &work, keyword);
            FUN_14141ff50(result, &holder.arr, apVM);

            if (holder.arr.countAndCapacity != 0) {
                FUN_141b114b0(&holder.arr);
                holder.arr.base.size = 0;
            }
            FUN_141b10fc0(&holder.arr.base);
        } else {
            FUN_1413ddff0(apVM, DAT_142da8528, auiStackID, 2);
        }
    } else {
        FUN_14270a120(&work);
        work.rArray = (ScrapArray_141407af0*)DAT_142d8dce0;
        work.rOwner = (Actor_141407af0*)DAT_142da8560;
        FUN_141b41ca0(&holder.fixedString);
        void** vtable = *(void***)apVM;
        ((void (*)(void*, void*, unsigned int, int))vtable[60])(apVM, &work, auiStackID, 2);
        FUN_141b41e60(&holder.fixedString);
        FUN_14270a140(&work);
    }
    return result;
}
}   // namespace f4m_141407af0

// @f4 0x141407f30
namespace f4m_141407f30 {
char* FUN_14047fc20(char*);
void FUN_141359110(char*, const char*, char*, uint32_t, uint32_t);
uint32_t FUN_1400dffb0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141407f30(char* arg0, uint32_t arg1, char* arg2)
{
    char* result1 = FUN_14047fc20(arg2);
    if (result1 != 0) {
        char* result3 = FUN_14047fc20(arg2);
        return FUN_1400dffb0(result3);
    }
    FUN_141359110(arg2, "is not a teleport door", arg0, arg1, 0x2);
    return 0;
}
}   // namespace f4m_141407f30

// @f4 0x141407fb0
namespace f4m_141407fb0 {
struct FUN_141407fb0_Reference;

void** FUN_14047fc20(FUN_141407fb0_Reference* reference);
void FUN_141359110(FUN_141407fb0_Reference* reference, const char* message, void* vm, uint32_t stackId, int severity);

// Papyrus native: returns the door's linked teleport destination, or logs an error when the reference is not a teleport door.
void* FUN_141407fb0(void* vm, uint32_t stackId, FUN_141407fb0_Reference* reference)
{
    if (FUN_14047fc20(reference)) {
        return *FUN_14047fc20(reference);
    }
    FUN_141359110(reference, "is not a teleport door", vm, stackId, 2);
    return 0;
}
}   // namespace f4m_141407fb0
