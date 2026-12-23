// src/f4staging/f4blk_1403b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>

// @f4 0x1403b30f0
namespace f4m_1403b30f0 {
// The part's value at +0x1c0.  src: reasoned name
struct Part {
    char unknown000[0x1c0];
    void* value;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct Owner {
    char unknown000[0xd0];
    Part* part;

    void* FUN_1403b30f0() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_1403b30f0() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_1403b30f0

// @f4 0x1403b3110
namespace f4m_1403b3110 {
// addr: 0x1403b3110
// src: reasoned; PC_PDB_2019 0x1403b3110 (TESObjectCELL::Clear3D)

class bhkWorld;

struct NiRefObject1403b3110 {
    virtual ~NiRefObject1403b3110();
    virtual void DeleteThis();
    unsigned int DecRefCount() {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }
    long m_uiRefCount;
};

struct NiPointer1403b3110 {
    NiRefObject1403b3110* m_pObject;
};

struct ExtraDataList1403b3110 {
    bhkWorld* FUN_140094f80();
    NiRefObject1403b3110* FUN_140095130();
    void FUN_140094e80(bhkWorld* apWorld);
};

struct ListenerIface1403b3110 {
    void FUN_140f9bdb0();
};

struct RHandle1403b3110 {
    RHandle1403b3110& FUN_1403d5f70(void* apEntry);
};

void FUN_140632180(bhkWorld* apWorld);
bool FUN_141ba5830(const NiPointer1403b3110& aspObject);
extern ListenerIface1403b3110* DAT_1459d6e08;
extern __declspec(thread) unsigned int DAT_146a8c9c0;

struct ContextGuard1403b3110 {
    unsigned int saved;
    ContextGuard1403b3110(unsigned int id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    void Leave() { DAT_146a8c9c0 = saved; }
};

struct Cell1403b3110 {
    char pad00[0x44];
    unsigned char flag44;
    char pad45;
    unsigned char flag46;
    char pad47[0x48 - 0x47];
    ExtraDataList1403b3110* extraList;
    char pad50[0xd0 - 0x50];
    char* pData;
    char padd8[0xe0 - 0xd8];
    RHandle1403b3110 handle;

    void FUN_1403c4ce0();
    void FUN_1403b3110();
};

void Cell1403b3110::FUN_1403b3110()
{
    ContextGuard1403b3110 guard(0x67);
    bhkWorld* pWorld = extraList->FUN_140094f80();
    if (pWorld)
        FUN_140632180(pWorld);
    flag44 = 1;
    FUN_1403c4ce0();
    NiRefObject1403b3110* pHf = extraList->FUN_140095130();
    if (pHf) {
        NiPointer1403b3110 sp;
        sp.m_pObject = pHf;
        _InterlockedIncrement(&pHf->m_uiRefCount);
        FUN_141ba5830(sp);
        if (sp.m_pObject)
            sp.m_pObject->DecRefCount();
    }
    DAT_1459d6e08->FUN_140f9bdb0();
    extraList->FUN_140094e80(0);
    if (pData)
        *(int*)(pData + 0x204) = 0;
    if (pData)
        *(int*)(pData + 0x200) = 0;
    if (pData)
        *(int*)(pData + 0x208) = 0;
    handle.FUN_1403d5f70(0);
    flag44 = 0;
    flag46 = 0;
    guard.Leave();
}
}   // namespace f4m_1403b3110

// @f4 0x1403b3220
namespace f4m_1403b3220 {
// The owner of a cell: the owner its extra data names, or else the owner of its encounter zone (the loaded cell
// data's zone, or the callee's answer for an unloaded cell) unless that is the zone at DAT_1459d6470.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 TESForms.h (the fields read here, the
// rest by offset).
class TESForm;         // src: RTTI
class ExtraDataList;   // src: RTTI
class BGSLocation;     // src: RTTI

// src: CommonLibF4 TESForms.h
struct ENCOUNTER_ZONE_DATA
{
    TESForm* zoneOwner;      // 00
    BGSLocation* location;   // 08
};

// src: RTTI (BGSEncounterZone); data after CommonLibF4 TESForms.h
class BGSEncounterZone
{
public:
    uint8_t unknown000[0x20];
    ENCOUNTER_ZONE_DATA data;   // 20
};

// src: CommonLibF4 TESForms.h
struct LOADED_CELL_DATA
{
    uint8_t unknown000[0x1F0];
    BGSEncounterZone* encounterZone;   // 1F0
};

extern BGSEncounterZone* DAT_1459d6470;   // a zone whose owner does not count

// src: RTTI (TESObjectCELL); fields after CommonLibF4 TESForms.h
class TESObjectCELL
{
public:
    TESForm* FUN_1403b3220();

    uint8_t unknown000[0x48];
    ExtraDataList* extraList;        // 48 (a BSTSmartPointer in CommonLibF4)
    uint8_t unknown050[0x80];
    LOADED_CELL_DATA* loadedData;    // D0
};

TESForm* FUN_14008afa0(ExtraDataList* extraList);            // the owner the extra data names
BGSEncounterZone* FUN_1403b3420(TESObjectCELL* cell);         // the zone of a cell without loaded data

TESForm* TESObjectCELL::FUN_1403b3220()
{
    TESForm* owner = FUN_14008afa0(extraList);
    if (!owner) {
        BGSEncounterZone* zone = loadedData ? loadedData->encounterZone : FUN_1403b3420(this);
        if (zone && zone != DAT_1459d6470) {
            owner = zone->data.zoneOwner;
        }
    }
    return owner;
}
}   // namespace f4m_1403b3220

// @f4 0x1403b3290
namespace f4m_1403b3290 {
// FUN_1403b3290: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct Inner_1403b3290 {
    uint64_t unk00;  // 00

    void FUN_14008b160();
};

struct Object_1403b3290 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_1403b3290* inner;  // 48

    void FUN_1403b3290();
};

void Object_1403b3290::FUN_1403b3290()
{
    inner->FUN_14008b160();
}
}   // namespace f4m_1403b3290

// @f4 0x1403b32a0
namespace f4m_1403b32a0 {
struct Part;
int FUN_14008b190(Part* part);

// src: reasoned name
struct Owner {
    char unknown000[0x48];
    Part* part;

