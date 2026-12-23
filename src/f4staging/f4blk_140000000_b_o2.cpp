// src/f4staging/f4blk_140000000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "Setting.h"
#include <float.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14000b000
namespace f4m_14000b000 {
extern void* DAT_1458cd038;

// Returns the global pointer stored at DAT_1458cd038.
void* FUN_14000b000()
{
    return DAT_1458cd038;
}
}   // namespace f4m_14000b000

// @f4 0x14000b010
namespace f4m_14000b010 {
extern void* DAT_1458cd038;

// Returns the global pointer stored at DAT_1458cd038.
void* FUN_14000b010()
{
    return DAT_1458cd038;
}
}   // namespace f4m_14000b010

// @f4 0x14000b020
namespace f4m_14000b020 {
extern void* DAT_1458cd038;

// Returns the address of the global slot DAT_1458cd038.
void** FUN_14000b020()
{
    return &DAT_1458cd038;
}
}   // namespace f4m_14000b020

// @f4 0x14000b030
namespace f4m_14000b030 {
// Returns the low 21 bits of a 32-bit flags word.
uint32_t FUN_14000b030(const uint32_t* flags)
{
    return *flags & 0x1FFFFF;
}
}   // namespace f4m_14000b030

// @f4 0x14000b040
namespace f4m_14000b040 {
struct Object_14000b040
{
    uint8_t unk00[0xC];
    uint8_t value; // 0x0C
};

// Returns the address of the member at offset 0xC.
uint8_t* FUN_14000b040(Object_14000b040* object)
{
    return &object->value;
}
}   // namespace f4m_14000b040

// @f4 0x14000b050
namespace f4m_14000b050 {
// Returns the low 10 bits of the word stored at offset 8.
struct Unk14000b050 {
    void* unk00;
    unsigned int unk08;
};

unsigned int FUN_14000b050(Unk14000b050* obj) {
    return obj->unk08 & 0x3ff;
}
}   // namespace f4m_14000b050

// @f4 0x14000b060
namespace f4m_14000b060 {
struct Record_14000b060
{
    __m128 field00, field10, field20;
    __m128 value;
};

// src: reasoned - copies the record's aligned vector to the destination.
__m128* CopyRecordVector(const Record_14000b060* record, __m128* destination)
{
    *destination = record->value;
    return destination;
}
}   // namespace f4m_14000b060

// @f4 0x14000b070
namespace f4m_14000b070 {
struct StaticTypeIdentity;
extern const StaticTypeIdentity DAT_1458cd030;

class BGSAIWorldLocationPrimitive;
class BGSAIWorldLocation;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation> {
public:
    virtual const void* FUN_14000b070() const;
};

const void* BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation>::FUN_14000b070() const
{
    return &DAT_1458cd030;
}
}   // namespace f4m_14000b070

// @f4 0x14000b080
namespace f4m_14000b080 {
void* FUN_14000b080(__m128* src, void* dest, uint32_t idx)
{
    __m128 v = src[idx];
    _mm_store_ps((float*)dest, v);
    return dest;
}
}   // namespace f4m_14000b080

// @f4 0x14000b0a0
namespace f4m_14000b0a0 {
void* FUN_14000b0a0(const float* source, float* destination)
{
    _mm_store_ps(destination, _mm_load_ps(source));
    return destination;
}
}   // namespace f4m_14000b0a0

// @f4 0x14000b0b0
namespace f4m_14000b0b0 {
struct RefObj_b0b0 {
    virtual void vfunc0();
    virtual void vfunc1();
    volatile long refCount;
};

void FUN_14000b0b0(void* unused, RefObj_b0b0* obj)
{
    if (!obj)
        return;
    long n = _InterlockedExchangeAdd(&obj->refCount, -1) - 1;
    if ((n & 0x3ff) != 0)
        return;
    obj->vfunc1();
}
}   // namespace f4m_14000b0b0

// @f4 0x14000b0e0
namespace f4m_14000b0e0 {
struct RefObj_b0e0 {
    virtual void vfunc0();
    virtual void vfunc1();
    volatile long refCount;
};

struct Holder_b0e0 {
    char pad[0x20];
    RefObj_b0e0 ref;
};

void FUN_14000b0e0(void* unused, Holder_b0e0* holder)
{
    if (!holder)
        return;
    RefObj_b0e0* ref = &holder->ref;
    long n = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
    if ((n & 0x3ff) != 0)
        return;
    ref->vfunc1();
}
}   // namespace f4m_14000b0e0

// @f4 0x14000b110
namespace f4m_14000b110 {
// FUN_14000b110: OR two masks and store to the out dword.
// src: reasoned â€” register operands show a plain int-or combine.
void FUN_14000b110(int* out, int a, int b) { *out = a | b; }
}   // namespace f4m_14000b110

// @f4 0x14000b120
namespace f4m_14000b120 {
struct Obj {
    int m_value;
};

void FUN_14000b120(Obj* self) { self->m_value = 0; }
}   // namespace f4m_14000b120

