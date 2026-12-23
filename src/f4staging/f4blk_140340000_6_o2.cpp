// src/f4staging/f4blk_140340000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140346110
namespace f4m_140346110 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140346110
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1403453f0(HashMap_140346110* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140345ea0(HashMap_140346110* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140346110(HashMap_140346110* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1403453f0(map, map->entries, hash, key, value, &existed))
    {
        FUN_140345ea0(map);
    }
}
}   // namespace f4m_140346110

// @f4 0x140346230
namespace f4m_140346230 {
class BGSMaterialObject;

namespace BSStreamer
{
class ScrapAllocator {};

template <class A> class BaseT
{
public:
    char pad00[0x10];
    mutable const uint8_t* pCurrent;    // 0x10
    uint16_t usVersion;                 // 0x18
    char pad1a[6];
};

class ScrapStreamer : public BaseT<ScrapAllocator>
{
public:
    template <class T> const ScrapStreamer& operator>>(T& arValue) const
    {
        uint8_t* pDest = (uint8_t*)&arValue;
        for (uint32_t i = 0; i < sizeof(T); ++i)
            pDest[i] = *pCurrent++;
        return *this;
    }
};
}

struct TESObjectSTATData
{
    void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

    BGSMaterialObject* pMaterialObj;    // 0x00
    float fMaterialThresholdAngle;      // 0x08
    float fLeafAmplitude;               // 0x0c
    float fLeafFrequency;               // 0x10
};

// src: PC_PDB_2019 0x140346230
void TESObjectSTATData::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
    uint32_t uiid = 0;
    arStreamer >> fMaterialThresholdAngle;
    arStreamer >> uiid;
    if (arStreamer.usVersion >= 107)
    {
        arStreamer >> fLeafAmplitude;
        arStreamer >> fLeafFrequency;
    }
    pMaterialObj = (BGSMaterialObject*)(uint64_t)uiid;
}
}   // namespace f4m_140346230

// @f4 0x140346350
namespace f4m_140346350 {
class TESBoundObject
{
public:
    TESBoundObject() throw();
    virtual ~TESBoundObject();
    unsigned char pad08[0x12];
    unsigned char formType;       // 0x1a
    unsigned char pad1b[0x4d];
};

class BGSModelMaterialSwap
{
public:
    BGSModelMaterialSwap() throw();
    virtual ~BGSModelMaterialSwap();
    unsigned char pad08[0x38];
};

class BGSPropertySheet
{
public:
    BGSPropertySheet() throw() : pProperties(0) {}
    virtual ~BGSPropertySheet();
    void* pProperties;
};

class BGSForcedLocRefType
{
public:
    BGSForcedLocRefType() throw();
    virtual ~BGSForcedLocRefType();
    unsigned char pad08[8];
};

class BGSNavmeshableObject
{
public:
    BGSNavmeshableObject() throw() : pNavmesh(0) {}
    void* pNavmesh;
};

struct TESObjectSTATData
{
    TESObjectSTATData() throw() : field0(0), field8(90.0f), fieldC(1.0f), field10(1.0f) {}
    void* field0;
    float field8;
    float fieldC;
    float field10;
    unsigned int pad;
};

// src: PC_PDB_2019 0x140346350
class TESObjectSTAT : public TESBoundObject, public BGSModelMaterialSwap, public BGSPropertySheet, public BGSForcedLocRefType, public BGSNavmeshableObject
{
public:
    TESObjectSTAT() throw();
    virtual ~TESObjectSTAT();
    TESObjectSTATData data;
};

TESObjectSTAT::TESObjectSTAT() throw()
{
    formType = 0x24;
}
}   // namespace f4m_140346350

// @f4 0x140346420
namespace f4m_140346420 {
extern "C" void* DAT_142c7e688;
extern "C" void* DAT_142c7e9c8;
extern "C" void* DAT_142c7ea28;
extern "C" void* DAT_142c7ea68;
extern "C" void* DAT_142c4bf38;
extern "C" void FUN_140054d30(void* self);
extern "C" void FUN_140052c90(void* self);
extern "C" void FUN_140324400(void* self);

struct RefCounted_140346420 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls_140346420 {
    void* vtbl00;
    uint8_t unk08[0x60];
    void* vtbl68;
    uint8_t unk70[0x38];
    void* vtbl_a8;
    uint8_t unk_b0[8];
    void* vtbl_b8;
    uint8_t unk_c0[8];
    void* unk_c8;
};

extern "C" void FUN_140346420(Cls_140346420* self)
{
    self->vtbl00 = &DAT_142c7e688;
    self->vtbl68 = &DAT_142c7e9c8;
    self->vtbl_a8 = &DAT_142c7ea28;
    self->vtbl_b8 = &DAT_142c7ea68;
    RefCounted_140346420* rc = static_cast<RefCounted_140346420*>(self->unk_c8);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    self->vtbl_b8 = &DAT_142c4bf38;
    FUN_140054d30(&self->vtbl_a8);
    FUN_140052c90(&self->vtbl68);
    FUN_140324400(self);
}
}   // namespace f4m_140346420

