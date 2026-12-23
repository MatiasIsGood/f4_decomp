// src/f4staging/f4blk_140d00000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>

// @f4 0x140d09000
namespace f4m_140d09000 {
// FUN_140d09000: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140d09000
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140d082b0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_140d09000(void* const& a_key, void* a_value);
};

void Table_140d09000::FUN_140d09000(void* const& a_key, void* a_value)
{
	Table_140d09000* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140d082b0(t->entries, hash, a_key, value);
}
}   // namespace f4m_140d09000

// @f4 0x140d09060
namespace f4m_140d09060 {
void FUN_140d0a090(char*, void*, void*, uint32_t, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d09060(char* arg0, void* arg1, void* arg2, uint8_t arg3)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x14));
    FUN_140d0a090(arg0, arg1, arg2, value1, arg3);
}
}   // namespace f4m_140d09060

// @f4 0x140d09090
namespace f4m_140d09090 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_140d08d50(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140d09090(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_140d08d50(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140d09090

// @f4 0x140d091e0
namespace f4m_140d091e0 {
struct HashMap_140d091e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140d08600(HashMap_140d091e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140d08e60(HashMap_140d091e0* map);

void FUN_140d091e0(HashMap_140d091e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140d08600(map, map->entries, keyHash, key, value, &result))
        FUN_140d08e60(map);
}
}   // namespace f4m_140d091e0

// @f4 0x140d09300
namespace f4m_140d09300 {
class TESForm;
class TESObjectREFR;
class TESObjectCELL;

class BGSSaveGameBuffer {
    char* buffer;
    uint32_t capacity;
    uint32_t size;

public:
    BGSSaveGameBuffer();
    virtual ~BGSSaveGameBuffer();
    virtual TESObjectREFR* GetReference();
    virtual TESForm* GetForm();
    virtual TESObjectCELL* GetCell();
};

#pragma pack(push, 1)
struct BGSNumericIDIndex {
    uint8_t bytes[3];

    BGSNumericIDIndex()
    {
        bytes[0] = 0;
        bytes[1] = 0;
        bytes[2] = 0;
    }
};

struct BGSSaveLoadFormInfo {
    uint8_t typeAndSize;
    uint8_t version;
};

struct BGSSaveLoadFormHeader {
    BGSNumericIDIndex formID;
    struct {
        uint32_t changeFlags;
        BGSSaveLoadFormInfo formInfo;
    } changeData;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
    BGSSaveLoadFormHeader header;
    TESObjectREFR* reference;

public:
    BGSSaveFormBuffer();
    virtual TESObjectREFR* GetReference();
    virtual TESForm* GetForm();
    virtual TESObjectCELL* GetCell();
};

// src: PC_PDB_2019 0x140d09300
BGSSaveFormBuffer::BGSSaveFormBuffer()
{
    std::memset(&header.changeData, 0, sizeof(header.changeData));
    reference = nullptr;
}
}   // namespace f4m_140d09300

// @f4 0x140d09560
namespace f4m_140d09560 {
// The saved form as a reference: the buffer's form, asked whether it is a reference (none: null).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;
class TESForm;
class TESWaterForm;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSoundTagComponent;
class BGSSoundDescriptorForm;
class BGSVoiceType;
class BSFixedString;
class TBO_InstanceData;
class NiAVObject;
class Actor;
struct FORM;
struct FORM_GROUP;
template <class Key, class Value> class BSTHashMap;
template <class T> class NiPointer;
template <class CharT> class BSStringT;

namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}

// src: CommonLibF4 FormComponents.h
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent();                                        // 02
    virtual void ClearDataComponent();                                             // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (TESForm); slots and members after CommonLibF4 TESForms.h.
class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();                                                         // 07
    virtual void ClearData();                                                              // 08
    virtual bool Load(TESFile* file);                                                      // 09
    virtual bool LoadPartial(TESFile* file);                                               // 0A
    virtual bool LoadEdit(TESFile* file);                                                  // 0B
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // 0C
    virtual bool AddChange(uint32_t changeFlags);                                          // 0D
    virtual void RemoveChange(uint32_t changeFlags);                                       // 0E
    virtual bool FindInFileFast(TESFile* file);                                            // 0F
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buffer) const;                           // 10
    virtual void SaveGame(BGSSaveFormBuffer* buffer);                                      // 11
    virtual void LoadGame(BGSLoadFormBuffer* buffer);                                      // 12
    virtual void InitLoadGame(BGSLoadFormBuffer* buffer);                                  // 13
    virtual void FinishLoadGame(BGSLoadFormBuffer* buffer);                                // 14
    virtual void Revert(BGSLoadFormBuffer* buffer);                                        // 15
    virtual void InitItemImpl();                                                           // 16
    virtual TESFile* GetRevertFile() const;                                                // 17
    virtual TESFile* GetDescriptionOwnerFile() const;                                      // 18
    virtual uint8_t GetSavedFormType() const;                                              // 19 (ENUM_FORM_ID)
    virtual void GetFormDetailedString(char* buffer, uint32_t size) const;                 // 1A
    virtual bool GetKnown() const;                                                         // 1B
    virtual bool GetRandomAnim() const;                                                    // 1C
    virtual bool GetPlayable(const TBO_InstanceData* data) const;                          // 1D
    virtual bool IsHeadingMarker() const;                                                  // 1E
    virtual bool IsHeadtrackMarker() const;                                                // 1F
    virtual bool GetDangerous() const;                                                     // 20
    virtual bool QHasCurrents() const;                                                     // 21
    virtual bool GetObstacle() const;                                                      // 22
    virtual bool QIsLODLandObject() const;                                                 // 23
    virtual bool GetOnLocalMap() const;                                                    // 24
    virtual bool GetMustUpdate() const;                                                    // 25
    virtual void SetOnLocalMap(bool value);                                                // 26
    virtual bool GetIgnoredBySandbox() const;                                              // 27
    virtual void SetDelete(bool deleted);                                                  // 28
    virtual void SetAltered(bool altered);                                                 // 29
    virtual void SaveObjectBound();                                                        // 2A
    virtual void LoadObjectBound(TESFile* file);                                           // 2B
    virtual void SavePreviewTransform(uint32_t chunkID);                                   // 2C (CHUNK_ID)
    virtual void LoadPreviewTransform(TESFile* file);                                      // 2D
    virtual bool IsBoundObject() const;                                                    // 2E
    virtual bool IsObject() const;                                                         // 2F
    virtual bool IsMagicItem() const;                                                      // 30
    virtual bool IsWater() const;                                                          // 31
    virtual TESObjectREFR* IsReference();                                                  // 33
    virtual const TESObjectREFR* IsReference() const;                                      // 32
    virtual uint32_t GetRefCount() const;                                                  // 34
    virtual const char* GetTextForParsedSubTag(const BSFixedString& subTag) const;         // 35
    virtual void Copy(TESForm* copy);                                                      // 36
    virtual bool BelongsInGroup(FORM* groupFORM, bool allowParentGroups, bool currentOnly);   // 37
    virtual void CreateGroupData(FORM* outGroupFORM, FORM_GROUP* parentGroup);             // 38
    virtual uint32_t GetFormEditorIDLength() const;                                        // 39
    virtual const char* GetFormEditorID() const;                                           // 3A
    virtual bool SetFormEditorID(const char* editorID);                                    // 3B
    virtual bool IsParentForm();                                                           // 3C
    virtual bool IsParentFormTree();                                                       // 3D
    virtual bool IsFormTypeChild(uint8_t type);                                            // 3E
    virtual bool LoopingActivate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef);  // 3F
    virtual bool Activate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef, TESBoundObject* objectToGet,
                          int32_t count);                                                  // 40
    virtual void SetFormID(uint32_t id, bool updateFile);                                  // 41
    virtual const char* GetObjectTypeName() const;                                         // 42
    virtual bool QAvailableInGame() const;                                                 // 43
    virtual BGSMod::Template::Items* GetObjectTemplate();                                  // 44
    virtual BGSPreviewTransform* GetPreviewTransform();                                    // 45
    virtual BGSSoundTagComponent* GetSoundTagComponent();                                  // 46
    virtual uint32_t GetFilledSlots() const;                                               // 47
    virtual uint32_t GetFilledSlotsImpl() const;                                           // 48
    virtual float GetDesirability(TBO_InstanceData* instanceData, const TESForm* user) const;   // 49

    void* sourceFiles;          // 08 (TESFileContainer)
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A (ENUM_FORM_ID)
    unsigned char unknown01B[0x5];
};

