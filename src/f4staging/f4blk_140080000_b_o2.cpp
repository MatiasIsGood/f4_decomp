// src/f4staging/f4blk_140080000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSSimpleList.h"

// @f4 0x14008b010
namespace f4m_14008b010 {
// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
const BSExtraData* FUN_1400436a0(const class ExtraDataList* apList, uint8_t aeType);

enum FORM_TYPE {
    kFormType_NPC = 0x2d,
    kFormType_ACHR = 0x41
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    uint8_t unk08[0x1a - 0x08];
    uint8_t cFormType;
};

class TESNPC : public TESForm {};

// src: PC_PDB_2019 (class and member names)
class Actor : public TESForm {
public:
    TESNPC* GetNPC() const;
};

// The form as T when its type is T's, else null.
template <class T, FORM_TYPE Type>
inline T* FormCast(TESForm* apForm)
{
    if (!apForm) {
        return nullptr;
    }
    return apForm->cFormType == Type ? static_cast<T*>(apForm) : nullptr;
}

// src: PC_PDB_2019 (class name).  Reasoned fields: the owning form and the owning actor's form ID.
class ExtraOwnership : public BSExtraData {
public:
    TESForm* pOwner;
    unsigned int uiOwnerActorID;
};

enum EXTRA_DATA_TYPE {
    kExtraData_Ownership = 0x21
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    TESNPC* GetOwnerAsNPC() const;
};

// src: PC_PDB_2019 0x14008b010
TESNPC* ExtraDataList::GetOwnerAsNPC() const
{
    TESNPC* pNPC = nullptr;
    const ExtraOwnership* pExtra = static_cast<const ExtraOwnership*>(FUN_1400436a0(this, kExtraData_Ownership));
    if (pExtra) {
        TESForm* pOwner = pExtra->pOwner;
        Actor* pActor = nullptr;
        if (pExtra->uiOwnerActorID) {
            pActor = FormCast<Actor, kFormType_ACHR>(TESForm::GetFormByNumericID(pExtra->uiOwnerActorID));
        }
        if (pActor) {
            pNPC = pActor->GetNPC();
        } else {
            pNPC = FormCast<TESNPC, kFormType_NPC>(pOwner);
        }
    }
    return pNPC;
}
}   // namespace f4m_14008b010

// @f4 0x14008b090
namespace f4m_14008b090 {
extern "C" {
const uint8_t* FUN_1400436a0(const void* owner, uint8_t type);
void* FUN_140152c90(uint32_t formID);
}

// src: reasoned name
void* ResolveType41FormFromExtraData(const void* owner)
{
    void* result = 0;
    const uint8_t* extra = FUN_1400436a0(owner, 0x21);
    if (extra) {
        const uint32_t formID = *reinterpret_cast<const uint32_t*>(extra + 0x20);
        if (formID) {
            void* form = FUN_140152c90(formID);
            if (form && static_cast<const uint8_t*>(form)[0x1a] == 0x41)
                result = form;
        }
    }
    return result;
}
}   // namespace f4m_14008b090

// @f4 0x14008b0d0
namespace f4m_14008b0d0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
bool FUN_14008b0d0(void* a) { void* r = FUN_1400436a0(a, 0x21); return r && *(uint32_t*)((char*)r + 0x20) != 0; }
}   // namespace f4m_14008b0d0

// @f4 0x14008b100
namespace f4m_14008b100 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
struct R { char pad[0x18]; uint8_t v; };
bool FUN_14008b100(void* a) { R* r = (R*)FUN_1400436a0(a, 0x21); return r && *(uint8_t*)((char*)r + 0x24) != 0; }
}   // namespace f4m_14008b100

// @f4 0x14008b130
namespace f4m_14008b130 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* FUN_14008b130(void* a) { R* r = (R*)FUN_1400436a0(a, 0xa3); return r ? r->v : nullptr; }
}   // namespace f4m_14008b130

// @f4 0x14008b160
namespace f4m_14008b160 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* FUN_14008b160(void* a) { R* r = (R*)FUN_1400436a0(a, 0x22); return r ? r->v : nullptr; }
}   // namespace f4m_14008b160