// @f4 0x14000b130
namespace f4m_14000b130 {
struct Holder130a { void* ptr; uint32_t raw; };

void FUN_14000b130(Holder130a* self, uint32_t value)
{
    self->raw &= 0x3ff;
    self->raw |= (value << 11) | (1u << 10);
}
}   // namespace f4m_14000b130

// @f4 0x14000b150
namespace f4m_14000b150 {
struct Self14000b150 {
    
    unsigned int value;
};

// src: reasoned - sets flag bits in the dword at 0x0
void FUN_14000b150(Self14000b150* self)
{
    self->value |= 0x4000000;
}
}   // namespace f4m_14000b150

// @f4 0x14000b160
namespace f4m_14000b160 {
struct VectorHolder
{
    uint8_t header[0x30];
    __m128 value;   // 0x30
};

// Stores a 16-byte aligned vector into the member at offset 0x30.
void FUN_14000b160(VectorHolder* holder, const __m128* value)
{
    holder->value = *value;
}
}   // namespace f4m_14000b160

// @f4 0x14000b170
namespace f4m_14000b170 {
// Stores the vector at index.
void FUN_14000b170(__m128* vectors, uint32_t index, const __m128& value)
{
    vectors[index] = value;
}
}   // namespace f4m_14000b170

// @f4 0x14000b180
namespace f4m_14000b180 {
// FUN_14000b180: copy one aligned 16-byte SSE vector from src to dst.
void FUN_14000b180(__m128* dst, const __m128* src) {
    *dst = *src;
}
}   // namespace f4m_14000b180

// @f4 0x14000b190
namespace f4m_14000b190 {
class BSReadWriteLock
{
public:
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy;

template <>
struct BSAutoLockWriteLockPolicy<BSReadWriteLock>
{
    static void Unlock(BSReadWriteLock& aLock);
};

// src: PC_PDB_2019 0x14000b190
void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Unlock(BSReadWriteLock& aLock)
{
    aLock.UnlockWrite();
}
}   // namespace f4m_14000b190

// @f4 0x14000b1a0
namespace f4m_14000b1a0 {
// Does nothing (an empty override or callback).
void FUN_14000b1a0()
{
}
}   // namespace f4m_14000b1a0

// @f4 0x14000b1b0
namespace f4m_14000b1b0 {
// Returns the 128-bit vector stored at the argument.
__m128 FUN_14000b1b0(__m128* p)
{
    return *p;
}
}   // namespace f4m_14000b1b0

// @f4 0x14000b1c0
namespace f4m_14000b1c0 {
void FUN_14000b1c0(__m128* destination, const __m128* source)
{
    *destination = *source;
}
}   // namespace f4m_14000b1c0

// @f4 0x14000b1d0
namespace f4m_14000b1d0 {
__m128 FUN_14000b1d0(const __m128* left, const __m128* right)
{
    return _mm_add_ps(*left, *right);
}
}   // namespace f4m_14000b1d0

// @f4 0x14000b1e0
namespace f4m_14000b1e0 {
__m128 FUN_14000b1e0(const __m128* left, const __m128* right)
{
    return _mm_mul_ps(*left, *right);
}
}   // namespace f4m_14000b1e0

// @f4 0x14000b1f0
namespace f4m_14000b1f0 {
// Broadcast a scalar float across all four lanes of the vector.
__m128 FUN_14000b1f0(float f)
{
    return _mm_set1_ps(f);
}
}   // namespace f4m_14000b1f0

// @f4 0x14000b200
namespace f4m_14000b200 {
// Holds one pointer as its first member.
struct FirstPointer
{
    void* unk00;   // 00
};

void* FUN_14000b200(FirstPointer* self)
{
    return self->unk00;
}
}   // namespace f4m_14000b200

// @f4 0x14000b220
namespace f4m_14000b220 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14000b220(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14000b220

// @f4 0x14000b240
namespace f4m_14000b240 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14000b240(void **item);
};

bool HolderStub::FUN_14000b240(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14000b240

// @f4 0x14000b280
namespace f4m_14000b280 {
// src: RTTI (??_7BGSAIWorldLocationRefRadius@@6B@) and PDB 1.10.155
struct BGSAIWorldLocationRefRadius {
    virtual ~BGSAIWorldLocationRefRadius() {}

    uint64_t locationRef;
    uint64_t radius;
    bool enabled;

    BGSAIWorldLocationRefRadius();
};

BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius()
{
    memset(&locationRef, 0, sizeof(uint64_t));
    radius = 0;
    enabled = true;
}
}   // namespace f4m_14000b280

// @f4 0x14000b2b0
namespace f4m_14000b2b0 {
// src: PC_PDB_2019 0x14000b2b0

// The reference-counted pointer the constructor takes.
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;  // 0x00
};

// A handle into the game's reference table.
template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;  // 0x00
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle() : handle(0) {}

    unsigned int handle;  // 0x00
};

// The base form of a reference. Only the vtable slot used by the constructor is
// declared; the slots before it are named by their vtable offsets.
class TESForm
{
public:
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void slot50();
    virtual void slot58();
    virtual void slot60();
    virtual void slot68();
    virtual void slot70();
    virtual void slot78();
    virtual void slot80();
    virtual void slot88();
    virtual void slot90();
    virtual void slot98();
    virtual void slotA0();
    virtual void slotA8();
    virtual void slotB0();
    virtual void slotB8();
    virtual void slotC0();
    virtual void slotC8();
    virtual void slotD0();
    virtual void slotD8();
    virtual void slotE0();
    virtual void slotE8();
    virtual bool IsUsable();
};

class TESObjectREFR;

// A placed reference. Only the members the constructor uses are named.
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool IsFurniture() const;