// src: RTTI (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
};

// src: RTTI (BGSSaveFormBuffer); its vtable has four slots (f4decomp symbol map), 01 named by its offset
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual TESForm* unknown008();
    virtual TESObjectREFR* FUN_140d09560();
};

TESObjectREFR* BGSSaveFormBuffer::FUN_140d09560()
{
    TESForm* form = unknown008();
    return form ? form->IsReference() : NULL;
}
}   // namespace f4m_140d09560

// @f4 0x140d09590
namespace f4m_140d09590 {
// The saved form as an actor: the buffer's reference when it is an actor (ACHR), otherwise null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x12];
    uint8_t formType;   // 1A (ENUM_FORM_ID: 0x41 is kACHR)
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: RTTI (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
};

// src: RTTI (BGSSaveFormBuffer); its vtable has four slots (f4decomp symbol map), 01 named by its offset
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual TESForm* unknown008();
    virtual TESObjectREFR* FUN_140d09560();   // the saved form as a reference
    virtual Actor* FUN_140d09590();
};

Actor* BGSSaveFormBuffer::FUN_140d09590()
{
    TESObjectREFR* reference = FUN_140d09560();
    if (reference)
        return reference->formType == 0x41 ? static_cast<Actor*>(reference) : NULL;
    return NULL;
}
}   // namespace f4m_140d09590