// @f4 0x14008b190
namespace f4m_14008b190 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
int32_t FUN_14008b190(void* a) { void* r = FUN_1400436a0(a, 0x23); if (r) return *(int32_t*)((char*)r + 0x18); else return -1; }
}   // namespace f4m_14008b190

// @f4 0x14008b1d0
namespace f4m_14008b1d0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
uint8_t FUN_14008b1d0(void* a) { void* r = FUN_1400436a0(a, 0x1f); if (r) return *(uint8_t*)((char*)r + 0x18); else return 0; }
}   // namespace f4m_14008b1d0

// @f4 0x14008b220
namespace f4m_14008b220 {
class ExtraDataList;

bool FUN_140023f30(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLevelItem type and the extra-data presence test.
bool ContainsLevelItemExtraData(const ExtraDataList* list)
{
    const unsigned char levelItemType = 0x2e;
    return FUN_140023f30(list, levelItemType);
}
}   // namespace f4m_14008b220

// @f4 0x14008b230
namespace f4m_14008b230 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kOutfitItem and the locked ExtraDataList lookup.
BSExtraData* GetOutfitItemExtraData(const ExtraDataList* list)
{
    const unsigned char outfitItemType = 0x8e;
    return FUN_1400436a0(list, outfitItemType);
}
}   // namespace f4m_14008b230

// @f4 0x14008b240
namespace f4m_14008b240 {
extern "C" void* FUN_1400436a0(void* self, uint8_t type);

// src: reasoned name
uint32_t HasNonpositiveType25Value(void* self)
{
    void* entry = FUN_1400436a0(self, 0x25);
    if (entry)
        return 0.0f >= *reinterpret_cast<const float*>(static_cast<const char*>(entry) + 0x18);
    return 0;
}
}   // namespace f4m_14008b240

// @f4 0x14008b270
namespace f4m_14008b270 {
extern "C" {
const uint8_t* FUN_1400436a0(void* owner, uint8_t id);
extern float DAT_142c48d60;
}

// src: reasoned name
bool IsEntry25ValueBelowThreshold(void* owner)
{
    const uint8_t* entry = FUN_1400436a0(owner, 0x25);
    if (entry)
        return DAT_142c48d60 > *reinterpret_cast<const float*>(entry + 0x18);
    return false;
}
}   // namespace f4m_14008b270

// @f4 0x14008b2b0
namespace f4m_14008b2b0 {
extern "C" {
void* FUN_14008a430(void* owner);
uint32_t FUN_14015acb0(void* context, void* object);
const void* FUN_1400436a0(void* owner, uint8_t type);
extern const float DAT_142c4b1f0;
}

// src: reasoned name
float GetScaledCount(void* owner, void* context)
{
    uint32_t count = FUN_14015acb0(context, FUN_14008a430(owner));
    if (count != 0) {
        const void* modifier = FUN_1400436a0(owner, 0x25);
        float value = static_cast<float>(static_cast<int64_t>(count));
        if (modifier)
            return value * *reinterpret_cast<const float*>(
                static_cast<const uint8_t*>(modifier) + 0x18);
        return value;
    }
    return DAT_142c4b1f0;
}
}   // namespace f4m_14008b2b0

// @f4 0x14008b320
namespace f4m_14008b320 {
extern float DAT_142c4b1f0;
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
float FUN_14008b320(void* a) { void* r = FUN_1400436a0(a, 0x25); if (r) return *(float*)((char*)r + 0x18); else return DAT_142c4b1f0; }
}   // namespace f4m_14008b320

// @f4 0x14008b350
namespace f4m_14008b350 {
extern "C" const uint8_t* FUN_1400436a0(const void* extraDataList, uint8_t type);

// src: reasoned name from the ExtraCount lookup and default stack count.
int32_t GetExtraDataStackCount(const void* extraDataList)
{
    const uint8_t* extraCount = FUN_1400436a0(extraDataList, 0x24);
    if (extraCount)
        return *reinterpret_cast<const int16_t*>(extraCount + 0x18);
    return 1;
}
}   // namespace f4m_14008b350

