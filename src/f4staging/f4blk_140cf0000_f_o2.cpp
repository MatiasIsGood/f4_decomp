// src/f4staging/f4blk_140cf0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <atomic>
#include <windows.h>
#include <new>

// @f4 0x140cff0b0
namespace f4m_140cff0b0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_140cfea30(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140cff0b0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140cfea30(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140cff0b0

// @f4 0x140cff200
namespace f4m_140cff200 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cff200
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140cfdbd0(HashMap_140cff200* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140cfec30(HashMap_140cff200* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140cff200(HashMap_140cff200* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140cfdbd0(map, map->entries, hash, key, value, &existed))
    {
        FUN_140cfec30(map);
    }
}
}   // namespace f4m_140cff200

// @f4 0x140cff290
namespace f4m_140cff290 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cff290
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140cfdd40(HashMap_140cff290* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140cfed40(HashMap_140cff290* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140cff290(HashMap_140cff290* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140cfdd40(map, map->entries, hash, key, value, &existed))
    {
        FUN_140cfed40(map);
    }
}
}   // namespace f4m_140cff290

// @f4 0x140cff3f0
namespace f4m_140cff3f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cff3f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cff3f0

// @f4 0x140cff440
namespace f4m_140cff440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cff440(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cff440

// @f4 0x140cff490
namespace f4m_140cff490 {
class ColorTable;
extern uint8_t* DAT_145a73360;
uint32_t FUN_140cdb310(void* table);

// Decodes a packed colour: bits 22-23 mark a literal (bit 22 keeps the alpha clear); otherwise uses the default colour.
uint32_t FUN_140cff490(const uint8_t* color) {
    uint32_t value = (color[1] << 8) + (color[0] << 16) + color[2];
    if (value & 0xc00000) {
        return ((value & 0x400000) ? 0 : 0xff000000) | (value & 0xff3fffff);
    }
    return FUN_140cdb310(DAT_145a73360 + 0x2b8);
}
}   // namespace f4m_140cff490

// @f4 0x140cff4e0
namespace f4m_140cff4e0 {
struct GlobalObject
{
    uint8_t unknown000[0x2b8];
    uint32_t unknown2b8;
};

extern "C" GlobalObject* DAT_145a73360;

extern "C" uint32_t FUN_140cdb160(uint32_t* state);

uint32_t FUN_140cff4e0(uint8_t* output, uint32_t value)
{
    uint32_t highByte = value >> 24;
    uint32_t result;
    if (value == 0 || (highByte != 0 && highByte != 0xff))
        result = FUN_140cdb160(&DAT_145a73360->unknown2b8);
    else
        result = (highByte == 0 ? 0x400000 : 0x800000) | value;
    output[2] = (uint8_t)result;
    output[0] = (uint8_t)(result >> 16);
    output[1] = (uint8_t)(result >> 8);
    return result;
}
}   // namespace f4m_140cff4e0

// @f4 0x140cff550
namespace f4m_140cff550 {
extern char DAT_143789f10[];
extern uint32_t DAT_145a73690;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cff550(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>(arg0);
    uint8_t value2 = value1 & 0x3f;
    uint32_t value3 = DAT_145a73690;
    if (value2 < value3) {
        uint32_t value4 = *reinterpret_cast<uint32_t*>((DAT_143789f10 + value2 * 4));
        return value4;
    }
    return 0;
}
}   // namespace f4m_140cff550

// @f4 0x140cff580
namespace f4m_140cff580 {
extern "C" {
extern unsigned char DAT_140000000[];
extern uint32_t DAT_145a73690;
extern char DAT_142c4bb83[];
extern unsigned char DAT_142d38770[];
void FUN_140cd9da0(void* object, int32_t index, const char* text);
}

void FUN_140cff580(uint8_t* object, int32_t index)
{
    uint8_t value = DAT_140000000[0x5a736e0 + (uint64_t)index];
    if (value >= DAT_145a73690)
    {
        const char* text;
        if (index < 0x9f)
        {
            text = *(const char**)&DAT_140000000[0x36d67d8 + (uint64_t)index * 24];
        }
        else
        {
            text = DAT_142c4bb83;
        }
        FUN_140cd9da0(DAT_142d38770, index, text);
    }
    *object &= 0xc0;
    *object |= value;
}
}   // namespace f4m_140cff580

// @f4 0x140cff5f0
namespace f4m_140cff5f0 {
class BGSSaveLoadFormInfo {
public:
    static void InitSaveGameFormTypes();
};

enum ENUM_FORM_ID : int;

enum { kFormTypeCount = 159, kSaveFormTypeCount = 50, kUnsupportedFormType = 0xFF };

extern const ENUM_FORM_ID DAT_143789f10[kSaveFormTypeCount];  // Compact save index to form type.
extern uint8_t DAT_145a736e0[kFormTypeCount];                 // Form type to compact save index.
extern unsigned int DAT_145a73690;                           // Number of supported save form types.

// src: PC_PDB_2019 0x140cff5f0
void BGSSaveLoadFormInfo::InitSaveGameFormTypes()
{
    memset(DAT_145a736e0, kUnsupportedFormType, sizeof(DAT_145a736e0));
    DAT_145a73690 = kSaveFormTypeCount;
    for (uint8_t index = 0; index < DAT_145a73690; ++index)
        DAT_145a736e0[DAT_143789f10[index]] = index;
}
}   // namespace f4m_140cff5f0

// @f4 0x140cff640
namespace f4m_140cff640 {
// src: PC_PDB_2019 0x140cff640
class ScrapHeap {
public:
    void* Allocate(unsigned long long size, unsigned long long alignment);
    void Deallocate(void* block);
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* initState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct internal_state;
struct z_stream {
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned int total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned int total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned int adler;
    unsigned int reserved;
};

extern "C" int deflate(z_stream* strm, int flush);
extern "C" int deflateEnd(z_stream* strm);
int FUN_141b65b40(z_stream* strm, int level, const char* version, int size);
void* DAT_140d048d0(void*, unsigned int, unsigned int);
void DAT_140d04cc0(void*, void*);

struct ZAllocator {
    void* memory;
    unsigned long long size;
};

class BGSSaveLoadUtilities {
public:
    static unsigned int CompressBuffer(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer, unsigned int auiOutputBufferSize);
};

unsigned int BGSSaveLoadUtilities::CompressBuffer(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer, unsigned int auiOutputBufferSize)
{
    unsigned int result = 0;
    if (auiInputBufferSize >= 0x20) {
        unsigned int cap = auiInputBufferSize - 1;
        if (auiOutputBufferSize < cap) {
            cap = auiOutputBufferSize;
        }
        ZAllocator allocator;
        allocator.memory = GetMemoryManager().GetThreadScrapHeap()->Allocate(0x41720, 8);
        allocator.size = 0x41720;
        z_stream zstream;
        zstream.zalloc = DAT_140d048d0;
        zstream.zfree = DAT_140d04cc0;
        zstream.opaque = &allocator;
        zstream.state = 0;
        if (FUN_141b65b40(&zstream, -1, "1.2.7", 0x58) == 0) {
            zstream.avail_in = auiInputBufferSize;
            zstream.next_in = (unsigned char*)apInputBuffer;
            zstream.avail_out = cap;
            zstream.next_out = (unsigned char*)apOutputBuffer;
            if (deflate(&zstream, 4) == 1) {
                result = cap - zstream.avail_out;
            }
        }
        deflateEnd(&zstream);
        GetMemoryManager().GetThreadScrapHeap()->Deallocate(allocator.memory);
    }
    return result;
}
}   // namespace f4m_140cff640

// @f4 0x140cff7a0
namespace f4m_140cff7a0 {
struct internal_state;

struct z_stream_s {
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" {
    int inflateInit_(z_stream_s*, const char*, int);
    int inflate(z_stream_s*, int);
    int inflateEnd(z_stream_s*);
    void* FUN_141b13f70(void*, uint64_t, uint64_t);
    void FUN_141b14580(void*, void*);
}

void* DAT_140d048d0(void*, unsigned int, unsigned int);
void DAT_140d04cc0(void*, void*);

struct ZLibAllocator {
    char* pBuffer;
    unsigned int uiSize;
    unsigned int uiPosition;

    ZLibAllocator(unsigned int size) {
        pBuffer = (char*)FUN_141b13f70(MemoryManager::Instance().GetThreadScrapHeap(), size, 8);
        uiSize = size;
        uiPosition = 0;
    }

    ~ZLibAllocator() {
        FUN_141b14580(MemoryManager::Instance().GetThreadScrapHeap(), pBuffer);
    }
};

bool FUN_140cff7a0(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer, unsigned int auiOutputBufferSize, bool abPartial)
{
    ZLibAllocator allocator(0x9be8);
    z_stream_s zstream;
    zstream.zalloc = DAT_140d048d0;
    zstream.zfree = DAT_140d04cc0;
    zstream.opaque = &allocator;
    zstream.state = 0;

    int result = inflateInit_(&zstream, "1.2.7", sizeof(zstream));
    if (result == 0) {
        zstream.avail_in = auiInputBufferSize;
        zstream.next_in = (unsigned char*)apInputBuffer;
        zstream.avail_out = auiOutputBufferSize;
        zstream.next_out = (unsigned char*)apOutputBuffer;
        result = inflate(&zstream, abPartial ? 2 : 4);
    }
    inflateEnd(&zstream);
    return result >= 0;
}
}   // namespace f4m_140cff7a0

// @f4 0x140cff900
namespace f4m_140cff900 {
// SavedFormData::GetFormName: copies a display name for the saved form into a buffer, falling back to the editor ID,
// and marks forms that are not loaded.

class TESObjectREFR;

// src: RTTI (class key)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: RTTI (class key)
class TESForm : public BaseFormComponent {
public:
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
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual TESObjectREFR* AsReference();  // src: reasoned name
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetFormEditorID() const;  // src: modding community

    uint64_t unk08;
    uint32_t formFlags;  // 10  src: modding community
    uint32_t formID;     // 14  src: modding community
    uint16_t unk18;
    uint8_t formType;    // 1A  src: modding community
};

// src: modding community (form type values)
enum ENUM_FORM_ID {
    kFormType_INFO = 0x4F  // src: modding community
};

// src: RTTI (class key)
class TESFullName : public BaseFormComponent {
public:
    // src: PC_PDB_2019 0x140052980
    virtual const char* GetFullName() const;

    // src: PC_PDB_2019 0x1401599b0
    static const char* GetFullName(const TESForm* apForm);

    uint64_t unk08;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm {
public:
    // src: PC_PDB_2019 0x14040bc60
    const char* GetBaseFullName() const;
};

// src: RTTI (class key)
class BGSStoryManagerTreeForm : public TESForm {
public:
    uint64_t unk20;
};

// src: RTTI (class key)
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
};

// src: RTTI (class key)
class TESTopic : public TESForm, public TESFullName {
public:
    uint64_t unk30;
    uint64_t unk38;
    TESQuest* ownerQuest;  // 40  src: modding community
};

// src: RTTI (class key)
class TESTopicInfo : public TESForm {
public:
    TESTopic* parentTopic;  // 20  src: modding community
};

// src: PC_PDB_2019 (class key)
struct SavedFormData {
    // src: PC_PDB_2019 0x140cff900
    void GetFormName(char* apBuffer, uint32_t auiBufferSize);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    TESForm* form;  // 18  src: reasoned name
    uint8_t unk20;
    bool unloaded;  // 21  src: reasoned name
};

// src: PC_PDB_2019 0x140cff900
void SavedFormData::GetFormName(char* apBuffer, uint32_t auiBufferSize)
{
    if (!form) {
        strcpy_s(apBuffer, auiBufferSize, "UNLOADED");
        return;
    }
    TESObjectREFR* ref = form->AsReference();
    strcpy_s(apBuffer, auiBufferSize,
             ref && ref->GetBaseFullName() ? ref->GetBaseFullName() : TESFullName::GetFullName(form));
    if (!strlen(apBuffer)) {
        strcpy_s(apBuffer, auiBufferSize, form->GetFormEditorID());
    }
    if (!strlen(apBuffer) && form->formType == kFormType_INFO) {
        strcpy_s(apBuffer, auiBufferSize, static_cast<TESTopicInfo*>(form)->parentTopic->ownerQuest->GetFormEditorID());
    }
    if (unloaded) {
        char name[260] = "UNLOADED - ";
        strcat_s(name, sizeof(name), apBuffer);
        strcpy_s(apBuffer, auiBufferSize, name);
    }
}
}   // namespace f4m_140cff900

// @f4 0x140cffa60
namespace f4m_140cffa60 {
extern "C" void* FUN_141b3d6c0(uint64_t size);
extern "C" void* FUN_142936d38(void* dest, int value, uint64_t count);
extern "C" void* DAT_142d386b8;
extern "C" void* DAT_142d38738;

struct Cls_140cffa60 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint32_t unk18;
    uint8_t unk1c[4];
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
};

extern "C" Cls_140cffa60* FUN_140cffa60(Cls_140cffa60* self, uint32_t flags)
{
    void* vtbl1 = &DAT_142d386b8;
    void* vtbl2 = &DAT_142d38738;
    self->vtable = vtbl1;
    self->unk08 = 0x25;
    self->unk18 = 0;
    void* mem = FUN_141b3d6c0(0x128);
    uint64_t size = static_cast<uint64_t>(self->unk08) << 3;
    self->unk10 = mem;
    FUN_142936d38(mem, 0, size);
    self->vtable = vtbl2;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk20 = nullptr;
    self->unk28 = nullptr;
    self->unk30 = nullptr;
    self->unk38 = flags;
    return self;
}
}   // namespace f4m_140cffa60

// @f4 0x140cffae0
namespace f4m_140cffae0 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;void Free(void* p){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(p,false);}void FUN_141b3d920(void*);extern void* DAT_142d38738[];extern void* DAT_142d386f8[];extern void* DAT_142d386b8[];struct List{void* data;List* next;void FreeData(){for(List* p=this;p;p=p->next)Free(p->data);}void FUN_140d03b00();};struct Item{Item* next;unsigned key;List* value;};struct Owned{virtual ~Owned();};struct Map;struct MapVtable{void* slot0;unsigned (*Hash)(const Map*,unsigned);};struct Map{MapVtable* vtable;unsigned count,field0c;Item** buckets;void* field18;List list;Owned* owned;Item* First()const{for(unsigned i=0;i<count;++i)if(buckets[i])return buckets[i];return 0;}void Next(Item*& pos,unsigned& key,List*& value)const{Item* item=pos;key=item->key;value=item->value;if(item->next){pos=item->next;return;}unsigned i=vtable->Hash(this,item->key);for(++i;i<count;++i){item=buckets[i];if(item){pos=item;return;}}pos=0;}void FUN_140d05bc0();void FUN_140cffae0();};void Map::FUN_140cffae0(){vtable=(MapVtable*)DAT_142d38738;delete owned;Item* pos=First();while(pos){unsigned key;List* value;Next(pos,key,value);if(value)value->FreeData();}list.FreeData();list.FUN_140d03b00();vtable=(MapVtable*)DAT_142d386f8;FUN_140d05bc0();vtable=(MapVtable*)DAT_142d386b8;FUN_140d05bc0();FUN_141b3d920(buckets);}
}   // namespace f4m_140cffae0

// @f4 0x140cffc70
namespace f4m_140cffc70 {
struct Map_140cffc70;
struct StatsObject_140cffc70;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

extern "C" void* DAT_142d386b8;
extern "C" void* DAT_142d38738;
extern "C" const char DAT_142c9e8d4[];
extern "C" const char DAT_142d387cc[];

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
extern "C" void* FUN_141b3d6c0(size_t size);
extern "C" void* FUN_142936d38(void* destination, int value, size_t count);
extern "C" StatsObject_140cffc70* FUN_141b54c50(void* memory, const char* path, uint32_t mode, uint32_t flags, bool flag);
extern "C" void FUN_140d002c0(Map_140cffc70* map);
extern "C" void FUN_140d00920(Map_140cffc70* map);
extern "C" void FUN_140cffae0(Map_140cffc70* map);

extern "C" int (*DAT_142c17fe0)(char* destination, size_t size, const char* source);
extern "C" int (*DAT_142c17918)(char* destination, size_t size, const char* source);
extern "C" int (*DAT_142c17ab8)(const char* path, int mode);
extern "C" int (*DAT_142c17130)(const char* path);
extern "C" void* (*DAT_142c180b8)(void* hwnd, const char* verb, const char* file, const char* parameters, const char* directory, int showCmd);

struct Map_140cffc70
{
    void* vtable;                     
    uint32_t bucketCount;             
    uint32_t unk0c;                   
    void* buckets;                    
    uint32_t count;                   
    uint32_t unk1c;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    StatsObject_140cffc70* stats;     
    uint32_t arg2;                    
    uint32_t unk3c;                   
};

struct StatsObject_140cffc70
{
    virtual void unk00(uint32_t flags) = 0;
};

// src: PC_PDB_2019 0x140cffc70
void FUN_140cffc70(const char* filename, uint32_t arg2)
{
    Map_140cffc70 map;
    char path[0x104];

    map.bucketCount = 0x25;
    map.vtable = &DAT_142d386b8;
    map.count = 0;
    map.buckets = FUN_141b3d6c0(0x128);
    FUN_142936d38(map.buckets, 0, (size_t)map.bucketCount << 3);

    map.vtable = &DAT_142d38738;
    map.unk20 = 0;
    map.unk28 = 0;
    map.stats = 0;
    map.arg2 = arg2;

    DAT_142c17fe0(path, 0x104, filename);
    DAT_142c17918(path, 0x104, DAT_142c9e8d4);

    if (DAT_142c17ab8(path, 0) != -1)
        DAT_142c17130(path);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1b0, 0, false);
    StatsObject_140cffc70* stats = 0;
    if (memory)
    {
        stats = FUN_141b54c50(memory, path, 1, 0x2800, false);
    }
    else
    {
        stats = 0;
    }
    map.stats = stats;

    FUN_140d002c0(&map);
    FUN_140d00920(&map);

    StatsObject_140cffc70* released = map.stats;
    if (released)
        released->unk00(1);

    map.stats = 0;
    DAT_142c180b8(0, DAT_142d387cc, path, 0, 0, 5);
    FUN_140cffae0(&map);
}
}   // namespace f4m_140cffc70

// @f4 0x140cffe00
namespace f4m_140cffe00 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cffe00(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
    }
    *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
}
}   // namespace f4m_140cffe00

