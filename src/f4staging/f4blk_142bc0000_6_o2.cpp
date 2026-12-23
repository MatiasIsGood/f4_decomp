// src/f4staging/f4blk_142bc0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bc6040
namespace f4m_142bc6040 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 30 reference-counted pointers; FUN_142bc6040 is its atexit destructor.
extern NiPointer<NiRefObject> DAT_145a5d660[30];

void FUN_142bc6040()
{
	NiPointer<NiRefObject>* element = DAT_145a5d660 + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bc6040

// @f4 0x142bc6090
namespace f4m_142bc6090 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 30 reference-counted pointers; FUN_142bc6090 is its atexit destructor.
extern NiPointer<NiRefObject> DAT_145a5daa0[30];

void FUN_142bc6090()
{
	NiPointer<NiRefObject>* element = DAT_145a5daa0 + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bc6090

// @f4 0x142bc60e0
namespace f4m_142bc60e0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 30 reference-counted pointers; FUN_142bc60e0 is its atexit destructor.
extern NiPointer<NiRefObject> DAT_145a5d570[30];

void FUN_142bc60e0()
{
	NiPointer<NiRefObject>* element = DAT_145a5d570 + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bc60e0

// @f4 0x142bc6130
namespace f4m_142bc6130 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 30 reference-counted pointers; FUN_142bc6130 is its atexit destructor.
extern NiPointer<NiRefObject> DAT_145a5db90[30];

void FUN_142bc6130()
{
	NiPointer<NiRefObject>* element = DAT_145a5db90 + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bc6130

// @f4 0x142bc6180
namespace f4m_142bc6180 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145a5e3a0;

void FUN_142bc6180()
{
    DAT_145a5e3a0 = &DAT_142c69048;
}
}   // namespace f4m_142bc6180

// @f4 0x142bc6190
namespace f4m_142bc6190 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145a5e3b0;

void FUN_142bc6190()
{
    DAT_145a5e3b0 = &DAT_142c69048;
}
}   // namespace f4m_142bc6190

// @f4 0x142bc61a0
namespace f4m_142bc61a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5e380;
void FUN_141b41e60(void *object);

void FUN_142bc61a0() { FUN_141b41e60(&DAT_145a5e380); }
}   // namespace f4m_142bc61a0

// @f4 0x142bc61b0
namespace f4m_142bc61b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5e390;
void FUN_141b41e60(void *object);

void FUN_142bc61b0() { FUN_141b41e60(&DAT_145a5e390); }
}   // namespace f4m_142bc61b0

// @f4 0x142bc61c0
namespace f4m_142bc61c0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc61c0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc61c0

// @f4 0x142bc6220
namespace f4m_142bc6220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6220()
{
}
}   // namespace f4m_142bc6220

// @f4 0x142bc6230
namespace f4m_142bc6230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6230()
{
}
}   // namespace f4m_142bc6230

// @f4 0x142bc6240
namespace f4m_142bc6240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6240()
{
}
}   // namespace f4m_142bc6240

// @f4 0x142bc6250
namespace f4m_142bc6250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6250()
{
}
}   // namespace f4m_142bc6250

// @f4 0x142bc6260
namespace f4m_142bc6260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6260()
{
}
}   // namespace f4m_142bc6260

// @f4 0x142bc6270
namespace f4m_142bc6270 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc6270() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc6270

// @f4 0x142bc62d0
namespace f4m_142bc62d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc62d0()
{
}
}   // namespace f4m_142bc62d0

// @f4 0x142bc62e0
namespace f4m_142bc62e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc62e0()
{
}
}   // namespace f4m_142bc62e0

// @f4 0x142bc62f0
namespace f4m_142bc62f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc62f0()
{
}
}   // namespace f4m_142bc62f0

// @f4 0x142bc6300
namespace f4m_142bc6300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6300()
{
}
}   // namespace f4m_142bc6300

// @f4 0x142bc6310
namespace f4m_142bc6310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5f4a8;
void FUN_1409c7df0(void *object);

void FUN_142bc6310() { FUN_1409c7df0(&DAT_145a5f4a8); }
}   // namespace f4m_142bc6310