// @f4 0x140d095c0
namespace f4m_140d095c0 {
uint64_t FUN_140cd9e20(uint32_t);
uint64_t FUN_140cd9e40(uint32_t);

uint64_t FUN_140d095c0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    const uint64_t callResult1 = FUN_140cd9e20(value1);
    const uint64_t callResult2 = FUN_140cd9e40(static_cast<uint32_t>(callResult1));
    return (static_cast<uint64_t>((static_cast<uint32_t>(callResult2) + static_cast<uint32_t>(callResult2))) + 9);
}
}   // namespace f4m_140d095c0

// @f4 0x140d09600
namespace f4m_140d09600 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d09600(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d09600

// @f4 0x140d09680
namespace f4m_140d09680 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d09680(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d09680

// @f4 0x140d09710
namespace f4m_140d09710 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d09710 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d09710 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d09710* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140d09710* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d09710(void* context, Entry140d09710** item)
{
    EntryManager140d09710* manager = DAT_1438ccfd0;
    Entry140d09710* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d09710

// @f4 0x140d09760
namespace f4m_140d09760 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d09760(ManagedObject* const& object)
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
}   // namespace f4m_140d09760

// @f4 0x140d097e0
namespace f4m_140d097e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d097e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d097e0

// @f4 0x140d09800
namespace f4m_140d09800 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d09800(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d09800

// @f4 0x140d09830
namespace f4m_140d09830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d098d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d09830(void* apArg1, int apArg2)
{
    FUN_140d098d0(apArg1, apArg2);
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
}   // namespace f4m_140d09830

// @f4 0x140d09890
namespace f4m_140d09890 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_140d09890(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_140d09890

// @f4 0x140d098a0
namespace f4m_140d098a0 {
struct Flags_140d098a0
{
    unsigned char lower : 6;
    unsigned char upper : 2;
};

// src: reasoned - assigns the upper two bits while preserving the lower six.
void SetUpperTwoBits(Flags_140d098a0* flags, unsigned char value)
{
    flags->upper = value;
}
}   // namespace f4m_140d098a0

// @f4 0x140d098b0
namespace f4m_140d098b0 {
extern const void* const DAT_142d38e78[];

struct SaveGameBuffer
{
    const void* const* dispatch;
    unsigned char* data;
    size_t size;
};

SaveGameBuffer* FUN_140d098b0(SaveGameBuffer* buffer)
{
    buffer->dispatch = DAT_142d38e78;
    buffer->data = 0;
    buffer->size = 0;
    return buffer;
}
}   // namespace f4m_140d098b0

// @f4 0x140d098d0
namespace f4m_140d098d0 {
extern int DAT_1438cce00;

// src: RTTI (vtable ??_7BGSSaveGameBuffer@@6B@)
struct MemoryManager_x
{
    void FUN_141b0f450(int* state) throw();
    void FUN_141b0f2e0(void* memory, bool aligned) throw();
};
extern MemoryManager_x DAT_1438cc980;

static inline MemoryManager_x& GetMM()
{
    if (DAT_1438cce00 != 2)
        DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
    return DAT_1438cc980;
}
struct SaveBufferStorage_140d098d0
{
    ~SaveBufferStorage_140d098d0() throw()
    {
        char* p = buffer;
        GetMM().FUN_141b0f2e0(p, false);
        buffer = 0;
    }
    char* buffer;
};
class BGSSaveGameBuffer : public SaveBufferStorage_140d098d0
{
public:
    virtual ~BGSSaveGameBuffer() throw();
};

BGSSaveGameBuffer::~BGSSaveGameBuffer() throw()
{
}
}   // namespace f4m_140d098d0

// @f4 0x140d09940
namespace f4m_140d09940 {
extern void* DAT_145a735c8;
void FUN_140ceea60(void*);

void FUN_140d09940()
{
    FUN_140ceea60(DAT_145a735c8);
}
}   // namespace f4m_140d09940

// @f4 0x140d09960
namespace f4m_140d09960 {
void FUN_140cd9e00(char*, char*, uint32_t);
void FUN_140cda410(char*, char*, uint32_t);
extern char* DAT_145a735c8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d09960(char* arg0, char* arg1)
{
    FUN_140cd9e00(arg1, (arg0 + 0x14), 4);
    char* value2 = DAT_145a735c8;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x14));
    uint8_t value4 = *reinterpret_cast<uint8_t*>((value2 + 0x3C));
    if (value4 != 0) {
        if (value3 != 0) {
            FUN_140cda410(arg1, 0, value3);
        }
        return;
    }
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value5 != 0) {
        if (value3 != 0) {
            FUN_140cda410(arg1, value5, value3);
        }
    }
}
}   // namespace f4m_140d09960

// @f4 0x140d09a20
namespace f4m_140d09a20 {
// src: PC_PDB_2019 0x140d09a20
// Packs a numeric form ID into a 3-byte index and writes it to the buffer.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

class BGSSaveLoadManager {
public:
	uint8_t _pad[0x3c];
	bool bSkipWrites;
};

extern BGSSaveLoadManager* g_145a735c8;

struct BGSNumericIDIndex {
	unsigned char cData1;
	unsigned char cData2;
	unsigned char cData3;

	void SetNumericID(unsigned int aiNumericID);
};

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!g_145a735c8->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg)
{
	BGSNumericIDIndex formIDIndex;
	formIDIndex.cData1 = 0;
	formIDIndex.cData2 = 0;
	formIDIndex.cData3 = 0;
	formIDIndex.SetNumericID(aiFormID);
	WriteBytes(&formIDIndex, 3, iBufferPosition);
}
}   // namespace f4m_140d09a20