    int FUN_1403b32a0();
};

// The part's index, with "none" (-1) read as 0.
int Owner::FUN_1403b32a0()
{
    int index = FUN_14008b190(part);
    return index == -1 ? 0 : index;
}
}   // namespace f4m_1403b32a0

// @f4 0x1403b32c0
namespace f4m_1403b32c0 {
// FUN_1403b32c0: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct Inner_1403b32c0 {
    uint64_t unk00;  // 00

    void FUN_14008f990();
};

struct Object_1403b32c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_1403b32c0* inner;  // 48

    void FUN_1403b32c0();
};

void Object_1403b32c0::FUN_1403b32c0()
{
    inner->FUN_14008f990();
}
}   // namespace f4m_1403b32c0

// @f4 0x1403b32d0
namespace f4m_1403b32d0 {
struct LoadedCellData;
int32_t FUN_14008f990(LoadedCellData* data);
void FUN_14008f9c0(LoadedCellData* data, uint32_t flags);

struct GameSettings {
    uint8_t unk00[0x360];
    uint32_t flags;
};

struct GameState {
    uint8_t unk00[0x25];
    bool loading;
};

extern GameSettings* DAT_145a73360;
extern GameState* DAT_145aa4278;

struct GridPoint {
    __forceinline GridPoint(const GridPoint& other) : x(other.x), y(other.y) {}

    int32_t x;
    int32_t y;
};

__forceinline bool TestBit(uint32_t value, uint32_t bit) {
    return ((value >> bit) & 1) != 0;
}

__forceinline bool FitsInByte(int32_t value) {
    return static_cast<uint32_t>(value + 0x80) <= 0xff;
}

class CellObject {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void SetFlags(uint32_t flags);
    virtual void ClearFlags(uint32_t flags);

    void FUN_1403b32d0(uint32_t flags, bool force);

    uint8_t unk08[0x38];
    uint8_t stateFlags;
    uint8_t unk41[7];
    LoadedCellData* loadedData;
    GridPoint* grid;
};

// Updates the cell's attachment flags.
void CellObject::FUN_1403b32d0(uint32_t flags, bool force) {
    if (!force && flags == 0xffffffff && !FUN_14008f990(loadedData)) {
        return;
    }
    if (!((TestBit(DAT_145a73360->flags, 1) || DAT_145aa4278->loading) && flags && !force)) {
        FUN_14008f9c0(loadedData, flags);
    }
    if (flags) {
        SetFlags(0x40000000);
        if (!(stateFlags & 1)) {
            GridPoint* point = grid;
            if (point) {
                GridPoint copy(*point);
                if (!FitsInByte(copy.x) || !FitsInByte(copy.y)) {
                    SetFlags(0x10000000);
                    return;
                }
            }
            SetFlags(0x20000000);
        }
    } else {
        ClearFlags(0x70000000);
    }
}
}   // namespace f4m_1403b32d0