// @f4 0x14008b380
namespace f4m_14008b380 {
extern "C" { void* FUN_1400436a0(void* a, uint8_t id); extern float DAT_142c4b1f0; }
float FUN_14008b380(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x27);
    return p ? *(float*)((char*)p + 0x18) : DAT_142c4b1f0;
}
}   // namespace f4m_14008b380

// @f4 0x14008b3b0
namespace f4m_14008b3b0 {
extern "C" { void* FUN_1400436a0(void* a, uint8_t id); extern float DAT_142c4b1f0; }
float FUN_14008b3b0(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x28);
    return p ? *(float*)((char*)p + 0x18) : DAT_142c4b1f0;
}
}   // namespace f4m_14008b3b0

// @f4 0x14008b3e0
namespace f4m_14008b3e0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
int FUN_14008b3e0(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x9c);
    return p ? *(int8_t*)((char*)p + 0x18) : 0;
}
}   // namespace f4m_14008b3e0

// @f4 0x14008b410
namespace f4m_14008b410 {
extern "C" { void* FUN_1400436a0(void* a, uint8_t id); extern float DAT_142c48d60; }
float FUN_14008b410(void* unused)
{
    void* p = FUN_1400436a0(unused, 0xb0);
    return p ? *(float*)((char*)p + 0x18) : DAT_142c48d60;
}
}   // namespace f4m_14008b410

// @f4 0x14008b440
namespace f4m_14008b440 {
extern "C" { void* FUN_1400436a0(void* a, uint8_t id); extern float DAT_142c48d60; }
float FUN_14008b440(void* unused)
{
    void* p = FUN_1400436a0(unused, 0xb0);
    return p ? *(float*)((char*)p + 0x1c) : DAT_142c48d60;
}
}   // namespace f4m_14008b440

// @f4 0x14008b470
namespace f4m_14008b470 {
extern "C" { void* FUN_1400436a0(void* a, uint8_t id); extern float DAT_142c48d60; }
float FUN_14008b470(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x2f);
    return p ? *(float*)((char*)p + 0x18) : DAT_142c48d60;
}
}   // namespace f4m_14008b470

// @f4 0x14008b4a0
namespace f4m_14008b4a0 {
struct Handle_14008b4a0
{
    uint32_t id;
    uint8_t flags0;             // 0x04
    uint8_t flags1;             // 0x05
};

struct BSExtraData
{
    char pad00[0x18];
};

struct ExtraHandle_14008b4a0 : public BSExtraData
{
    Handle_14008b4a0 handle;    // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

bool FUN_14008b4a0(ExtraDataList* list, Handle_14008b4a0* out)
{
    BSExtraData* extra = list->GetByType(0x4e);
    if (extra)
        *out = static_cast<ExtraHandle_14008b4a0*>(extra)->handle;
    else
    {
        out->id = 0xffffffff;
        out->flags0 = 0;
        out->flags1 = 0;
    }
    return extra != 0;
}
}   // namespace f4m_14008b4a0

// @f4 0x14008b4f0
namespace f4m_14008b4f0 {
// Stand-in for the record looked up by tag: only the five dwords copied out matter here.
struct TaggedRecord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    int32_t unk18;
    int32_t unk1C;
    int32_t unk20;
    int32_t unk24;
    int32_t unk28;
};

// Stand-in for the small result block the caller receives.
struct RecordSummary
{
    int32_t unk00;
    int32_t unk04;
    int32_t unk08;
    int32_t unk0C;
    int32_t unk10;
};

TaggedRecord* FUN_1400436a0(void* owner, char tag);

// Copies the five values of the record tagged 'y' into out; true when such a record exists.
bool FUN_14008b4f0(void* owner, RecordSummary* out)
{
    TaggedRecord* record = FUN_1400436a0(owner, 'y');
    if (record)
    {
        out->unk00 = record->unk18;
        out->unk04 = record->unk1C;
        out->unk08 = record->unk20;
        out->unk0C = record->unk24;
        out->unk10 = record->unk28;
    }
    return record != 0;
}
}   // namespace f4m_14008b4f0

