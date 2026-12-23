// src/f4staging/f4blk_140550000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14055f130
namespace f4m_14055f130 {
void FUN_14055f570();

void FUN_14055f130(void)
{
    FUN_14055f570();
    return;
}
}   // namespace f4m_14055f130

// @f4 0x14055f140
namespace f4m_14055f140 {
class BGSBodyPart;

// src: RTTI .?AVBGSBodyPartData@@; slot 7 of its vtable clears the body part table. Its real name is not known yet; the
// 26-entry table follows the public modding-community layout of the class.
class BGSBodyPartData {
public:
    virtual void FUN_14055f140();  // vtable slot 7

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BGSBodyPart* parts[26];  // 58
};

// Empties the body part table.
void BGSBodyPartData::FUN_14055f140()
{
    memset(parts, 0, sizeof(parts));
}
}   // namespace f4m_14055f140

// @f4 0x14055f160
namespace f4m_14055f160 {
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
    CHUNK_BPTN = 0x4E545042,
    CHUNK_BPNN = 0x4E4E5042,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_RAGA = 0x41474152,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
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
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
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

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedStringCopy : public BSFixedString
{
public:
    void FUN_141b41ed0(const BSFixedString& other);               // assigns another string
};

// src: RTTI (BGSBodyPart)
class BGSBodyPart
{
public:
    BGSBodyPart* FUN_14055c0d0();                                 // constructor
    void FUN_14055c1b0();                                         // destructor
    bool FUN_14055c2d0(TESFile* file);                            // loads the part from its chunks

    uint8_t pad000[0x18];
    BSFixedStringCopy m_names[5];   // 018
    uint8_t pad040[0x114 - 0x40];
    uint8_t m_flags;                // 114
    uint8_t m_type;                 // 115
    uint8_t pad116[0x150 - 0x116];
};

class BGSPreloadable
{
public:
    virtual ~BGSPreloadable();
};

// src: RTTI (BGSBodyPartData)
class BGSBodyPartData : public TESForm, public TESModel, public BGSPreloadable
{
public:
    bool Load(TESFile* file);

    BGSBodyPart* m_parts[26];               // 058
    BSFixedStringCopy m_names[5];           // 128
};

// src: RTTI (BGSBodyPartData vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSBodyPartData::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x60)
        return false;
    FUN_140154520(file);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        bool skipNext = false;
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
        case CHUNK_MODL:
        case CHUNK_MODT:
            static_cast<TESModel*>(this)->FUN_1401600f0(file);
            break;
        case CHUNK_BPTN:
        case CHUNK_BPNN:
        case CHUNK_PNAM: {
            BGSBodyPart* part;
            void* memory = GetMemoryManager().Allocate(sizeof(BGSBodyPart), 0, false);
            if (memory)
                part = static_cast<BGSBodyPart*>(memory)->FUN_14055c0d0();
            else
                part = 0;
            if (!part->FUN_14055c2d0(file)) {
                if (part) {
                    part->FUN_14055c1b0();
                    GetMemoryManager().Deallocate(part, false);
                }
                return false;
            }
            const ChunkID next = file->FUN_1401316e0();
            if (next == CHUNK_RAGA || next == CHUNK_PNAM || next == CHUNK_BPNN || next == CHUNK_BPTN)
                skipNext = true;
            if (part) {
                const uint32_t type = part->m_type;
                if (type <= 25) {
                    BGSBodyPart* old = m_parts[type];
                    if (old) {
                        old->FUN_14055c1b0();
                        GetMemoryManager().Deallocate(old, false);
                    }
                    m_parts[type] = part;
                }
            }
            if ((part->m_flags & 2) && (part->m_flags & 4)) {
                m_names[0].FUN_141b41ed0(part->m_names[0]);
                m_names[1].FUN_141b41ed0(part->m_names[1]);
                m_names[2].FUN_141b41ed0(part->m_names[2]);
                m_names[3].FUN_141b41ed0(part->m_names[3]);
                m_names[4].FUN_141b41ed0(part->m_names[4]);
            }
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!skipNext && !file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_14055f160

// @f4 0x14055f510
namespace f4m_14055f510 {
uint64_t FUN_140153d70(uint64_t, uint8_t);
uint64_t FUN_14055cae0(uint64_t, uint64_t);

void FUN_14055f510(uint64_t arg1)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value61 >> 3)) & 1) != 0) {
        return;
    } else {
        uint64_t loopValue1 = arg1 + 0x58;
        uint64_t loopValue2 = static_cast<uint64_t>(0x1a);
        for (;;) {
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(loopValue1);
            if (!(value381 == 0)) {
                FUN_14055cae0(value381, arg1);
            }
            loopValue1 = (loopValue1 + 8);
            loopValue2 = (loopValue2 - 1);
            if (loopValue2 != 0) {
                continue;
            } else {
                FUN_140153d70(arg1, 1);
                return;
            }
        }
    }
}
}   // namespace f4m_14055f510

// @f4 0x14055f570
namespace f4m_14055f570 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);

struct Entry_14055f570;
void FUN_14055c1b0(Entry_14055f570* entry);