// @f4 0x142bc6320
namespace f4m_142bc6320 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d10d28;
extern void* DAT_143758570;

void FUN_142bc6320()
{
    DAT_143758570 = &DAT_142d10d28;
}
}   // namespace f4m_142bc6320

// @f4 0x142bc6330
namespace f4m_142bc6330 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bc6330()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc6330

// @f4 0x142bc6390
namespace f4m_142bc6390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6390()
{
}
}   // namespace f4m_142bc6390

// @f4 0x142bc63a0
namespace f4m_142bc63a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc63a0()
{
}
}   // namespace f4m_142bc63a0

// @f4 0x142bc63b0
namespace f4m_142bc63b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc63b0()
{
}
}   // namespace f4m_142bc63b0

// @f4 0x142bc63c0
namespace f4m_142bc63c0 {
class FUN_142bc63c0_Counter {
public:
    virtual void Unknown00();
    virtual void Destroy();
    uint32_t refCount;
};

struct FUN_142bc63c0_Slot {
    FUN_142bc63c0_Counter* object;
    void* reserved;
};

extern FUN_142bc63c0_Slot DAT_1458cd038[1];

// Exit-time destructor of a global array of two million smart pointers, released from the last element to the first.
void FUN_142bc63c0()
{
    int index = 0x1fffff;
    FUN_142bc63c0_Slot* slot = DAT_1458cd038;
    do {
        --slot;
        FUN_142bc63c0_Counter* object = slot->object;
        if (object && (_InterlockedDecrement((long*)&object->refCount) & 0x3ff) == 0) {
            object->Destroy();
        }
    } while (--index >= 0);
}
}   // namespace f4m_142bc63c0

// @f4 0x142bc6420
namespace f4m_142bc6420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6420()
{
}
}   // namespace f4m_142bc6420

// @f4 0x142bc6430
namespace f4m_142bc6430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6430()
{
}
}   // namespace f4m_142bc6430

// @f4 0x142bc6440
namespace f4m_142bc6440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6440()
{
}
}   // namespace f4m_142bc6440

// @f4 0x142bc6450
namespace f4m_142bc6450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6450()
{
}
}   // namespace f4m_142bc6450

// @f4 0x142bc6460
namespace f4m_142bc6460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6460()
{
}
}   // namespace f4m_142bc6460

// @f4 0x142bc6470
namespace f4m_142bc6470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6470()
{
}
}   // namespace f4m_142bc6470

// @f4 0x142bc6480
namespace f4m_142bc6480 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d11070[];
extern unsigned char DAT_142d11210[];
extern unsigned char DAT_142d11228[];
extern void* DAT_1437589f0;
extern void* DAT_1437589f8;
extern void* DAT_143758a00;

void* FUN_142bc6480()
{
    DAT_143758a00 = DAT_142d11228;
    DAT_1437589f8 = DAT_142d11210;
    DAT_1437589f0 = DAT_142d11070;
    return DAT_142d11070;
}
}   // namespace f4m_142bc6480

// @f4 0x142bc64b0
namespace f4m_142bc64b0 {
extern void* DAT_143758940;
extern void* DAT_142d110c0[];
extern void* DAT_142c4df38[];
void FUN_140d3e590(void* apThis);

void FUN_142bc64b0()
{
	DAT_143758940 = DAT_142d110c0;
	FUN_140d3e590(&DAT_143758940);
	DAT_143758940 = DAT_142c4df38;
}
}   // namespace f4m_142bc64b0

// @f4 0x142bc64f0
namespace f4m_142bc64f0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "bPreloadPAEnter:GamePlay".
extern SettingT<INISettingCollection> DAT_143758910;

// Exit-time destructor of the INI setting "bPreloadPAEnter:GamePlay".  src: STRING "bPreloadPAEnter:GamePlay" (the setting's key)
void DestroyINISetting_bPreloadPAEnter_GamePlay()
{
    DAT_143758910.~SettingT();
}
}   // namespace f4m_142bc64f0

// @f4 0x142bc6530
namespace f4m_142bc6530 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "bPreloadPAExit:GamePlay".
extern SettingT<INISettingCollection> DAT_143758928;

