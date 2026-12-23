// src/f4staging/f4blk_140030000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1400371b0
namespace f4m_1400371b0 {
extern "C" void FUN_141b965e0(void* a);

class BGSRetargetOnDeleteExtraData {
public:
    virtual void dummy() {}
    char pad[0x1d];
};

BGSRetargetOnDeleteExtraData* FUN_1400371b0(BGSRetargetOnDeleteExtraData* self, uint32_t* src)
{
    FUN_141b965e0(self);
    self->BGSRetargetOnDeleteExtraData::BGSRetargetOnDeleteExtraData();
    *(uint32_t*)((char*)self + 0x18) = *src;
    *(uint8_t*)((char*)self + 0x1c) = 1;
    return self;
}
}   // namespace f4m_1400371b0

// @f4 0x140037270
namespace f4m_140037270 {
// Always false (a trivial override).
bool FUN_140037270()
{
    return false;
}
}   // namespace f4m_140037270

// @f4 0x140037280
namespace f4m_140037280 {
// Always false (a trivial override).
bool FUN_140037280()
{
    return false;
}
}   // namespace f4m_140037280

// @f4 0x140037290
namespace f4m_140037290 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1C;
};

void FUN_140037290(UnkObject* self) {
    self->unk1C = 0;
}
}   // namespace f4m_140037290

// @f4 0x1400372a0
namespace f4m_1400372a0 {
// Copies one 32-bit value into another and hands back the destination.
uint32_t* FUN_1400372a0(uint32_t* destination, const uint32_t* source)
{
    *destination = *source;
    return destination;
}
}   // namespace f4m_1400372a0

// @f4 0x1400372b0
namespace f4m_1400372b0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400372b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400372b0

