// src/f4staging/f4blk_140580000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x140588120
namespace f4m_140588120 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140588120(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140588120

// @f4 0x140588170
namespace f4m_140588170 {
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

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140588170(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140588170

// @f4 0x1405881c0
namespace f4m_1405881c0 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
};
extern void* DAT_142cb6cd8[];
void FUN_140151e30(Object* apThis);

Object* FUN_1405881c0(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->pVtable = DAT_142cb6cd8;
	apThis->u1a = 0x7d;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 3;
	return apThis;
}
}   // namespace f4m_1405881c0

// @f4 0x140588200
namespace f4m_140588200 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
};

extern void* DAT_142cb6cd8[];
void FUN_140151e30();

Object* FUN_140588200(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140151e30();
	apThis->u20 = auiArg1;
	apThis->pVtable = DAT_142cb6cd8;
	apThis->u1a = 0x7d;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 3;
	return apThis;
}
}   // namespace f4m_140588200

// @f4 0x140588250
namespace f4m_140588250 {
class BGSRelationship;

// A form as the relationship reads it: its id at +0x14.
struct R8250Form {
    char unk00[0x14];   // 00
    uint32_t formID;    // 14
};

// One entry of the relationship table (24 bytes): the pair key, the relationship and the chain link.
struct R8250Entry {
    uint64_t key;              // 00
    BGSRelationship* value;    // 08
    R8250Entry* next;          // 10
};

// The game state flags: whether the game is shutting down at +0x100D.
struct R8250GameState {
    char unk0000[0x100D];      // 0000
    bool shuttingDown;         // 100D
};

extern R8250GameState* DAT_1458cf080;    // the game state
extern uint32_t DAT_1437144fc;           // the relationship table's capacity
extern uint32_t DAT_143714500;           // its free count
extern R8250Entry* DAT_143714508;        // its sentinel
extern R8250Entry* DAT_143714518;        // its entries

bool FUN_140153cc0(BGSRelationship* relationship);  // whether the form was registered
void FUN_140152220(BGSRelationship* relationship);  // clears the form's components
void FUN_140152030(BGSRelationship* relationship);  // the base form destructor
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a key

// src: RTTI .?AVBGSRelationship@@ (a TESForm); the destructor's body.
class BGSRelationship {
public:
    virtual ~BGSRelationship();

    char unk08[0x18];          // 08
    R8250Form* parent;         // 20
    R8250Form* child;          // 28
};

// Unfiles the relationship from the pair table (keyed by the two form ids, larger one high), then destroys the form.
__forceinline BGSRelationship::~BGSRelationship()
{
    if (FUN_140153cc0(this) && !DAT_1458cf080->shuttingDown && parent && child) {
        uint32_t low = child->formID;
        uint32_t high = parent->formID;
        if (high < low) {
            const uint32_t swap = low;
            low = high;
            high = swap;
        }
        const uint64_t key = (static_cast<uint64_t>(high) << 32) | low;
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        R8250Entry* entries = DAT_143714518;
        if (entries) {
            R8250Entry* entry = &entries[hash & (DAT_1437144fc - 1)];
            if (entry->next) {
                R8250Entry* previous = NULL;
                do {
                    if (entry->key == key) {
                        goto found;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != DAT_143714508);
                goto done;
            found:
                R8250Entry* next = entry->next;
                if (next == DAT_143714508) {
                    if (previous) {
                        previous->next = DAT_143714508;
                    }
                    entry->next = NULL;
                } else {
                    entry->next = NULL;
                    memcpy_s(entry, sizeof(R8250Entry), next, sizeof(R8250Entry));
                    next->next = NULL;
                }
                ++DAT_143714500;
            }
        }
    }
done:
    FUN_140152220(this);
    FUN_140152030(this);
}

// src: RTTI .?AVBGSRelationship@@; the destructor (not the deleting one).
void FUN_140588250(BGSRelationship* relationship)
{
    relationship->BGSRelationship::~BGSRelationship();
}
}   // namespace f4m_140588250

// @f4 0x140588380
namespace f4m_140588380 {
// Sets a relationship form's data to its defaults: no NPCs, no association type, packed data 3.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class TESNPC;
class BGSAssociationType;

// src: RTTI (BGSRelationship)
class BGSRelationship
{
public:
    void FUN_140588380();