struct Owner_14055f570
{
    char pad00[0x58];
    Entry_14055f570* entries[26];   // 0x58

    void FUN_14055f570();
};

void Owner_14055f570::FUN_14055f570()
{
    for (int i = 0; i < 26; ++i)
    {
        Entry_14055f570* entry = entries[i];
        if (entry)
        {
            FUN_14055c1b0(entry);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(entry, false);
        }
        entries[i] = 0;
    }
}
}   // namespace f4m_14055f570

// @f4 0x14055f600
namespace f4m_14055f600 {
uint64_t FUN_14055f600(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint32_t>(arg2) > 0x19)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 8) + 0x58);
        return value1;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_14055f600

// @f4 0x14055f620
namespace f4m_14055f620 {
class ActorValueInfo;

struct PART_DATA
{
    uint8_t pad0[0x80];
    ActorValueInfo* pActorValue;
};

class BGSBodyPart
{
public:
    uint8_t pad0[0x80];
    PART_DATA Data;
};

class BGSBodyPartData
{
public:
    uint8_t pad0[0x58];
    BGSBodyPart* pPartArray[26];

    BGSBodyPart* GetBodyPart(const ActorValueInfo* apInfo) const;
};

// src: PC_PDB_2019 0x14055f620
BGSBodyPart* BGSBodyPartData::GetBodyPart(const ActorValueInfo* apInfo) const
{
    BGSBodyPart* pResult = 0;
    if (apInfo)
    {
        for (__int64 i = 0; i < 26; ++i)
        {
            if (pPartArray[i] && pPartArray[i]->Data.pActorValue == apInfo)
            {
                pResult = pPartArray[i];
                break;
            }
        }
    }
    return pResult;
}
}   // namespace f4m_14055f620

// @f4 0x14055f660
namespace f4m_14055f660 {
struct FilterKey;
struct FilterSet;

struct FilterEntry
{
    static const size_t keyOffset = 0x40;

    const FilterKey* Key() const
    {
        return *reinterpret_cast<FilterKey* const*>(reinterpret_cast<const char*>(this) + keyOffset);
    }
};

struct FilterSlot
{
    static const size_t keyOffset = 0x100;

    const FilterKey* Key() const
    {
        return *reinterpret_cast<FilterKey* const*>(reinterpret_cast<const char*>(this) + keyOffset);
    }
};

const FilterEntry* FUN_1405643b0(const FilterSet* filters, uint32_t index);

struct FilterLookup
{
    static const size_t slotsOffset = 0x58;
    static const ptrdiff_t slotCount = 26;

    FilterSlot* const* Slots() const
    {
        return reinterpret_cast<FilterSlot* const*>(reinterpret_cast<const char*>(this) + slotsOffset);
    }

    FilterSlot* FUN_14055f660(const FilterSet* filters) const;
};

FilterSlot* FilterLookup::FUN_14055f660(const FilterSet* filters) const
{
    const FilterKey* key;
    if (filters)
        key = FUN_1405643b0(filters, 0)->Key();
    else
        key = 0;
    FilterSlot* result = 0;
    if (key)
    {
        for (ptrdiff_t index = 0; index < slotCount; ++index)
        {
            FilterSlot* slot = Slots()[index];
            if (slot && slot->Key() == key)
            {
                result = slot;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_14055f660

// @f4 0x14055f6d0
namespace f4m_14055f6d0 {
struct FormData
{
    uint8_t formData[0x115];
    uint8_t category;
};

struct FormDataRegistry
{
    uint8_t registryState[0x58];
    FormData* categories[26];
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14055c1b0(FormData* data);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_14055f6d0(FormDataRegistry* registry, FormData* data)
{
    if (data)
    {
        const uint32_t category = data->category;
        if (category <= 25)
        {
            FormData* previous = registry->categories[category];
            if (previous)
            {
                FUN_14055c1b0(previous);
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, previous, false);
            }
            registry->categories[category] = data;
        }
    }
}
}   // namespace f4m_14055f6d0

// @f4 0x14055f760
namespace f4m_14055f760 {
uint64_t FUN_14055d460(uint64_t);

void FUN_14055f760(uint64_t arg1)
{
    uint64_t loopValue1 = arg1 + 0x58;
    uint64_t loopValue2 = static_cast<uint64_t>(0x1a);
    for (;;) {
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value191 == 0)) {
            FUN_14055d460(value191);
        }
        loopValue1 = (loopValue1 + 8);
        loopValue2 = (loopValue2 - 1);
        if (!(loopValue2 != 0)) {
            break;
        }
    }
}
}   // namespace f4m_14055f760

// @f4 0x14055f7a0
namespace f4m_14055f7a0 {
// src: RTTI (class key); only the virtual slots this code calls are named
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29(bool value);
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void SetFormID(uint32_t formID, bool updateFile);
};

// src: RTTI (class key)
class BGSBodyPartData : public TESForm
{
};

struct TESDataHandler;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern TESDataHandler* DAT_1458cf080;
extern BGSBodyPartData* DAT_1459da300;
extern BGSBodyPartData* DAT_1459da308;

void FUN_141b0f450(MemoryManager* manager, int32_t* initState);
TESForm* FUN_140152c90(uint32_t formID);
BGSBodyPartData* FUN_14055efe0(void* memory);
void FUN_14010e850(TESDataHandler* handler, TESForm* form);

// Looks up the default and player body part data forms, creating them when the data files do not supply them.
void FUN_14055f7a0()
{
    DAT_1459da300 = dynamic_cast<BGSBodyPartData*>(FUN_140152c90(0x1D));
    if (!DAT_1459da300) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = DAT_1438cc980.Allocate(0x150, 0, false);
        DAT_1459da300 = memory ? FUN_14055efe0(memory) : 0;
        DAT_1459da300->SetFormID(0x1D, true);
        DAT_1459da300->SetFormEditorID("DefaultBodyPartData");
        FUN_14010e850(DAT_1458cf080, DAT_1459da300);
        DAT_1459da300->Unk29(false);
    }

    DAT_1459da308 = dynamic_cast<BGSBodyPartData*>(FUN_140152c90(0x1C));
    if (!DAT_1459da308) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = DAT_1438cc980.Allocate(0x150, 0, false);
        DAT_1459da308 = memory ? FUN_14055efe0(memory) : 0;
        DAT_1459da308->SetFormID(0x1C, true);
        DAT_1459da308->SetFormEditorID("PlayerBodyPartData");
        FUN_14010e850(DAT_1458cf080, DAT_1459da308);
        DAT_1459da308->Unk29(false);
        DAT_1459da308 = 0;
    }
}
}   // namespace f4m_14055f7a0