// @f4 0x14008b540
namespace f4m_14008b540 {
// The value produced by a lookup: a 32-bit id followed by a 16-bit qualifier.
// A failed lookup is reported with the id set to -1 and the qualifier cleared.
struct RecordHandle {
    uint32_t id;
    uint8_t qualifierLow;
    uint8_t qualifierHigh;
    uint16_t reserved;
};

extern "C" void* FUN_1400436a0(void* arg, char code);

// ResolveRecordHandle: src: reasoned name (looks up a record by code and copies its stored handle).
void ResolveRecordHandle(void* arg, RecordHandle* out) {
    void* record = FUN_1400436a0(arg, (char)0x86);
    if (record) {
        *out = *(const RecordHandle*)((const char*)record + 0x18);
        return;
    }
    out->id = 0xffffffffu;
    out->qualifierLow = 0;
    out->qualifierHigh = 0;
}
}   // namespace f4m_14008b540

// @f4 0x14008b580
namespace f4m_14008b580 {
struct T
{
    uint8_t m_auGap00[0x18];
    void*   m_pField18;
};

struct Result
{
    uint32_t m_uField0;
    uint8_t  m_uField4;
    uint8_t  m_uField5;
};

extern "C" T* FUN_1400436a0(void* self, uint8_t c);

void FUN_14008b580(void* self, Result* out)
{
    T* p = FUN_1400436a0(self, 0x83);
    if (p)
    {
        *(void**)out = p->m_pField18;
    }
    else
    {
        out->m_uField0 = 0xffffffff;
        out->m_uField4 = 0;
        out->m_uField5 = 0;
    }
}
}   // namespace f4m_14008b580

// @f4 0x14008b5c0
namespace f4m_14008b5c0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
uint8_t FUN_14008b5c0(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x30);
    return p ? *(uint8_t*)((char*)p + 0x18) : 0xff;
}
}   // namespace f4m_14008b5c0

// @f4 0x14008b5f0
namespace f4m_14008b5f0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
void* FUN_14008b5f0(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x18);
    return p ? (char*)p + 0x18 : nullptr;
}
}   // namespace f4m_14008b5f0

// @f4 0x14008b620
namespace f4m_14008b620 {
// src: RTTI (class key)
class TESObjectREFR;

// src: modding community (Buffout 4 PDB)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of type T.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    Handle untyped;
};

// The handle that points at nothing.  src: reasoned (returned when the entry is missing)
extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;

// One entry of an object's extra data.  src: RTTI
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint8_t pad010[0x8];
};

// The extra-data entry of type 0x1C: the original reference and the container reference.  src: reasoned (class name unknown)
class ExtraReferenceHandleEntry : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> originalRef;   // src: reasoned (read at +0x18)
    BSPointerHandle<TESObjectREFR> containerRef;  // src: reasoned (read at +0x1C)
};

// The extra data of a form or reference.  src: modding community (Buffout 4 PDB)
class ExtraDataList {
public:
    // ExtraDataList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* FUN_1400436a0(uint8_t type) const;

    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

// The original reference handle, or the null handle.  src: modding community (Buffout 4 PDB)
BSPointerHandle<TESObjectREFR> ExtraDataList::GetOriginalReferenceHandle() const
{
    ExtraReferenceHandleEntry* extra = static_cast<ExtraReferenceHandleEntry*>(FUN_1400436a0(0x1C));
    return extra ? BSPointerHandle<TESObjectREFR>(extra->originalRef) : DAT_1438cce04;
}
}   // namespace f4m_14008b620

// @f4 0x14008b660
namespace f4m_14008b660 {
// src: RTTI (class key)
class TESObjectREFR;

// src: modding community (Buffout 4 PDB)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of type T.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    Handle untyped;
};

// The handle that points at nothing.  src: reasoned (returned when the entry is missing)
extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;

