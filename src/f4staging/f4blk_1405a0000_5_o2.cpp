// src/f4staging/f4blk_1405a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <float.h>
#include <string.h>
#include <new>

// @f4 0x1405a5260
namespace f4m_1405a5260 {
extern "C" void* DAT_1458d0ac0;
extern "C" uint32_t DAT_143714fd0;
extern "C" uint32_t FUN_140d1db00(void* self);
extern "C" bool FUN_14040ec60(void* self);

struct Cls_1405a5260 {
    void* vtable;
    uint8_t unk08[0xc8];
    void* unk_d0;
    uint32_t unk_d8;
};

extern "C" bool FUN_1405a5260(Cls_1405a5260* self)
{
    uint32_t eax = FUN_140d1db00(DAT_1458d0ac0);
    uint32_t ecx = self->unk_d8;
    if (ecx != 0xFFFFFFFFU) {
        uint32_t edx = eax - ecx;
        if (edx < DAT_143714fd0) {
            return false;
        }
    }
    self->unk_d8 = eax;
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0xd])(self, 0x40000000U);
    void* rcx = self->unk_d0;
    if (rcx != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(rcx);
        bool al = FUN_14040ec60(rcx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl2[0xb1])(self->unk_d0, !al);
    }
    return true;
}
}   // namespace f4m_1405a5260

// @f4 0x1405a5370
namespace f4m_1405a5370 {
enum SEX : uint32_t;

struct BGSLocalizedString_1405a5370 { uint32_t id; uint32_t unk04; };
struct RANK_DATA
{
    BGSLocalizedString_1405a5370 MaleRankTitle;
    BGSLocalizedString_1405a5370 FemaleRankTitle;
    uint64_t unk10;
    uint64_t unk18;
};

class TESFaction
{
public:
    char const* GetRankName(SEX aiSex, RANK_DATA* apRankData) const;
};

extern "C" uint32_t FUN_1401b2eb0(const BGSLocalizedString_1405a5370* str);
extern "C" const char* FUN_1401b2e10(const BGSLocalizedString_1405a5370* str);
extern const char DAT_142c68ec4[];

// src: PC_PDB_2019 0x1405a5370
char const* TESFaction::GetRankName(SEX aiSex, RANK_DATA* apRankData) const
{
    const char* pName = DAT_142c68ec4;
    if (apRankData)
    {
        switch (aiSex)
        {
        case 1:
            if (FUN_1401b2eb0(&apRankData->FemaleRankTitle) != 0)
                return FUN_1401b2e10(&apRankData->FemaleRankTitle);
        case 0:
            if (FUN_1401b2eb0(&apRankData->MaleRankTitle) != 0)
                return FUN_1401b2e10(&apRankData->MaleRankTitle);
        }
        return pName;
    }
    return DAT_142c68ec4;
}
}   // namespace f4m_1405a5370

// @f4 0x1405a53f0
namespace f4m_1405a53f0 {
struct NamedString {
    void* data;  // 00

    uint32_t FUN_141b42170() const;
    const char* FUN_141b41fe0() const;
};

struct NamedEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NamedString name;  // 18
};

template <class T>
struct SimpleListNode {
    T* item;               // 00
    SimpleListNode* next;  // 08

    bool IsEmpty() const { return !next && !item; }
};

// Only the entry list at +0xE0 is used here.
struct EntryOwner {
    const char* FUN_1405a53f0(uint32_t index);
};

// Returns the name of the entry at the given index in the entry list, or null when it has none.
const char* EntryOwner::FUN_1405a53f0(uint32_t index)
{
    uint32_t i = 0;
    NamedEntry* found = 0;
    SimpleListNode<NamedEntry>* entries =
        reinterpret_cast<SimpleListNode<NamedEntry>*>(reinterpret_cast<uint8_t*>(this) + 0xE0);
    for (SimpleListNode<NamedEntry>* node = entries; node; node = node->next) {
        if (node->IsEmpty())
            break;
        if (found)
            break;
        if (i == index)
            found = node->item;
        ++i;
    }
    if (found && found->name.FUN_141b42170())
        return found->name.FUN_141b41fe0();
    return 0;
}
}   // namespace f4m_1405a53f0

