// src/f4staging/f4blk_141c10000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <float.h>
#include "BSFixedString.h"

// @f4 0x141c17490
namespace f4m_141c17490 {
struct Object;
class Type1_0;
class Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
};

class Type2_8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29(unsigned __int64);
};



void FUN_141c17490(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_0* v0 = apThis->p0;
	if (v0)
	{
	v0->V29();
	}
	Type2_8* v1 = apThis->p8;
	if (v1)
	{
	v1->V29(auiArg1);
	}
}
}   // namespace f4m_141c17490

// @f4 0x141c174e0
namespace f4m_141c174e0 {
class DispatchInterface141c174e0_19 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c174e0_26 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c174e0_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c174e0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<DispatchInterface141c174e0_19*>(arg2)->Invoke(value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    reinterpret_cast<DispatchInterface141c174e0_26*>(arg2)->Invoke(value5);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c174e0_40*>(value7)->Invoke(arg1 + 0x19, 1);
    *reinterpret_cast<uint64_t*>(value7 + 0x8) = (*reinterpret_cast<const uint64_t*>(value7 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141c174e0

// @f4 0x141c17540
namespace f4m_141c17540 {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiObject {
public:
    virtual void UnusedSlot0();
    virtual void DeleteThis();
    volatile long refCount;
};

class NiBinaryStream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual size_t Read(void* data, uint32_t size);

    size_t position;
};

class NiStream {
public:
    NiObject* ResolveLinkID();

    char unknown[0x398];
    NiBinaryStream* istr;
};

struct InterpArrayItem {
    NiObject* spInterpolator;
    NiObject* spInterpCtlr;
    void* pBlendInterp;
    uint8_t ucBlendIdx;
    uint8_t ucPriority;

    void LoadBinary(NiStream& kStream);
};

static inline void AssignPointer(NiObject*& slot, NiObject* next)
{
    NiObject* previous = slot;
    if (previous != next) {
        if (next)
            _InterlockedIncrement(&next->refCount);
        slot = next;
        if (previous && AtomicDecrement(&previous->refCount) == 0)
            previous->DeleteThis();
    }
}

// src: PC_PDB_2019 0x141c17540
void InterpArrayItem::LoadBinary(NiStream& kStream)
{
    AssignPointer(spInterpolator, kStream.ResolveLinkID());
    AssignPointer(spInterpCtlr, kStream.ResolveLinkID());
    NiBinaryStream* istr = kStream.istr;
    istr->position += istr->Read(&ucPriority, 1);
}
}   // namespace f4m_141c17540

// @f4 0x141c175f0
namespace f4m_141c175f0 {
// src: PC_PDB_2019 0x141c175f0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

// src: PDB 1.10.155 (member)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (the destructor and slot 31, IsEqual, with its parameter); the slots this function does not call
// are named by their vtable offsets
class NiObject
{
public:
    virtual ~NiObject();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual bool IsEqual(NiObject* pObject);
};

// src: PDB 1.10.155 (base)
class NiInterpolator : public NiObject
{
};

// src: PDB 1.10.155 (base)
class NiInterpController : public NiObject
{
};

class NiBlendInterpolator;

// src: PDB 1.10.155 (the nested InterpArrayItem: members, IsEqual and its parameter)
class NiControllerSequence
{
public:
    class InterpArrayItem
    {
    public:
        bool IsEqual(const InterpArrayItem& kDest);

    private:
        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };
};

// True when kDest holds an equal interpolator and an equal controller (or neither, like this one) at the same priority.
bool NiControllerSequence::InterpArrayItem::IsEqual(const InterpArrayItem& kDest)
{
    // either both have an interpolator or neither does, and two are equal
    if ((m_spInterpolator && !kDest.m_spInterpolator) || (!m_spInterpolator && kDest.m_spInterpolator) ||
        (m_spInterpolator && kDest.m_spInterpolator && !m_spInterpolator->IsEqual(kDest.m_spInterpolator)))
    {
        return false;
    }

    // the same for the controller
    if ((m_spInterpCtlr && !kDest.m_spInterpCtlr) || (!m_spInterpCtlr && kDest.m_spInterpCtlr))
    {
        return false;
    }
    if (m_spInterpCtlr && kDest.m_spInterpCtlr && !m_spInterpCtlr->IsEqual(kDest.m_spInterpCtlr))
    {
        return false;
    }

    if (m_ucPriority != kDest.m_ucPriority)
    {
        return false;
    }

    return true;
}
}   // namespace f4m_141c175f0

// @f4 0x141c17690
namespace f4m_141c17690 {
// One entry of the array walked here: a pointer, a callback object, a result byte and a
// selector byte.
struct Entry {
    void*         field0;    // 0x00: first argument of the virtual call (may be null)
    unsigned __int64 unk08;  // 0x08
    void*         field10;   // 0x10: object whose virtual slot 0x1e0 is called (may be null)
    unsigned char ok18;      // 0x18: result of the virtual call
    unsigned char byte19;    // 0x19: selector byte, 0xff means "use the incoming flag"
    unsigned char unk1a;     // 0x1a
    unsigned char unk1b;     // 0x1b
    unsigned char unk1c;     // 0x1c
    unsigned char unk1d;     // 0x1d
    unsigned char unk1e;     // 0x1e
    unsigned char unk1f;     // 0x1f
};

// Stand-in for the array-owning object.
struct ThisClass {
    unsigned __int64 unk00;   // 0x00
    unsigned __int64 unk08;   // 0x08
    unsigned __int64 unk10;   // 0x10
    unsigned int     count18; // 0x18: number of entries
    unsigned int     unk1c;   // 0x1c
    Entry*           arr20;   // 0x20: entry array
    unsigned __int64 unk28;   // 0x28
    float            f30;     // 0x30: float passed to the virtual call
};

// Stand-in for the object reached through Entry::field10; only slot 0x1e0 is known.
struct SlotHolder {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void vm53();
    virtual void vm54();
    virtual void vm55();
    virtual void vm56();
    virtual void vm57();
    virtual void vm58();
    virtual void vm59();
    virtual bool vm60(void* a, float b, unsigned char c, float d); // 0x1e0
};

extern float DAT_142c48d60;

// Walks the entry array. For every live entry the selector byte picks the index passed to
// the entry's virtual slot 0x1e0; a selector of 0xff falls back to the incoming flag. The
// call result is kept in the entry's own byte.
void FUN_141c17690(ThisClass* self, char flag)
{
    unsigned i = 0;
    if (i < self->count18) {
        float scale = DAT_142c48d60;
        do {
            Entry* e = &self->arr20[i];
            if (e->field0 && e->field10) {
                int idx = e->byte19 == 0xff ? flag : e->byte19;
                e->ok18 = ((SlotHolder*)e->field10)->vm60(e->field0, self->f30,
                                                          (unsigned char)idx, scale);
            }
            ++i;
        } while (i < self->count18);
    }
}
}   // namespace f4m_141c17690

// @f4 0x141c17730
namespace f4m_141c17730 {
struct ListenerEntry;

struct ListenerTarget {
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
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8(uint8_t flag);
};

struct ListenerEntry {
    uint64_t unk00;
    uint64_t unk08;
    ListenerTarget* target;
    uint8_t flag;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
    uint32_t unk1c;
};

struct ListenerOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    ListenerEntry* entries;
};

void FUN_141c17730(ListenerOwner* owner)
{
    for (uint32_t i = 0; i < owner->unk18; ++i) {
        ListenerEntry* entry = &owner->entries[i];
        if (entry->target != 0)
            entry->target->unk1e8(entry->flag);
    }
}
}   // namespace f4m_141c17730

// @f4 0x141c17ca0
namespace f4m_141c17ca0 {
struct Slot_141c17ca0
{
	char pad0[8];
	float f08;          // 0x08
	char pad1[8];
	float f14;          // 0x14
	float f18;          // 0x18
	char pad2[4];
};

struct Target_141c17ca0
{
	char pad0[0x18];
	uint8_t flags;      // 0x18
	char pad1;
	uint8_t kind;       // 0x1a
	uint8_t index;      // 0x1b
	char pad2[4];
	Slot_141c17ca0* slots;  // 0x20
	char pad3[0x34 - 0x28];
	float value;        // 0x34
	union { struct { float minX, minY, minZ; }; float min[3]; };  // 0x38
	void SetDirty() { flags |= 4; }
};

struct Entry_141c17ca0
{
	char pad[0x10];
	Target_141c17ca0* target;   // 0x10
	uint8_t index;              // 0x18
	char pad2[7];
};

struct Holder_141c17ca0
{
	char pad[0x18];
	uint32_t count;             // 0x18
	uint32_t pad1c;
	Entry_141c17ca0* entries;   // 0x20

	void FUN_141c17ca0(float a, float b, float c);
};

void Holder_141c17ca0::FUN_141c17ca0(float a, float b, float c)
{
	for (uint32_t i = 0; i < count; ++i) {
		Entry_141c17ca0* entry = &entries[i];
		Target_141c17ca0* target = entry->target;
		if (!target)
			continue;
		uint8_t index = entry->index;
		if (target->kind == 1 && index == target->index) {
			target->value = c;
		} else {
			target->slots[index].f18 = c;
			target->slots[index].f08 = a;
			target->slots[index].f14 = b;
			target->min[0] = -FLT_MAX;
			target->min[1] = -FLT_MAX;
			target->min[2] = -FLT_MAX;
			target->flags |= 4;
		}
	}
}
}   // namespace f4m_141c17ca0

// @f4 0x141c17d30
namespace f4m_141c17d30 {
class Node
{
public:
    uint8_t unknown000[0x80];
    Node* parent;
};

bool FUN_141c17d30(Node* object, Node* node)
{
    Node* current = node->parent;
    while (current != NULL)
    {
        if (current == object)
            return false;
        current = current->parent;
    }
    return true;
}
}   // namespace f4m_141c17d30

// @f4 0x141c17d60
namespace f4m_141c17d60 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

const char* FUN_141b41fe0(const BSFixedString* name);

extern const char* DAT_14384a408;
extern unsigned int DAT_14384a410;

// src: Gamebryo 2.6 NiTextKey
struct NiTextKey
{
    float m_fTime;
    BSFixedString m_kText;
    const char* GetText() const { return FUN_141b41fe0(&m_kText); }
};

// src: Gamebryo 2.6 NiTextKeyExtraData
struct NiTextKeyExtraData
{
    char pad_00[0x18];
    unsigned int m_uiNumKeys;
    char pad_1c[4];
    NiTextKey* m_pkKeys;
};

class NiControllerSequence
{
public:
    bool VerifyMatchingMorphKeys(NiControllerSequence* pkTimeSyncSeq);
protected:
    char pad_00[0x38];
    NiTextKeyExtraData* m_spTextKeys;
};

// src: PC_PDB_2019 0x141c17d60
// src: Gamebryo 2.6 source NiControllerSequence.cpp
bool NiControllerSequence::VerifyMatchingMorphKeys(NiControllerSequence* pkTimeSyncSeq)
{
    NiTextKeyExtraData* pkTextKeys2;
    pkTextKeys2 = m_spTextKeys;
    if (pkTextKeys2 == NULL || pkTimeSyncSeq->m_spTextKeys == NULL)
    {
        return false;
    }
    NiTextKeyExtraData* pkTextKeys1 = pkTimeSyncSeq->m_spTextKeys;

    const NiTextKey* pkKeys1 = pkTextKeys1->m_pkKeys;
    unsigned int uiNumKeys1 = pkTextKeys1->m_uiNumKeys;
    unsigned int uiNumKeys2 = pkTextKeys2->m_uiNumKeys;
    NiTextKey* pkKeys2 = pkTextKeys2->m_pkKeys;

    bool bMorphKeysExist1 = false;
    unsigned int ui;
    for (ui = 0; ui < uiNumKeys1; ui++)
    {
        const char* pcText1 = pkKeys1[ui].GetText();
        if (_strnicmp(pcText1, DAT_14384a408, DAT_14384a410) == 0)
        {
            bMorphKeysExist1 = true;
            bool bFound = false;
            for (unsigned int uj = 0; uj < uiNumKeys2; uj++)
            {
                const char* pcText2 = pkKeys2[uj].GetText();
                if (strcmp(pcText1, pcText2) == 0)
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
            {
                return false;
            }
        }
    }
    if (!bMorphKeysExist1)
    {
        return false;
    }

    bool bMorphKeysExist2 = false;
    for (ui = 0; ui < uiNumKeys2; ui++)
    {
        const char* pcText2 = pkKeys2[ui].GetText();
        unsigned int n = DAT_14384a410;
        if (_strnicmp(pcText2, DAT_14384a408, n) == 0)
        {
            bMorphKeysExist2 = true;
            bool bFound = false;
            for (unsigned int uj = 0; uj < uiNumKeys1; uj++)
            {
                const char* pcText1 = pkKeys1[uj].GetText();
                if (strcmp(pcText2, pcText1) == 0)
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
            {
                return false;
            }
        }
    }
    if (!bMorphKeysExist2)
    {
        return false;
    }

    return true;
}
}   // namespace f4m_141c17d60
