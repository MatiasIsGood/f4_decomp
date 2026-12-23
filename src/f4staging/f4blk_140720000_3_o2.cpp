// src/f4staging/f4blk_140720000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x140723020
namespace f4m_140723020 {
struct Local18;
struct Object;

struct Local18
{
	unsigned char u0;
	char pad01[0x7];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
unsigned __int64 FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1407264f0(unsigned __int64);
unsigned __int64 FUN_140728860(unsigned __int64, unsigned __int64);

void FUN_140723020(Object* apThis, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	kLocal18.u0 = 0;
	unsigned __int64 r0 = FUN_140d06e20(auiArg1, &kLocal18, 1, 1);
	unsigned __int64 v1;
	v1 = r0;
	if (kLocal18.u0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x20, 0, false);
	unsigned __int64 v0;
	v0 = r2;
	if (r2)
	{
	unsigned __int64 r3 = FUN_1407264f0(r2);
	v0 = r3;
	}
	apThis->u8 = v0;
	unsigned __int64 r4 = FUN_140728860(v0, auiArg1);
	v1 = r4;
	}
}
}   // namespace f4m_140723020

// @f4 0x1407230b0
namespace f4m_1407230b0 {
extern "C" void* DAT_142cfc298;
extern "C" void* DAT_142cfc048;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct TESEatPackageData_1407230b0 {
    void* vtable;
    void* unk08;
};

extern "C" TESEatPackageData_1407230b0* FUN_1407230b0(TESEatPackageData_1407230b0* self, uint32_t flags)
{
    self->vtable = &DAT_142cfc298;
    void* p = self->unk08;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
    }
    self->vtable = &DAT_142cfc048;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1407230b0

// @f4 0x140723130
namespace f4m_140723130 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* DAT_142cfc2d0[];

Object* FUN_140723130(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0xc8;
	apThis->pVtable = DAT_142cfc2d0;
	return apThis;
}
}   // namespace f4m_140723130

// @f4 0x140723160
namespace f4m_140723160 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};

struct Arg1
{
	unsigned int u0;
};

extern void* DAT_142cfc2d0[];

Object* FUN_140723160(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142cfc2d0;
	apThis->u10 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_140723160

// @f4 0x1407231d0
namespace f4m_1407231d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_143743128[];
extern unsigned char DAT_1437432a8[];
extern unsigned char DAT_1438cc980[];
void* FUN_1407264f0(void*);
void* FUN_140726960(void*, void*, int);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
Object3* FUN_142936c62(void*, int, void*, void*, int);

void FUN_1407231d0(Object* apArg1, void* apArg2)
{
    Object3* result = (Object3*)(FUN_142936c62(apArg2, 0, DAT_143743128, DAT_1437432a8, 0));
    void* value9 = 0;
    if (result != 0)
    {
        if (apArg1->m8 != 0)
        {
            apArg1->m8->vf0(0 + 1);
            apArg1->m8 = 0;
        }
        void* value8 = 0;
        if (result->m8 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            void* result4 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x20, 0, 0);
            void* value6 = 0;
            if (result4 != 0)
            {
                void* result5 = FUN_1407264f0(result4);
                value6 = result5;
            }
            apArg1->m8 = (Object2*)value6;
            FUN_140726960(value6, result->m8, 0);
            value8 = value6;
        }
        apArg1->m10 = result->m10;
        value9 = value8;
    }
}
}   // namespace f4m_1407231d0

// @f4 0x1407232a0
namespace f4m_1407232a0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
class TESPackageData { public: virtual ~TESPackageData(); };
class TESEscortPackageData { public: virtual ~TESEscortPackageData(); };
struct LocationDescriptor;
struct EscortLocationComparison { bool FUN_140726b70(LocationDescriptor*); };
struct EscortComparison {
 void* m_vtbl; LocationDescriptor* m_pPackageTarget; int m_iValue;
 bool FUN_1407232a0(TESPackageData* compare);
};
bool EscortComparison::FUN_1407232a0(TESPackageData* compare)
{
    EscortComparison* other = reinterpret_cast<EscortComparison*>(dynamic_cast<TESEscortPackageData*>(compare));
    if (!other)
        return true;
    if (m_pPackageTarget)
    {
        if (reinterpret_cast<EscortLocationComparison*>(m_pPackageTarget)->FUN_140726b70(other->m_pPackageTarget))
            return true;
    }
    else if (other->m_pPackageTarget)
    {
        return true;
    }
    if (m_iValue != other->m_iValue)
        return true;
    return false;
}
}   // namespace f4m_1407232a0