// @f4 0x1405a5470
namespace f4m_1405a5470 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1405a5470
{
    explicit ScopedMemoryContext_1405a5470(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1405a5470() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

struct RANK_DATA
{
    char pad00[0x18];
    BSFixedString insignia;     // 0x18
};

class TESFaction
{
public:
    void SetRankInsignia(int aiRank, const char* apImageFile);

    char pad00[0xe0];
    BSSimpleList<RANK_DATA*> m_rankDataList;    // 0xe0
};

// src: PC_PDB_2019 0x1405a5470
void TESFaction::SetRankInsignia(int aiRank, const char* apImageFile)
{
    int i = 0;
    RANK_DATA* pRank = 0;
    const BSSimpleList<RANK_DATA*>* node = &m_rankDataList;
    while (node)
    {
        const BSSimpleList<RANK_DATA*>* next = node->m_pkNext;
        if (!next && !node->m_item)
            break;
        if (pRank)
            break;
        if (i == aiRank)
            pRank = node->m_item;
        i++;
        node = next;
    }
    if (pRank)
    {
        ScopedMemoryContext_1405a5470 scope(0x62);
        pRank->insignia = apImageFile;
    }
}
}   // namespace f4m_1405a5470

// @f4 0x1405a55c0
namespace f4m_1405a55c0 {
class Object;

class Object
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
	virtual void V13(unsigned int);
	char pad08[0x50];
	unsigned int u58;
	char pad5c[0xa0];
	float ffc;
};

extern unsigned __int64 DAT_1458d0ac0;
extern unsigned __int64 DAT_1458cee98;
extern unsigned __int64 DAT_145aa4388;
float FUN_140d1db20(unsigned __int64);
void FUN_140f0b670(unsigned __int64, Object*);
void FUN_140da35a0(unsigned __int64, unsigned char);

void FUN_1405a55c0(Object* apThis, unsigned char auiArg1, unsigned char auiArg2)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u58 = apThis->u58 | 8;
	}
	else
	{
	apThis->u58 = apThis->u58 & 0xfffffff7;
	}
	apThis->V13(2);
	if ((unsigned char)((unsigned char)auiArg1))
	{
	float r1 = FUN_140d1db20(DAT_1458d0ac0);
	apThis->ffc = r1 * 24.0f;
	apThis->V13(0x80000000);
	}
	else
	{
	if ((unsigned char)((unsigned char)auiArg2))
	{
	FUN_140f0b670(DAT_1458cee98, apThis);
	}
	}
	FUN_140da35a0(DAT_145aa4388, 1);
}
}   // namespace f4m_1405a55c0

// @f4 0x1405a5690
namespace f4m_1405a5690 {
namespace PackageNS
{
enum CRIME_TYPE { kSteal, kPickpocket, kTrespass, kAttack, kMurder };
}

class TESFaction
{
public:
    bool GetIgnoringCrimeType(PackageNS::CRIME_TYPE type) const;
private:
    uint32_t GetFactionFlags() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x58);
    }
};

// src: PC_PDB_2019 0x1405a5690
bool TESFaction::GetIgnoringCrimeType(PackageNS::CRIME_TYPE type) const
{
    using namespace PackageNS;
    bool ignored = false;
    switch (type) {
    case kSteal: ignored = (GetFactionFlags() & (1u << 9)) != 0; break;
    case kPickpocket: ignored = (GetFactionFlags() & (1u << 13)) != 0; break;
    case kTrespass: ignored = (GetFactionFlags() & (1u << 10)) != 0; break;
    case kAttack: ignored = (GetFactionFlags() & (1u << 8)) != 0; break;
    case kMurder: ignored = (GetFactionFlags() & (1u << 7)) != 0; break;
    }
    return ignored;
}
}   // namespace f4m_1405a5690

// @f4 0x1405a56e0
namespace f4m_1405a56e0 {
// The object reached through the owner's +0x80 slot.  src: reasoned name
struct SubObject {
    char pad00[0x10];
};

// The owner holding the sub-object pointer.  src: reasoned name
struct Owner {
    char pad00[0x80];
    SubObject* object;    // +0x80
};

extern "C" int32_t FUN_1404b07c0(SubObject* object);

// Tells whether the owner's object accepts the current request.  src: reasoned name
bool FUN_1405a56e0(Owner* self)
{
    SubObject* object = self->object;
    if (object != NULL && FUN_1404b07c0(object) >= 0)
        return true;

    return false;
}
}   // namespace f4m_1405a56e0

// @f4 0x1405a5710
namespace f4m_1405a5710 {
class Object;

class Object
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
	virtual void V13(unsigned int);
	char pad08[0xec];
	unsigned int uf4;
};