// Exit-time destructor of the INI setting "bPreloadPAExit:GamePlay".  src: STRING "bPreloadPAExit:GamePlay" (the setting's key)
void DestroyINISetting_bPreloadPAExit_GamePlay()
{
    DAT_143758928.~SettingT();
}
}   // namespace f4m_142bc6530

// @f4 0x142bc6570
namespace f4m_142bc6570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5f650;
void FUN_141b41e60(void *object);

void FUN_142bc6570() { FUN_141b41e60(&DAT_145a5f650); }
}   // namespace f4m_142bc6570

// @f4 0x142bc6580
namespace f4m_142bc6580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5f660;
void FUN_141b41e60(void *object);

void FUN_142bc6580() { FUN_141b41e60(&DAT_145a5f660); }
}   // namespace f4m_142bc6580

// @f4 0x142bc6590
namespace f4m_142bc6590 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fPowerArmorLimbArmorBase".
extern SettingT<GameSettingCollection> DAT_143758990;

// Exit-time destructor of the game setting "fPowerArmorLimbArmorBase".  src: STRING "fPowerArmorLimbArmorBase" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbArmorBase()
{
    DAT_143758990.~SettingT();
}
}   // namespace f4m_142bc6590

// @f4 0x142bc65d0
namespace f4m_142bc65d0 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fPowerArmorLimbArmorDmgReductionExp".
extern SettingT<GameSettingCollection> DAT_1437589a8;

// Exit-time destructor of the game setting "fPowerArmorLimbArmorDmgReductionExp".  src: STRING "fPowerArmorLimbArmorDmgReductionExp" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbArmorDmgReductionExp()
{
    DAT_1437589a8.~SettingT();
}
}   // namespace f4m_142bc65d0

// @f4 0x142bc6610
namespace f4m_142bc6610 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fPowerArmorLimbArmorFactor".
extern SettingT<GameSettingCollection> DAT_143758978;

// Exit-time destructor of the game setting "fPowerArmorLimbArmorFactor".  src: STRING "fPowerArmorLimbArmorFactor" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbArmorFactor()
{
    DAT_143758978.~SettingT();
}
}   // namespace f4m_142bc6610

// @f4 0x142bc6650
namespace f4m_142bc6650 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fPowerArmorLimbDamageBase".
extern SettingT<GameSettingCollection> DAT_143758960;

// Exit-time destructor of the game setting "fPowerArmorLimbDamageBase".  src: STRING "fPowerArmorLimbDamageBase" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbDamageBase()
{
    DAT_143758960.~SettingT();
}
}   // namespace f4m_142bc6650

// @f4 0x142bc6690
namespace f4m_142bc6690 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fPowerArmorLimbDamageFactor".
extern SettingT<GameSettingCollection> DAT_143758948;

// Exit-time destructor of the game setting "fPowerArmorLimbDamageFactor".  src: STRING "fPowerArmorLimbDamageFactor" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbDamageFactor()
{
    DAT_143758948.~SettingT();
}
}   // namespace f4m_142bc6690

// @f4 0x142bc66d0
namespace f4m_142bc66d0 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fPowerArmorLimbMaxDamageReduction".
extern SettingT<GameSettingCollection> DAT_1437589d8;

// Exit-time destructor of the game setting "fPowerArmorLimbMaxDamageReduction".  src: STRING "fPowerArmorLimbMaxDamageReduction" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbMaxDamageReduction()
{
    DAT_1437589d8.~SettingT();
}
}   // namespace f4m_142bc66d0

// @f4 0x142bc6710
namespace f4m_142bc6710 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fPowerArmorLimbMinDamageReduction".
extern SettingT<GameSettingCollection> DAT_1437589c0;

// Exit-time destructor of the game setting "fPowerArmorLimbMinDamageReduction".  src: STRING "fPowerArmorLimbMinDamageReduction" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbMinDamageReduction()
{
    DAT_1437589c0.~SettingT();
}
}   // namespace f4m_142bc6710

// @f4 0x142bc6750
namespace f4m_142bc6750 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc6750() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc6750

// @f4 0x142bc67b0
namespace f4m_142bc67b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc67b0()
{
}
}   // namespace f4m_142bc67b0