// @f4 0x140d09aa0
namespace f4m_140d09aa0 {
// src: PC_PDB_2019 0x140d09aa0
// Packs a form's numeric ID into a 3-byte index and writes it to the buffer.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

class BGSSaveLoadManager {
public:
	uint8_t _pad[0x3c];
	bool bSkipWrites;
};

extern BGSSaveLoadManager* g_145a735c8;

struct BGSNumericIDIndex {
	unsigned char cData1;
	unsigned char cData2;
	unsigned char cData3;

	void SetNumericID(unsigned int aiNumericID);
};

class TESForm {
public:
	uint8_t _pad[0x14];
	unsigned int formID;
};

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!g_145a735c8->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg)
{
	unsigned int formID = apForm ? apForm->formID : 0;
	BGSNumericIDIndex formIDIndex;
	formIDIndex.cData1 = 0;
	formIDIndex.cData2 = 0;
	formIDIndex.cData3 = 0;
	formIDIndex.SetNumericID(formID);
	WriteBytes(&formIDIndex, 3, iBufferPosition);
}
}   // namespace f4m_140d09aa0

// @f4 0x140d09b30
namespace f4m_140d09b30 {
// src: PC_PDB_2019 0x140d09b30
// Writes a 2-byte length, then the string bytes if the length is non-zero.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

class BGSSaveLoadManager {
public:
	uint8_t _pad[0x3c];
	bool bSkipWrites;
};

extern BGSSaveLoadManager* g_145a735c8;

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!g_145a735c8->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg)
{
	unsigned short usLength = apString ? static_cast<unsigned short>(strlen(apString)) : 0;
	unsigned short usSavedLength = usLength;
	WriteBytes(&usLength, 2, iBufferPosition);
	if (usSavedLength) {
		unsigned int n = usSavedLength;
		unsigned int pos = iBufferPosition;
		unsigned int end = pos + n;
		if (end > iBufferSize) {
			ExpandBuffer(end);
		}
		if (!g_145a735c8->bSkipWrites) {
			memcpy(Buffer.pData + pos, apString, n);
		}
		if (end > iBufferPosition) {
			iBufferPosition = end;
		}
	}
}
}   // namespace f4m_140d09b30