// One entry of an object's extra data.  src: RTTI
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint8_t pad010[0x8];
};

// The extra-data entry of type 0x1C: the original reference and the container reference.  src: reasoned (class name unknown)
class ExtraReferenceHandleEntry : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> originalRef;   // src: reasoned (read at +0x18)
    BSPointerHandle<TESObjectREFR> containerRef;  // src: reasoned (read at +0x1C)
};

// The extra data of a form or reference.  src: modding community (Buffout 4 PDB)
class ExtraDataList {
public:
    // ExtraDataList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* FUN_1400436a0(uint8_t type) const;

    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
};

// The container reference, or the null handle.  src: modding community (Buffout 4 PDB)
BSPointerHandle<TESObjectREFR> ExtraDataList::GetContainerReferenceHandle() const
{
    ExtraReferenceHandleEntry* extra = static_cast<ExtraReferenceHandleEntry*>(FUN_1400436a0(0x1C));
    return extra ? BSPointerHandle<TESObjectREFR>(extra->containerRef) : DAT_1438cce04;
}
}   // namespace f4m_14008b660

// @f4 0x14008b6a0
namespace f4m_14008b6a0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
void* FUN_14008b6a0(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x19);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace f4m_14008b6a0

// @f4 0x14008b6d0
namespace f4m_14008b6d0 {
// FUN_14008b6d0: returns the byte value of the type-0x19 extra data, or 0 when there is none.

struct ExtraData19
{
    unsigned char pad00[0x28];
    uint8_t value;
};

struct ExtraDataList
{
    uint8_t FUN_14008b6d0();
    ExtraData19* FUN_1400436a0(uint8_t a_type);
};

uint8_t ExtraDataList::FUN_14008b6d0()
{
    ExtraData19* extra = FUN_1400436a0(0x19);
    if (extra) {
        return extra->value;
    }
    return 0;
}
}   // namespace f4m_14008b6d0

// @f4 0x14008b700
namespace f4m_14008b700 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
uint32_t FUN_14008b700(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x19);
    return p ? *(uint8_t*)((char*)p + 0x29) : 0;
}
}   // namespace f4m_14008b700

// @f4 0x14008b730
namespace f4m_14008b730 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
void* FUN_14008b730(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x1a);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace f4m_14008b730

// @f4 0x14008b760
namespace f4m_14008b760 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
uint32_t FUN_14008b760(void* unused)
{
    void* p = FUN_1400436a0(unused, 0x19);
    return p ? *(uint32_t*)((char*)p + 0x20) : 0;
}
}   // namespace f4m_14008b760

// @f4 0x14008b790
namespace f4m_14008b790 {
extern "C" {
const uint8_t* FUN_1400436a0(void* object, uint8_t type);
extern const uint32_t DAT_1438cce04;
}

// src: reasoned name based on the type 0x19 lookup and fallback value
uint32_t* CopyType19Value(void* object, uint32_t* result)
{
    const uint8_t* entry = FUN_1400436a0(object, 0x19);
    const uint32_t* value = entry
        ? reinterpret_cast<const uint32_t*>(entry + 0x24)
        : &DAT_1438cce04;
    *result = *value;
    return result;
}
}   // namespace f4m_14008b790