void FUN_1405a5710(Object* apThis, unsigned int auiArg1)
{
	apThis->uf4 = apThis->uf4 + (unsigned int)auiArg1;
	apThis->V13(0x80000000);
}
}   // namespace f4m_1405a5710

// @f4 0x1405a5730
namespace f4m_1405a5730 {
class Object;

class Object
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
	virtual void V13(unsigned int);
	char pad08[0xec];
	unsigned int uf4;
};



void FUN_1405a5730(Object* apThis, unsigned int auiArg1)
{
	apThis->uf4 = (unsigned int)auiArg1;
	apThis->V13(0x80000000);
}
}   // namespace f4m_1405a5730

// @f4 0x1405a5750
namespace f4m_1405a5750 {
class Object;

class Object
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
	virtual void V13(unsigned int);
	char pad08[0xe8];
	unsigned int uf0;
};



void FUN_1405a5750(Object* apThis, unsigned int auiArg1)
{
	apThis->uf0 = apThis->uf0 + (unsigned int)auiArg1;
	apThis->V13(0x80000000);
}
}   // namespace f4m_1405a5750

// @f4 0x1405a5770
namespace f4m_1405a5770 {
class Object;

class Object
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
	virtual void V13(unsigned int);
	char pad08[0xe8];
	unsigned int uf0;
};



void FUN_1405a5770(Object* apThis, unsigned int auiArg1)
{
	apThis->uf0 = (unsigned int)auiArg1;
	apThis->V13(0x80000000);
}
}   // namespace f4m_1405a5770