// @f4 0x140d09c10
namespace f4m_140d09c10 {
// src: PC_PDB_2019 0x140d09c10
// Writes a '#' marker at the current position and returns the prior position.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

class BGSSaveLoadManager {
public:
	uint8_t _pad[0x3c];
	bool bSkipWrites;
};

extern BGSSaveLoadManager* g_145a735c8;

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	unsigned int StartVariableSizedValue();

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!g_145a735c8->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

unsigned int BGSSaveGameBuffer::StartVariableSizedValue()
{
	unsigned int iposition = iBufferPosition;
	char cvalue = 0x23;
	WriteBytes(&cvalue, 1, iBufferPosition);
	return iposition;
}
}   // namespace f4m_140d09c10

// @f4 0x140d09c70
namespace f4m_140d09c70 {
// src: PC_PDB_2019 0x140d09c70
// Writes the value shifted left by 2 with its size class (1, 2 or 4 bytes) in the low 2 bits.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

class BGSSaveLoadManager {
public:
	uint8_t _pad[0x3c];
	bool bSkipWrites;
};

extern BGSSaveLoadManager* g_145a735c8;
extern const char g_142d36990[];

void SaveGameWarning(const char* apFormat, ...);

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveVariableSizedValue(unsigned int aiVariableValue);

protected:
	void ExpandBuffer(unsigned int aiNewSize);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!g_145a735c8->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveVariableSizedValue(unsigned int aiVariableValue)
{
	if (aiVariableValue < 0x40) {
		unsigned char cvalue = static_cast<unsigned char>(aiVariableValue << 2);
		WriteBytes(&cvalue, 1, iBufferPosition);
	} else if (aiVariableValue < 0x4000) {
		unsigned short svalue = static_cast<unsigned short>((aiVariableValue << 2) | 1);
		WriteBytes(&svalue, 2, iBufferPosition);
	} else if (aiVariableValue < 0x40000000) {
		unsigned int ivalue = (aiVariableValue << 2) | 2;
		WriteBytes(&ivalue, 4, iBufferPosition);
	} else {
		SaveGameWarning(g_142d36990, aiVariableValue);
	}
}
}   // namespace f4m_140d09c70

// @f4 0x140d09d80
namespace f4m_140d09d80 {
// src: PC_PDB_2019 0x140d09d80
// Writes the value shifted left by 2 with its size class at aiPosition, shifting the buffer when the encoding grows.

// Q5: private types the shared headers lack; layouts from the PDB, the data pointer inferred.
class BGSSaveLoadBuffer {
public:
	uint8_t* pData;
};

class BGSSaveLoadManager {
public:
	uint8_t _pad[0x3c];
	bool bSkipWrites;
};

extern BGSSaveLoadManager* g_145a735c8;
extern const char g_142d36990[];

void SaveGameWarning(const char* apFormat, ...);

class BGSSaveGameBuffer {
public:
	void* __vftable;
	BGSSaveLoadBuffer Buffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;

