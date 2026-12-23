// src/f4staging/f4blk_141400000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1414030e0
namespace f4m_1414030e0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1414030e0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1414030e0

// @f4 0x141403110
namespace f4m_141403110 {
struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state) throw();  // one-time singleton setup
	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	return DAT_1438cc980;
}

class BSReadWriteLock
{
public:
	void FUN_141b109b0() throw();  // lock for writing
	void UnlockWrite() throw();

	uint32_t writerThread;  // 00
	uint32_t lockCount;     // 04
};

struct BSWriteLockGuard
{
	explicit BSWriteLockGuard(BSReadWriteLock* a_lock) : lock(a_lock) { lock->FUN_141b109b0(); }
	~BSWriteLockGuard()
	{
		if (lock)
			lock->UnlockWrite();
	}

	BSReadWriteLock* lock;
};

class BSExtraData
{
public:
	void FUN_1400c0cd0(void* a_owner, uint64_t a_value) throw();
};

class ExtraTextDisplayData : public BSExtraData
{
public:
	ExtraTextDisplayData* FUN_1400aa210() throw();  // constructor
};

struct BaseExtraList
{
	void FUN_140080410(BSExtraData* a_extra) throw();  // add
};

class ExtraDataList
{
public:
	uint64_t        unk00;  // 00
	BaseExtraList   extra;  // 08
	uint64_t        unk10;  // 10
	uint64_t        unk18;  // 18
	BSReadWriteLock lock;   // 20
};

BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* a_list) throw();

struct TextDisplaySource
{
	uint64_t unk00;  // 00
	uint64_t value;  // 08
};

// src: reasoned - finds or adds the list's text display data and applies the source to it.
void FUN_141403110(TextDisplaySource* a_source, ExtraDataList* a_list)
{
	BSExtraData* data = GetTextDisplayDataExtraData(a_list);
	if (!data) {
		void* memory = MemoryManager::GetSingleton().Allocate(0x48, 0, false);
		data = memory ? static_cast<ExtraTextDisplayData*>(memory)->FUN_1400aa210() : 0;
		BSWriteLockGuard guard(&a_list->lock);
		a_list->extra.FUN_140080410(data);
	}
	data->FUN_1400c0cd0(a_source, a_source->value);
}
}   // namespace f4m_141403110

// @f4 0x1414031d0
namespace f4m_1414031d0 {
// src: PC_PDB_2019 0x1414031d0
// GameScript::`anonymous namespace'::mem_ObjectReference_AddToMap (Game/Script/Bindings/BGSTESObjectREFRBindings.cpp):
// the Papyrus ObjectReference.AddToMap native; shows the marker on the map (optionally fast-travel enabled) and
// announces newly added markers on the HUD.

// src: PC_PDB_2019 (TESForm, reduced; slot 13 is AddChange)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual bool AddChange(int aiChangeFlags);   // 13
};

// src: PC_PDB_2019 (MapMarkerData, reduced)
class MapMarkerData
{
public:
    const char* GetLocationName() const;
    bool GetVisible() const;
    void SetVisible(bool abVisible);
    bool GetTravelLoc() const;
    void SetTravelLoc(bool abTravelLoc);
    bool GetHidden() const;
    void SetHidden(bool abHidden);
};

// src: PC_PDB_2019 (BSUntypedPointerHandle / BSPointerHandle, reduced)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle();
    Handle kHandle;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    enum
    {
        CHANGE_REFR_MAP_MARKER_FLAGS = 0x80000000
    };

    MapMarkerData* GetMapMarkerData();
    BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace BSScript
{
    class IVirtualMachine;

    // src: PC_PDB_2019 (BSScript::ErrorLogger::Severity)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError,
            kFatal
        };
    };
}

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                      BSScript::ErrorLogger::Severity aeSeverity);
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

namespace TravelMarkerStateChange
{
    void NotifyOfChange(const BSPointerHandle<TESObjectREFR>& arMarker, const MapMarkerData* apData, unsigned int auiType,
                        bool abMapAdded);
}

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

// map marker "added" HUD text (game setting string)
extern const char* DAT_14372f560;