    unsigned long long unk000;  // 0x000
    unsigned long long unk008;  // 0x008
    unsigned long long unk010;  // 0x010
    unsigned long long unk018;  // 0x018
    unsigned long long unk020;  // 0x020
    unsigned long long unk028;  // 0x028
    unsigned long long unk030;  // 0x030
    unsigned long long unk038;  // 0x038
    unsigned long long unk040;  // 0x040
    unsigned long long unk048;  // 0x048
    unsigned long long unk050;  // 0x050
    unsigned long long unk058;  // 0x058
    unsigned long long unk060;  // 0x060
    unsigned long long unk068;  // 0x068
    unsigned long long unk070;  // 0x070
    unsigned long long unk078;  // 0x078
    unsigned long long unk080;  // 0x080
    unsigned long long unk088;  // 0x088
    unsigned long long unk090;  // 0x090
    unsigned long long unk098;  // 0x098
    unsigned long long unk0A0;  // 0x0a0
    unsigned long long unk0A8;  // 0x0a8
    unsigned long long unk0B0;  // 0x0b0
    unsigned long long unk0B8;  // 0x0b8
    unsigned long long unk0C0;  // 0x0c0
    unsigned long long unk0C8;  // 0x0c8
    unsigned long long unk0D0;  // 0x0d0
    unsigned long long unk0D8;  // 0x0d8
    TESForm* baseForm;          // 0x0e0
};

extern const float DAT_1436cb468;
extern const float DAT_14371b468;
extern const float DAT_14371aa90;
extern const float DAT_14371aaa8;
extern const float DAT_14371b450;
extern const float DAT_14371c2a8;
extern const float DAT_14371c308;
extern const float DAT_14371c2c0;
extern const float DAT_14371b438;
extern TESForm* DAT_1459d6f18;

// An AI world location that points at a reference with a radius.
class BGSAIWorldLocationRefRadius
{
public:
    BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>& aspRef, float afRadius);

    virtual void slot00();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x08
    float fRadius;                                                         // 0x0c
    float fHeight;                                                         // 0x10
    float fAngleTolerance;                                                 // 0x14
    bool bPreferSoftPathing;                                               // 0x18
};

BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>& aspRef, float afRadius)
    : hRef(aspRef->GetHandle())
{
    fRadius = 0.0f;
    fHeight = afRadius > DAT_14371b468 ? afRadius : DAT_14371b468;
    TESForm* pBase = aspRef->baseForm;
    bPreferSoftPathing = true;
    if (pBase->IsUsable() || pBase == DAT_1459d6f18)
    {
        fRadius = afRadius > DAT_14371aaa8 ? afRadius : DAT_14371aaa8;
        fAngleTolerance = DAT_1436cb468 * DAT_14371c2c0;
    }
    else if (aspRef->IsFurniture())
    {
        fRadius = afRadius > DAT_14371aa90 ? afRadius : DAT_14371aa90;
        fAngleTolerance = DAT_14371c2a8 * DAT_1436cb468;
        bPreferSoftPathing = DAT_14371aa90 >= afRadius;
    }
    else
    {
        bool preferSoft = DAT_14371b450 > afRadius;
        fAngleTolerance = DAT_14371c308 * DAT_1436cb468;
        fRadius = preferSoft ? DAT_14371b438 : afRadius;
        bPreferSoftPathing = preferSoft;
    }
}
}   // namespace f4m_14000b2b0

// @f4 0x14000b400
namespace f4m_14000b400 {
class TESFile;
class TESForm;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class TBO_InstanceData;

// The base of the parts a form is built from.  src: PC_PDB_2019 (class name); virtual functions src: modding
// community (CommonLibF4), order checked against the executable's vtable
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* apComponent, TESForm* apForm);
    virtual void CopyComponent(BaseFormComponent* apComponent);
};
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); virtual functions src: modding community
// (CommonLibF4; slots 0x0C, 0x10 and 0x1A agree with the bound names)
class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, void* apCopyMap);
    virtual bool AddChange(uint32_t auiChangeFlags);
    virtual void RemoveChange(uint32_t auiChangeFlags);
    virtual bool FindInFileFast(TESFile* apFile);
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void Revert(BGSLoadFormBuffer* apBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual uint8_t GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, uint32_t auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData* apData) const;
    virtual bool IsHeadingMarker() const;
};
// A form with a size in the world.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
};