    unsigned char unknown000[0x20];
    TESNPC* npc1;
    TESNPC* npc2;
    BGSAssociationType* assocType;
    uint32_t packedData;
};

void BGSRelationship::FUN_140588380()
{
    npc1 = 0;
    npc2 = 0;
    assocType = 0;
    packedData = 3;
}
}   // namespace f4m_140588380

// @f4 0x1405883a0
namespace f4m_1405883a0 {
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
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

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

class TESNPC;
class BGSAssociationType;

// The DATA chunk as stored in the file.  src: reasoned name
struct RelationshipData
{
    uint32_t uiNPC1FormID;          // 00
    uint32_t uiNPC2FormID;          // 04
    uint32_t uiPackedData;          // 08
    uint32_t uiAssocTypeFormID;     // 0c
};

// src: PC_PDB_2019
class BGSRelationship : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    TESNPC* pNPC1;                          // 20
    TESNPC* pNPC2;                          // 28
    BGSAssociationType* pAssocType;         // 30
    uint32_t uiPackedData;                  // 38
};

// src: PC_PDB_2019 (BGSRelationship::Load)
bool BGSRelationship::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    if (file->FUN_1401312a0() != 0x7d) {
        outer.Restore();
        return false;
    }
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
        case CHUNK_DATA: {
            RelationshipData data;
            file->FUN_1401317f0(&data, sizeof(data));
            pNPC1 = (TESNPC*)(uintptr_t)data.uiNPC1FormID;
            pNPC2 = (TESNPC*)(uintptr_t)data.uiNPC2FormID;
            pAssocType = (BGSAssociationType*)(uintptr_t)data.uiAssocTypeFormID;
            uiPackedData = data.uiPackedData;
            break;
        }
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
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    outer.Restore();
    return true;
}
}   // namespace f4m_1405883a0

// @f4 0x1405885a0
namespace f4m_1405885a0 {
class TESFile;
class TESForm;
struct RegionLocationHandleMapTag;

template <class Key, class Value, class Tag>
class BSTScatterTable
{
public:
    void Grow();
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);   // CRC32 of a 64-bit key

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)

    bool IsInitialized() const { return (m_flags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;       // 10
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class BGSRelationship;

class TESNPC : public TESForm
{
public:
    void FUN_1405b3990(BGSRelationship* relationship);            // adds the relationship to the NPC
};

class BGSAssociationType : public TESForm
{
};

class BGSRelationship : public TESForm
{
public:
    void InitItemImpl();

    TESNPC* m_npc1;                     // 20
    TESNPC* m_npc2;                     // 28
    BGSAssociationType* m_association;  // 30
};

inline uint32_t CalcHash(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// The global map of relationships, keyed by the two NPC form IDs (larger one in the high half).
class RelationshipMap : public BSTScatterTable<uint64_t, uint64_t, RegionLocationHandleMapTag>
{
public:
    bool FUN_140589680(void* entries, uint32_t hash, uint64_t& key, BGSRelationship*& value, bool& inserted);

    __forceinline void Insert(uint64_t key, BGSRelationship* value)
    {
        const uint32_t hash = CalcHash(key);
        bool inserted;
        while (!FUN_140589680(m_entries, hash, key, value, inserted))
            Grow();
    }

    uint8_t pad00[0x20];
    void* m_entries;    // 20
};

extern RelationshipMap DAT_1437144f8;
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // form type being initialized on this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

// src: RTTI (BGSRelationship vtable slot 22 = TESForm::InitItemImpl in the modding community's TESForm layout)
void BGSRelationship::InitItemImpl()
{
    FormTypeScope scope(0x62);
    if (!IsInitialized()) {
        if (m_npc1) {
            uint32_t formID = (uint32_t)(uintptr_t)m_npc1;
            AddCompileIndex(formID, GetFile(-1));
            TESForm* form = FUN_140152c90(formID);
            if (form && form->m_formType == 0x2d)
                m_npc1 = (TESNPC*)form;
            else
                m_npc1 = 0;
        }
        if (m_npc2) {
            uint32_t formID = (uint32_t)(uintptr_t)m_npc2;
            AddCompileIndex(formID, GetFile(-1));
            TESForm* form = FUN_140152c90(formID);
            if (form && form->m_formType == 0x2d)
                m_npc2 = (TESNPC*)form;
            else
                m_npc2 = 0;
        }
        if (m_association) {
            uint32_t formID = (uint32_t)(uintptr_t)m_association;
            AddCompileIndex(formID, GetFile(-1));
            TESForm* form = FUN_140152c90(formID);
            if (form && form->m_formType == 0x7f)
                m_association = (BGSAssociationType*)form;
            else
                m_association = 0;
        }
        if (m_npc1 && m_npc2) {
            uint32_t low = m_npc2->m_formID;
            uint32_t high = m_npc1->m_formID;
            if (high < low) { const uint32_t t = low; low = high; high = t; }
            DAT_1437144f8.Insert(((uint64_t)high << 32) | low, this);
            m_npc1->FUN_1405b3990(this);
            if (m_npc1 != m_npc2) m_npc2->FUN_1405b3990(this);
        }
        FUN_140153d70(true);
    }
    scope.Restore();
}
}   // namespace f4m_1405885a0

// @f4 0x1405887b0
namespace f4m_1405887b0 {
struct Record_1405887b0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned int value;
};
unsigned int FUN_1405887b0(const Record_1405887b0* record)
{
    return record->value & 0x7fffffffu;
}
}   // namespace f4m_1405887b0

// @f4 0x1405887c0
namespace f4m_1405887c0 {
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
	char pad08[0x30];
	unsigned int u38;
};



void FUN_1405887c0(Object* apThis, unsigned int auiArg1)
{
	apThis->u38 = apThis->u38 & 0x80000000;
	apThis->u38 = apThis->u38 | (unsigned int)auiArg1;
	apThis->V13(2);
}
}   // namespace f4m_1405887c0