// @f4 0x1403b33d0
namespace f4m_1403b33d0 {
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
	char pad08[0x40];
	unsigned __int64 u48;
};

void FUN_140086740(unsigned __int64, unsigned __int64, unsigned int);

void FUN_1403b33d0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140086740(apThis->u48, auiArg1, 0);
	apThis->V13(8);
}
}   // namespace f4m_1403b33d0

// @f4 0x1403b3400
namespace f4m_1403b3400 {
class BGSEncounterZone;
class TESObjectCELL;

BGSEncounterZone* FUN_1403b3420(TESObjectCELL* cell);

// A loaded cell's data: its encounter zone at 0x1f0.  src: modding community (CommonLibF4 LOADED_CELL_DATA)
struct LOADED_CELL_DATA {
    char unk000[0x1f0];
    BGSEncounterZone* encounterZone;
};

// A cell: its loaded data at 0xd0.  src: modding community (CommonLibF4 TESObjectCELL)
class TESObjectCELL {
public:
    BGSEncounterZone* GetEncounterZone();

    char unk00[0xd0];
    LOADED_CELL_DATA* loadedData;
};

// The cell's encounter zone: from the loaded data when the cell is loaded, else looked up.  src: modding community (CommonLibF4 + Address Library)
BGSEncounterZone* TESObjectCELL::GetEncounterZone()
{
    if (loadedData) {
        return loadedData->encounterZone;
    }
    return FUN_1403b3420(this);
}
}   // namespace f4m_1403b3400

// @f4 0x1403b3420
namespace f4m_1403b3420 {
class BGSEncounterZone;
class BGSLocation
{
public:
    BGSEncounterZone* GetEncounterZone(bool abWorldspaceFallback) const;
};

class ExtraDataList
{
public:
    BGSEncounterZone* GetEncounterZone() const;
    BGSLocation* GetLocation() const;
};

class TESWorldSpace
{
public:
    BGSEncounterZone* GetEncounterZone() const;
};

class TESObjectCELL
{
public:
    BGSEncounterZone* CalculateEncounterZone() const;

    bool IsFlagBit3() const { return (formFlags >> 3) & 1; }

    char pad00[0x10];
    uint32_t formFlags;             // 0x10
    char pad14[0x40 - 0x14];
    uint16_t sCellFlags;            // 0x40
    char pad42[0x48 - 0x42];
    ExtraDataList* spExtraList;     // 0x48
    char pad50[0xc8 - 0x50];
    TESWorldSpace* pWorldSpace;     // 0xc8
};

// src: PC_PDB_2019 0x1403b3420
BGSEncounterZone* TESObjectCELL::CalculateEncounterZone() const
{
    BGSEncounterZone* zone = spExtraList->GetEncounterZone();
    if (!zone)
    {
        if (IsFlagBit3())
        {
            BGSLocation* location = spExtraList->GetLocation();
            if (location)
                zone = location->GetEncounterZone(true);
        }
        if (!zone && !(sCellFlags & 1) && pWorldSpace)
            zone = pWorldSpace->GetEncounterZone();
    }
    return zone;
}
}   // namespace f4m_1403b3420

// @f4 0x1403b34c0
namespace f4m_1403b34c0 {
extern "C" unsigned char DAT_1436e9c00;

struct BSReadWriteLock1403b34c0 {
    unsigned char data[8];
};

extern "C" void FUN_141b10930(BSReadWriteLock1403b34c0* lock) throw();
extern "C" void FUN_141b10bf0(BSReadWriteLock1403b34c0* lock) throw();
extern "C" void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed) throw();

struct ReadLockGuard1403b34c0 {
    BSReadWriteLock1403b34c0* lock;