// @f4 0x140cffe30
namespace f4m_140cffe30 {
struct TESForm;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);

static inline void *allocateRecord(size_t bytes) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
}

template <class T> struct PackedField {
  unsigned char storage[sizeof(T)];
  operator T() const {
    T value;
    memcpy(&value, storage, sizeof(T));
    return value;
  }
  PackedField &operator=(T value) {
    memcpy(storage, &value, sizeof(T));
    return *this;
  }
};
struct ChangeFlags {
  unsigned bits;
  operator unsigned() const { return bits; }
};
struct SavedFormData {
  PackedField<unsigned> id, changeFlags, length, source, offset, extra;
  PackedField<TESForm *> data;
  unsigned char version, flags;
  SavedFormData() { changeFlags = 0; }
  static void *operator new(size_t n) throw() { return allocateRecord(n); }
  // Compare the combined size of the three saved-data sections.
  int compare(const SavedFormData &other) const {
    unsigned lhs = length + offset + extra,
             rhs = other.length + other.offset + other.extra;
    return lhs > rhs ? -1 : lhs < rhs ? 1 : 0;
  }
};

static_assert(sizeof(SavedFormData) == 34, "Unexpected saved record layout");
struct SavedFormList {
  SavedFormData *item;
  SavedFormList *next;
  SavedFormList(SavedFormData *item = 0) : item(item), next(0) {}
  static void *operator new(size_t n) throw() { return allocateRecord(n); }
};
struct SavedFormMap;
extern void FUN_140d05fc0(SavedFormMap *, unsigned, SavedFormList *);
struct SavedFormMap {
  struct Entry {
    Entry *next;
    unsigned formType;
    SavedFormList *value;
  };
  virtual ~SavedFormMap();
  virtual unsigned bucket(unsigned) const;
  virtual bool equal(unsigned, unsigned) const;
  unsigned bucketCount;
  Entry **buckets;
  void FUN_140cffe30(unsigned id, struct TESForm *data, unsigned formType,
                     ChangeFlags changes, unsigned length, unsigned source,
                     unsigned offset, unsigned extra, unsigned char version,
                     unsigned char flags);
};