// @f4 0x14008b7d0
namespace f4m_14008b7d0 {
extern void* FUN_1400436a0(void*, uint8_t);

void* FUN_14008b7d0(void* self)
{
    void* p = FUN_1400436a0(self, 52);
    void* result = 0;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_14008b7d0

// @f4 0x14008b800
namespace f4m_14008b800 {
extern void* FUN_1400436a0(void*, uint8_t);

uint32_t FUN_14008b800(void* self)
{
    void* p = FUN_1400436a0(self, 46);
    uint32_t result = 0;
    if (p)
        result = *(uint32_t*)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_14008b800

// @f4 0x14008b830
namespace f4m_14008b830 {
extern void* FUN_1400436a0(void*, uint8_t);

void* FUN_14008b830(void* self)
{
    void* p = FUN_1400436a0(self, 11);
    void* result = 0;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_14008b830

// @f4 0x14008b860
namespace f4m_14008b860 {
extern void* FUN_1400436a0(void*, uint8_t);

void* FUN_14008b860(void* self)
{
    void* p = FUN_1400436a0(self, 20);
    void* result = 0;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_14008b860

// @f4 0x14008b890
namespace f4m_14008b890 {
extern void* FUN_1400436a0(void*, uint8_t);

extern void FUN_141b41fe0(void*);

void FUN_14008b890(void* self)
{
    void* p = FUN_1400436a0(self, 0x40);
    if (p)
        FUN_141b41fe0((char*)p + 0x18);
}
}   // namespace f4m_14008b890

// @f4 0x14008b8c0
namespace f4m_14008b8c0 {
extern "C" {
void* FUN_1400436a0(void* form, uint8_t type);
void FUN_1401b2d50(void* string, const char* text);
int FUN_142936bcc(void (*callback)());
void DAT_142b543e0();

extern const char DAT_142c4bb83[];
extern const char* DAT_1458d0690;
extern uint32_t DAT_1458d0698;
}

// src: reasoned name
const char* const* GetFormStringOrDefault(void* form)
{
    const unsigned char* typedForm =
        static_cast<const unsigned char*>(FUN_1400436a0(form, 0xA8));
    if (typedForm) {
        const unsigned char* data =
            *reinterpret_cast<const unsigned char* const*>(typedForm + 0x18);
        if (data)
            return reinterpret_cast<const char* const*>(data + 0x28);
    }

    if ((DAT_1458d0698 & 1) == 0) {
        DAT_1458d0698 |= 1;
        FUN_1401b2d50(&DAT_1458d0690, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b543e0);
    }
    return &DAT_1458d0690;
}
}   // namespace f4m_14008b8c0

// @f4 0x14008b930
namespace f4m_14008b930 {
extern void* FUN_1400436a0(void*, uint8_t);

void* FUN_14008b930(void* self)
{
    void* p = FUN_1400436a0(self, 168);
    void* result = 0;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace f4m_14008b930

// @f4 0x14008b960
namespace f4m_14008b960 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class BGSMessage;

class BSExtraData
{
public:
    BSExtraData() throw() : next(0), flags(0) {}
    virtual ~BSExtraData();
    virtual uint8_t GetType() const;

    BSExtraData* next;              // 0x08
    uint16_t flags;                 // 0x10
    uint8_t type;                   // 0x12
};

class ExtraTeleportName : public BSExtraData
{
public:
    ExtraTeleportName() throw() : message(0) { type = 0xa8; }
    virtual ~ExtraTeleportName();
    virtual uint8_t GetType() const;

    BGSMessage* message;            // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
    bool RemoveExtra(uint8_t type) throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();

    // src: PC_PDB_2019 0x14008b960
    void SetTeleportNameMessage(BGSMessage* apName);
};

void ExtraDataList::SetTeleportNameMessage(BGSMessage* apName)
{
    if (apName)
    {
        ExtraTeleportName* extra = (ExtraTeleportName*)GetExtraData(0xa8);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraTeleportName() : 0;
            AddExtra(extra);
        }
        extra->message = apName;
    }
    else
    {
        RemoveExtra(0xa8);
    }
}
}   // namespace f4m_14008b960

// @f4 0x14008ba20
namespace f4m_14008ba20 {
extern "C" void* FUN_1400436a0(void* form, uint8_t type);

// One keyed entry: the key pointer and a byte payload.
// src: reasoned name
struct Entry {
    void* key;      // +0x00
    uint8_t value;  // +0x08
};

// A node of the bucket's chain.
// src: reasoned name
struct Node {
    Entry* entry;  // +0x00
    Node* next;    // +0x08
};

// The per-type lookup table hangs its first chain at +0x18.
// src: reasoned name
struct LookupTable {
    char pad0[0x18];
    Node* head;  // +0x18
};

// Finds the payload recorded for the key in the table of the given type.
// src: reasoned name
uint8_t LookupByKey(void* form, void* key)
{
    LookupTable* table = reinterpret_cast<LookupTable*>(FUN_1400436a0(form, 0x1b));
    if (!table)
        return 0xff;
    for (Node* node = table->head; node != NULL; node = node->next) {
        Entry* entry = node->entry;
        if (!entry)
            return 0xff;
        if (entry->key == key)
            return entry->value;
    }
    return 0xff;
}
}   // namespace f4m_14008ba20

// @f4 0x14008bc20
namespace f4m_14008bc20 {
// src: PC_PDB_2019 0x14008bc20

class MemoryManager
{
public:
    static void FUN_141b0f450(char* manager, uint32_t* initFence);
    void FUN_141b0f2e0(void* memory, bool aligned);
};

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(DAT_1438cc980), &DAT_1438cce00);
    }
    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->FUN_141b0f2e0(memory, false);
}

extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

class PackageSchedule
{
public:
    float FUN_140728f00();

    uint8_t unknown00[8];
    int32_t hour;
};

class TESPackage
{
public:
    uint8_t unknown00[0x50];
    PackageSchedule schedule;
};

// A package that runs once on a given day.
struct RunOncePackage
{
    TESPackage* package;
    char day;
};

typedef BSSimpleList<RunOncePackage*> RunOnceList;

void FUN_1400aa7a0(RunOnceList* list);

inline void DeleteNode(RunOnceList* node)
{
    FUN_1400aa7a0(node);
    FreeMemory(node);
}

struct BSExtraData
{
    void* vtable;
    BSExtraData* next;
    uint8_t type;
};

struct ExtraRunOncePacks : BSExtraData
{
    RunOnceList* packs;
};

class ExtraDataList
{
public:
    BSExtraData* FUN_1400436a0(uint8_t type);

    void CheckRemoveRunOnceDayPackage(char acday);
};

void ExtraDataList::CheckRemoveRunOnceDayPackage(char acday)
{
    ExtraRunOncePacks* extra = static_cast<ExtraRunOncePacks*>(FUN_1400436a0(0x1b));
    if (!extra)
    {
        return;
    }

    AllocationContextScope scope;
    scope.Enter(0x5e);
    RunOnceList* node = extra->packs;
    while (node)
    {
        RunOncePackage* runOnce = node->m_item;
        if (!runOnce)
        {
            break;
        }
        bool bpastDay = false;
        TESPackage* package = runOnce->package;
        if (package)
        {
            const int32_t hour = package->schedule.hour;
            if (package->schedule.FUN_140728f00() + static_cast<float>(hour) >= 21.0f)
            {
                bpastDay = true;
            }
        }
        if (runOnce->day == acday && !bpastDay)
        {
            node = node->m_pkNext;
        }
        else
        {
            RunOnceList* list = extra->packs;
            RunOnceList* next = list->m_pkNext;
            if (next || list->m_item)
            {
                RunOnceList* found = list;
                RunOnceList* previous = list;
                while (found && found->m_item != runOnce)
                {
                    previous = found;
                    found = found->m_pkNext;
                }
                if (found)
                {
                    if (found == list)
                    {
                        if (next)
                        {
                            list->m_pkNext = next->m_pkNext;
                            list->m_item = next->m_item;
                            next->m_pkNext = 0;
                            DeleteNode(next);
                        }
                        else
                        {
                            list->m_item = 0;
                        }
                    }
                    else
                    {
                        previous->m_pkNext = found->m_pkNext;
                        found->m_pkNext = 0;
                        DeleteNode(found);
                    }
                }
            }
            FreeMemory(runOnce);
            node = extra->packs;
        }
    }
    scope.Leave();
}
}   // namespace f4m_14008bc20

// @f4 0x14008be50
namespace f4m_14008be50 {
struct ListItem {
    void* target;
};

struct ListItemNode {
    ListItem* item;
    ListItemNode* next;
};

struct TaggedRecord {
    uint8_t unk00[0x18];
    ListItemNode* items;
};

TaggedRecord* FUN_1400436a0(void* owner, char tag);

// Whether the owner's tag-0x1b record lists the target.
bool FUN_14008be50(void* owner, void* target) {
    TaggedRecord* record = FUN_1400436a0(owner, 0x1b);
    if (record) {
        for (ListItemNode* node = record->items; node; node = node->next) {
            ListItem* item = node->item;
            if (!item) {
                break;
            }
            if (item->target == target) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_14008be50

// @f4 0x14008bea0
namespace f4m_14008bea0 {
struct ExtraDataList;
struct BSExtraData;

extern "C" BSExtraData* FUN_1400436a0(ExtraDataList*, uint8_t);

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }

    NiPoint3(float aX, float aY, float aZ)
    {
        x = aX;
        y = aY;
        z = aZ;
    }
};

struct ExtraDistantData
{
    void* vftable;
    uint64_t typeAndRefCount;
    uint64_t flags;
    NiPoint3 normal;
};

struct ExtraDataList
{
    NiPoint3 FUN_14008bea0();
};

NiPoint3 ExtraDataList::FUN_14008bea0()
{
    ExtraDistantData* pDistantData = reinterpret_cast<ExtraDistantData*>(FUN_1400436a0(this, static_cast<uint8_t>(0x13)));
    if (pDistantData != 0)
    {
        return pDistantData->normal;
    }
    return NiPoint3(0.0f, 0.0f, 0.97f);
}
}   // namespace f4m_14008bea0

// @f4 0x14008bef0
namespace f4m_14008bef0 {
extern "C" {
extern uint32_t DAT_1438cce04;
}

// A game form: the fields this routine reads and writes.
struct GameForm {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t formId;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t sourceId;
};

// Dispatch table of the resolver returned by the id lookup: the dispatch
// entry for the reference conversion sits at its published offset.
typedef void* VTableSlot;
struct ResolverVTable {
    VTableSlot slot00, slot01, slot02, slot03, slot04, slot05, slot06, slot07;
    VTableSlot slot08, slot09, slot0a, slot0b, slot0c, slot0d, slot0e, slot0f;
    VTableSlot slot10, slot11, slot12, slot13, slot14, slot15, slot16, slot17;
    VTableSlot slot18, slot19, slot1a, slot1b, slot1c, slot1d, slot1e, slot1f;
    VTableSlot slot20, slot21, slot22, slot23, slot24, slot25, slot26, slot27;
    VTableSlot slot28, slot29, slot2a, slot2b, slot2c, slot2d, slot2e, slot2f;
    VTableSlot slot30, slot31, slot32;
    void* (*resolveReference)(void* self);
};

struct ReferenceResolver {
    ResolverVTable* vtable;
};

extern "C" {
GameForm* FUN_1400436a0(GameForm* form, uint8_t code);
bool FUN_140023f30(GameForm* form, uint8_t code);
ReferenceResolver* FUN_140152c90(uint32_t id);
uint32_t* FUN_140411410(void* reference, uint32_t* out);
}

// Resolves the form id held by a form, following a secondary lookup when the
// primary id is still the default, and writes the resolved id to the caller.
uint32_t* FUN_14008bef0(GameForm* form, uint32_t* __restrict out)
{
    *out = DAT_1438cce04;
    GameForm* primary = FUN_1400436a0(form, 0x36);
    if (primary) {
        uint32_t id = primary->formId;
        *out = id;
        if (id == DAT_1438cce04) {
            if (FUN_140023f30(form, 0xb3)) {
                GameForm* secondary = FUN_1400436a0(form, 0xb3);
                ReferenceResolver* resolver = FUN_140152c90(secondary->sourceId);
                if (resolver) {
                    void* reference = resolver->vtable->resolveReference(resolver);
                    if (reference) {
                        uint32_t resolved;
                        uint32_t* result = FUN_140411410(reference, &resolved);
                        uint32_t value = *result;
                        *out = value;
                        primary->formId = value;
                    }
                }
            }
        }
    }
    return out;
}
}   // namespace f4m_14008bef0