// @f4 0x1405887e0
namespace f4m_1405887e0 {
struct Record_1405887e0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
};
unsigned int FUN_1405887e0(const Record_1405887e0* record)
{
    return record->unk38 >> 0x1fu;
}
}   // namespace f4m_1405887e0

// @f4 0x1405887f0
namespace f4m_1405887f0 {
struct FUN_1405887f0_Obj {
    void* vtable;
    uint8_t unk08[0x30];
    uint32_t flags;
};

extern "C" void FUN_1405887f0(FUN_1405887f0_Obj* self, uint8_t dl)
{
    if (dl != 0)
    {
        self->flags |= 0x80000000U;
    }
    else
    {
        self->flags &= 0x7FFFFFFFU;
    }

    void* vtable = self->vtable;
    typedef void (*VFunc)(void*, uint32_t);
    VFunc fn = *reinterpret_cast<VFunc*>(reinterpret_cast<uint8_t*>(vtable) + 0x68);
    fn(self, 2);
}
}   // namespace f4m_1405887f0

// @f4 0x140588820
namespace f4m_140588820 {
uint64_t FUN_1405a2560(uint64_t);
uint64_t FUN_14055b480(uint64_t, uint32_t, uint32_t);

uint64_t FUN_140588820(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value2 == 0)) {
            const uint64_t callResult1 = FUN_1405a2560(value1);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
            return FUN_14055b480(value4, 0, static_cast<uint32_t>(callResult1));
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140588820

// @f4 0x140588860
namespace f4m_140588860 {
extern "C" int FUN_1405a2560(void* self);
extern "C" int FUN_14055b480(void* self, int a, int b);

struct FUN_140588860_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    void* unk30;
};

extern "C" int FUN_140588860(FUN_140588860_Struct* self)
{
    if (self->unk28 == nullptr || self->unk30 == nullptr) {
        return 0;
    }
    int sex = FUN_1405a2560(self->unk28);
    return FUN_14055b480(self->unk30, 1, sex);
}
}   // namespace f4m_140588860

// @f4 0x1405888b0
namespace f4m_1405888b0 {
struct FUN_1405888b0_Data
{
    uint8_t unk00[0x40];
    uint8_t flag : 1; // 0x40
    uint8_t unkHigh : 7;
};

// Reasoned: flag bit 0 of the data at 0x30 (false without data).
struct FUN_1405888b0_Object
{
    bool FUN_1405888b0() const;

