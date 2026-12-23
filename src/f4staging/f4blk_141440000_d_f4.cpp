// src/f4staging/f4blk_141440000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14144d480
namespace f4m_14144d480 {
class NiAVObject;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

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

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);

    template <class T> void PostErrorToLogger(const T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
};
} // namespace BSScript

// src: PC_PDB_2019 (TESForm, TESObjectREFR vtable slots)
class TESForm
{
public:
    virtual void Unk000();  // 0x0
    virtual void Unk008();  // 0x8
    virtual void Unk010();  // 0x10
    virtual void Unk018();  // 0x18
    virtual void Unk020();  // 0x20
    virtual void Unk028();  // 0x28
    virtual void CopyComponent();  // 0x30
    virtual void InitializeData();  // 0x38
    virtual void ClearData();  // 0x40
    virtual void Load();  // 0x48
    virtual void Unk050();  // 0x50
    virtual void LoadEdit();  // 0x58
    virtual void Unk060();  // 0x60
    virtual void AddChange();  // 0x68
    virtual void Unk070();  // 0x70
    virtual void Unk078();  // 0x78
    virtual void CheckSaveGame();  // 0x80
    virtual void SaveGame();  // 0x88
    virtual void LoadGame();  // 0x90
    virtual void InitLoadGame();  // 0x98
    virtual void FinishLoadGame();  // 0xa0
    virtual void Revert();  // 0xa8
    virtual void InitItemImpl();  // 0xb0
    virtual void TESForm_GetLastSourceFile();  // 0xb8
    virtual void GetFile();  // 0xc0
    virtual void Unk0C8();  // 0xc8
    virtual void GetFormDetailedString();  // 0xd0
    virtual void Unk0D8();  // 0xd8
    virtual void Unk0E0();  // 0xe0
    virtual void Unk0E8();  // 0xe8
    virtual void Unk0F0();  // 0xf0
    virtual void Unk0F8();  // 0xf8
    virtual void Unk100();  // 0x100
    virtual void IsFlagged();  // 0x108
    virtual void GetObstacle();  // 0x110
    virtual void Unk118();  // 0x118
    virtual void Unk120();  // 0x120
    virtual void Unk128();  // 0x128
    virtual void SetOnLocalMap();  // 0x130
    virtual void Unk138();  // 0x138
    virtual void SetDelete();  // 0x140
    virtual void SetAltered();  // 0x148
    virtual void Unk150();  // 0x150
    virtual void Unk158();  // 0x158
    virtual void Unk160();  // 0x160
    virtual void Unk168();  // 0x168
    virtual void Unk170();  // 0x170
    virtual void Unk178();  // 0x178
    virtual void Unk180();  // 0x180
    virtual void IsWater();  // 0x188
    virtual void Unk190();  // 0x190
    virtual void Unk198();  // 0x198
    virtual void Unk1A0();  // 0x1a0
    virtual void GetTextForParsedSubTag();  // 0x1a8
    virtual void Copy();  // 0x1b0
    virtual void BelongsInGroup();  // 0x1b8
    virtual void Unk1C0();  // 0x1c0
    virtual void Unk1C8();  // 0x1c8
    virtual void Unk1D0();  // 0x1d0
    virtual void Unk1D8();  // 0x1d8
    virtual void Unk1E0();  // 0x1e0
    virtual void Unk1E8();  // 0x1e8
    virtual void Unk1F0();  // 0x1f0
    virtual void Unk1F8();  // 0x1f8
    virtual void Unk200();  // 0x200
    virtual void SetFormID();  // 0x208
    virtual void Unk210();  // 0x210
    virtual void Unk218();  // 0x218
    virtual void Unk220();  // 0x220
    virtual void Unk228();  // 0x228
    virtual void Unk230();  // 0x230
    virtual void Unk238();  // 0x238
    virtual void Unk240();  // 0x240
    virtual void Unk248();  // 0x248
    virtual void Predestroy();  // 0x250
    virtual void Unk258();  // 0x258
    virtual void GetEditorLocation();  // 0x260
    virtual void Unk268();  // 0x268
    virtual void Unk270();  // 0x270
    virtual void Unk278();  // 0x278
    virtual void Update3DPosition();  // 0x280
    virtual void UpdateSoundCallBack();  // 0x288
    virtual void Unk290();  // 0x290
    virtual void Unk298();  // 0x298
    virtual void Unk2A0();  // 0x2a0
    virtual void Unk2A8();  // 0x2a8
    virtual void Unk2B0();  // 0x2b0
    virtual void GetExtraValue();  // 0x2b8
    virtual void Unk2C0();  // 0x2c0
    virtual void Unk2C8();  // 0x2c8
    virtual void Unk2D0();  // 0x2d0
    virtual void Unk2D8();  // 0x2d8
    virtual void Unk2E0();  // 0x2e0
    virtual void Unk2E8();  // 0x2e8
    virtual void UpdateInDialogue();  // 0x2f0
    virtual void Unk2F8();  // 0x2f8
    virtual void Unk300();  // 0x300
    virtual void StopCurrentDialogue();  // 0x308
    virtual void FadeCurrentDialogue();  // 0x310
    virtual void Unk318();  // 0x318
    virtual void Unk320();  // 0x320
    virtual void SetActorCause();  // 0x328
    virtual void Unk330();  // 0x330
    virtual void GetActorWidthOrRefDiameter();  // 0x338
    virtual void GetActorHeightOrRefBound();  // 0x340
    virtual void Unk348();  // 0x348
    virtual void Unk350();  // 0x350
    virtual void SetStartingPosition();  // 0x358
    virtual void UpdateRefLight();  // 0x360
    virtual void RemoveItem();  // 0x368
    virtual void Unk370();  // 0x370
    virtual void Unk378();  // 0x378
    virtual void Unk380();  // 0x380
    virtual void Unk388();  // 0x388
    virtual void DispatchToOptionalChild();  // 0x390
    virtual void SendContainerChangedEvent();  // 0x398
    virtual void Unk3A0();  // 0x3a0
    virtual void RemoveAllObjectsWorn();  // 0x3a8
    virtual void PostRemoveWornObject();  // 0x3b0
    virtual void Unk3B8();  // 0x3b8
    virtual void Unk3C0();  // 0x3c0
    virtual void Unk3C8();  // 0x3c8
    virtual void AddObjecttoContainer();  // 0x3d0
    virtual void GetLookingAtLocation();  // 0x3d8
    virtual void GetMagicCaster();  // 0x3e0
    virtual void GetMagicTarget();  // 0x3e8
    virtual void Unk3F0();  // 0x3f0
    virtual void Unk3F8();  // 0x3f8
    virtual void Unk400();  // 0x400
    virtual void Unk408();  // 0x408
    virtual void Unk410();  // 0x410
    virtual void Unk418();  // 0x418
    virtual void DetachHavok();  // 0x420
    virtual void InitHavok();  // 0x428
    virtual void Load3D();  // 0x430
    virtual void Release3DRelatedData();  // 0x438
    virtual void Set3D();  // 0x440
    virtual void ShouldBackgroundClone();  // 0x448
    virtual void Unk450();  // 0x450
    virtual void Unk458();  // 0x458
    virtual NiAVObject* Get3D() const;  // 0x460

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    char pad020[0xb0];
    NiPoint3 kLocation;
};