// A handle (an index into the handle table) that finds an object while it exists.  src: PC_PDB_2019 (class names);
// layout src: modding community (CommonLibF4)
template <int FreeListBits, int AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// A reference: one placed instance of a base object.  src: PC_PDB_2019 (class name); layout src: reasoned
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> GetHandle();
    // src: PC_PDB_2019 (bound name)
    bool IsFurniture() const;
    char unk00[0xe0];
    TESBoundObject* pObjectReference;
};
// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

// src: PC_PDB_2019 (data names)
extern SettingT<GameSettingCollection> fAIMinLocationHeight;
extern SettingT<GameSettingCollection> fAIFurnitureDestinationRadius;
extern SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance;
extern SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation;
extern SettingT<GameSettingCollection> fDefaultAngleTolerance;
extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius;
extern SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance;
// The base object of heading markers.  src: reasoned
extern TESBoundObject* DAT_1459d6f18;

// A place an actor can go to: a reference and the radius around it (its base, BGSTypedItem, is not modelled).  src:
// PC_PDB_2019 (class name, field names)
class BGSAIWorldLocationRefRadius {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>& aspRef, float afRadius, float afHeight);
    virtual ~BGSAIWorldLocationRefRadius();
    BSPointerHandle<TESObjectREFR> hRef;
    float fRadius;
    float fHeight;
    float fAngleTolerance;
    bool bPreferSoftPathing;
};

BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>& aspRef, float afRadius, float afHeight)
    : hRef(aspRef->GetHandle()), fRadius(0.0f),
      fHeight(afHeight > fAIMinLocationHeight.uValue.f ? afHeight : fAIMinLocationHeight.uValue.f)
{
    TESBoundObject* pBase = aspRef->pObjectReference;
    if (!pBase->IsHeadingMarker() && pBase != DAT_1459d6f18) {
        if (aspRef->IsFurniture()) {
            fRadius = afRadius > fAIFurnitureDestinationRadius.uValue.f ? afRadius : fAIFurnitureDestinationRadius.uValue.f;
            fAngleTolerance = fFurnitureMarkerAngleTolerance.uValue.f * 0.017453292f;
            bPreferSoftPathing = fAIFurnitureDestinationRadius.uValue.f >= afRadius;
        } else {
            bool bForce = fAIDistanceRadiusForceToMinLocation.uValue.f > afRadius;
            fAngleTolerance = fDefaultAngleTolerance.uValue.f * 0.017453292f;
            if (bForce)
                afRadius = fAIDistanceRadiusMinLocation.uValue.f;
            fRadius = afRadius;
            bPreferSoftPathing = bForce;
        }
    } else {
        fRadius = afRadius > fAIMarkerDestinationRadius.uValue.f ? afRadius : fAIMarkerDestinationRadius.uValue.f;
        fAngleTolerance = fHeadingMarkerAngleTolerance.uValue.f * 0.017453292f;
        bPreferSoftPathing = true;
    }
}
}   // namespace f4m_14000b400

// @f4 0x14000b560
namespace f4m_14000b560 {
// addr: 0x14000b560
// src: RTTI, PC_PDB_2019 0x14000b560

extern __declspec(thread) int DAT_146a8c9c0;

struct BSHandleRefObject_14000b560
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_14000b560
{
    char pad00[0x20];
    BSHandleRefObject_14000b560 handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject_14000b560* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
};

struct IAIWorldLocation_14000b560
{
    void* vftable;
};

struct BGSAIWorldLocationRefRadius_14000b560;

bool FUN_14000ac90(const uint32_t* handle, TESObjectREFR_14000b560** out) throw();
BGSAIWorldLocationRefRadius_14000b560* FUN_14000bfd0(TESObjectREFR_14000b560** spref, float radius, float height) throw();

struct MemContextScope_14000b560
{
    int saved;
    MemContextScope_14000b560(int ctx) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemContextScope_14000b560() throw() { DAT_146a8c9c0 = saved; }
};

struct BGSAIWorldLocationRefRadius_14000b560 : IAIWorldLocation_14000b560
{
    uint32_t hRef;
    float fRadius;
    float fHeight;
    float fAngleTolerance;
    bool bPreferSoftPathing;

    IAIWorldLocation_14000b560* FUN_14000b560() const;
};


struct NiPointer_14000b560
{
    TESObjectREFR_14000b560* m_pObject;
    NiPointer_14000b560() throw() : m_pObject(0) {}
    ~NiPointer_14000b560() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    operator TESObjectREFR_14000b560*() const throw() { return m_pObject; }
};
IAIWorldLocation_14000b560* BGSAIWorldLocationRefRadius_14000b560::FUN_14000b560() const
{
    MemContextScope_14000b560 scope(0x70);
    TESObjectREFR_14000b560* spref = 0;
    FUN_14000ac90(&hRef, &spref);
    IAIWorldLocation_14000b560* result = 0;
    {
        NiPointer_14000b560 ref;
        ref.m_pObject = spref;
        if (ref)
            result = FUN_14000bfd0(&spref, fRadius, fHeight);
    }
    return result;
}
}   // namespace f4m_14000b560

// @f4 0x14000b620
namespace f4m_14000b620 {
struct ReferenceHandle
{
    virtual ~ReferenceHandle();
    virtual void DeleteThis();

    long references;

