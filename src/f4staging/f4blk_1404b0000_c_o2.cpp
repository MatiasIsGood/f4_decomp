// src/f4staging/f4blk_1404b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>

// @f4 0x1404bc060
namespace f4m_1404bc060 {
// src: PC_PDB_2019 0x1404bc060
// Shared/TESForms/Gameplay/BGSMusicType.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void FUN_141b10fd0(BSTArrayHeapAllocator* pAllocator);
void FUN_141b10d00(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
};

class BSIMusicTrack
{
public:
    enum MUSIC_STATUS
    {
        MUSIC_STATUS_INACTIVE = 0
    };
};

class BSIMusicType
{
public:
    BSIMusicType();
    virtual ~BSIMusicType();

    unsigned int uiFlags;
    unsigned char ucPriority;
    unsigned char ucPadding;
    unsigned short usDucksOtherMusicBy;
    float fFadeTime;
    unsigned int uiCurrentTrackIndex;
    BSTArray<unsigned int, BSTArrayHeapAllocator> TrackHistoryA;
    BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator> TracksA;
    BSIMusicTrack::MUSIC_STATUS eTypeStatus;
};

BSIMusicType::BSIMusicType()
    : uiFlags(0), ucPriority(50), ucPadding(0), usDucksOtherMusicBy(0), fFadeTime(0.0f), uiCurrentTrackIndex(0),
      eTypeStatus(BSIMusicTrack::MUSIC_STATUS_INACTIVE)
{
}
}   // namespace f4m_1404bc060

// @f4 0x1404bc0d0
namespace f4m_1404bc0d0 {
class TESForm;
class BGSMusicType;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSMusicType, 113>::~ConcreteFormFactory()
{
    FUN_140151c30(113);
    FUN_140151af0(this);
}
}   // namespace f4m_1404bc0d0

// @f4 0x1404bc130
namespace f4m_1404bc130 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Destroy() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class BSIMusicType {
public:
    virtual ~BSIMusicType();

    uint8_t unk08[0x10];
    Array<void*> tracks;
    Array<void*> conditions;
};

BSIMusicType::~BSIMusicType() {
    conditions.Destroy();
    tracks.Destroy();
}
}   // namespace f4m_1404bc130

// @f4 0x1404bc1c0
namespace f4m_1404bc1c0 {
// src: RTTI
class BGSMusicTrackFormWrapper : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMusicTrackFormWrapper.
BGSMusicTrackFormWrapper* FUN_1404bc1c0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSMusicTrackFormWrapper*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1404bc1c0

// @f4 0x1404bc200
namespace f4m_1404bc200 {
// FUN_1404bc200: ConcreteFormFactory<BGSMusicType, 0x71>, virtual function slot 0 (the deleting
// destructor). Unregisters the factory for form type 0x71, runs the factory base teardown, then
// returns the object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

void FUN_140151c30(unsigned char a_formType);
void FUN_140151af0(void* a_factory);

class BGSMusicType;

template <class T, int FORM_TYPE>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FORM_TYPE);
        FUN_140151af0(this);
    }

    ConcreteFormFactory* FUN_1404bc200(unsigned int a_flags);
};

template <class T, int FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>* ConcreteFormFactory<T, FORM_TYPE>::FUN_1404bc200(unsigned int a_flags)
{
    this->ConcreteFormFactory::~ConcreteFormFactory();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}

template class ConcreteFormFactory<BGSMusicType, 0x71>;
}   // namespace f4m_1404bc200