    uint8_t             unk00[0x30];
    FUN_1405888b0_Data* data; // 0x30
};

bool FUN_1405888b0_Object::FUN_1405888b0() const
{
    if (data)
        return data->flag ? true : false;
    return false;
}
}   // namespace f4m_1405888b0

// @f4 0x1405888d0
namespace f4m_1405888d0 {
extern uint32_t DAT_143714428[];

uint32_t FUN_1405888d0(uint32_t value)
{
    bool found = false;
    uint32_t result = 4;
    const uint32_t* current = DAT_143714428;
    uint32_t index = 0;

    do
    {
        if (found)
            break;
        if (*current == value)
        {
            result = index;
            found = true;
        }
        ++index;
        ++current;
    } while (index < 9);

    return result;
}
}   // namespace f4m_1405888d0

// @f4 0x140588c20
namespace f4m_140588c20 {
// The rank of the relationship between two NPCs (its packed data without the top bit), or 4 when they have none.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESNPC;

// src: RTTI (BGSRelationship), members after CommonLibF4 TESForms.h
class BGSRelationship
{
public:
    virtual ~BGSRelationship();

    unsigned char unknown008[0x18];
    TESNPC* npc1;               // 20
    TESNPC* npc2;               // 28
    void* assocType;            // 30 (BGSAssociationType)
    uint32_t packedData;        // 38
};

BGSRelationship* FUN_1405891a0(TESNPC* first, TESNPC* second);

int32_t FUN_140588c20(TESNPC* first, TESNPC* second)
{
    BGSRelationship* relationship = FUN_1405891a0(first, second);
    if (relationship)
        return relationship->packedData & 0x7FFFFFFF;
    return 4;
}
}   // namespace f4m_140588c20

// @f4 0x140588c50
namespace f4m_140588c50 {
extern "C" void* FUN_1405891a0();
extern "C" void* DAT_143714400;
extern "C" void* DAT_1437143e0;

extern "C" uint32_t FUN_140588c50()
{
    uint32_t saved = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(DAT_143714400) + 8);
    void* result = FUN_1405891a0();
    if (result != nullptr) {
        uint32_t index = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x38);
        index &= 0x7FFFFFFFU;
        void* entry = reinterpret_cast<void**>(&DAT_1437143e0)[index];
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(entry) + 8);
    }
    return saved;
}
}   // namespace f4m_140588c50

// @f4 0x140588ca0
namespace f4m_140588ca0 {
// Returns the id (+8) of the table entry selected by the current object's index (+0x38, top bit masked off), or the
// default entry's (index 4) id when there is no current object. Real name unknown.

struct TableEntry140588ca0
{
    void* unk00;
    uint32_t id;   // 08
};

struct Current140588ca0
{
    char unk00[0x38];
    uint32_t index;   // 38 (top bit is a flag)
};

extern TableEntry140588ca0* DAT_143714450[];
Current140588ca0* FUN_1405891a0();

uint32_t FUN_140588ca0()
{
    TableEntry140588ca0* fallback = DAT_143714450[4];
    uint32_t fallbackID = fallback ? fallback->id : 0;
    Current140588ca0* current = FUN_1405891a0();
    if (current) {
        TableEntry140588ca0* entry = DAT_143714450[current->index & 0x7fffffff];
        return entry ? entry->id : 0;
    }
    return fallbackID;
}
}   // namespace f4m_140588ca0

// @f4 0x140588d10
namespace f4m_140588d10 {
extern "C" {
    extern void* DAT_1437143e0[];
}

int32_t FUN_140588d10(int32_t index) {
    void* ptr = DAT_1437143e0[index];
    struct Target {
        uint64_t unk00;
        uint32_t val;
    };
    Target* target = (Target*)ptr;
    return target->val;
}
}   // namespace f4m_140588d10

// @f4 0x140588d30
namespace f4m_140588d30 {
struct DataEntry
{
    uint8_t unk00[0x8];
    int32_t value;
};

extern "C" {
    extern DataEntry* DAT_143714450[];
}

extern "C" int32_t FUN_140588d30(int32_t index)
{
    DataEntry* entry = DAT_143714450[index];

    if (entry != nullptr)
    {
        return entry->value;
    }

    return 0;
}
}   // namespace f4m_140588d30