// @f4 0x140723330
namespace f4m_140723330 {
// src: RTTI .?AVTESEscortPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESEscortPackageData {
public:
    virtual void FUN_140723330();  // vtable slot 3
};

// Does nothing in this class.
void TESEscortPackageData::FUN_140723330()
{
}
}   // namespace f4m_140723330

// @f4 0x140723340
namespace f4m_140723340 {
// src: PC_PDB_2019 0x140723340 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for int 0x140025db0 and for bool 0x140006c00)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(int), aiUnusuedMetaDataArg);
    }

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (SaveGame)
class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (the virtual destructor, SaveGame); a private stand-in until include/ has it
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (base, members, SaveGame)
class TESEscortPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    PackageLocation* pSearchLocation;
    int iFollowPackRadius;
};

// Saves the follow radius, whether there is a search location and, if there is, the location. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void TESEscortPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveData(&iFollowPackRadius, sizeof(iFollowPackRadius), 0);
    bool bhasLocation = pSearchLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation), 0);
    if (bhasLocation)
        pSearchLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140723340

// @f4 0x1407233e0
namespace f4m_1407233e0 {
// src: pack owner (TESEscortPackageData, virtual function slot 5)

class BGSLoadGameBuffer
{
public:
    void* unk00;
};

extern MemoryManager DAT_1438cc980;  // the memory manager
extern uint32_t DAT_1438cce00;       // MemoryManager::FlagsMemoryManager

// BGSLoadGameBuffer::LoadDataEndian, MemoryManager::UpdateInitState, and the
// sub-object's constructor/loader.
extern void FUN_140d06e20(BGSLoadGameBuffer* buffer, void* data, uint32_t size, uint32_t count);
extern void FUN_141b0f450(MemoryManager* manager, uint32_t* flags);
extern void* FUN_1407264f0(void* object);
extern void FUN_140728860(void* object, BGSLoadGameBuffer* buffer);

struct TESEscortPackageData
{
    void* unk00;
    void* extra;
    uint32_t unk10;
    uint32_t unk14;
};

void FUN_1407233e0(TESEscortPackageData* data, BGSLoadGameBuffer* buffer)
{
    FUN_140d06e20(buffer, &data->unk10, 4, 4);

    uint8_t hasExtra = 0;
    FUN_140d06e20(buffer, &hasExtra, 1, 1);
    if (hasExtra)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        void* extra = DAT_1438cc980.Allocate(0x20, 0, false);
        if (extra)
            extra = FUN_1407264f0(extra);

        data->extra = extra;
        FUN_140728860(extra, buffer);
    }
}
}   // namespace f4m_1407233e0

// @f4 0x140723480
namespace f4m_140723480 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cfc048[];
extern unsigned char DAT_142cfc2d0[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140723480(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfc2d0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf0(1);
    }
    apArg1->m0 = DAT_142cfc048;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140723480

// @f4 0x140723500
namespace f4m_140723500 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* DAT_142cfc308[];

Object* FUN_140723500(Object* apThis)
{
	apThis->pVtable = DAT_142cfc308;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_140723500

// @f4 0x140723520
namespace f4m_140723520 {
class TESFollowPackageData {
public:
    TESFollowPackageData(float v)
    {
        value = v;
        field08 = 0;
    }
    virtual void Reset() {}
    uint64_t field08;
    float value;
};

TESFollowPackageData* FUN_140723520(TESFollowPackageData* rcx, int32_t edx)
{
    __assume(rcx != 0);
    float v = *(float*)&edx;
    new (rcx) TESFollowPackageData(v);
    return rcx;
}
}   // namespace f4m_140723520

// @f4 0x140723590
namespace f4m_140723590 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class PackageTarget {
public:
    virtual ~PackageTarget();

    PackageTarget* FUN_1407264f0();
    void FUN_140726960(PackageTarget* source, bool flag);
};

class TESPackageData {
public:
    virtual ~TESPackageData();
};

class TESFollowPackageData : public TESPackageData {
public:
    void FUN_140723590(TESPackageData* other);

    PackageTarget* target;
    uint32_t distance;
};

// Copies another follow package's data.
void TESFollowPackageData::FUN_140723590(TESPackageData* other) {
    TESFollowPackageData* source = dynamic_cast<TESFollowPackageData*>(other);
    if (source) {
        distance = source->distance;
        if (target) {
            delete target;
            target = 0;
        }
        if (source->target) {
            void* memory = GetMemoryManager()->Allocate(0x20, 0, false);
            target = memory ? static_cast<PackageTarget*>(memory)->FUN_1407264f0() : 0;
            target->FUN_140726960(source->target, false);
        }
    }
}
}   // namespace f4m_140723590

// @f4 0x1407236e0
namespace f4m_1407236e0 {
// src: RTTI .?AVTESFollowPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESFollowPackageData {
public:
    virtual void FUN_1407236e0();  // vtable slot 3
};

// Does nothing in this class.
void TESFollowPackageData::FUN_1407236e0()
{
}
}   // namespace f4m_1407236e0