    void Release()
    {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Point3
{
    float x;
    float y;
    float z;

    float DistanceSquared(const Point3& other) const
    {
        const float dz = z - other.z;
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float zSquared = dz * dz;
        const float xSquared = dx * dx;
        const float ySquared = dy * dy;
        return ySquared + xSquared + zSquared;
    }
};

struct ObjectReference
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
    ReferenceHandle handle;
    const void* inactiveGraphEventVtable;
    const void* animationEventVtable;
    const void* inventoryEventVtable;
    const void* animationGraphManagerVtable;
    const void* keywordFormVtable;
    const void* actorValueOwnerVtable;
    const void* actorValueEventSourceVtable;
    uint64_t referenceStorage68;
    uint64_t referenceStorage70;
    uint64_t referenceStorage78;
    uint64_t referenceStorage80;
    uint64_t referenceStorage88;
    uint64_t referenceStorage90;
    uint64_t referenceStorage98;
    uint64_t referenceStorageA0;
    uint64_t referenceStorageA8;
    uint64_t referenceStorageB0;
    uint64_t referenceStorageB8;
    uint32_t referenceStorageC0;
    Point3 rotation;
    Point3 position;
};

struct ReferencePtr
{
    ObjectReference* reference;
};

struct BGSAIWorldLocationRefRadius
{
    virtual ~BGSAIWorldLocationRefRadius();
    virtual void Initialize();
    virtual void Clear();
    virtual bool Contains(const ObjectReference* reference);

    uint32_t centerHandle;

    float FUN_14000b620(const ObjectReference* candidate);
};

bool FUN_14000ac90(const uint32_t* handle, ReferencePtr* result);

float BGSAIWorldLocationRefRadius::FUN_14000b620(const ObjectReference* candidate)
{
    float distance = FLT_MAX;
    ReferencePtr center = {nullptr};
    FUN_14000ac90(&centerHandle, &center);
    ObjectReference* reference = center.reference;
    if (reference)
    {
        if (Contains(candidate))
            distance = reference->position.DistanceSquared(candidate->position);
        reference->handle.Release();
    }
    return distance;
}
}   // namespace f4m_14000b620

// @f4 0x14000b7e0
namespace f4m_14000b7e0 {
// BGSAIWorldLocationRefRadius, virtual function slot 6 (RTTI). Resolves the
// world-location reference to a radius value; returns 0.0f when unresolved.

extern "C" bool FUN_14000ac90(void* handle, void** result);

// Ref-counted header at +0x20 of the resolved reference: vtable at +0x00,
// 32-bit reference count at +0x08; releasing the last count calls slot 1.
struct RefCountedPart {
    virtual void slot0() {}
    virtual void releaseHook() {}
    long refCount;   // +0x08
};

// The resolved world-location reference object.
struct ResolvedRef {
    int unk00;   // +0x00
    int unk04;   // +0x04
    int unk08;   // +0x08
    int unk0c;   // +0x0c
    int unk10;   // +0x10
    int unk14;   // +0x14
    int unk18;   // +0x18
    int unk1c;   // +0x1c
    RefCountedPart counter;   // +0x20 (vtable +0x20, refCount +0x28)
    int unk30;   // +0x30
    int unk34;   // +0x34
    int unk38;   // +0x38
    int unk3c;   // +0x3c
    int unk40;   // +0x40
    int unk44;   // +0x44
    int unk48;   // +0x48
    int unk4c;   // +0x4c
    int unk50;   // +0x50
    int unk54;   // +0x54
    int unk58;   // +0x58
    int unk5c;   // +0x5c
    int unk60;   // +0x60
    int unk64;   // +0x64
    int unk68;   // +0x68
    int unk6c;   // +0x6c
    int unk70;   // +0x70
    int unk74;   // +0x74
    int unk78;   // +0x78
    int unk7c;   // +0x7c
    int unk80;   // +0x80
    int unk84;   // +0x84
    int unk88;   // +0x88
    int unk8c;   // +0x8c
    int unk90;   // +0x90
    int unk94;   // +0x94
    int unk98;   // +0x98
    int unk9c;   // +0x9c
    int unka0;   // +0xa0
    int unka4;   // +0xa4
    int unka8;   // +0xa8
    int unkac;   // +0xac
    int unkb0;   // +0xb0
    int unkb4;   // +0xb4
    int unkb8;   // +0xb8
    int unkbc;   // +0xbc
    int unkc0;   // +0xc0
    int unkc4;   // +0xc4
    float radius;   // +0xc8
};

struct BGSAIWorldLocationRefRadius {
    int unk00;   // +0x00 (vtable pointer)
    int unk04;   // +0x04
    unsigned int handle;   // +0x08
};

extern "C" float FUN_14000b7e0(BGSAIWorldLocationRefRadius* self) {
    ResolvedRef* ref = 0;
    FUN_14000ac90(&self->handle, (void**)&ref);
    if (ref) {
        RefCountedPart* counter = &ref->counter;
        float radius = ref->radius;
        long oldCount = _InterlockedExchangeAdd(&counter->refCount, -1);
        if (((oldCount - 1) & 0x3ff) == 0) {
            counter->releaseHook();
        }
        return radius;
    }
    return 0.0f;
}
}   // namespace f4m_14000b7e0

// @f4 0x14000b850
namespace f4m_14000b850 {
extern "C" {
void FUN_14000ac90(void* source, void** result);
extern uint8_t DAT_1438487e0;
}

class ReferenceState {
public:
    virtual void Slot0() = 0;
    virtual void Release() = 0;