// @f4 0x1405a5940
namespace f4m_1405a5940 {
extern "C" {
    void FUN_140165850(void* param);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
    uint64_t unk_field_0x18;
    uint64_t unk_field_0x20;
    uint64_t unk_field_0x28;
    uint64_t unk_field_0x30;
};

void FUN_1405a5940(TargetObject* self) {
    FUN_140165850((uint8_t*)self + 0x30);

    void* vtable = self->vtable;
    int32_t arg_edx = 4;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace f4m_1405a5940

// @f4 0x1405a5970
namespace f4m_1405a5970 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1401659e0(void*);

void FUN_1405a5970(Object* apArg1)
{
    FUN_1401659e0(&apArg1->m30);
}
}   // namespace f4m_1405a5970

// @f4 0x1405a5980
namespace f4m_1405a5980 {
extern "C" {
    void FUN_140165a20(void* param);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
    uint64_t unk_field_0x18;
    uint64_t unk_field_0x20;
    uint64_t unk_field_0x28;
    uint64_t unk_field_0x30;
};

void FUN_1405a5980(TargetObject* self) {
    FUN_140165a20((uint8_t*)self + 0x30);

    void* vtable = self->vtable;
    int32_t arg_edx = 4;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace f4m_1405a5980

// @f4 0x1405a59b0
namespace f4m_1405a59b0 {
extern "C" {
    void FUN_140165be0(void* param);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
    uint64_t unk_field_0x18;
    uint64_t unk_field_0x20;
    uint64_t unk_field_0x28;
    uint64_t unk_field_0x30;
};

void FUN_1405a59b0(TargetObject* self) {
    FUN_140165be0((uint8_t*)self + 0x30);

    void* vtable = self->vtable;
    int32_t arg_edx = 4;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace f4m_1405a59b0

// @f4 0x1405a59f0
namespace f4m_1405a59f0 {
class TESFaction;

// A save-game buffer: its bytes at +0x08, capacity at +0x10, used size at +0x14 and change flags at +0x1B.
struct FactionSaveBuffer {
    void* unk00;        // 00
    uint8_t* data;      // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void FUN_140152a00(TESFaction* faction, FactionSaveBuffer* buffer);  // saves the form part
void FUN_140165d30(void* reactions, FactionSaveBuffer* buffer);      // saves the reactions
void FUN_140e8f180(void* crimeData, FactionSaveBuffer* buffer);      // saves the crime gold
void FUN_140d0a110(FactionSaveBuffer* buffer, uint32_t size);        // grows the buffer

// The buffer's change flags (+0x1B).
inline uint32_t FactionChangeFlags(const FactionSaveBuffer* buffer)
{
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(buffer) + 0x1B);
}

// Whether a change flag bit is set.
inline bool FactionChanged(const FactionSaveBuffer* buffer, uint32_t bit)
{
    return (FactionChangeFlags(buffer) >> bit) & 1;
}

// Appends a value to a save buffer.
template <class T>
inline void FactionSaveWrite(FactionSaveBuffer* buffer, T value)
{
    const uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        FUN_140d0a110(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: RTTI .?AVTESFaction@@, virtual function slot 17 (the form's save-game slot); the real name is not known yet.
// Saves the faction's changed state: the form and its reactions, then, by change flag, its flags (bit 1), its crime
// values and gold (bit 31) and its other value (bit 30).
void FUN_1405a59f0(TESFaction* faction, FactionSaveBuffer* buffer)
{
    char* self = reinterpret_cast<char*>(faction);
    FUN_140152a00(faction, buffer);
    FUN_140165d30(self + 0x30, buffer);
    if (FactionChanged(buffer, 1)) {
        FactionSaveWrite(buffer, *reinterpret_cast<uint32_t*>(self + 0x58));
    }
    if (FactionChangeFlags(buffer) & 0x80000000) {
        FactionSaveWrite(buffer, *reinterpret_cast<uint32_t*>(self + 0xF0));
        FactionSaveWrite(buffer, *reinterpret_cast<uint32_t*>(self + 0xF4));
        FUN_140e8f180(self + 0xF8, buffer);
        FactionSaveWrite(buffer, *reinterpret_cast<float*>(self + 0xFC));
    }
    if (FactionChanged(buffer, 30)) {
        FactionSaveWrite(buffer, *reinterpret_cast<uint32_t*>(self + 0xD8));
    }
}
}   // namespace f4m_1405a59f0

// @f4 0x1405a5b40
namespace f4m_1405a5b40 {
struct Object;
struct Arg1;

struct Member30_Object
{
	char data[0x28];
};

struct Member58_Object
{
	char data[0x80];
};

struct Memberd8_Object
{
	char data[0x18];
};

struct Memberf0_Object
{
	char data[0x4];
};

struct Memberf4_Object
{
	char data[0x4];
};

struct Memberf8_Object
{
	char data[0x4];
};

struct Memberfc_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
	Member58_Object k58;
	Memberd8_Object kd8;
	Memberf0_Object kf0;
	Memberf4_Object kf4;
	Memberf8_Object kf8;
	Memberfc_Object kfc;
};

struct Arg1
{
	char pad00[0x40];
	unsigned int u40;
};

void FUN_140152a90();
void FUN_140165e20(void*, Arg1*);
void FUN_140d06e20(Arg1*, void*, unsigned int, unsigned int);
void FUN_140e8f200(void*, Arg1*);

void FUN_1405a5b40(Object* apThis, Arg1* apArg1)
{
	FUN_140152a90();
	FUN_140165e20(&apThis->k30, apArg1);
	if (((unsigned char)(apArg1->u40 >> 1) & 1))
	{
	FUN_140d06e20(apArg1, &apThis->k58, 4, 4);
	}
	if ((apArg1->u40 & 0x80000000))
	{
	FUN_140d06e20(apArg1, &apThis->kf0, 4, 4);
	FUN_140d06e20(apArg1, &apThis->kf4, 4, 4);
	FUN_140e8f200(&apThis->kf8, apArg1);
	FUN_140d06e20(apArg1, &apThis->kfc, 4, 4);
	}
	if (((unsigned char)(apArg1->u40 >> 0x1e) & 1))
	{
	FUN_140d06e20(apArg1, &apThis->kd8, 4, 4);
	}
}
}   // namespace f4m_1405a5b40

// @f4 0x1405a5c20
namespace f4m_1405a5c20 {
// src: PC_PDB_2019 0x1405a5c20

class BGSLoadFormBuffer;

class TESForm
{
public:
    virtual void Unused(); // stand-in for the first vtable slot

    uint64_t m_unk08; // +0x08
    uint64_t m_unk10; // +0x10
    uint64_t m_unk18; // +0x18
};

// TESForm::Revert: the base implementation this override chains to.
void FUN_140152bb0(TESForm* pThis, BGSLoadFormBuffer* apLoadGameBuffer);

// The -FLT_MAX constant the original reads from the image's constant pool.
extern const float DAT_142c4b1f4;

// The load buffer a form is reverted from. Only the flag word this function
// reads is modelled.
class BGSLoadFormBuffer
{
public:
    uint64_t unk00; // +0x00
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint64_t unk18; // +0x18
    uint64_t unk20; // +0x20
    uint64_t unk28; // +0x28
    uint64_t unk30; // +0x30
    uint64_t unk38; // +0x38
    uint32_t unk40; // +0x40
    uint32_t unk44; // +0x44, bit 30 and bit 31 are read
};

class TESFullName
{
public:
    uint64_t m_unk00; // +0x00
    uint64_t m_unk08; // +0x08
};

class TESReactionForm
{
public:
    uint64_t m_unk00; // +0x00
    uint64_t m_unk08; // +0x08
    uint64_t m_unk10; // +0x10
    uint64_t m_unk18; // +0x18
};

class FACTION_CRIME_DATA
{
public:
    uint64_t unk00; // +0x00
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint64_t unk18; // +0x18
    uint64_t unk20; // +0x20
    uint64_t unk28; // +0x28
    uint64_t unk30; // +0x30
    uint64_t unk38; // +0x38
    uint64_t unk40; // +0x40
};

class FACTION_VENDOR_DATA
{
public:
    uint64_t unk00; // +0x00
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint64_t unk18; // +0x18
    uint64_t unk20; // +0x20
    uint64_t unk28; // +0x28
    int32_t unk30;  // +0x30
    int32_t unk34;  // +0x34
};

// An AI timestamp: a float wrapped in a value type.
class AITimeStamp
{
public:
    AITimeStamp() : fTime(0.0f) {}
    AITimeStamp(float afTime) : fTime(afTime) {}

    float fTime; // +0x00
};

class TESFaction : public TESForm, public TESFullName, public TESReactionForm
{
public:
    void* pCrimeGoldMap;            // +0x50
    uint64_t data;                  // +0x58
    FACTION_CRIME_DATA CrimeData;   // +0x60
    FACTION_VENDOR_DATA VendorData; // +0xA8
    uint64_t m_rankDataListFirst;   // +0xE0
    uint64_t m_rankDataListLast;    // +0xE8
    int32_t iMajorCrime;            // +0xF0
    int32_t iMinorCrime;            // +0xF4
    AITimeStamp fResistArrestTimeStamp; // +0xF8
    float fPCEnemyFlagTimeStamp;    // +0xFC

    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
};

void TESFaction::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FUN_140152bb0(this, apLoadGameBuffer);

    if (apLoadGameBuffer->unk44 & 0x80000000u)
    {
        AITimeStamp fResist(DAT_142c4b1f4);
        fPCEnemyFlagTimeStamp = FLT_MAX;
        iMajorCrime = 0;
        iMinorCrime = 0;
        fResistArrestTimeStamp = fResist;
    }

    bool bResetVendorData = (apLoadGameBuffer->unk44 >> 30) & 1;
    if (bResetVendorData)
    {
        VendorData.unk30 = -1;
    }
}
}   // namespace f4m_1405a5c20

// @f4 0x1405a5c90
namespace f4m_1405a5c90 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

extern uint8_t DAT_143714fe0[];     // the shared end-of-chain sentinel of scatter tables

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    BSTScatterTableBase()
        : m_capacity(0), m_freeCount(0), m_freeIndex(0), m_sentinel((Entry*)DAT_143714fe0), m_entries(0)
    {
    }

protected:
    ~BSTScatterTableBase();

public:

    // Number of entries in use.  src: reasoned name
    uint32_t size() const { return m_capacity - m_freeCount; }

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == this->m_sentinel) {
                            if (prev)
                                prev->next = this->m_sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != this->m_sentinel);
            }
        }
    }
};

class MemoryManager;
extern MemoryManager DAT_1438cc980;     // the memory manager singleton
extern uint32_t DAT_1438cce00;          // its initialization state (2 = ready)

// src: PC_PDB_2019
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