void SavedFormMap::FUN_140cffe30(unsigned id, struct TESForm *data,
                                 unsigned formType, ChangeFlags changes,
                                 unsigned length, unsigned source,
                                 unsigned offset, unsigned extra,
                                 unsigned char version, unsigned char flags) {
  SavedFormData *record = new SavedFormData;
  record->id = id;
  record->data = data;
  record->changeFlags = changes;
  record->length = length;
  record->source = source;
  record->offset = offset;
  record->extra = extra;
  record->version = version;
  record->flags = flags;

  Entry *entry = buckets[bucket(formType)];
  while (entry && !equal(formType, entry->formType))
    entry = entry->next;
  SavedFormList *list;
  if (entry)
    list = entry->value;
  else {
    list = new SavedFormList;
    FUN_140d05fc0(this, formType, list);
  }
  SavedFormList *node = list;
  SavedFormList *prev = 0;
  bool inserted = false;
  for (; node && !inserted; prev = node, node = node->next) {
    if (!node->item) {
      node->item = record;
      inserted = true;
    } else if (record->compare(*node->item) > 0) {
      if (!node->next) {
        node->next = new SavedFormList(record);
        inserted = true;
      }
    } else {
      if (!prev) {
        if (list->item) {
          SavedFormList *old = new SavedFormList(list->item);
          old->next = list->next;
          list->next = old;
        }
        list->item = record;
      } else {
        prev->next = new SavedFormList(record);
        prev->next->next = node;
      }
      inserted = true;
    }
  }
}
}   // namespace f4m_140cffe30