// @f4 0x142bc67c0
namespace f4m_142bc67c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc67c0()
{
}
}   // namespace f4m_142bc67c0

// @f4 0x142bc67d0
namespace f4m_142bc67d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc67d0()
{
}
}   // namespace f4m_142bc67d0

// @f4 0x142bc67e0
namespace f4m_142bc67e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc67e0()
{
}
}   // namespace f4m_142bc67e0

// @f4 0x142bc67f0
namespace f4m_142bc67f0 {
namespace VATSEvents { struct ModeChange; }
class VATSCommand;

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class VATSFaceEmotionManager :
    public BSTEventSink<VATSEvents::ModeChange>,
    public BSTEventSink<VATSCommand>
{
};
extern VATSFaceEmotionManager DAT_143758c28;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void FUN_142bc67f0()
{
    DAT_143758c28.VATSFaceEmotionManager::~VATSFaceEmotionManager();
}
}   // namespace f4m_142bc67f0

// @f4 0x142bc6810
namespace f4m_142bc6810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5f6a0;
void FUN_141b41e60(void *object);

void FUN_142bc6810() { FUN_141b41e60(&DAT_145a5f6a0); }
}   // namespace f4m_142bc6810

// @f4 0x142bc6820
namespace f4m_142bc6820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5f698;
void FUN_141b41e60(void *object);

void FUN_142bc6820() { FUN_141b41e60(&DAT_145a5f698); }
}   // namespace f4m_142bc6820

// @f4 0x142bc6830
namespace f4m_142bc6830 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bc6830()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc6830

// @f4 0x142bc6890
namespace f4m_142bc6890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6890()
{
}
}   // namespace f4m_142bc6890

// @f4 0x142bc68a0
namespace f4m_142bc68a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc68a0()
{
}
}   // namespace f4m_142bc68a0

// @f4 0x142bc68b0
namespace f4m_142bc68b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc68b0()
{
}
}   // namespace f4m_142bc68b0

// @f4 0x142bc68c0
namespace f4m_142bc68c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc68c0()
{
}
}   // namespace f4m_142bc68c0

// @f4 0x142bc68d0
namespace f4m_142bc68d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc68d0()
{
}
}   // namespace f4m_142bc68d0

// @f4 0x142bc68e0
namespace f4m_142bc68e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc68e0()
{
}
}   // namespace f4m_142bc68e0

// @f4 0x142bc6ab0
namespace f4m_142bc6ab0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "fMaxActivateHeadingDiff:Interface".
extern SettingT<INISettingCollection> DAT_143758e30;

// Exit-time destructor of the INI setting "fMaxActivateHeadingDiff:Interface".  src: STRING "fMaxActivateHeadingDiff:Interface" (the setting's key)
void DestroyINISetting_fMaxActivateHeadingDiff_Interface()
{
    DAT_143758e30.~SettingT();
}
}   // namespace f4m_142bc6ab0

// @f4 0x142bc6af0
namespace f4m_142bc6af0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "fMinTerminalActivateDotProduct:Gameplay".
extern SettingT<INISettingCollection> DAT_143758e60;

// Exit-time destructor of the INI setting "fMinTerminalActivateDotProduct:Gameplay".  src: STRING "fMinTerminalActivateDotProduct:Gameplay" (the setting's key)
void DestroyINISetting_fMinTerminalActivateDotProduct_Gameplay()
{
    DAT_143758e60.~SettingT();
}
}   // namespace f4m_142bc6af0

// @f4 0x142bc6c30
namespace f4m_142bc6c30 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc6c30() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc6c30

// @f4 0x142bc6c90
namespace f4m_142bc6c90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6c90()
{
}
}   // namespace f4m_142bc6c90

// @f4 0x142bc6ca0
namespace f4m_142bc6ca0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6ca0()
{
}
}   // namespace f4m_142bc6ca0

// @f4 0x142bc6cb0
namespace f4m_142bc6cb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6cb0()
{
}
}   // namespace f4m_142bc6cb0

// @f4 0x142bc6cc0
namespace f4m_142bc6cc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc6cc0()
{
}
}   // namespace f4m_142bc6cc0