    long count;
};

// src: target disassembly, resolves the value and releases the temporary reference.
void* ResolveReferencedValue(void* self)
{
    void* object = 0;
    FUN_14000ac90(static_cast<uint8_t*>(self) + 8, &object);

    if (object) {
        uint8_t* base = static_cast<uint8_t*>(object);
        void* value = base + 0xd0;
        ReferenceState* reference = reinterpret_cast<ReferenceState*>(base + 0x20);
        if ((_InterlockedDecrement(&reference->count) & 0x3ff) == 0)
            reference->Release();
        return value;
    }

    return &DAT_1438487e0;
}
}   // namespace f4m_14000b850

// @f4 0x14000b8c0
namespace f4m_14000b8c0 {
extern "C" void FUN_14000ac90(void* self, void** out);

struct Cls_140008f10 {
    uint8_t unk00[8];
    uint8_t unk08[0xb0];
    void* unk_b8;
};

struct RefCounted_140008f10 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void* FUN_14000b8c0(Cls_140008f10* self)
{
    void* result = nullptr;
    FUN_14000ac90(self->unk08, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0xb8);
        RefCounted_140008f10* rc = reinterpret_cast<RefCounted_140008f10*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return rbx;
    }
    return nullptr;
}
}   // namespace f4m_14000b8c0

// @f4 0x14000bac0
namespace f4m_14000bac0 {
// FUN_14000bac0: returns the 32-bit handle at +0x08 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_14000bac0 {
    Handle_14000bac0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_14000bac0 {
    uint64_t unk00;  // 00
    uint32_t handle;  // 08

    Handle_14000bac0 FUN_14000bac0();
};

Handle_14000bac0 Object_14000bac0::FUN_14000bac0()
{
    return Handle_14000bac0(handle);
}
}   // namespace f4m_14000bac0

// @f4 0x14000bad0
namespace f4m_14000bad0 {
// FUN_14000bad0: float getter at offset 0x14.
// src: reasoned â€” movss getter shape.
struct Self14000bad0 {
    void* f00; void* f08;
    int   f10;
    float value;
};
float FUN_14000bad0(Self14000bad0* self) { return self->value; }
}   // namespace f4m_14000bad0

// @f4 0x14000bae0
namespace f4m_14000bae0 {
extern float DAT_1438487e0;
extern float DAT_1438487e4;
extern float DAT_1438487e8;

struct Counter {
    virtual void Func0() throw();
    virtual void Func1() throw();
    long count;
};

struct Obj {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    Counter counter;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Result {
    Vec3 v;
    uint8_t padc[0x4];
    void* q;
};

struct Ptr {
    Obj* ptr;
    Ptr(Obj* p) throw() : ptr(p) {}
    ~Ptr() throw() {
        if (ptr) {
            Counter* c = &ptr->counter;
            if ((_InterlockedDecrement(&c->count) & 0x3ff) == 0) {
                c->Func1();
            }
        }
    }
};

void FUN_14000ac90(void* self, Obj** out) throw();
Result* FUN_14040bcb0(Obj* obj, Result* tmp) throw();

class Target {
public:
    bool FUN_14000bae0(Result& out);
};

bool Target::FUN_14000bae0(Result& out)
{
    Obj* raw = nullptr;
    FUN_14000ac90((uint8_t*)this + 8, &raw);
    Ptr h(raw);
    Result tmp;
    Result tmp2;
    Result* src;
    if (h.ptr) {
        src = FUN_14040bcb0(h.ptr, &tmp2);
    } else {
        tmp.v.x = DAT_1438487e0;
        tmp.v.y = DAT_1438487e4;
        tmp.v.z = DAT_1438487e8;
        tmp.q = nullptr;
        src = &tmp;
    }
    out.v = src->v;
    out.q = src->q;
    return h.ptr != nullptr;
}
}   // namespace f4m_14000bae0

// @f4 0x14000bbb0
namespace f4m_14000bbb0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    bool SameAge(const BSUntypedPointerHandle& other) const
    {
        return ((value ^ other.value) & (((1u << AgeBits) - 1) << IndexBits)) == 0;
    }
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;
template <class T, class Handle = UntypedHandle> class BSPointerHandle : public Handle {};

struct HandleEntry {
    enum { kInUse = 1u << 26 };
    UntypedHandle handle;
    BSHandleRefObject* object;
};

extern "C" HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool IsValid(const BSPointerHandle<T>& handle)
    {
        const uint32_t index = handle.Index();
        const HandleEntry& entry = DAT_1438cd030[index];
        bool valid = false;
        if ((entry.handle.value & HandleEntry::kInUse) && entry.handle.SameAge(handle))
            valid = entry.object->HandleIndex() == index;
        return valid;
    }
};