    // The singleton, created on first use.  src: reasoned name
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);
};

class TESNPC;

typedef BSTScatterTableTraits<const TESNPC*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESNPC*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESNPC*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    CrimeGoldTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESNPC*, uint32_t, BSTDefaultScatterTable>; layout from the code)
struct CrimeGoldHashMap
{
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    uint8_t pad00[0x08];
    BSTScatterTable<CrimeGoldTraits> m_table;       // 08
};

// src: PC_PDB_2019
class TESFaction
{
public:
    void SetCrimeGoldValue(TESNPC* apNPC, uint32_t aiValue);

    uint8_t pad00[0x50];
    CrimeGoldHashMap* pCrimeGoldMap;                // 50
};

// src: PC_PDB_2019 0x1405a5c90
void TESFaction::SetCrimeGoldValue(TESNPC* apNPC, uint32_t aiValue)
{
    if (apNPC) {
        if (!aiValue && pCrimeGoldMap) {
            pCrimeGoldMap->m_table.Remove(apNPC);
            if (pCrimeGoldMap->m_table.size() < 1) {
                delete pCrimeGoldMap;
                pCrimeGoldMap = 0;
            }
        } else {
            if (!pCrimeGoldMap) {
                pCrimeGoldMap = new CrimeGoldHashMap;
            }
            pCrimeGoldMap->m_table.SetAt(apNPC, aiValue);
        }
    }
}
}   // namespace f4m_1405a5c90