// @f4 0x142bc6dd0
namespace f4m_142bc6dd0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc6dd0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc6dd0

// @f4 0x142bc6e70
namespace f4m_142bc6e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5f980;
void FUN_140d069d0(void *object);

void FUN_142bc6e70() { FUN_140d069d0(&DAT_145a5f980); }
}   // namespace f4m_142bc6e70

// @f4 0x142bc6e80
namespace f4m_142bc6e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143759a68;
void FUN_1409f2c20(void *object);

void FUN_142bc6e80() { FUN_1409f2c20(&DAT_143759a68); }
}   // namespace f4m_142bc6e80

// @f4 0x142bc6e90
namespace f4m_142bc6e90 {
extern BSTArrayHeapAllocator DAT_145a5f910;
extern BSTArrayBase DAT_145a5f920;

void FUN_140389b80(BSTArrayHeapAllocator* allocator, uint32_t firstIndex, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Clears the global heap-backed array, then rebuilds its bookkeeping and releases the allocator.
void FUN_142bc6e90()
{
    if (DAT_145a5f910.data) {
        FUN_140389b80(&DAT_145a5f910, 0, DAT_145a5f920.size);
        DAT_145a5f910.Deallocate();
        DAT_145a5f920.size = 0;
    }
    FUN_141b10fc0(&DAT_145a5f920);
    FUN_141b11250(&DAT_145a5f910);
}
}   // namespace f4m_142bc6e90

// @f4 0x142bc6ef0
namespace f4m_142bc6ef0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a5f928;
void FUN_140389b80(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bc6ef0()
{
    if (DAT_145a5f928.heap.data) {
        FUN_140389b80(&DAT_145a5f928, 0, DAT_145a5f928.base.size);
        DAT_145a5f928.heap.Deallocate();
        DAT_145a5f928.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a5f928.base);
    FUN_141b11250(&DAT_145a5f928.heap);
}
}   // namespace f4m_142bc6ef0

// @f4 0x142bc6f50
namespace f4m_142bc6f50 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a5f958;
void FUN_140389b80(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bc6f50()
{
    if (DAT_145a5f958.heap.data) {
        FUN_140389b80(&DAT_145a5f958, 0, DAT_145a5f958.base.size);
        DAT_145a5f958.heap.Deallocate();
        DAT_145a5f958.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a5f958.base);
    FUN_141b11250(&DAT_145a5f958.heap);
}
}   // namespace f4m_142bc6f50

// @f4 0x142bc6fb0
namespace f4m_142bc6fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143759af8;
void FUN_1409f2ce0(void *object);

void FUN_142bc6fb0() { FUN_1409f2ce0(&DAT_143759af8); }
}   // namespace f4m_142bc6fb0

// @f4 0x142bc6fc0
namespace f4m_142bc6fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143759b40;
void FUN_1409f2e60(void *object);

void FUN_142bc6fc0() { FUN_1409f2e60(&DAT_143759b40); }
}   // namespace f4m_142bc6fc0

// @f4 0x142bc6fd0
namespace f4m_142bc6fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5fa10;
void FUN_141b41e60(void *object);

void FUN_142bc6fd0() { FUN_141b41e60(&DAT_145a5fa10); }
}   // namespace f4m_142bc6fd0

// @f4 0x142bc6fe0
namespace f4m_142bc6fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5fa20;
void FUN_141b41e60(void *object);

void FUN_142bc6fe0() { FUN_141b41e60(&DAT_145a5fa20); }
}   // namespace f4m_142bc6fe0

// @f4 0x142bc6ff0
namespace f4m_142bc6ff0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a5f9d0;
void FUN_1409f4ca0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bc6ff0()
{
    if (DAT_145a5f9d0.heap.data) {
        FUN_1409f4ca0(&DAT_145a5f9d0, 0, DAT_145a5f9d0.base.size);
        DAT_145a5f9d0.heap.Deallocate();
        DAT_145a5f9d0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a5f9d0.base);
    FUN_141b11250(&DAT_145a5f9d0.heap);
}
}   // namespace f4m_142bc6ff0