namespace GameScript
{
    namespace
    {
        void mem_ObjectReference_AddToMap(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
                                          bool arg1)
        {
            if (apSelf->GetMapMarkerData())
            {
                MapMarkerData* pData = apSelf->GetMapMarkerData();
                bool mapAdded = !pData->GetVisible() || pData->GetHidden();
                pData->SetVisible(true);
                pData->SetHidden(false);
                apSelf->AddChange(TESObjectREFR::CHANGE_REFR_MAP_MARKER_FLAGS);
                if (arg1)
                {
                    mapAdded |= !pData->GetTravelLoc();
                    apSelf->GetMapMarkerData()->SetTravelLoc(true);
                }
                if (mapAdded)
                {
                    char acBuffer[260];
                    const char* pFormat = DAT_14372f560;
                    FormatTextBuffer(acBuffer, sizeof(acBuffer), pFormat, pData->GetLocationName());
                    SendHUDMessage::ShowHUDMessage(acBuffer, 0, true, true);
                }
                TravelMarkerStateChange::NotifyOfChange(apSelf->GetHandle(), pData, 0, mapAdded);
            }
            else
            {
                LogFormError(apSelf, "is not a map marker", apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
        }
    }
}
}   // namespace f4m_1414031d0

// @f4 0x1414035c0
namespace f4m_1414035c0 {
extern "C" void FUN_1400599c0(void* self, void* a2, void* a3, uint8_t a4);

extern "C" void FUN_1414035c0(void* self, void* a2, void* a3, void* a4, float a6, float a7, float a8, float a9, uint8_t a5)
{
    __m128 v = _mm_set_ps(a9, a8, a7, a6);
    FUN_1400599c0(a3, a4, &v, a5);
}
}   // namespace f4m_1414035c0

// @f4 0x141403610
namespace f4m_141403610 {
namespace BSScript { class IVirtualMachine; }
class TESObjectREFR;
namespace BGSMotorAction { bool SetOn(TESObjectREFR& arRef, bool abOn); }

namespace GameScript {

// src: STRING "FanMotorOn" (native function of the script class ObjectReference)
bool mem_ObjectReference_FanMotorOn(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, bool abOn)
{
    return BGSMotorAction::SetOn(*apRef, abOn);
}

}
}   // namespace f4m_141403610

// @f4 0x141403630
namespace f4m_141403630 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140059df0(void*, void*, void*);

void FUN_141403630(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140059df0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141403630

// @f4 0x141403640
namespace f4m_141403640 {
// The script VM.  src: PC_PDB_2019
class IVirtualMachine
{
public:
    char pad000[0x10];
};


// A 4-float vector.  src: reasoned
struct hkVector4f
{
    __m128 m_quad;
};

// The conveyor-belt add.  src: PC_PDB_2019
extern "C" int FUN_140056ef0(TESObjectREFR* apSelf, const BSFixedString* arg1,
                             const hkVector4f* velForce, bool arg5, bool arg6);

// src: PC_PDB_2019 0x141403640
void FUN_141403640(IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
                   BSFixedString const& arg1, float arg2, float arg3, float arg4,
                   bool arg5, bool arg6)
{
    hkVector4f velForce;
    velForce.m_quad = _mm_setr_ps(arg2, arg3, arg4, 0.0f);
    FUN_140056ef0(apSelf, &arg1, &velForce, arg5, arg6);
}
}   // namespace f4m_141403640

// @f4 0x1414036a0
namespace f4m_1414036a0 {
void FUN_1400572f0(void*, bool);

void FUN_1414036a0(void*, void*, void* object, bool value)
{
    FUN_1400572f0(object, value);
}
}   // namespace f4m_1414036a0

// @f4 0x1414036c0
namespace f4m_1414036c0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140057380(void*, void*, void*);

void FUN_1414036c0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140057380(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1414036c0

// @f4 0x1414036d0
namespace f4m_1414036d0 {
void FUN_140057400(void*, bool);

void FUN_1414036d0(void*, void*, void* object, bool value)
{
    FUN_140057400(object, value);
}
}   // namespace f4m_1414036d0

// @f4 0x1414036f0
namespace f4m_1414036f0 {
extern "C" void FUN_140057230(void* ctx, void* v);

void FUN_1414036f0(void* a1, void* a2, void* a3,
                   float f4, float f5, float f6)
{
    __m128 v = _mm_set_ps(0.0f, f6, f5, f4);
    FUN_140057230(a3, &v);
}
}   // namespace f4m_1414036f0

// @f4 0x141403730
namespace f4m_141403730 {
extern unsigned __int64 DAT_1459d75c8;

struct TESBoundObject;
struct BGSEquipSlot;
struct Actor;
struct TBO_InstanceData;
struct BGSObjectInstance;

extern "C" {
BGSObjectInstance* FUN_1403fdf70(const Actor* container, const TESBoundObject* object);
bool FUN_1401a6c20(const BGSObjectInstance* item, unsigned int index);
void FUN_1402f7b50(BGSObjectInstance* result, const TESBoundObject* object, TBO_InstanceData* instanceData);
bool FUN_140e1c0b0(void* manager, Actor* actor, const BGSObjectInstance& object, unsigned int count,
                   const BGSEquipSlot* slot, unsigned int flags, bool a7, bool a8, bool a9, bool a10, void* a11);
bool FUN_140e1bcd0(void* manager, Actor* actor, const BGSObjectInstance& object, unsigned int count,
                   unsigned int slotIndex, const BGSEquipSlot* slot, bool a7, bool a8, bool a9, bool a10, bool a11);
}

struct InstanceDataVTable {
    void (*destroy)(TBO_InstanceData* self, int flags);
};

struct TBO_InstanceData {
    InstanceDataVTable* vtable;
    long refCount;
};

struct InstanceDataRef {
    TBO_InstanceData* pPtr;
};

struct BGSObjectInstance {
    const TESBoundObject* pObject;
    InstanceDataRef spInstanceData;
};

struct ActorVTable {
    unsigned char reserved[0x390];
    void (*setEquipStateLocked)(Actor* self, const TESBoundObject* object, bool locked);
};

struct Actor {
    ActorVTable* vtable;
    unsigned char gap[0x12];
    unsigned char formType;
};

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x141403730
void PostModifyInventoryItemMod(Actor* apContainer, const TESBoundObject* apBoundObj, bool abEquipLocked)
{
    BGSObjectInstance* item = FUN_1403fdf70(apContainer, apBoundObj);
    if (FUN_1401a6c20(item, 0u))
    {
        Actor* actor = (apContainer->formType == 0x41u) ? apContainer : nullptr;
        if (actor != nullptr)
        {
            if (abEquipLocked)
                actor->vtable->setEquipStateLocked(actor, apBoundObj, false);

            BGSObjectInstance unequipped;
            FUN_1402f7b50(&unequipped, apBoundObj, nullptr);
            FUN_140e1c0b0((void*)DAT_1459d75c8, actor, unequipped, 1u, nullptr, 0xFFFFFFFFu,
                          false, false, true, false, nullptr);

            TBO_InstanceData* data = unequipped.spInstanceData.pPtr;
            if (data != nullptr && _InterlockedDecrement(&data->refCount) == 0)
                data->vtable->destroy(data, 1);

            BGSObjectInstance equipped;
            FUN_1402f7b50(&equipped, apBoundObj, nullptr);
            FUN_140e1bcd0((void*)DAT_1459d75c8, actor, equipped, 0u, 1u, nullptr,
                          true, false, true, false, false);

            data = equipped.spInstanceData.pPtr;
            if (data != nullptr && _InterlockedDecrement(&data->refCount) == 0)
                data->vtable->destroy(data, 1);

            if (abEquipLocked)
                actor->vtable->setEquipStateLocked(actor, apBoundObj, true);
        }
    }
}

} // namespace
} // namespace GameScript
}   // namespace f4m_141403730

// @f4 0x1414038b0
namespace f4m_1414038b0 {
class TESBoundObject;
class TESObjectREFR;

namespace BSScript
{
class IVirtualMachine;

namespace ErrorLogger
{
enum Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};
} // namespace ErrorLogger
} // namespace BSScript

namespace BGSMod
{
namespace Attachment
{
class Mod;
} // namespace Attachment
} // namespace BGSMod

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual bool IsBoundObject() const; // 0x170
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual const char* GetFullName() const; // 0x1d0