// @f4 0x1405a5eb0
namespace f4m_1405a5eb0 {
class MemoryManager;

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// One entry of the count map (24 bytes): its key, count and chain link.
struct A5EB0Entry {
    const void* key;       // 00
    uint32_t count;        // 08
    char unk0C[0x04];      // 0C
    A5EB0Entry* next;      // 10
};

extern void* DAT_143714fe0;  // the shared empty-chain sentinel

// A map of keys to counts (0x30 bytes).
struct A5EB0Map {
    char unk00[0x0C];          // 00
    uint32_t capacity;         // 0C
    uint32_t freeCount;        // 10
    uint32_t goodCount;        // 14
    A5EB0Entry* sentinel;      // 18
    char unk20[0x08];          // 20
    A5EB0Entry* entries;       // 28

    A5EB0Map() : capacity(0), freeCount(0), goodCount(0), sentinel(reinterpret_cast<A5EB0Entry*>(&DAT_143714fe0)), entries(NULL) {}
};

// The owner of the count map (made on first use, at +0x50).
struct A5EB0Owner {
    char unk00[0x50];          // 00
    A5EB0Map* counts;          // 50
};

void FUN_141b10830(uint32_t* result, const void* key, uint32_t seed);   // hashes a key
void FUN_1405a5c90(A5EB0Owner* owner, const void* key, uint32_t count);  // sets a key's count

// The entry filed under a key, or NULL.
__forceinline A5EB0Entry* A5EB0Find(A5EB0Map* map, const void* key)
{
    A5EB0Entry* found = NULL;
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    A5EB0Entry* entries = map->entries;
    if (entries) {
        A5EB0Entry* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    return found;
}

// src: reasoned name (changes a key's count; the real name is not known yet).
// Makes the count map on first use, then sets the key's count to its current count plus the change (never below 0).
void FUN_1405a5eb0(A5EB0Owner* owner, const void* key, int32_t change)
{
    if (!key) {
        return;
    }
    if (!owner->counts) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(A5EB0Map), 0, false);
        owner->counts = memory ? new (memory) A5EB0Map : NULL;
    }
    A5EB0Map* map = owner->counts;
    uint32_t count = 0;
    A5EB0Entry* entry = A5EB0Find(map, key);
    if (entry) {
        count = entry->count;
    }
    if (change < 0 && count < static_cast<uint32_t>(-change)) {
        count = 0;
    } else {
        count += change;
    }
    FUN_1405a5c90(owner, key, count);
}
}   // namespace f4m_1405a5eb0

// @f4 0x1405a5fe0
namespace f4m_1405a5fe0 {
// src: RTTI (class key)
class TESNPC;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the actor-base-to-crime-gold hash table.  src: reasoned (key, value, next: 24 bytes)
struct CrimeGoldEntry {
    const TESNPC* key;
    uint32_t value;
    CrimeGoldEntry* next;
};

// A hash table from actor base to crime gold.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct CrimeGoldMap {
    CrimeGoldEntry* Find(const TESNPC* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        CrimeGoldEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    CrimeGoldEntry* sentinel;
    uint64_t pad20;
    CrimeGoldEntry* entries;
};

// A faction.  src: RTTI
class TESFaction {
public:
    uint32_t GetCrimeGoldValue(TESNPC* npc) const;

    uint8_t pad000[0x50];
    CrimeGoldMap* crimeGold;  // src: reasoned (the table pointer at +0x50)
};

// The crime gold this faction holds against an actor base, or 0.  src: modding community (Buffout 4 PDB)
uint32_t TESFaction::GetCrimeGoldValue(TESNPC* npc) const
{
    uint32_t result = 0;
    if (npc) {
        CrimeGoldMap* map = crimeGold;
        if (map) {
            CrimeGoldEntry* entry = map->Find(npc);
            if (entry) {
                result = entry->value;
            }
        }
    }
    return result;
}
}   // namespace f4m_1405a5fe0