// @f4 0x14055f980
namespace f4m_14055f980 {
struct BodyPart;
struct FormLoadContext;
struct FormLoadState;

struct BodyPartData
{
    const void* vtable;
    BodyPart* parts[26];

    void FUN_14055f980(FormLoadContext* context, uint32_t flags, FormLoadState* state);
};

void FUN_14055d2f0(BodyPart* part, FormLoadContext* context, uint32_t flags, FormLoadState* state);

void BodyPartData::FUN_14055f980(FormLoadContext* context, uint32_t flags, FormLoadState* state)
{
    for (size_t index = 0; index < 26; ++index)
    {
        BodyPart* part = parts[index];
        if (part)
            FUN_14055d2f0(part, context, flags, state);
    }
}
}   // namespace f4m_14055f980

// @f4 0x14055fa30
namespace f4m_14055fa30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14055fa30(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14055fa30

// @f4 0x14055fab0
namespace f4m_14055fab0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14055fab0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14055fab0

// @f4 0x14055fb40
namespace f4m_14055fb40 {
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

bool FUN_14055fb40(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14055fb40

// @f4 0x14055fb90
namespace f4m_14055fb90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14055fb90(ManagedObject* const& object)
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
}   // namespace f4m_14055fb90

// @f4 0x14055fc10
namespace f4m_14055fc10 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14055fc10(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14055fc10

// @f4 0x14055fc30
namespace f4m_14055fc30 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14055fc30(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14055fc30

// @f4 0x14055fcf0
namespace f4m_14055fcf0 {
// Each element is tested against two values carried by the caller's context.
int FUN_14055fd70(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_14055fcf0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_14055fd70(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14055fcf0

// @f4 0x14055fd70
namespace f4m_14055fd70 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_14055fd70(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_14055fd70(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_14055fd70

// @f4 0x14055fe40
namespace f4m_14055fe40 {
class TESForm;
class BGSBodyPartData;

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
ConcreteFormFactory<BGSBodyPartData, 96>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(96, this);
}
}   // namespace f4m_14055fe40

// @f4 0x14055feb0
namespace f4m_14055feb0 {
class TESForm;
class BGSBodyPartData;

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
ConcreteFormFactory<BGSBodyPartData, 96>::~ConcreteFormFactory()
{
    FUN_140151c30(96);
    FUN_140151af0(this);
}
}   // namespace f4m_14055feb0

// @f4 0x14055ff10
namespace f4m_14055ff10 {
void FUN_141b41ed0(void*, void*);

void* FUN_14055ff10(void* apArg1, void* apArg2)
{
    FUN_141b41ed0(apArg1, apArg2);
    FUN_141b41ed0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 8));
    FUN_141b41ed0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x10),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 0x10));
    FUN_141b41ed0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 0x18));
    FUN_141b41ed0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 0x20));
    return apArg1;
}
}   // namespace f4m_14055ff10

// @f4 0x14055fff0
namespace f4m_14055fff0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSBodyPartData (form type 0x60).
struct BGSBodyPartDataFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb2928; // ConcreteFormFactory<BGSBodyPartData, 96> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSBodyPartDataFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSBodyPartData, 96, 40, 0> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSBodyPartDataFormFactory* ConcreteObjectFormFactory_BGSBodyPartData_ScalarDeletingDestructor(BGSBodyPartDataFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb2928;
    FUN_140151c30(0x60);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_14055fff0