class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class NiPoint3;
class BGSWorldLocation;

// Interface prefix through IsValid. The unnamed accessors are identified by
// their implementations in the two reference-backed location classes.
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsRefInSameCellOrWorld(TESObjectREFR* ref) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* ref) const;
    virtual bool IsRefAt(TESObjectREFR* ref) const;
    virtual float GetHeading() const;
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual bool UsesMinimumRadius() const;
    virtual float GetAngleTolerance() const;
    virtual bool GetWorldLocation(BGSWorldLocation& location) const;
    virtual bool IsRadiusLocation() const;
    virtual BSPointerHandle<TESObjectREFR> GetRefHandle() const;
    virtual bool IsValid() const;
};

class BGSAIWorldLocation : public IAIWorldLocation {};
template <class T, class Base> class BGSTypedItem : public Base {};

class BGSAIWorldLocationRefRadius : public BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation> {
public:
    virtual bool IsValid() const;
private:
    BSPointerHandle<TESObjectREFR> refHandle;
    float radius;
    float height;
    float angleTolerance;
    bool usesMinimumRadius;
};

// src: PC_PDB_2019 0x14000bbb0
bool BGSAIWorldLocationRefRadius::IsValid() const
{
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(refHandle) &&
        (GetWorldSpace() || GetCell());
}
}   // namespace f4m_14000bbb0

// @f4 0x14000bc30
namespace f4m_14000bc30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int FUN_14000bc30(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_14000bc30

// @f4 0x14000bc40
namespace f4m_14000bc40 {
extern "C" void FUN_14000ac90(void* self, void** out);

struct Cls_14000bc40 {
    uint8_t unk00[8];
    uint8_t unk08[0x18];
};

struct RefCounted_14000bc40 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_14000bc40(Cls_14000bc40* self)
{
    void* result = nullptr;
    FUN_14000ac90(self->unk08, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        bool r = reinterpret_cast<bool(*)(void*)>(vtbl[0x5a])(ptr);
        RefCounted_14000bc40* rc = reinterpret_cast<RefCounted_14000bc40*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
        return r;
    }
    return false;
}
}   // namespace f4m_14000bc40

// @f4 0x14000bcc0
namespace f4m_14000bcc0 {
// FUN_14000bcc0: float setter at offset 0xc.
// src: reasoned â€” movss setter shape.
struct Self14000bcc0 {
    void* f00;
    int   f08;
    float value;
};
void FUN_14000bcc0(Self14000bcc0* self, float v) { self->value = v; }
}   // namespace f4m_14000bcc0

// @f4 0x14000bdf0
namespace f4m_14000bdf0 {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x4];
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
	Member14_Object k14;
	Member18_Object k18;
};

void FUN_140009f10(unsigned __int64, void*);
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_14000bdf0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140009f10(auiArg1, &apThis->k8);
	FUN_140d06e20(auiArg1, &apThis->kc, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k10, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k14, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k18, 1, 1);
}
}   // namespace f4m_14000bdf0

// @f4 0x14000be70
namespace f4m_14000be70 {
// src: RTTI (BGSAIWorldLocationRefRadius, virtual slot 26)
struct BGSAIWorldLocationRefRadius {
    virtual ~BGSAIWorldLocationRefRadius();

    void FUN_14000be70();
};

// Empty override: this location type has nothing to do here.
void BGSAIWorldLocationRefRadius::FUN_14000be70()
{
}
}   // namespace f4m_14000be70

// @f4 0x14000be80
namespace f4m_14000be80 {
struct Handle
{
    uint32_t value;
};

struct BGSAIWorldLocationRefRadius
{
    void* vtable;
    Handle hRef;
    float fRadius;
    float fHeight;
    float fAngleTolerance;
    bool bPreferSoftPathing;
};

struct WorldLocationFactory
{
    virtual void Slot0();
    virtual BGSAIWorldLocationRefRadius* Allocate();
};

struct BaseObject
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual bool UseDefaultRadius();
};

struct Reference
{
    uint8_t pad0[0xe0];
    BaseObject* baseObject;
};

struct RefPointer
{
    Reference* object;
};

extern WorldLocationFactory* DAT_1458cd040;
extern BaseObject* DAT_1459d6f18;
extern float DAT_1436cb468;
extern float DAT_14371aa90;
extern float DAT_14371aaa8;
extern float DAT_14371b438;
extern float DAT_14371b450;
extern float DAT_14371b468;
extern float DAT_14371c2a8;
extern float DAT_14371c2c0;
extern float DAT_14371c308;

Handle* FUN_140411410(void*, void*);
unsigned char FUN_14047c9a0(void*);