// @f4 0x1403464c0
namespace f4m_1403464c0 {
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
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_MODD = 0x44444F4D,
    CHUNK_MOSD = 0x44534F4D,
    CHUNK_MODC = 0x43444F4D,
    CHUNK_MODS = 0x53444F4D,
    CHUNK_PRPS = 0x53505250,
    CHUNK_FTYP = 0x50595446,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);    // reads a versioned struct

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
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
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
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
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
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class BGSMaterialSwap;

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
    BGSMaterialSwap* m_materialSwap;    // 30 MODS
    float m_colorRemappingIndex;        // 38 MODC
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

// src: symbol map (BGSLocalizedString)
struct BGSLocalizedString
{
    void FUN_1401b2cf0();                       // constructor
    void FUN_1401b30b0(TESFile& file);          // LoadChunk
    void FUN_141b427e0();                       // destructor (BSFixedStringCS)

    const char* m_data;
};

// src: symbol map (TESFullName::SetSparseFullName)
void FUN_140159b90(TESForm* form, const BGSLocalizedString& name);

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

// src: symbol map (BGSPropertySheet::Load)
class BGSPropertySheet
{
public:
    virtual ~BGSPropertySheet();
    static void Load(BGSPropertySheet* sheet, TESFile* file);

    void* m_properties;     // 08
};

class BGSLocationRefType;

// src: RTTI (BGSForcedLocRefType)
class BGSForcedLocRefType
{
public:
    virtual ~BGSForcedLocRefType();

    BGSLocationRefType* m_forcedType;   // 08 FTYP
};

// src: symbol map (BGSNavmeshableObject::LoadEmbeddedNavmesh)
class BGSNavmeshableObject
{
public:
    void LoadEmbeddedNavmesh(TESFile* file);

    void* m_navmesh;        // 00
};

class BGSMaterialObject;

// src: symbol map (TESObjectSTATData, read with TESFile::GetChunkDataStructStream)
struct TESObjectSTATData
{
    float m_maxAngle;               // 00
    BGSMaterialObject* m_material;  // 08
};

// src: RTTI (TESObjectSTAT)
class TESObjectSTAT : public TESBoundObject, public TESModel, public BGSPropertySheet, public BGSForcedLocRefType,
                      public BGSNavmeshableObject
{
public:
    virtual bool Load(TESFile* file);

    TESObjectSTATData m_data;       // d0 DNAM
};

// src: symbol map (TESObjectSTAT::Load)
bool TESObjectSTAT::Load(TESFile* file)
{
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
        case CHUNK_FULL: {
            BGSLocalizedString name;
            name.FUN_1401b2cf0();
            name.FUN_1401b30b0(*file);
            FUN_140159b90(this, name);
            name.FUN_141b427e0();
            break;
        }
        case CHUNK_MODL:
        case CHUNK_MODT:
        case CHUNK_MODD:
        case CHUNK_MOSD:
            static_cast<TESModel*>(this)->FUN_1401600f0(file);
            break;
        case CHUNK_MODC: {
            float colorRemappingIndex = 0.0f;
            file->FUN_1401317f0(&colorRemappingIndex, sizeof(colorRemappingIndex));
            static_cast<TESModel*>(this)->m_colorRemappingIndex = colorRemappingIndex;
            break;
        }
        case CHUNK_MODS: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, sizeof(formID));
            static_cast<TESModel*>(this)->m_materialSwap = (BGSMaterialSwap*)(uintptr_t)formID;
            break;
        }
        case CHUNK_PRPS:
            BGSPropertySheet::Load(static_cast<BGSPropertySheet*>(this), file);
            break;
        case CHUNK_FTYP: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, sizeof(formID));
            m_forcedType = (BGSLocationRefType*)(uintptr_t)formID;
            break;
        }
        case CHUNK_DNAM:
            file->GetChunkDataStructStream(m_data);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        LoadEmbeddedNavmesh(file);
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_1403464c0