// @f4 0x140037330
namespace f4m_140037330 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140037330(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140037330

// @f4 0x1400373c0
namespace f4m_1400373c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400373c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400373c0

// @f4 0x140037410
namespace f4m_140037410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140037410(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140037410

// @f4 0x140037490
namespace f4m_140037490 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140037490(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140037490

// @f4 0x1400374b0
namespace f4m_1400374b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1400374b0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400374b0

// @f4 0x1400374e0
namespace f4m_1400374e0 {
class BGSRetargetOnDeleteExtraData {
public:
    void* FUN_1400374e0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400371f0(void* object);

void* BGSRetargetOnDeleteExtraData::FUN_1400374e0(unsigned int flags)
{
    FUN_1400371f0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400374e0

// @f4 0x140037540
namespace f4m_140037540 {
extern uint8_t DAT_145c08e90[];

// Returns the address of a static object.
void* FUN_140037540()
{
    return DAT_145c08e90;
}
}   // namespace f4m_140037540

// @f4 0x140037550
namespace f4m_140037550 {
// Default for slot 22 of the NiObject vtable (shared by many Ni classes that do not override it):
// returns a null result.
// Real name unknown: the slot's name is not confirmed, so the address name is kept.
void* FUN_140037550()
{
    return 0;
}
}   // namespace f4m_140037550

// @f4 0x140037560
namespace f4m_140037560 {
// Default for slot 24 of the NiObject vtable (shared by many Ni classes that do not override it):
// returns a null result.
// Real name unknown: the slot's name is not confirmed, so the address name is kept.
void* FUN_140037560()
{
    return 0;
}
}   // namespace f4m_140037560

// @f4 0x140037570
namespace f4m_140037570 {
// BGSRetargetOnDeleteExtraData virtual slot 21: returns zero. // src: RTTI (owner in pack.json)

int ReturnZero()
{
    return 0;
}
}   // namespace f4m_140037570

// @f4 0x140037580
namespace f4m_140037580 {
// BGSRetargetOnDeleteExtraData virtual slot 23: returns zero. // src: RTTI (owner in pack.json)

int ReturnZero_140037580()
{
    return 0;
}
}   // namespace f4m_140037580

// @f4 0x140037590
namespace f4m_140037590 {
// BGSRetargetOnDeleteExtraData virtual slot 11: returns zero. // src: RTTI (owner in pack.json)

int ReturnZero_140037590()
{
    return 0;
}
}   // namespace f4m_140037590

// @f4 0x1400375a0
namespace f4m_1400375a0 {
// Reports no inherited value for the retarget-on-delete extra data.
int FUN_1400375a0() { return 0; }
}   // namespace f4m_1400375a0

// @f4 0x1400375b0
namespace f4m_1400375b0 {
// Returns zero.
int FUN_1400375b0() { return 0; }
}   // namespace f4m_1400375b0

// @f4 0x1400375c0
namespace f4m_1400375c0 {
// Returns zero.
int FUN_1400375c0() { return 0; }
}   // namespace f4m_1400375c0

// @f4 0x1400375d0
namespace f4m_1400375d0 {
// src: RTTI. BGSRetargetOnDeleteExtraData is not in the shared headers yet;
// declare only the virtual this unit defines.
class BGSRetargetOnDeleteExtraData {
public:
    virtual int FUN_1400375d0();
};

// Default stub: returns zero.
int BGSRetargetOnDeleteExtraData::FUN_1400375d0()
{
    return 0;
}
}   // namespace f4m_1400375d0

// @f4 0x1400375e0
namespace f4m_1400375e0 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot 7 of BGSRetargetOnDeleteExtraData: the data has nothing to release
// when it is deleted.
uint32_t FUN_1400375e0(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_1400375e0

// @f4 0x1400375f0
namespace f4m_1400375f0 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot 14 of BGSRetargetOnDeleteExtraData: no extra data is attached to
// this object.
uint32_t FUN_1400375f0(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_1400375f0

// @f4 0x140037600
namespace f4m_140037600 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t FUN_140037600(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_140037600

// @f4 0x140037610
namespace f4m_140037610 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t FUN_140037610(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_140037610

// @f4 0x140037620
namespace f4m_140037620 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t FUN_140037620(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_140037620

// @f4 0x140037630
namespace f4m_140037630 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t FUN_140037630(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_140037630

// @f4 0x140037640
namespace f4m_140037640 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t FUN_140037640(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace f4m_140037640

// @f4 0x140037650
namespace f4m_140037650 {
// Returns zero.
int FUN_140037650() { return 0; }
}   // namespace f4m_140037650

// @f4 0x140037660
namespace f4m_140037660 {
// Returns zero.
int FUN_140037660() { return 0; }
}   // namespace f4m_140037660

// @f4 0x140037670
namespace f4m_140037670 {
// Returns zero.
int FUN_140037670() { return 0; }
}   // namespace f4m_140037670

// @f4 0x140037680
namespace f4m_140037680 {
// Returns zero.
int FUN_140037680() { return 0; }
}   // namespace f4m_140037680

// @f4 0x140037690
namespace f4m_140037690 {
// Returns zero.
int FUN_140037690() { return 0; }
}   // namespace f4m_140037690

// @f4 0x1400376a0
namespace f4m_1400376a0 {
// Returns zero.
int FUN_1400376a0() { return 0; }
}   // namespace f4m_1400376a0

// @f4 0x1400376b0
namespace f4m_1400376b0 {
// Returns zero.
int FUN_1400376b0() { return 0; }
}   // namespace f4m_1400376b0

// @f4 0x1400376c0
namespace f4m_1400376c0 {
// Always false (a trivial override).
bool FUN_1400376c0()
{
    return false;
}
}   // namespace f4m_1400376c0

// @f4 0x1400376d0
namespace f4m_1400376d0 {
class NiExtraData;

// src: RTTI and CommonLibF4 declaration order, NiExtraData::KeepForExporterOnly, slot 0x29.
extern "C" bool FUN_1400376d0(const NiExtraData*)
{
    return false;
}
}   // namespace f4m_1400376d0

// @f4 0x1400376e0
namespace f4m_1400376e0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1400376e0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1400376e0

// @f4 0x140037700
namespace f4m_140037700 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140037700(void **item);
};

bool HolderStub::FUN_140037700(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140037700

// @f4 0x140037740
namespace f4m_140037740 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142c4bb90;
Obj* FUN_140037740(Obj* self) { self->m_value = &DAT_142c4bb90; return self; }
}   // namespace f4m_140037740

// @f4 0x140037760
namespace f4m_140037760 {
extern void* DAT_1458cede0;
extern char DAT_1458cedf0;
extern void* FUN_140038db0(void*);

void FUN_140037760()
{
    if (!DAT_1458cede0)
        DAT_1458cede0 = FUN_140038db0(&DAT_1458cedf0);
}
}   // namespace f4m_140037760

// @f4 0x140037790
namespace f4m_140037790 {
struct I {
    virtual void vf0(uint32_t);
};
extern I* DAT_1458cede0;

void FUN_140037790()
{
    I* p = DAT_1458cede0;
    if (p) {
        p->vf0(0);
        DAT_1458cede0 = nullptr;
    }
}
}   // namespace f4m_140037790

// @f4 0x1400377f0
namespace f4m_1400377f0 {
extern void* DAT_1458cede0;

void FUN_14003a3c0(void*, void*, void*, void*);

void FUN_1400377f0(void* object, void* object2, void* object3)
{
    FUN_14003a3c0(DAT_1458cede0, object, object2, object3);
}
}   // namespace f4m_1400377f0

// @f4 0x140037810
namespace f4m_140037810 {
extern void* DAT_1458cede0;
extern void FUN_14003a5e0(void*, void*, void*, void*, void*);

void FUN_140037810(void* a, void* b, void* c, void* d)
{
    FUN_14003a5e0(DAT_1458cede0, a, b, c, d);
}
}   // namespace f4m_140037810

// @f4 0x140037840
namespace f4m_140037840 {

// The TESObjectREFR slots past the TESForm ones, in table order.
// src: PDB 1.10.155, reasoned as a view type
class TESObjectREFRDynamicIdleView : public TESObjectREFR
{
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void GetEditorLocation();
    virtual void GetEditorLocationByPoints();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* auiCRCs, unsigned int auiCount);
};

extern const char DAT_142c4bb83[];
class FixedLengthMemoryManagementPol
{
public:
    char pMemberString[260];
};

template <class CharType, int N, class Pol>
class BSStringT : public Pol
{
public:
    bool Set(const CharType* apString, unsigned long long auiLength);
    operator const char*() const { return pString ? pString : DAT_142c4bb83; }
    BSStringT& operator=(const CharType* path) {
        Set(path, 0);
        return *this;
    }
    CharType* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
public:
    using BSStringT<char, N, FixedLengthMemoryManagementPol>::operator=;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

namespace BSResource
{
    // src: PDB 1.10.155
    class FileID
    {
    public:
        FileID(const char* apPath);
        unsigned int uiFile;
        unsigned int uiExt;
    };
}

void FUN_140038090(BSScrapArray<BSFixedString>* apArray, void* apFunctor, bool abRemove);


namespace DynamicIdleDataSingleton
{
    bool GetRandomFileName(TESObjectREFR& arActor, BSScrapArray<BSFixedString>& arRandomFilenameA, BSStaticStringT<260>& arOutPath);
}

// Holds the state shared with the removal predicate.  // src: reasoned
struct RemoveUsedFileFunctor
{
    BSScrapArray<BSFixedString>* arRandomFilenameA;
    const unsigned int* initialSize;
    unsigned int* uicrcA;
    unsigned int* ui;
};

// Picks a random idle file that the actor has not used recently.
// src: PC_PDB_2019 0x140037840
bool DynamicIdleDataSingleton::GetRandomFileName(TESObjectREFR& arActor, BSScrapArray<BSFixedString>& arRandomFilenameA, BSStaticStringT<260>& arOutPath)
{
    bool found = true; // Q14: use one result, clearing it only for an empty array.
    if (arRandomFilenameA.size > 0)
    {
        unsigned int uicrcA[3] = { 0 };
        static_cast<TESObjectREFRDynamicIdleView&>(arActor).GetPreviousDynamicIdleCRCS(uicrcA, 3);

        const unsigned int initialSize = arRandomFilenameA.size;

        for (unsigned int ui = 0; ui < 3; ++ui)
        {
            RemoveUsedFileFunctor aFunctor = { &arRandomFilenameA, &initialSize, uicrcA, &ui };
            FUN_140038090(&arRandomFilenameA, &aFunctor, false);
        }

        const BSFixedString& selectedName = arRandomFilenameA[BSRandom::UnsignedInt(arRandomFilenameA.size)];
        arOutPath = selectedName.QString();

        BSResource::FileID selectedFileCRC(arOutPath);
        static_cast<TESObjectREFRDynamicIdleView&>(arActor).AddDynamicIdleCRC(selectedFileCRC.uiFile);
    }
    else
    {
        found = false;
    }
    return found;
}
}   // namespace f4m_140037840

// @f4 0x140037970
namespace f4m_140037970 {
// Returns the character code 0x24 ('$').
char FUN_140037970()
{
    return 0x24;
}
}   // namespace f4m_140037970

// @f4 0x140037980
namespace f4m_140037980 {
// Returns the character code 0x2a ('*').
char FUN_140037980()
{
    return 0x2a;
}
}   // namespace f4m_140037980

// @f4 0x140037990
namespace f4m_140037990 {
// Global object at 0x1458cedd8.
extern uint8_t DAT_1458cedd8[];

// Returns the address of that global object.
void* FUN_140037990()
{
    return DAT_1458cedd8;
}
}   // namespace f4m_140037990

// @f4 0x1400379a0
namespace f4m_1400379a0 {
extern void* DAT_1458ced90;

// Returns the address of the global slot DAT_1458ced90.
void** FUN_1400379a0()
{
    return &DAT_1458ced90;
}
}   // namespace f4m_1400379a0

// @f4 0x1400379b0
namespace f4m_1400379b0 {
extern void* DAT_1458ceda0;

// Returns the address of the global slot DAT_1458ceda0.
void** FUN_1400379b0()
{
    return &DAT_1458ceda0;
}
}   // namespace f4m_1400379b0

// @f4 0x1400379c0
namespace f4m_1400379c0 {
extern void* DAT_1458ced98;

// Returns the address of the global slot DAT_1458ced98.
void** FUN_1400379c0()
{
    return &DAT_1458ced98;
}
}   // namespace f4m_1400379c0

// @f4 0x1400379d0
namespace f4m_1400379d0 {
extern void* DAT_1458cedc0;

// Returns the address of the global slot DAT_1458cedc0.
void** FUN_1400379d0()
{
    return &DAT_1458cedc0;
}
}   // namespace f4m_1400379d0

// @f4 0x1400379e0
namespace f4m_1400379e0 {
extern unsigned char DAT_1458ceda8[];

unsigned char* FUN_1400379e0()
{
    return DAT_1458ceda8;
}
}   // namespace f4m_1400379e0

// @f4 0x1400379f0
namespace f4m_1400379f0 {
extern void* DAT_1458cedb0;

// Returns the address of the global slot DAT_1458cedb0.
void** FUN_1400379f0()
{
    return &DAT_1458cedb0;
}
}   // namespace f4m_1400379f0

// @f4 0x140037a00
namespace f4m_140037a00 {
extern void* DAT_1458cedb8;

// Returns the address of the global slot DAT_1458cedb8.
void** FUN_140037a00()
{
    return &DAT_1458cedb8;
}
}   // namespace f4m_140037a00

// @f4 0x140037a10
namespace f4m_140037a10 {
extern unsigned char DAT_1458cedd0[];

void* FUN_140037a10()
{
    return DAT_1458cedd0;
}
}   // namespace f4m_140037a10

// @f4 0x140037a20
namespace f4m_140037a20 {
extern char DAT_1458ced98;
extern char DAT_1458cedc8;
extern char DAT_1458cedd0;
extern uint32_t FUN_141b42170(void*);

char* FUN_140037a20(char* str)
{
    size_t len = strlen(str);
    uint32_t idx = FUN_141b42170(&DAT_1458ced98);
    if (idx < len) {
        size_t pos = FUN_141b42170(&DAT_1458ced98);
        if (str[pos] == '\\')
            return &DAT_1458cedc8;
        return &DAT_1458cedd0;
    }
    return &DAT_1458cedc8;
}
}   // namespace f4m_140037a20

// @f4 0x140037a80
namespace f4m_140037a80 {
extern "C" int (__cdecl *DAT_142c18020)(const char*);

extern unsigned char DAT_1458cedd8[];

void FUN_141b93840(void*, void*, uint8_t, uint8_t);
int FUN_141b93c40(void*, char*, unsigned int, int);
char* FUN_141b13c20(char*);
unsigned int FUN_141b42170(void*);
void FUN_141b41d40(void*, const char*);
void* FUN_141b138a0(void*, int);
void FUN_141b41d70(void*, void*);
void FUN_141b41e60(void*);
void FUN_141b93a00(void*);

struct Arena
{
    uint64_t field0;
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

void FUN_140037a80(const void* aspDynamicIdleDataStream, Arena& arFileA)
{
    struct { __int64 q[40]; } lframe;
    char* streamObj = (char*)&lframe;
    char* readData = (char*)&lframe + 0x30;
    bool flag = true;
    FUN_141b93840(streamObj, (void*)aspDynamicIdleDataStream, flag, flag);
    FUN_141b93c40(streamObj, readData, 260, 10);
    FUN_141b13c20(readData);
    DAT_142c18020(readData + FUN_141b42170(DAT_1458cedd8));
    while (FUN_141b93c40(streamObj, readData, 260, 10) != 0)
    {
        char temp[8];
        FUN_141b41d40(temp, FUN_141b13c20(readData));
        void* newPage;
        if (arFileA.pCurr == nullptr || arFileA.pCurrAddPos == (char*)arFileA.pCurr + 0x100)
        {
            if (arFileA.pAvail != nullptr)
            {
                newPage = arFileA.pAvail;
                arFileA.pAvail = *(void**)((char*)arFileA.pAvail + 0x100);
            }
            else
            {
                newPage = FUN_141b138a0(&arFileA, 0x108);
            }
            if (newPage != nullptr)
            {
                *(void**)((char*)newPage + 0x100) = nullptr;
                *(void**)arFileA.ppTail = newPage;
                arFileA.ppTail = (char*)newPage + 0x100;
            }
            else
            {
                newPage = nullptr;
            }
            arFileA.pCurr = newPage;
            arFileA.pCurrAddPos = (char*)newPage;
            if (arFileA.pCurrHeadPos == nullptr)
                arFileA.pCurrHeadPos = (char*)newPage;
        }
        char* slot = arFileA.pCurrAddPos;
        arFileA.Size++;
        arFileA.pCurrAddPos = slot + 8;
        if (slot != nullptr)
            FUN_141b41d70(slot, temp);
        FUN_141b41e60(temp);
    }
    FUN_141b93a00(streamObj);
}
}   // namespace f4m_140037a80

// @f4 0x140037c30
namespace f4m_140037c30 {
struct DynamicIdleFileID140037c30 { uint32_t low; uint32_t high; };

struct BSTObjectArenaScrapAllocBase140037c30 { uint64_t data[1]; };
struct BSFixedString140037c30 { uint64_t data[2]; };

struct BSTObjectArena140037c30 {
    BSTObjectArenaScrapAllocBase140037c30 allocator;
    BSFixedString140037c30* begin;
    BSFixedString140037c30* end;
    BSFixedString140037c30* capacity;
    __m128i pad38;
    uint64_t f50;
    uint32_t count;
};

extern "C" void FUN_141b13830(BSTObjectArenaScrapAllocBase140037c30* allocator);
extern "C" void FUN_140037a80(void* stream, BSTObjectArena140037c30* fileA);
extern "C" void FUN_1400390c0(BSTObjectArena140037c30* arena);
extern "C" void FUN_140039cd0(void* lookup, const BSTObjectArena140037c30* fileA);

struct DynamicIdleDataSingletonLambda_b2734f835c468cebb533b29b4437f3ef {
    const DynamicIdleFileID140037c30* currentFileID;
    void* lookup;

    // src: PC_PDB_2019 0x140037c30
    int operator()(const DynamicIdleFileID140037c30& arFileID, void* arspStream);
};

// src: PC_PDB_2019 0x140037c30
int DynamicIdleDataSingletonLambda_b2734f835c468cebb533b29b4437f3ef::operator()(const DynamicIdleFileID140037c30& arFileID, void* arspStream)
{
    uint64_t requestedID = static_cast<uint64_t>(arFileID.high) << 32 | arFileID.low;
    const DynamicIdleFileID140037c30* current = currentFileID;
    uint64_t currentID = static_cast<uint64_t>(current->high) << 32 | current->low;
    if (requestedID != currentID) {
        BSTObjectArena140037c30 fileA;
        FUN_141b13830(&fileA.allocator);
        fileA.begin = nullptr;
        fileA.end = reinterpret_cast<BSFixedString140037c30*>(&fileA.begin);
        fileA.capacity = nullptr;
        fileA.pad38 = _mm_castps_si128(_mm_setzero_ps());
        fileA.f50 = 0;
        fileA.count = 0;
        FUN_140037a80(arspStream, &fileA);
        FUN_140039cd0(lookup, &fileA);
        FUN_1400390c0(&fileA);
    }
    return 1;
}
}   // namespace f4m_140037c30

// @f4 0x140037ce0
namespace f4m_140037ce0 {
void FUN_140035720(void* apObject);

int FUN_140037ce0(void** appObject)
{
	FUN_140035720(*appObject);
	return 1;
}
}   // namespace f4m_140037ce0

// @f4 0x140037d30
namespace f4m_140037d30 {
struct IndexedValueSource {
    uint8_t reserved[0x18];
    uint32_t count;
};

struct IndexedValueComparison {
    const IndexedValueSource* source;
    const uint32_t* inputCount;
    const uint32_t* values;
    const uint32_t* index;
};

extern "C" {
void* FUN_141b41fe0(void* input);
void FUN_141b6efc0(uint32_t* value, void* input);
}

// src: indexed value comparison in the supplied disassembly
int CompareIndexedValue(const IndexedValueComparison* self, void* input, bool* equal)
{
    const uint32_t minimum = static_cast<uint32_t>(*self->inputCount > 2u) + 1u;
    if (self->source->count <= minimum)
        return 0;

    uint32_t value;
    FUN_141b6efc0(&value, FUN_141b41fe0(input));
    *equal = value == self->values[*self->index];
    return 1;
}
}   // namespace f4m_140037d30

// @f4 0x140037dc0
namespace f4m_140037dc0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140037dc0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140037dc0

// @f4 0x140037e40
namespace f4m_140037e40 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140037e40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140037e40

// @f4 0x140037ed0
namespace f4m_140037ed0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140037ed0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140037ed0

// @f4 0x140037f20
namespace f4m_140037f20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140037f20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140037f20

// @f4 0x140037fa0
namespace f4m_140037fa0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140037fa0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140037fa0

// @f4 0x140037fc0
namespace f4m_140037fc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140037fc0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140037fc0

// @f4 0x140037ff0
namespace f4m_140037ff0 {
// Keyed slot: the key and its value.
struct KeyedSlot
{
    void* key;
    void* value;  // 0x08
};

// Array of keyed slots.
struct KeyedSlotArray
{
    KeyedSlot* data;
    uint64_t capacity;  // 0x08
    uint32_t size;      // 0x10

    int Find(void* const& key) const
    {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i)
        {
            if (data[i].key == key)
                index = i;
        }
        return index;
    }

    int FUN_140037ff0(void* const& key);
};

int FUN_1400398d0(KeyedSlotArray* slots, void* const& key);

// Index of the slot with the key, adding one when there is none.
int KeyedSlotArray::FUN_140037ff0(void* const& key)
{
    int index = Find(key);
    if (index == -1)
        index = FUN_1400398d0(this, key);
    return index;
}
}   // namespace f4m_140037ff0