// @f4 0x1407236f0
namespace f4m_1407236f0 {
// src: PC_PDB_2019 0x1407236f0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for float 0x1400088c0 and for bool 0x140006c00)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (SaveGame)
class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (the virtual destructor, SaveGame); a private stand-in until include/ has it
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (base, members, SaveGame)
class TESFollowPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    PackageLocation* pStartLocation;
    float fTriggerRadius;
};

// Saves the trigger radius, whether there is a start location and, if there is, the location. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void TESFollowPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveData(&fTriggerRadius, sizeof(fTriggerRadius), 0);
    bool bhasLocation = pStartLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation), 0);
    if (bhasLocation)
        pStartLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_1407236f0

// @f4 0x1407237a0
namespace f4m_1407237a0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct SaveStream;
void FUN_140d06e20(SaveStream* stream, void* buffer, uint32_t size, uint32_t count);

struct LoadedData;
LoadedData* FUN_1407264f0(void* memory);
void FUN_140728860(LoadedData* data, SaveStream* stream);

struct DataOwner {
    void FUN_1407237a0(SaveStream* stream);

    uint64_t unk00;
    LoadedData* data;
    uint32_t value;
};

// Loads the value and, when present, the attached data.
void DataOwner::FUN_1407237a0(SaveStream* stream) {
    FUN_140d06e20(stream, &value, 4, 4);
    bool present = false;
    FUN_140d06e20(stream, &present, 1, 1);
    if (present) {
        void* memory = GetMemoryManager()->Allocate(0x20, 0, false);
        LoadedData* loaded = memory ? FUN_1407264f0(memory) : 0;
        data = loaded;
        FUN_140728860(loaded, stream);
    }
}
}   // namespace f4m_1407237a0

// @f4 0x140723840
namespace f4m_140723840 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cfc048[];
extern unsigned char DAT_142cfc308[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140723840(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfc308;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf0(1);
    }
    apArg1->m0 = DAT_142cfc048;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140723840

// @f4 0x1407238d0
namespace f4m_1407238d0 {
// src: RTTI
struct TESPatrolPackageData { virtual ~TESPatrolPackageData(); unsigned char m8; unsigned char m9; TESPatrolPackageData(); };
// src: RTTI
TESPatrolPackageData::TESPatrolPackageData() : m8(1), m9(0) {}
}   // namespace f4m_1407238d0

// @f4 0x1407238f0
namespace f4m_1407238f0 {
extern unsigned char DAT_142cfc340[];

uint64_t FUN_1407238f0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfc340);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9) = static_cast<uint8_t>((static_cast<uint16_t>(arg2) >> 8));
    return arg1;
}
}   // namespace f4m_1407238f0

// @f4 0x140723910
namespace f4m_140723910 {
// src: RTTI
class TESPackageData
{
public:
    TESPackageData() {}
    virtual ~TESPackageData();

    void FUN_140723910();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void TESPackageData::FUN_140723910()
{
    this->TESPackageData::TESPackageData();
}
}   // namespace f4m_140723910

// @f4 0x140723930
namespace f4m_140723930 {
// Copies the patrol data's two flags from another package data, when that is patrol data too.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESForm;

// src: RTTI (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: RTTI (TESPatrolPackageData); its two flags are named by their offset
class TESPatrolPackageData : public TESPackageData
{
public:
    void FUN_140723930(TESPackageData* source, TESForm* owner);

    bool unknown008;   // 008
    bool unknown009;   // 009
};

void TESPatrolPackageData::FUN_140723930(TESPackageData* source, TESForm* owner)
{
    TESPatrolPackageData* patrol = dynamic_cast<TESPatrolPackageData*>(source);
    if (patrol)
    {
        unknown008 = patrol->unknown008;
        unknown009 = patrol->unknown009;
    }
}
}   // namespace f4m_140723930

// @f4 0x140723980
namespace f4m_140723980 {
// src: PC_PDB_2019 0x140723980

class TESPackageData {
public:
    virtual void Dummy();
};

class TESPatrolPackageData : public TESPackageData {
public:
    bool bRepeatable;
    bool bStartAtNearestPoint;