    unsigned int GetFormID() const { return iFormID; }

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    class StackDataCompareFunctor
    {
    public:
        virtual bool UseDefaultStackIfNoMatch() const;
    };

    class CheckStackIDFunctor : public StackDataCompareFunctor
    {
    public:
        CheckStackIDFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual bool UseDefaultStackIfNoMatch() const;

        unsigned int uiStackID;
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl();

        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    class ModifyModDataFunctor : public StackDataWriteFunctor
    {
    public:
        ModifyModDataFunctor(BGSMod::Attachment::Mod* apMod, char acRank, bool abAttach, bool* apSuccess)
            : pMod(apMod), pFoundObj(0), pSuccess(apSuccess), cRank(acRank), bAttach(abAttach), bNeedsReset(false)
        {
        }
        virtual void WriteDataImpl();

        BGSMod::Attachment::Mod* pMod;
        TESBoundObject* pFoundObj;
        bool* pSuccess;
        char cRank;
        bool bAttach;
        bool bNeedsReset;
    };
};

// src: PC_PDB_2019 (BGSInventoryList)
class BGSInventoryList
{
public:
    static bool StandardObjectCompareCallbackFn(TESBoundObject* apObj1, TESBoundObject* apObj2);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompare, BGSInventoryItem::StackDataWriteFunctor& arWrite, bool (*apObjCompFn)(TESBoundObject*, TESBoundObject*), bool abAllStacks);
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

extern const char DAT_142da7ed8[];
extern const char DAT_142da7f10[];

void FUN_141403730(TESObjectREFR* apContainer, TESBoundObject* apObject, bool abNeedsReset);

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
} // namespace GameScript