// @f4 0x140346830
namespace f4m_140346830 {
class TESFile;

// The base of every game record.  src: modding community (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    bool IsDeleted() const { return ((formFlags >> 3) & 1) != 0; }

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b;
};

TESForm* FUN_140152c90(uint32_t formID);

class LinkedForm : public TESForm {
public:
    void FUN_140346830();
    void FUN_140153d70(bool notify);

    uint8_t unk020[0xb0];
    TESForm* linked;
};

// Resolves the linked form id read from the plugin (type 0x82 only), then refreshes.
void LinkedForm::FUN_140346830() {
    if (IsDeleted()) {
        return;
    }
    if (linked) {
        TESForm* form;
        {
            uint32_t id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(linked));
            TESForm::AddCompileIndex(id, GetFile(-1));
            form = FUN_140152c90(id);
        }
        if (form && form->formType == 0x82) {
            linked = form;
            FUN_140153d70(true);
            return;
        }
        linked = 0;
    }
    FUN_140153d70(true);
}
}   // namespace f4m_140346830

// @f4 0x1403468c0
namespace f4m_1403468c0 {
// Does nothing (an empty override or callback).
void FUN_1403468c0()
{
}
}   // namespace f4m_1403468c0

// @f4 0x1403468d0
namespace f4m_1403468d0 {
void FUN_1401547a0(unsigned __int64, unsigned int, unsigned int);

void FUN_1403468d0(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	FUN_1401547a0(auiArg0, 0x20, (unsigned char)auiArg1);
}
}   // namespace f4m_1403468d0

// @f4 0x1403468f0
namespace f4m_1403468f0 {
struct Flags
{
	char pad00[0x18];
	unsigned char ucLow : 5;
	unsigned char ucField : 1;
};

bool FUN_1403468f0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1403468f0

// @f4 0x140346900
namespace f4m_140346900 {
extern "C" void FUN_140325540(void* self);

struct Cls_140346900 {
    uint8_t unk00[0xdc];
    uint32_t f0dc;
    uint32_t f0e0;
};

extern "C" void FUN_140346900(Cls_140346900* self, void* a2, void** a3)
{
    FUN_140325540(self);
    void* p = *a3;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn30)(void*);
        void* r = reinterpret_cast<Fn30>(vt[6])(p);
        if (r != nullptr) {
            void** vt2 = *reinterpret_cast<void***>(r);
            typedef void* (__fastcall *Fn220)(void*);
            void* r2 = reinterpret_cast<Fn220>(vt2[0x44])(r);
            if (r2 != nullptr) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(r2) + 0x1c4) = self->f0dc;
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(r2) + 0x1c8) = self->f0e0;
            }
        }
    }
}
}   // namespace f4m_140346900

// @f4 0x140346970
namespace f4m_140346970 {
// GetComponentsTESObjectSTAT  // src: PDB 1.10.155

struct BaseFormComponent {
    void* vtable;
};

struct TESForm : BaseFormComponent {
    void* sourceFiles;  // 0x08
};

BaseFormComponent* __fastcall FUN_140346970(TESForm* apForm, unsigned int auiType)
{
    if (auiType == 0x524C4643)
    {
        if (apForm != nullptr)
            return (BaseFormComponent*)apForm + 23;
    }
    else if (auiType == 0x534D4D43)
    {
        if (apForm != nullptr)
            return (BaseFormComponent*)apForm + 13;
    }
    else if (auiType == 0x53525043)
    {
        if (apForm != nullptr)
            return (BaseFormComponent*)apForm + 21;
    }
    return nullptr;
}
}   // namespace f4m_140346970

// @f4 0x1403469c0
namespace f4m_1403469c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1403469c0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1403469c0

// @f4 0x1403469d0
namespace f4m_1403469d0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403469d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403469d0

// @f4 0x140346a50
namespace f4m_140346a50 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140346a50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140346a50

// @f4 0x140346ae0
namespace f4m_140346ae0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140346ae0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140346ae0

// @f4 0x140346b30
namespace f4m_140346b30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140346b30(ManagedObject* const& object)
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
}   // namespace f4m_140346b30

// @f4 0x140346bb0
namespace f4m_140346bb0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140346bb0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140346bb0

// @f4 0x140346bd0
namespace f4m_140346bd0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140346bd0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140346bd0

// @f4 0x140346c80
namespace f4m_140346c80 {
class TESForm;
class TESObjectSTAT;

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
ConcreteFormFactory<TESObjectSTAT, 36>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(36, this);
}
}   // namespace f4m_140346c80