// @f4 0x1404bc270
namespace f4m_1404bc270 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c91838[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMusicType; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMusicType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c91838;
    FUN_140151c30(113);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404bc270

// @f4 0x1404bc2e0
namespace f4m_1404bc2e0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct BGSMusicType
{
    void FUN_1404bb890();
    BGSMusicType* FUN_1404bc2e0(uint32_t flags);
};

BGSMusicType* BGSMusicType::FUN_1404bc2e0(uint32_t flags)
{
    FUN_1404bb890();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1404bc2e0

// @f4 0x1404bc340
namespace f4m_1404bc340 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404bc130(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404bc340(void* object, uint32_t flags)
{
    FUN_1404bc130(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404bc340

// @f4 0x1404bc440
namespace f4m_1404bc440 {
// Does nothing (an empty override or callback).
void FUN_1404bc440()
{
}
}   // namespace f4m_1404bc440

// @f4 0x1404bc450
namespace f4m_1404bc450 {
// Does nothing (an empty override or callback).
void FUN_1404bc450()
{
}
}   // namespace f4m_1404bc450

// @f4 0x1404bc460
namespace f4m_1404bc460 {
// Does nothing (an empty override or callback).
void FUN_1404bc460()
{
}
}   // namespace f4m_1404bc460

// @f4 0x1404bc470
namespace f4m_1404bc470 {
struct Record_1404bc470
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
bool FUN_1404bc470(const Record_1404bc470* record, unsigned int mask)
{
    return (record->unk08 & mask) != 0;
}
}   // namespace f4m_1404bc470

// @f4 0x1404bc480
namespace f4m_1404bc480 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

int FUN_141b42170(void*);

void FUN_1404bc480(Object* apArg1)
{
    FUN_141b42170(&apArg1->m70);
}
}   // namespace f4m_1404bc480

// @f4 0x1404bc490
namespace f4m_1404bc490 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMusicType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMusicTypeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x71);
}
}   // namespace f4m_1404bc490

// @f4 0x1404bc4a0
namespace f4m_1404bc4a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404bc4a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bc4a0

// @f4 0x1404bc4b0
namespace f4m_1404bc4b0 {
typedef uint8_t Entry[4];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count4ByteEntriesFrom0To0_1404bc4b0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[0];
}
}   // namespace f4m_1404bc4b0

// @f4 0x1404bc4c0
namespace f4m_1404bc4c0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMusicType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMusicTypeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1404bc4c0

// @f4 0x1404bc4d0
namespace f4m_1404bc4d0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404bc4d0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bc4d0

// @f4 0x1404bc4e0
namespace f4m_1404bc4e0 {
class BGSMusicType;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8> {
public:
    virtual unsigned FUN_1404bc4e0() const;
};

unsigned ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>::FUN_1404bc4e0() const
{
    return 68;
}
}   // namespace f4m_1404bc4e0

// @f4 0x1404bc4f0
namespace f4m_1404bc4f0 {
struct Record_1404bc4f0
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char FUN_1404bc4f0(const Record_1404bc4f0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404bc4f0

// @f4 0x1404bc500
namespace f4m_1404bc500 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool DwordAt48EqualsWith4(const uint32_t* fields) {
    return fields[18] == 0x4;
}
}   // namespace f4m_1404bc500

// @f4 0x1404bc510
namespace f4m_1404bc510 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool DwordAt48EqualsWith3(const uint32_t* fields) {
    return fields[18] == 0x3;
}
}   // namespace f4m_1404bc510

// @f4 0x1404bc520
namespace f4m_1404bc520 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool DwordAt48EqualsWith2(const uint32_t* fields) {
    return fields[18] == 0x2;
}
}   // namespace f4m_1404bc520

// @f4 0x1404bc530
namespace f4m_1404bc530 {
struct Record_1404bc530
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    bool flag : 1;
};
bool FUN_1404bc530(const Record_1404bc530* record)
{
    return record->flag;
}
}   // namespace f4m_1404bc530