	void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition);

protected:
	void ExpandBuffer(unsigned int aiNewSize);
	void ShiftBuffer(unsigned int aiPosition, int aiExtraBytes);

private:
	void WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset);
};

inline void BGSSaveGameBuffer::WriteBytes(const void* apData, unsigned int aiSize, unsigned int aiOffset)
{
	unsigned int end = aiOffset + aiSize;
	if (end > iBufferSize) {
		ExpandBuffer(end);
	}
	if (!g_145a735c8->bSkipWrites) {
		memcpy(Buffer.pData + aiOffset, apData, aiSize);
	}
	if (end > iBufferPosition) {
		iBufferPosition = end;
	}
}

void BGSSaveGameBuffer::SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition)
{
	if (aiVariableValue < 0x40) {
		unsigned char cvalue = static_cast<unsigned char>(aiVariableValue << 2);
		WriteBytes(&cvalue, 1, aiPosition);
	} else if (aiVariableValue < 0x4000) {
		ShiftBuffer(aiPosition, 1);
		unsigned short svalue = static_cast<unsigned short>((aiVariableValue << 2) | 1);
		WriteBytes(&svalue, 2, aiPosition);
	} else if (aiVariableValue < 0x40000000) {
		ShiftBuffer(aiPosition, 3);
		unsigned int ivalue = (aiVariableValue << 2) | 2;
		WriteBytes(&ivalue, 4, aiPosition);
	} else {
		SaveGameWarning(g_142d36990, aiVariableValue);
	}
}
}   // namespace f4m_140d09d80

// @f4 0x140d09eb0
namespace f4m_140d09eb0 {
struct StreamSettings {
    uint8_t unk00[0x3c];
    bool readOnly;
};

extern StreamSettings* DAT_145a735c8;

struct ByteBuffer {
    void FUN_140d09eb0(const void* source, uint32_t count);

    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

void FUN_140d0a110(ByteBuffer* buffer, uint32_t capacity);

// Appends count bytes, growing as needed.
void ByteBuffer::FUN_140d09eb0(const void* source, uint32_t count) {
    uint32_t offset = size;
    uint32_t end = offset + count;
    if (end > capacity) {
        FUN_140d0a110(this, end);
    }
    if (!DAT_145a735c8->readOnly) {
        memcpy(data + offset, source, count);
    }
    if (end > size) {
        size = end;
    }
}
}   // namespace f4m_140d09eb0

// @f4 0x140d09f30
namespace f4m_140d09f30 {
class NiPoint4 {
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3& arRotation);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    template <class T>
    void SaveData(T aValue) {
        unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize) {
            ExpandBuffer(uiNewPosition);
        }
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiNewPosition;
    }

    void SaveData(const NiMatrix3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);

protected:
    void ExpandBuffer(unsigned int auiNewSize);

    char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PC_PDB_2019 0x140d09f30
void BGSSaveGameBuffer::SaveData(const NiMatrix3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
    const unsigned int uiCount = auiSize / sizeof(NiMatrix3);
    for (unsigned int i = 0; i < uiCount; ++i) {
        NiQuaternion quat;
        quat.FromRotation(apData[i]);
        SaveData(quat);
    }
}
}   // namespace f4m_140d09f30

// @f4 0x140d09fd0
namespace f4m_140d09fd0 {
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

struct GrowableBuffer
{
    void* unk00;        // 00
    uint8_t* data;      // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14

    void FUN_140d0a110(uint32_t required);
    void FUN_140d09fd0(const NiPoint4* points, uint32_t byteCount);
};

// Appends the xyz part of each 16-byte point as a packed 12-byte point.
void GrowableBuffer::FUN_140d09fd0(const NiPoint4* points, uint32_t byteCount)
{
    uint32_t count = byteCount >> 4;
    for (uint32_t i = 0; i < count; ++i)
    {
        float x = points[i].x;
        float y = points[i].y;
        float z = points[i].z;
        uint32_t newSize = size + 12;
        if (newSize > capacity)
            FUN_140d0a110(newSize);
        float* out = reinterpret_cast<float*>(data + size);
        out[0] = x;
        out[1] = y;
        out[2] = z;
        size = newSize;
    }
}
}   // namespace f4m_140d09fd0