// @f4 0x140346d68
namespace f4m_140346d68 {
struct TESObjectSTATPrimaryBase_140346d68 {
    virtual ~TESObjectSTATPrimaryBase_140346d68();
    char pad[0x60];
};

struct TESObjectSTATSecondaryBase_140346d68 {
    virtual ~TESObjectSTATSecondaryBase_140346d68();
};

class TESObjectSTAT : public TESObjectSTATPrimaryBase_140346d68, public TESObjectSTATSecondaryBase_140346d68 {
public:
    // src: RTTI 0x140346d68
    virtual ~TESObjectSTAT();
};


template <class T>
void InstantiateVtable_140346d68() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140346d68<TESObjectSTAT>();
}   // namespace f4m_140346d68

// @f4 0x140346d90
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140346d90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectSTAT;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESObjectSTAT, 36>* FUN_140346d90(ConcreteFormFactory<TESObjectSTAT, 36>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectSTAT, 36>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140346d90
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140346e00
namespace f4m_140346e00 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c7eaa8[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESObjectSTAT; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESObjectSTAT(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c7eaa8;
    FUN_140151c30(36);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140346e00

// @f4 0x140346e70
namespace f4m_140346e70 {
// candidate for FUN_140346e70 (0x140346e70, 85 bytes) - TESObjectSTAT scalar deleting destructor

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_140346420(__int64);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);

void* FUN_140346e70(void* self, int flags)
{
    FUN_140346420((__int64)self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((__int64)DAT_1438cc980, (__int64)&DAT_1438cce00);
        FUN_141b0f2e0((__int64)DAT_1438cc980, (__int64)self, 0);
    }
    return self;
}
}   // namespace f4m_140346e70

// @f4 0x140346ed0
namespace f4m_140346ed0 {
// FUN_140346ed0: ConcreteFormFactory<TESObjectSTAT, 0x24>, virtual function slot 1. Allocates
// a 0xe8-byte TESObjectSTAT from the pool and constructs it; null when the pool is exhausted.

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
void* FUN_141b0efd0(InstancePool* a_pool, unsigned __int64 a_size, unsigned int a_alignment, bool a_aligned);

class TESObjectSTAT
{
public:
    unsigned char pad00[0xe8];
};

TESObjectSTAT* FUN_140346350(void* a_memory);

template <class T, int FORM_TYPE>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();

    T* FUN_140346ed0();
};

template <class T, int FORM_TYPE>
T* ConcreteFormFactory<T, FORM_TYPE>::FUN_140346ed0()
{
    if (DAT_1438cce00.state != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(T), 0, false);
    return memory ? FUN_140346350(memory) : 0;
}

template TESObjectSTAT* ConcreteFormFactory<TESObjectSTAT, 0x24>::FUN_140346ed0();
}   // namespace f4m_140346ed0

// @f4 0x140346f20
namespace f4m_140346f20 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectSTAT factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectSTATFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x24);
}
}   // namespace f4m_140346f20

// @f4 0x140346f30
namespace f4m_140346f30 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140346f30(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140346f30

// @f4 0x140346f40
namespace f4m_140346f40 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectSTAT factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectSTATFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_140346f40

// @f4 0x140346f50
namespace f4m_140346f50 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140346f50(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140346f50

// @f4 0x140346f60
namespace f4m_140346f60 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectSTAT factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_140346f60(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(8);
}
}   // namespace f4m_140346f60

// @f4 0x140346f70
namespace f4m_140346f70 {
float FUN_140346f70(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0xdc);
}
}   // namespace f4m_140346f70

// @f4 0x140346f80
namespace f4m_140346f80 {
struct Obj {
    char m_pad_0x0[0xe0];
    float m_value;
};

float FUN_140346f80(Obj* self) { return self->m_value; }
}   // namespace f4m_140346f80

// @f4 0x140346f90
namespace f4m_140346f90 {
void FUN_140346f90(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x1c8) = value;
}
}   // namespace f4m_140346f90

// @f4 0x140346fa0
namespace f4m_140346fa0 {
void FUN_140346fa0(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x1c4) = value;
}
}   // namespace f4m_140346fa0

// @f4 0x140346fb0
namespace f4m_140346fb0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140346fb0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140346fb0

// @f4 0x140346fd0
namespace f4m_140346fd0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140346fd0(void **item);
};

bool HolderStub::FUN_140346fd0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140346fd0