    virtual bool Compare(TESPackageData* apCompare);
};

bool TESPatrolPackageData::Compare(TESPackageData* apCompare) {
    TESPatrolPackageData* pOther = dynamic_cast<TESPatrolPackageData*>(apCompare);
    if (!pOther)
        return true;
    if (bRepeatable != pOther->bRepeatable)
        return true;
    return bool(bStartAtNearestPoint != pOther->bStartAtNearestPoint);
}
}   // namespace f4m_140723980

// @f4 0x1407239e0
namespace f4m_1407239e0 {
// src: RTTI .?AVTESPatrolPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESPatrolPackageData {
public:
    virtual void FUN_1407239e0();  // vtable slot 3
};

// Does nothing in this class.
void TESPatrolPackageData::FUN_1407239e0()
{
}
}   // namespace f4m_1407239e0

// @f4 0x1407239f0
namespace f4m_1407239f0 {
// A growable byte buffer.
struct ByteBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

void FUN_140d0a110(ByteBuffer* buffer, uint32_t capacity);

inline void WriteByte(ByteBuffer* buffer, uint8_t value) {
    uint32_t newSize = buffer->size + 1;
    if (newSize > buffer->capacity) {
        FUN_140d0a110(buffer, newSize);
    }
    buffer->data[buffer->size] = value;
    buffer->size = newSize;
}

struct BytePair {
    uint64_t unk00;
    uint8_t first;
    uint8_t second;
};

// Appends both bytes to the buffer.
void FUN_1407239f0(const BytePair* pair, ByteBuffer* buffer) {
    WriteByte(buffer, pair->first);
    WriteByte(buffer, pair->second);
}
}   // namespace f4m_1407239f0

// @f4 0x140723a70
namespace f4m_140723a70 {
extern "C" void FUN_140d06e20(void* self, void* ptr, uint32_t size, uint32_t count);

extern "C" void FUN_140723a70(void* self, void* arg)
{
    FUN_140d06e20(arg, reinterpret_cast<uint8_t*>(self) + 8, 1, 1);
    FUN_140d06e20(arg, reinterpret_cast<uint8_t*>(self) + 9, 1, 1);
}
}   // namespace f4m_140723a70

// @f4 0x140723ac0
namespace f4m_140723ac0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x8.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x4];
    Member member;

    Holder* FUN_140723ac0();
};

void FUN_140725120(Member* member);

// Starts the count at 0 and constructs the member.
Holder* Holder::FUN_140723ac0()
{
    count = 0;
    FUN_140725120(&member);
    return this;
}
}   // namespace f4m_140723ac0

// @f4 0x140723af0
namespace f4m_140723af0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140725150(void*);

void FUN_140723af0(Object* apArg1)
{
    FUN_140725150(&apArg1->m8);
}
}   // namespace f4m_140723af0

// @f4 0x140723b00
namespace f4m_140723b00 {
struct Inner_140723b00
{
    void FUN_140725120() throw();
    char data[8];
};

struct Pair_140723b00
{
    uint32_t value;                 // 0x00
    char pad04[4];
    Inner_140723b00 inner;          // 0x08
};

Pair_140723b00* FUN_140723b00(Pair_140723b00* self, const uint32_t* source) throw()
{
    self->value = *source;
    self->inner.FUN_140725120();
    return self;
}
}   // namespace f4m_140723b00

// @f4 0x140723b30
namespace f4m_140723b30 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
};

void FUN_140725340(void*, void*);

void FUN_140723b30(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	FUN_140725340(&apThis->k8, &apArg1->k8);
}
}   // namespace f4m_140723b30

// @f4 0x140723ba0
namespace f4m_140723ba0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned int u10;
};

void FUN_140725270(void*);

void FUN_140723ba0(Object* apThis)
{
	apThis->u10 = 3;
	FUN_140725270(&apThis->k8);
}
}   // namespace f4m_140723ba0

// @f4 0x140723bc0
namespace f4m_140723bc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140725180(void*);

void FUN_140723bc0(Object* apArg1)
{
    FUN_140725180(&apArg1->m8);
}
}   // namespace f4m_140723bc0

// @f4 0x140723bd0
namespace f4m_140723bd0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfc048;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140723bd0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfc048;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140723bd0