// @f4 0x140588d50
namespace f4m_140588d50 {
struct Source_140588d50 {
    uint8_t unk00[0x20];    
    uint64_t value1;        
    uint64_t value2;        
    uint64_t value3;        
    uint32_t value4;        
};

struct Object_140588d50 {
    void* unk00;            
    uint8_t* data;          
    uint32_t capacity;      
    uint32_t size;          
    uint8_t unk18[3];       
    uint8_t flagBytes[4];   
};

void FUN_140152a00(Source_140588d50* source, Object_140588d50* array);
bool FUN_140153cc0(Source_140588d50* source);
void FUN_140d09aa0(Object_140588d50* array, uint64_t value, int options);
void FUN_140d0a110(Object_140588d50* array, uint32_t capacity);

void FUN_140588d50(Source_140588d50* source, Object_140588d50* array)
{
    FUN_140152a00(source, array);

    if (FUN_140153cc0(source))
    {
        FUN_140d09aa0(array, source->value1, 0);
        FUN_140d09aa0(array, source->value2, 0);
        FUN_140d09aa0(array, source->value3, 0);
    }

    uint32_t flags = *(uint32_t*)array->flagBytes;
    if (((uint8_t)(flags >> 1) & 1) != 0)
    {
        uint32_t value = source->value4;
        uint32_t newSize = array->size + 4;
        if (newSize > array->capacity)
            FUN_140d0a110(array, newSize);
        uint32_t index = array->size;
        *(uint32_t*)(index + array->data) = value;
        array->size = newSize;
    }
}
}   // namespace f4m_140588d50

// @f4 0x140588fe0
namespace f4m_140588fe0 {
class TESFile;
class BGSLoadFormBuffer;

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned) throw();
}

class TESForm {
public:
  virtual ~TESForm();
  virtual void InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) throw();
  TESFile *GetFile(int aiIndex) throw();
  static void AddCompileIndex(unsigned &aiID, TESFile *apFile) throw();
  static TESForm *GetFormByNumericID(unsigned aiSearchID) throw();
  char pad08[0x18];
};
extern void FUN_140152b90(TESForm *self, BGSLoadFormBuffer *) throw();
class TESNPC : public TESForm {};
class BGSAssociationType;

class BGSRelationship : public TESForm {
public:
  virtual void InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) throw();
  TESNPC *pNPC1;
  TESNPC *pNPC2;
  BGSAssociationType *pAssocType;
  unsigned uiPackedData;
};

struct RelationMap {
  struct Entry {
    unsigned __int64 key;
    BGSRelationship *value;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(unsigned __int64 key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  __forceinline void Erase(unsigned __int64 key) {
    unsigned hash = Hash(key);
    if (entries) {
      Entry *cursor = entries + (hash & (capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == key) {
            Entry *next = cursor->next;
            if (next == sentinel) {
              if (previous)
                previous->next = sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != sentinel);
      }
    }
  }
};

extern RelationMap DAT_1437144f8;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) throw() : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
};

// src: PC_PDB_2019 0x140588fe0
void BGSRelationship::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  MemoryContext context(0x62);
  FUN_140152b90(this, apLoadGameBuffer);
  unsigned uitempID1 = static_cast<unsigned>(reinterpret_cast<unsigned __int64>(pNPC1));
  if (uitempID1) {
    AddCompileIndex(uitempID1, GetFile(-1));
    pNPC1 = dynamic_cast<TESNPC *>(GetFormByNumericID(uitempID1));
  }
  unsigned uitempID2 = static_cast<unsigned>(reinterpret_cast<unsigned __int64>(pNPC2));
  if (uitempID2) {
    AddCompileIndex(uitempID2, GetFile(-1));
    pNPC2 = dynamic_cast<TESNPC *>(GetFormByNumericID(uitempID2));
  }
  if (!pNPC1 || !pNPC2) {
    unsigned id2 = uitempID2;
    unsigned id1 = uitempID1;
    if (id1 < id2) {
      unsigned t = id2;
      id2 = id1;
      id1 = t;
    }
    unsigned __int64 key = (unsigned __int64(id1) << 32) | id2;
    DAT_1437144f8.Erase(key);
  }
}
}   // namespace f4m_140588fe0