BGSAIWorldLocationRefRadius* FUN_14000be80(const RefPointer& aspRef, float afRadius)
{

    BGSAIWorldLocationRefRadius* result = DAT_1458cd040->Allocate();
    Handle handle;
    result->hRef.value = FUN_140411410(aspRef.object, &handle)->value;

    float height = DAT_14371b468;
    if (afRadius > DAT_14371b468)
        height = afRadius;
    (&result->fHeight)[0] = height;

    BaseObject* baseObject = aspRef.object->baseObject;
    if (!(!baseObject->UseDefaultRadius() && baseObject != DAT_1459d6f18)) {
        if (!(afRadius > DAT_14371aaa8))
            afRadius = DAT_14371aaa8;
        result->fRadius = afRadius;
        float angleTolerance = DAT_1436cb468 * DAT_14371c2c0;
        auto* __restrict fieldPtr1 = &result->bPreferSoftPathing;
        (fieldPtr1)[0] = true;
        result->fAngleTolerance = angleTolerance;
    } else {
        if (FUN_14047c9a0(aspRef.object) != 0)
        {
            float radius = DAT_14371aa90;
            if (afRadius > DAT_14371aa90)
                radius = afRadius;
            result->fRadius = radius;
            (&result->fAngleTolerance)[0] = DAT_14371c2a8 * DAT_1436cb468;
            (&result->bPreferSoftPathing)[0] = DAT_14371aa90 >= afRadius;
            return result;
        }

        bool preferSoftPathing = DAT_14371b450 > afRadius;
        result->fAngleTolerance = DAT_14371c308 * DAT_1436cb468;
        if (preferSoftPathing)
            afRadius = DAT_14371b438;
        result->fRadius = afRadius;
        result->bPreferSoftPathing = preferSoftPathing;
    }
    return result;
}
}   // namespace f4m_14000be80

// @f4 0x14000bfd0
namespace f4m_14000bfd0 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class TESFile;

struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();
    // Slots 0x08-0xE8 are not used here.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    // Name is a guess: false in TESForm; TESObjectSTAT returns true for a form flag or one fixed form ID.
    virtual bool IsLocationMarker() const;

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class BSHandleRefObject : public NiRefObject {};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject : public TESForm {};
struct OBJ_REFR
{
    NiPoint3A rotation;                 // +00 guess
    NiPoint3A position;                 // +10 guess
    TESBoundObject* pBaseObject;         // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    BSPointerHandle<TESObjectREFR> GetHandle();
    bool IsFurniture() const;
};

extern SettingT<GameSettingCollection> fAIMinLocationHeight;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius;
extern SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance;
extern SettingT<GameSettingCollection> fAIFurnitureDestinationRadius;
extern SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance;
extern SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation;
extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;
extern SettingT<GameSettingCollection> fDefaultAngleTolerance;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
};

class BGSAIWorldLocation : public IAIWorldLocation {};
template <class T, class Base> class BGSTypedItem : public Base {};

class BGSAIWorldLocationRefRadius : public BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>
{
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& aspRef, float afRadius, float afHeight);

    BSPointerHandle<TESObjectREFR> hRef;
    float fRadius;
    float fHeight;
    float fAngleTolerance;
    bool bPreferSoftPathing;
};

template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() = 0;
};

extern IBSTCreator<IAIWorldLocation>* DAT_1458cd040;
extern TESBoundObject* DAT_1459d6f18;
const float DEG_TO_RAD = 3.14159265358979323846f / 180.0f;

// src: PC_PDB_2019 0x14000bfd0
BGSAIWorldLocationRefRadius* BGSAIWorldLocationRefRadius::Allocate(
    const NiPointer<TESObjectREFR>& aspRef, float afRadius, float afHeight)
{
    BGSAIWorldLocationRefRadius* location = static_cast<BGSAIWorldLocationRefRadius*>(DAT_1458cd040->Create());
    location->hRef = aspRef.m_pObject->GetHandle();
    location->fHeight = afHeight > fAIMinLocationHeight.uValue.f ? afHeight : fAIMinLocationHeight.uValue.f;

    TESBoundObject* baseObject = aspRef.m_pObject->data.pBaseObject;
    if (baseObject->IsLocationMarker() || baseObject == DAT_1459d6f18)
    {
        location->fRadius = afRadius > fAIMarkerDestinationRadius.uValue.f ? afRadius : fAIMarkerDestinationRadius.uValue.f;
        location->fAngleTolerance = fHeadingMarkerAngleTolerance.uValue.f * DEG_TO_RAD;
        location->bPreferSoftPathing = true;
    }
    else if (aspRef.m_pObject->IsFurniture())
    {
        location->fRadius = afRadius > fAIFurnitureDestinationRadius.uValue.f ? afRadius : fAIFurnitureDestinationRadius.uValue.f;
        location->fAngleTolerance = fFurnitureMarkerAngleTolerance.uValue.f * DEG_TO_RAD;
        location->bPreferSoftPathing = afRadius <= fAIFurnitureDestinationRadius.uValue.f;
    }
    else
    {
        bool useMinimum = afRadius < fAIDistanceRadiusForceToMinLocation.uValue.f;
        location->fAngleTolerance = fDefaultAngleTolerance.uValue.f * DEG_TO_RAD;
        location->fRadius = useMinimum ? fAIDistanceRadiusMinLocation.uValue.f : afRadius;
        location->bPreferSoftPathing = useMinimum;
    }
    return location;
}
}   // namespace f4m_14000bfd0