    ReadLockGuard1403b34c0(BSReadWriteLock1403b34c0* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard1403b34c0()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct CombinedObjectNode {
    unsigned int formID;
    unsigned int pad;
    CombinedObjectNode* next;
};

struct CombinedObjectTable {
    unsigned char pad00[0x24];
    unsigned int mask;
    unsigned char pad28[8];
    CombinedObjectNode* end;
    unsigned char pad38[8];
    CombinedObjectNode* buckets;
};

struct BaseExtraList1403b34c0 {
    unsigned char data[0x18];
};

struct ExtraDataList1403b34c0 {
    unsigned char pad00[8];
    BaseExtraList1403b34c0 extraData;
    BSReadWriteLock1403b34c0 lock;
};

struct TESObjectREFR1403b34c0 {
    unsigned char pad00[0x14];
    unsigned int iFormID;
};

struct TESObjectCELL {
    unsigned char pad00[0x48];
    ExtraDataList1403b34c0* extraList;

    bool IsCombinedObjectRef(const TESObjectREFR1403b34c0& arRef) const;
};

extern "C" CombinedObjectTable* FUN_140080680(BaseExtraList1403b34c0* list, unsigned char kind) throw();

// src: PC_PDB_2019 0x1403b34c0
bool TESObjectCELL::IsCombinedObjectRef(const TESObjectREFR1403b34c0& arRef) const
{
    if (DAT_1436e9c00)
    {
        ExtraDataList1403b34c0* pPtr = this->extraList;

        CombinedObjectTable* pTable;
        {
            ReadLockGuard1403b34c0 guard(&pPtr->lock);
            pTable = FUN_140080680(&pPtr->extraData, 0xC5);
        }

        if (!pTable)
            return false;

        unsigned int iFormID = arRef.iFormID;
        unsigned int aiCRC;
        FUN_141b107a0(&aiCRC, iFormID, 0);

        CombinedObjectNode* buckets = pTable->buckets;
        if (!buckets)
            return false;

        CombinedObjectNode* node = buckets + (aiCRC & (pTable->mask - 1));
        if (!node || !node->next)
            return false;

        do
        {
            if (node->formID == iFormID)
                return true;
            node = node->next;
            if (!node)
                return false;
        } while (node != pTable->end);

        return false;
    }
    return false;
}
}   // namespace f4m_1403b34c0

// @f4 0x1403b3590
namespace f4m_1403b3590 {
class TESObjectREFR;
class TESObjectCELL;

class TESForm {
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual TESObjectREFR* AsReference();
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectREFR : public TESForm {
public:
    unsigned long long unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60;
    unsigned long long unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0;
    TESObjectCELL* parentCell;
};

class TESObjectCELL {
public:
    static TESObjectREFR* IsCombinedObjectRef(unsigned int auiRefID);
    bool IsCombinedObjectRef(const TESObjectREFR& arRef) const;
};

// src: PC_PDB_2019 0x1403b3590
TESObjectREFR* TESObjectCELL::IsCombinedObjectRef(unsigned int auiRefID)
{
    TESObjectREFR* pRef = nullptr;
    TESForm* pForm = TESForm::GetFormByNumericID(auiRefID);
    if (pForm) {
        pRef = pForm->AsReference();
        if (pRef) {
            TESObjectCELL* pCell = pRef->parentCell;
            if (!pCell || !pCell->IsCombinedObjectRef(*pRef))
                pRef = nullptr;
        }
    }
    return pRef;
}
}   // namespace f4m_1403b3590

// @f4 0x1403b3820
namespace f4m_1403b3820 {
extern "C" int FUN_14035d330(void* a1, void* a2);

struct Some
{
    char pad000[0x188];
    char m_sub188[0x88];
    int m_i210;
};

struct Self
{
    char pad000[0xd0];
    Some* m_pD0;
};

bool FUN_1403b3820(Self* self)
{
    Some* p = self->m_pD0;
    bool result = false;
    if (p != NULL)
    {
        result = p->m_i210 != 0;
        if (result)
            return result;
    }
    else
        result = false;
    Some* q = self->m_pD0;
    if (q != NULL)
        result = FUN_14035d330((char*)q + 0x188, self) == 0;
    return result;
}
}   // namespace f4m_1403b3820

// @f4 0x1403b3870
namespace f4m_1403b3870 {
// src: reasoned — tests a count in an optional object state block.
uint32_t HasObjectStateCount(const void *object) {
  const void *state = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(object) + 0xD0);
  uint32_t result = 0;
  if (state) {
    result = *reinterpret_cast<const uint32_t *>(
                 static_cast<const uint8_t *>(state) + 0x210) != 0;
  }
  return result;
}
}   // namespace f4m_1403b3870

// @f4 0x1403b3890
namespace f4m_1403b3890 {
// The looked-up result with its type byte.  src: reasoned name
struct Result
{
    uint8_t pad000[0x1a];
    uint8_t field1a;   // +0x1a
};

// The object holding the lookup handle.  src: reasoned name
struct Object
{
    uint8_t pad000[0x48];
    void*   field48;   // +0x48
};

// Looks the handle up.  src: reasoned name
extern "C" Result* FUN_14008b130(void* p);
// Tests the result.  src: reasoned name
extern "C" int FUN_1404b09c0(Result* r);

// Returns true unless the result is missing or the type is the special one.
// src: reasoned name
bool FUN_1403b3890(Object* self)
{
    Result* r = FUN_14008b130(self->field48);
    if (r != NULL)
    {
        if (r->field1a == 0x5e)
            return FUN_1404b09c0(r) != 0;
        return true;
    }
    return false;
}
}   // namespace f4m_1403b3890

// @f4 0x1403b38d0
namespace f4m_1403b38d0 {
__int64 FUN_14008b130(__int64);
__int64 FUN_140d702a0(__int64);

struct Fl_32_48It { __int64* p; Fl_32_48It(__int64* q) : p(q) {} __int64& operator*() const { return *p; } Fl_32_48It& operator++() { ++p; return *this; } bool operator!=(const Fl_32_48It& o) const { return p != o.p; } }; struct Fl_32_48 { char p0[32]; __int64* data; char p1[8]; unsigned int count; bool empty() const { return count == 0; } Fl_32_48It begin() { return Fl_32_48It(empty() ? 0 : data); } Fl_32_48It end() { return Fl_32_48It(empty() ? 0 : data + count); } }; bool FUN_1403b38d0(__int64 a0, __int64 a1)
{
    __int64 v1004;
    ;
    __int64 v1010;
    __int64 v1019;
    unsigned int v1020;
    __int64 v1021;
    __int64 v1026;
    unsigned char v1035;
    __int64 v1038;
    bool v1039;
    __int64 v1044;
    ;
    ;
    __int64 v1055;
    ;
    ;
    ;
    ;
    unsigned char v1066;
    bool vret = false;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 72));
    ;
    v1010 = (__int64)FUN_14008b130((__int64)(v1004));
    v1019 = (__int64)(v1010);
    if (v1010 != (__int64)0) {
        v1020 = (unsigned int)(*(unsigned char*)((char*)(v1010) + 26));
        if (v1020 == (unsigned int)45) {
            v1021 = (__int64)((a1));
            v1026 = (__int64)FUN_140d702a0((__int64)(v1021));
            v1035 = (unsigned char)(v1026 == v1019);
            vret = (((unsigned char)(v1035)) != 0); goto L_ret;
        }
        if (v1020 == (unsigned int)94) {
            v1038 = (__int64)((a1));
            v1039 = 0;
            v1044 = (__int64)FUN_140d702a0((__int64)(v1038));



            v1055 = (__int64)(v1044);







            for (__int64 fl_x53 : *(Fl_32_48*)(v1019)) {

                if (fl_x53 == v1055) {
                v1039 = 1; break;
                }




            }

            vret = v1039; goto L_ret;
        }
    }
    v1066 = (unsigned char)((unsigned char)0);
    L_ret:; return vret;
}
}   // namespace f4m_1403b38d0