// @f4 0x140723c20
namespace f4m_140723c20 {
extern void* DAT_142cfc378[];

void** FUN_140723c20(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142cfc378;
	return apThis;
}
}   // namespace f4m_140723c20

// @f4 0x140723c80
namespace f4m_140723c80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class PackageLocation {
public:
    virtual ~PackageLocation();
};
PackageLocation* FUN_1407264f0(void* memory);
void FUN_140726960(PackageLocation* location, PackageLocation* source, int32_t flags);

class TESPackageData {
public:
    virtual ~TESPackageData();
};

class TESUseItemPackageData : public TESPackageData {
public:
    PackageLocation* location;
    void FUN_140723c80(TESPackageData* source);
};

inline void* AllocatePackageLocation()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
}

void TESUseItemPackageData::FUN_140723c80(TESPackageData* source)
{
    TESUseItemPackageData* useItem = dynamic_cast<TESUseItemPackageData*>(source);
    if (useItem) {
        if (location) {
            delete location;
            location = 0;
        }
        if (useItem->location) {
            void* memory = AllocatePackageLocation();
            location = memory ? FUN_1407264f0(memory) : 0;
            FUN_140726960(location, useItem->location, 0);
        }
    }
}
}   // namespace f4m_140723c80

// @f4 0x140723d50
namespace f4m_140723d50 {
// src: New Vegas reference; FO4 target uses its address-specific name.
class AF50Location
{
  public:
    bool FUN_140726b70(AF50Location* pkOther);
};

class TESPackageData
{
  public:
    virtual ~TESPackageData();
};

class TESUseItemPackageData : public TESPackageData
{
  public:
    virtual ~TESUseItemPackageData();
    bool FUN_140723d50(TESPackageData* pkOtherData);

    AF50Location* m_pkLocation;
};


bool TESUseItemPackageData::FUN_140723d50(TESPackageData* pkOtherData)
{
    TESUseItemPackageData* pkOther = dynamic_cast<TESUseItemPackageData*>(pkOtherData);
    if (!pkOther)
        return true;

    if (m_pkLocation)
    {
        if (m_pkLocation->FUN_140726b70(pkOther->m_pkLocation))
            return true;
    }
    else if (pkOther->m_pkLocation)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_140723d50

// @f4 0x140723dc0
namespace f4m_140723dc0 {
// src: RTTI .?AVTESUseItemPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESUseItemPackageData {
public:
    virtual void FUN_140723dc0();  // vtable slot 3
};

// Does nothing in this class.
void TESUseItemPackageData::FUN_140723dc0()
{
}
}   // namespace f4m_140723dc0

// @f4 0x140723dd0
namespace f4m_140723dd0 {
class TESForm;

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const bool* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            bool bValue = *apValues;
            unsigned uiEnd = uiPosition + 1;
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            pBuffer[uiPosition] = bValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 1, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void Copy(TESPackageData* apSource, TESForm* apOwner);
    virtual bool Compare(TESPackageData* apOther);
    virtual void InitItem(TESForm* apForm);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class TESUseItemPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PackageLocation* pSearchLocation;
};

// src: PC_PDB_2019 0x140723dd0
void TESUseItemPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = pSearchLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation)
        pSearchLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140723dd0

// @f4 0x140723e50
namespace f4m_140723e50 {
struct Local18;
struct Object;

struct Local18
{
	unsigned char u0;
	char pad01[0x7];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
unsigned __int64 FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1407264f0(unsigned __int64);
unsigned __int64 FUN_140728860(unsigned __int64, unsigned __int64);

void FUN_140723e50(Object* apThis, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	kLocal18.u0 = 0;
	unsigned __int64 r0 = FUN_140d06e20(auiArg1, &kLocal18, 1, 1);
	unsigned __int64 v1;
	v1 = r0;
	if (kLocal18.u0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x20, 0, false);
	unsigned __int64 v0;
	v0 = r2;
	if (r2)
	{
	unsigned __int64 r3 = FUN_1407264f0(r2);
	v0 = r3;
	}
	apThis->u8 = v0;
	unsigned __int64 r4 = FUN_140728860(v0, auiArg1);
	v1 = r4;
	}
}
}   // namespace f4m_140723e50

// @f4 0x140723ee0
namespace f4m_140723ee0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cfc048[];
extern unsigned char DAT_142cfc378[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140723ee0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfc378;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf0(1);
    }
    apArg1->m0 = DAT_142cfc048;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140723ee0

// @f4 0x140723fd0
namespace f4m_140723fd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140723fd0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140723fd0