// @f4 0x1404bc540
namespace f4m_1404bc540 {
struct Record_1404bc540
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char FUN_1404bc540(const Record_1404bc540* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 3);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404bc540

// @f4 0x1404bc610
namespace f4m_1404bc610 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1404bc610 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1404bc610(PointerArray_1404bc610* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1404bc610

// @f4 0x1404bc6f0
namespace f4m_1404bc6f0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1404bc6f0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1404bc6f0

// @f4 0x1404bc750
namespace f4m_1404bc750 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_1404bc750(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1404bc750

// @f4 0x1404bc790
namespace f4m_1404bc790 {
struct Base { void* vtable; uint64_t id; uint64_t flags; uint16_t extra; uint8_t formType; };
struct BGSReverbParameters : Base { void* data; uint32_t first; uint32_t second; uint32_t third; uint8_t fourth; uint32_t fifth; };
extern void* DAT_142c91ba8;
extern void* DAT_142c91948;
void FUN_140151e30(Base*);
BGSReverbParameters* FUN_1404bc790(BGSReverbParameters* reverb) {
    FUN_140151e30(reverb);
    reverb->vtable = &DAT_142c91948;
    reverb->formType = 0x8a;
    reverb->data = &DAT_142c91ba8;
    reverb->first = 0x032004e2;
    reverb->second = 0x6464;
    reverb->third = 0x64000064;
    reverb->fourth = 0x64;
    reverb->fifth = 0;
    return reverb;
}
}   // namespace f4m_1404bc790

// @f4 0x1404bc810
namespace f4m_1404bc810 {
// Sets a reverb parameters form's data to its defaults.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
struct ReverbParams
{
    uint16_t decayTime;
    uint16_t hfReference;
    int8_t roomFilter;
    int8_t roomHFFilter;
    int8_t reflections;
    int8_t reverb;
    int8_t decayHFRatio;
    int8_t reflectionDelay;
    int8_t reverbDelay;
    int8_t diffusionPct;
    int8_t densityPct;
};

// src: RTTI (BGSReverbParameters)
class BGSReverbParameters
{
public:
    void FUN_1404bc810();

    unsigned char unknown000[0x28];
    ReverbParams data;
    unsigned char unknown036[0x2];
    uint32_t reverbClass;
};

void BGSReverbParameters::FUN_1404bc810()
{
    data.decayTime = 1250;
    data.hfReference = 800;
    data.roomFilter = 100;
    data.roomHFFilter = 100;
    data.reflections = 0;
    data.reverb = 0;
    data.decayHFRatio = 100;
    data.reflectionDelay = 0;
    data.reverbDelay = 0;
    data.diffusionPct = 100;
    data.densityPct = 100;
    reverbClass = 0;
}
}   // namespace f4m_1404bc810

// @f4 0x1404bc840
namespace f4m_1404bc840 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_ANAM = 0x4D414E41,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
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
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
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
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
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
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

struct ReverbData
{
    uint16_t m_decayTime;       // 28
    uint16_t m_hfReference;     // 2a
    uint8_t m_values[0xe - 0x4];
};

class BGSReverbParameters : public TESForm
{
public:
    bool Load(TESFile* file);

    uint8_t pad20[0x28 - 0x20];
    ReverbData m_data;          // 28
    uint8_t pad36[0x38 - 0x36];
    uint32_t m_reverbClass;     // 38
};

// src: RTTI (BGSReverbParameters vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSReverbParameters::Load(TESFile* file)
{
    bool result = false;
    if (file->FUN_1401312a0() == 0x8a) {
        FUN_140154520(file);
        ChunkID chunk = file->FUN_1401316e0();
        while (chunk) {
            switch (chunk) {
            case CHUNK_OBND:
                LoadBoundData(file);
                break;
            case CHUNK_EDID: {
                FormTypeScope scope(0x62);
                ScrapBuffer buffer;
                buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
                char* editorID = buffer.m_data;
                file->FUN_1401317f0(editorID, file->m_chunkSize);
                SetFormEditorID(editorID);
                buffer.FUN_141b0ed40();
                scope.Restore();
                break;
            }
            case CHUNK_VMAD:
                FUN_140154230(file);
                break;
            case CHUNK_OBTE:
            case CHUNK_OBLT:
            case CHUNK_OBML: {
                BGSObjectTemplate* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    objectTemplate->FUN_140051400(file);
                break;
            }
            case CHUNK_DATA:
                result = file->FUN_1401317f0(&m_data, sizeof(m_data));
                if (m_data.m_decayTime > 20000)
                    m_data.m_decayTime = 20000;
                else if (m_data.m_decayTime < 100)
                    m_data.m_decayTime = 100;
                if (m_data.m_hfReference > 20000)
                    m_data.m_hfReference = 20000;
                else if (m_data.m_hfReference < 20)
                    m_data.m_hfReference = 20;
                break;
            case CHUNK_ANAM:
                file->FUN_1401317f0(&m_reverbClass, sizeof(m_reverbClass));
                break;
            case CHUNK_STCP:
                FUN_1401544d0(file);
                break;
            case CHUNK_PTRN:
                LoadPreviewTransform(file);
                break;
            }
            if (!file->NextChunk())
                break;
            chunk = file->FUN_1401316e0();
        }
    }
    return result;
}
}   // namespace f4m_1404bc840

// @f4 0x1404bcab0
namespace f4m_1404bcab0 {
struct Object1404bcab0 {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[0x24];
    uint32_t counter;

    // Flag bit 3.
    bool HasFlag3() const { return (flags >> 3) & 1; }
};

extern uint32_t DAT_1436efde0;

void FUN_140153d70(Object1404bcab0* object, bool value);

// Unless flag bit 3 is set, wraps the counter at the global limit and updates the object.
void FUN_1404bcab0(Object1404bcab0* object)
{
    if (object->HasFlag3())
        return;
    if (object->counter >= DAT_1436efde0)
        object->counter = 0;
    FUN_140153d70(object, true);
}
}   // namespace f4m_1404bcab0

// @f4 0x1404bcae0
namespace f4m_1404bcae0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
	unsigned short u2;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	unsigned char u7;
	unsigned char u8;
	unsigned char u9;
	char pad0a[0x1];
	unsigned char ub;
	unsigned char uc;
};

struct Object
{
	unsigned short u0;
	unsigned short u2;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	unsigned char u7;
	unsigned char u8;
	unsigned char u9;
	unsigned char ua;
	unsigned char ub;
	unsigned char uc;
};



unsigned char FUN_1404bcae0(Object* apThis, Arg1* apArg1)
{
	if (apThis->u0 == (unsigned short)apArg1->u0)
	{
	if (apThis->u2 == (unsigned short)apArg1->u2)
	{
	if (apThis->u4 == (unsigned char)apArg1->u4)
	{
	if (apThis->u5 == (unsigned char)apArg1->u5)
	{
	if (apThis->u6 == (unsigned char)apArg1->u6)
	{
	unsigned char v0 = apArg1->u7;
	if (apThis->u7 == (unsigned char)v0)
	{
	if (apThis->u8 == (unsigned char)apArg1->u8)
	{
	if (apThis->u9 == (unsigned char)apArg1->u9)
	{
	if (apThis->ua == (signed char)((unsigned char)v0))
	{
	if (apThis->ub == (unsigned char)apArg1->ub)
	{
	unsigned char v1 = apArg1->uc;
	if (apThis->uc == (unsigned char)v1)
	{
	return 1;
	}
	}
	}
	}
	}
	}
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_1404bcae0

// @f4 0x1404bcb60
namespace f4m_1404bcb60 {
// mov eax, dword ptr [rip -> DAT_1436efde0]. // src: reasoned name

extern "C" { extern int DAT_1436efde0; }

int FUN_1404bcb60(void)
{
    return DAT_1436efde0;
}
}   // namespace f4m_1404bcb60

// @f4 0x1404bcb70
namespace f4m_1404bcb70 {
struct Record_1404bcb70
{
    unsigned __int64 unk00;
    unsigned int unk08;
    signed char value;
};

int FUN_1404bcb70(const Record_1404bcb70* record)
{
    return record->value * 100;
}
}   // namespace f4m_1404bcb70

// @f4 0x1404bcb80
namespace f4m_1404bcb80 {
struct Record_1404bcb80
{
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned char unk0c;
    signed char value;
};
int FUN_1404bcb80(const Record_1404bcb80* record)
{
    return record->value * 100;
}
}   // namespace f4m_1404bcb80

// @f4 0x1404bcb90
namespace f4m_1404bcb90 {
// The decay time in seconds (stored in milliseconds).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetDecayTime() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 02; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetDecayTime() const
{
    return static_cast<float>(decayTime) * 0.001f;
}
}   // namespace f4m_1404bcb90

// @f4 0x1404bcbb0
namespace f4m_1404bcbb0 {
// The decay high-frequency ratio (stored in hundredths).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetDecayHFRatio() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 03; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetDecayHFRatio() const
{
    return static_cast<float>(decayHFRatio) * 0.01f;
}
}   // namespace f4m_1404bcbb0

// @f4 0x1404bcbd0
namespace f4m_1404bcbd0 {
struct Record_1404bcbd0
{
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned short unk0c;
    signed char value;
};
int FUN_1404bcbd0(const Record_1404bcbd0* record)
{
    return record->value * 100;
}
}   // namespace f4m_1404bcbd0

// @f4 0x1404bcbe0
namespace f4m_1404bcbe0 {
// The reflection delay in seconds (stored in steps of 1.2 milliseconds).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetReflectionDelay() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 05; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetReflectionDelay() const
{
    return static_cast<float>(reflectionDelay) * 0.0012f;
}
}   // namespace f4m_1404bcbe0

// @f4 0x1404bcc00
namespace f4m_1404bcc00 {
struct Record_1404bcc00
{
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned short unk0c;
    unsigned char unk0e;
    signed char value;
};
int FUN_1404bcc00(const Record_1404bcc00* record)
{
    return record->value * 100;
}
}   // namespace f4m_1404bcc00

// @f4 0x1404bcc10
namespace f4m_1404bcc10 {
// The reverb delay in seconds (stored in milliseconds).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetReverbDelay() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 07; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetReverbDelay() const
{
    return static_cast<float>(reverbDelay) * 0.001f;
}
}   // namespace f4m_1404bcc10

// @f4 0x1404bcc30
namespace f4m_1404bcc30 {
// The diffusion, as stored.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetDiffusion() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 08; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetDiffusion() const
{
    return static_cast<float>(diffusion);
}
}   // namespace f4m_1404bcc30

// @f4 0x1404bcc50
namespace f4m_1404bcc50 {
// The density, as stored.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetDensity() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 09; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetDensity() const
{
    return static_cast<float>(density);
}
}   // namespace f4m_1404bcc50

// @f4 0x1404bcc70
namespace f4m_1404bcc70 {
// The high-frequency reference, as stored.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetHFReference() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 0A; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetHFReference() const
{
    return static_cast<float>(hfReference);
}
}   // namespace f4m_1404bcc70

// @f4 0x1404bcc80
namespace f4m_1404bcc80 {
void FUN_1401317f0(void*, void*, int);

void FUN_1404bcc80(void* apArg1, void* apArg2)
{
    FUN_1401317f0(apArg1, apArg2, 0xe);
}
}   // namespace f4m_1404bcc80

// @f4 0x1404bcc90
namespace f4m_1404bcc90 {
class TESForm;
class BGSReverbParameters;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSReverbParameters, 138>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(138, this);
}
}   // namespace f4m_1404bcc90

// @f4 0x1404bcd10
namespace f4m_1404bcd10 {
class TESForm;
class BGSReverbParameters;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSReverbParameters, 138>::~ConcreteFormFactory()
{
    FUN_140151c30(138);
    FUN_140151af0(this);
}
}   // namespace f4m_1404bcd10

// @f4 0x1404bcd70
namespace f4m_1404bcd70 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSReverbParameters (form type 0x8a).
struct BGSReverbParametersFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c91c08; // ConcreteFormFactory<BGSReverbParameters, 138> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSReverbParametersFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSReverbParameters,138> (scalar deleting destructor)
BGSReverbParametersFormFactory* BGSReverbParametersFormFactory_DeletingDestructor(BGSReverbParametersFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c91c08;
    FUN_140151c30(0x8a);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404bcd70

// @f4 0x1404bcde0
namespace f4m_1404bcde0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c91c08[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSReverbParameters; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSReverbParameters(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c91c08;
    FUN_140151c30(138);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404bcde0

// @f4 0x1404bce50
namespace f4m_1404bce50 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BGSReverbParameters (src: RTTI)
struct BGSReverbParameters {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableBSIReverbType;
};

// src: RTTI vtable ??_7BGSReverbParameters@@6B@
extern const void* const DAT_142c91948[];
// src: RTTI vtable ??_7BGSReverbParameters@@6BBSIReverbType@@@
extern const void* const DAT_142c91ba8[];
void FUN_140152030(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BGSReverbParameters vtable)
BGSReverbParameters* BGSReverbParameters_ScalarDeletingDestructor(BGSReverbParameters* object, uint32_t flags)
{
    object->vtable = DAT_142c91948;
    object->vtableBSIReverbType = DAT_142c91ba8;
    FUN_140152030(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404bce50

// @f4 0x1404bcec0
namespace f4m_1404bcec0 {
// MemoryManager globals (src: PDB 1.10.155)
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Vtables (src: PDB 1.10.155)
extern char DAT_142c91948;
extern char DAT_142c91ba8;

// Callees (src: PDB 1.10.155)
extern void FUN_141b0f450(void* apBuffer, int* apInitFence);
extern void* FUN_141b0efd0(void* apBuffer, unsigned int auiSize, unsigned int auiAlignment, bool abZeroed);
extern void FUN_140151e30(void* apForm);

// src: PDB 1.10.155 - BGSReverbParameters layout (0x40 bytes total)
struct BGSReverbParameters
{
    void* __vftable;              // 0x00
    void* pad_08;                 // 0x08
    unsigned int pad_10;          // 0x10
    unsigned int pad_14;          // 0x14
    unsigned short pad_18;        // 0x18
    unsigned char pad_1a;         // 0x1a (cFormType)
    unsigned char pad_1b;         // 0x1b
    char pad_1c;                  // 0x1c
    char pad_1d;                  // 0x1d
    char pad_1e;                  // 0x1e
    char pad_1f;                  // 0x1f
    void* vftable_20;             // 0x20 (BSIReverbType vtable)
    unsigned int Data_28;         // 0x28
    unsigned int Data_2c;         // 0x2c
    unsigned int Data_30;         // 0x30
    unsigned char Data_34;        // 0x34
    char pad_35;                  // 0x35
    char pad_36;                  // 0x36
    char pad_37;                  // 0x37
    unsigned int uiReverbClass;   // 0x38
    char pad_3c[8];               // 0x3c
};

// src: PDB 1.10.155 - ConcreteFormFactory<BGSReverbParameters,138>::Create
BGSReverbParameters* FUN_1404bcec0(void* apFactory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    BGSReverbParameters* pForm = (BGSReverbParameters*)FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, false);
    if (pForm)
    {
        FUN_140151e30(pForm);
        pForm->pad_1a = 0x8a;
        pForm->__vftable = &DAT_142c91948;
        pForm->Data_28 = 0x32004e2;
        pForm->vftable_20 = &DAT_142c91ba8;
        pForm->Data_2c = 0x6464;
        pForm->Data_30 = 0x64000064;
        pForm->Data_34 = 0x64;
        pForm->uiReverbClass = 0;
        return pForm;
    }
    return pForm;
}
}   // namespace f4m_1404bcec0

// @f4 0x1404bcf50
namespace f4m_1404bcf50 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSReverbParameters factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSReverbParametersFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8a);
}
}   // namespace f4m_1404bcf50

// @f4 0x1404bcf60
namespace f4m_1404bcf60 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404bcf60(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bcf60

// @f4 0x1404bcf70
namespace f4m_1404bcf70 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSReverbParameters factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSReverbParametersFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1404bcf70

// @f4 0x1404bcf80
namespace f4m_1404bcf80 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404bcf80(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bcf80

// @f4 0x1404bcf90
namespace f4m_1404bcf90 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSReverbParameters factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSReverbParametersFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x66);
}
}   // namespace f4m_1404bcf90