// GameScript::`anonymous namespace'::ModifyInventoryItemMod
// src: PC_PDB_2019 0x1414038b0
bool FUN_1414038b0(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apContainer, TESForm* apBaseObject, BGSMod::Attachment::Mod* apMod, bool abAttach)
{
    TESBoundObject* ptemp = (apBaseObject && apBaseObject->IsBoundObject()) ? reinterpret_cast<TESBoundObject*>(apBaseObject) : 0;
    bool bsuccess = false;
    if (!ptemp)
    {
        GameScript::LogFormError(apBaseObject, "is not a valid inventory item", apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
    }
    else
    {
        unsigned int uiCount = apContainer->GetInventoryObjectCount(ptemp);
        if (uiCount == 0)
        {
            char sbuffer[1024];
            FormatTextBuffer(sbuffer, sizeof(sbuffer), DAT_142da7ed8, apBaseObject->GetFullName(), apBaseObject->GetFormID());
            GameScript::LogFormError(reinterpret_cast<TESForm*>(apContainer), sbuffer, apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
        }
        else if (uiCount > 1)
        {
            char sbuffer[1024];
            FormatTextBuffer(sbuffer, sizeof(sbuffer), DAT_142da7f10, apBaseObject->GetFullName(), apBaseObject->GetFormID());
            GameScript::LogFormError(reinterpret_cast<TESForm*>(apContainer), sbuffer, apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
        }
        else
        {
            BGSInventoryItem::CheckStackIDFunctor compareFunc(0);
            int cRank = 0xff;
            if (abAttach)
                cRank = 0;
            BGSInventoryItem::ModifyModDataFunctor recreateFunc(apMod, cRank, abAttach, &bsuccess);
            bsuccess = true;
            apContainer->FindAndWriteStackDataForInventoryItem(ptemp, compareFunc, recreateFunc, BGSInventoryList::StandardObjectCompareCallbackFn, false);
            FUN_141403730(apContainer, ptemp, recreateFunc.bNeedsReset);
        }
    }
    return bsuccess;
}
}   // namespace f4m_1414038b0

// @f4 0x141403a70
namespace f4m_141403a70 {
extern char DAT_142da6e10[];
extern unsigned char DAT_142d11060[];
void FUN_1403fb460(void*, void*, void*, unsigned int);
void FUN_141403730(void*, void*, unsigned int);

struct CompareFunctor
{
    void* vftable;
    unsigned short uniqueID;
};

struct RecreateFunctor
{
    void* vftable;
    uint8_t m8;
    uint8_t m9;
    uint8_t pada[0x6];
    void* mod;
    void* m18;
    bool* outSuccess;
    uint8_t attachIndex;
    uint8_t attach;
    uint8_t success;
};

bool FUN_141403a70(void* apContainer, unsigned short ausUniqueID, void* apMod, unsigned char aucAttachIndex, bool abAttach)
{
    CompareFunctor compareFunc;
    RecreateFunctor recreateFunc;
    bool bsuccess;

    recreateFunc.m8 = 1;
    recreateFunc.m9 = 0;
    recreateFunc.mod = apMod;
    recreateFunc.attachIndex = aucAttachIndex;
    recreateFunc.m18 = 0;
    compareFunc.vftable = DAT_142da6e10;
    recreateFunc.vftable = DAT_142d11060;
    compareFunc.uniqueID = ausUniqueID;
    recreateFunc.outSuccess = &bsuccess;
    recreateFunc.success = 0;
    bsuccess = true;
    recreateFunc.attach = abAttach;
    FUN_1403fb460(apContainer, &compareFunc, &recreateFunc, 0);
    FUN_141403730(apContainer, recreateFunc.m18, recreateFunc.success);
    return bsuccess;
}
}   // namespace f4m_141403a70

// @f4 0x141403bf0
namespace f4m_141403bf0 {
void FUN_1414038b0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void FUN_141403bf0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_1414038b0(auiArg0, auiArg1, auiArg2, auiArg3, auiArg4, 1);
}
}   // namespace f4m_141403bf0

// @f4 0x141403d70
namespace f4m_141403d70 {
extern "C" bool FUN_140153cc0(void* self);
extern "C" void FUN_141403c20(void* self, void* other);
extern "C" void FUN_141359110(void* self, const char* msg, void* a, uint32_t b, uint32_t c);
extern "C" char DAT_142da7f68;

extern "C" void FUN_141403d70(void* self, uint32_t edx, void* r8, void* r9)
{
    if (r9 != nullptr) {
        if (FUN_140153cc0(r8)) {
            FUN_141403c20(r9, r8);
        } else {
            FUN_141359110(r8, &DAT_142da7f68, self, edx, 2);
        }
    } else {
        FUN_141359110(r8, "cannot be attached to a None reference", self, edx, 2);
    }
}
}   // namespace f4m_141403d70

// @f4 0x141403f20
namespace f4m_141403f20 {
char* FUN_14047fcc0(char*);
void FUN_141359110(char*, const char*, char*, uint32_t, uint32_t);
bool FUN_1400dea70(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_141403f20(char* arg0, uint32_t arg1, char* arg2)
{
    char* result1 = FUN_14047fcc0(arg2);
    if (result1 != 0) {
        return FUN_1400dea70(result1);
    }
    FUN_141359110(arg2, "is not a marker", arg0, arg1, 0x2);
    return false;
}
}   // namespace f4m_141403f20

// @f4 0x141403f90
namespace f4m_141403f90 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1401f6290(void*, void*, void*);

void FUN_141403f90(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1401f6290(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141403f90

// @f4 0x141403fa0
namespace f4m_141403fa0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* initState) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// A handle to a reference.
struct ObjectRefHandle {
    uint32_t value;
};

class TESObjectREFR {
public:
    ObjectRefHandle FUN_140411410() throw();
};

// The script machine; counted, with the count after the virtual table.
class VirtualMachine {
public:
    virtual ~VirtualMachine() throw();

    long refCount;
};

// Holds one reference to the script machine.
struct MachinePointer {
    MachinePointer(VirtualMachine* machine) throw() : machine(machine)
    {
        if (this->machine) {
            _InterlockedIncrement(&this->machine->refCount);
        }
    }

    VirtualMachine* machine;
};

// Something the game runs later on behalf of a script stack; counted and deleted through its virtual destructor.
class __declspec(novtable) StackFunctor {
public:
    StackFunctor(uint32_t stackId) throw() : refCount(0), stackId(stackId) {}
    virtual ~StackFunctor() throw();

    void* operator new(size_t size) throw() { return GetMemoryManager()->Allocate(size, 0, false); }

    long refCount;
    uint32_t stackId;
};

// The virtual function table of the functor that clears a reference's destruction. That class lives in an unnamed
// namespace in the game (GameScript, ClearDestructionFunctor), so its table is referred to by address here.
extern const void* const DAT_142da7c68[];

// Stands for the unnamed class's own table: sets it where the compiler would.
class __declspec(novtable) ClearDestructionTable : public StackFunctor {
public:
    ClearDestructionTable(uint32_t stackId) throw() : StackFunctor(stackId)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142da7c68;
    }
};

// Clears the destruction of a reference when it is run.
class __declspec(novtable) ClearDestructionFunctor : public ClearDestructionTable {
public:
    ClearDestructionFunctor(const ObjectRefHandle& handle, VirtualMachine* machine, uint32_t stackId) throw()
        : ClearDestructionTable(stackId), handle(handle), machine(machine)
    {
    }

    ObjectRefHandle handle;
    MachinePointer machine;
};

// Holds one reference to a functor.
struct FunctorPointer {
    FunctorPointer(StackFunctor* functor) throw() : functor(functor)
    {
        if (this->functor) {
            _InterlockedIncrement(&this->functor->refCount);
        }
    }
    ~FunctorPointer() throw()
    {
        StackFunctor* current = functor;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }

    StackFunctor* functor;
};

struct GameMachine;
bool FUN_141373170(GameMachine* game, FunctorPointer* functor) throw();
extern GameMachine* DAT_1458d3308;

// Script function: queues clearing the destruction of the reference; true when it was queued.
bool FUN_141403fa0(VirtualMachine* machine, uint32_t stackId, TESObjectREFR* reference)
{
    FunctorPointer functor(new ClearDestructionFunctor(reference->FUN_140411410(), machine, stackId));
    return FUN_141373170(DAT_1458d3308, &functor);
}
}   // namespace f4m_141403fa0