// @f4 0x1403b3b40
namespace f4m_1403b3b40 {
extern void* DAT_1458d0ac0;

void FUN_1403b32d0(void*, uint32_t, int);
uint32_t FUN_140d1db40(void*);

void FUN_1403b3b40(void* object)
{
    FUN_1403b32d0(object, FUN_140d1db40(DAT_1458d0ac0), 0);
}
}   // namespace f4m_1403b3b40

// @f4 0x1403b3b70
namespace f4m_1403b3b70 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

extern bool DAT_1436e9c00; // whether the feature is enabled

// src: modding community (Sky singleton)
struct Sky_1403b3b70
{
    uint8_t unk00[0x58];
    void*   unk58; // 0x58
};

extern Sky_1403b3b70* DAT_145aa4288;

struct Reference_1403b3b70;

struct Data_1403b3b70
{
    uint8_t  unk000[0x188];
    void*    first;  // 0x188
    void*    second; // 0x190
    uint8_t  unk198[0x78];
    uint32_t state;  // 0x210
};

void FUN_14035d490(void** first, void** second, Reference_1403b3b70* reference, uint32_t mode) throw();

struct Reference_1403b3b70
{
    void FUN_1403b3b70();

    uint8_t         unk00[0x40];
    uint8_t         flags; // 0x40
    uint8_t         unk41[0x8F];
    Data_1403b3b70* data;  // 0xD0
};

// In memory context 0x67: refreshes the reference's data when enabled, and marks it when it has nothing.
void Reference_1403b3b70::FUN_1403b3b70()
{
    MemoryContextScope scope(0x67);
    if (DAT_1436e9c00)
    {
        uint32_t mode = ((flags & 1) || DAT_145aa4288->unk58) ? 3 : 1;
        FUN_14035d490(&data->first, &data->second, this, mode);
    }
    if (!data->first)
    {
        data->state = 1;
    }
}
}   // namespace f4m_1403b3b70