// src: PC_PDB_2019 (BSISoundDescriptor)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// src: PC_PDB_2019 (BGSSoundDescriptorForm)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
public:
    void* pImpl;
};

// src: PC_PDB_2019 (BSSoundHandle)
class BSSoundHandle
{
public:
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}
    void SetObjectToFollow(NiAVObject* apObject);
    bool Play();

    unsigned int uiSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& arPosition) const;
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra);
};

BSAudioManager* FUN_141ac9a70();

namespace TESAudio
{
bool SoundDistanceTest(const BGSSoundDescriptorForm& arDescriptor, const TESObjectREFR& arRef, const NiPoint3* apPosition);
}

extern bool DAT_143822a70;

namespace GameScript
{
// src: PC_PDB_2019 0x14144d480
unsigned int mem_Sound_Play(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSSoundDescriptorForm* apSelf, TESObjectREFR* arg1)
{
    if (arg1)
    {
        NiAVObject* p3D = arg1->Get3D();
        if (p3D)
        {
            if (DAT_143822a70 && TESAudio::SoundDistanceTest(*apSelf, *arg1, 0))
            {
                float fDistance = FUN_141ac9a70()->GetListenerDistance(arg1->kLocation);
                BSSoundHandle hsoundHandle;
                FUN_141ac9a70()->GetSoundHandle(hsoundHandle, *static_cast<BSISoundDescriptor*>(apSelf), fDistance, 0x10, 0);
                hsoundHandle.SetObjectToFollow(p3D);
                if (hsoundHandle.Play())
                    return hsoundHandle.uiSoundID;
            }
        }
        else
        {
            apVM->PostErrorToLogger("Object reference has no 3D", auiStackID, BSScript::ErrorLogger::kError);
        }
        return 0;
    }
    apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot play a sound from a None object"), auiStackID, BSScript::ErrorLogger::kError);
    return 0;
}
} // namespace GameScript
}   // namespace f4m_14144d480

// @f4 0x14144df30
namespace f4m_14144df30 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_14144df30
{
	int m_savedState;

	ScriptStateScope_14144df30()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_14144df30
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_14144df30() {}
	explicit ScriptTypeInfo_14144df30(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_14144df30 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_14144df30
{
	virtual ~ScriptObjectTypeInfo_14144df30();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_14144df30
{
	ScriptObjectTypeInfo_14144df30* m_object;

	ScriptObjectTypePtr_14144df30() : m_object(0) {}
	~ScriptObjectTypePtr_14144df30()
	{
		ScriptObjectTypeInfo_14144df30* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_14144df30
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_14144df30& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_14144df30
{
	void* m_name;
	ScriptTypeInfo_14144df30 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_14144df30
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_14144df30 m_returnType;
	ScriptParameter_14144df30* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_14144df30* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142db2318;

static ScriptTypeInfo_14144df30 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_14144df30(a_rawType + 10) : ScriptTypeInfo_14144df30(a_rawType);
}

static ScriptTypeInfo_14144df30 ObjectParameterType(ScriptVirtualMachine_14144df30* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_14144df30 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_14144df30(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VBGSSoundDescriptorForm@@IPEAVTESObjectREFR@@);
// returns raw type 3 (Int), the parameter is an object of form type 0x40.
struct ScriptNativeFunction1_14144df30 : ScriptNativeFunctionBase_14144df30
{
	void* m_callback;

	ScriptNativeFunction1_14144df30* FUN_14144df30(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_14144df30** a_vm);
};

ScriptNativeFunction1_14144df30* ScriptNativeFunction1_14144df30::FUN_14144df30(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_14144df30** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142db2318;
	ScriptStateScope_14144df30 stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_14144df30
