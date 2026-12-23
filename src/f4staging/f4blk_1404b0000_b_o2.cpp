// src/f4staging/f4blk_1404b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1404bb000
namespace f4m_1404bb000 {
// A node stored in one of the table's hash buckets.
struct HashNode
{
    uint32_t key;      // +0x00
    uint32_t field04;  // +0x04
    uint64_t field08;  // +0x08
    HashNode* next;    // +0x10
};

// The header of the chained hash table.
struct HashTable
{
    uint32_t field00;  // +0x00
    uint32_t count;    // +0x04
    uint64_t field08;  // +0x08
    HashNode* end;     // +0x10

    HashNode* FUN_1404bb000(HashNode* buckets, uint32_t hash, uint32_t* key);
};

// Looks up a node by key in the bucket selected by the hash, stopping at the
// table's end sentinel.  Returns the matching node, or null.
HashNode* HashTable::FUN_1404bb000(HashNode* buckets, uint32_t hash, uint32_t* key)
{
    HashNode* found = nullptr;
    if (!buckets)
        goto done;

    HashNode* node = &buckets[(this->count - 1) & hash];
    if (!node)
        goto done;
    if (!node->next)
        goto done;

    uint32_t wanted = *key;
    do
    {
        if (node->key == wanted)
        {
            found = node;
            break;
        }
        node = node->next;
        if (!node)
            goto done;
    } while (node != this->end);

done:
    return found;
}
}   // namespace f4m_1404bb000

// @f4 0x1404bb060
namespace f4m_1404bb060 {
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HashEntry* sentinel;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    HashEntry* entries;

    bool FUN_1404bb060(const uint32_t& key, void*& value) const;
};

bool HashTable::FUN_1404bb060(const uint32_t& key, void*& value) const
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        value = found->value;
    return ok;
}
}   // namespace f4m_1404bb060

// @f4 0x1404bb110
namespace f4m_1404bb110 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_1404bb110 { uint32_t key; void* value; Entry_1404bb110* next; };

struct Table_1404bb110 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1404bb110* sentinel;
    uint8_t pad18[0xc0];
    Entry_1404bb110* entries;

    __forceinline Entry_1404bb110* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_1404bb110* result = 0;
        if (entries) {
            Entry_1404bb110* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1404bb110 {
    uint8_t pad0[0x8];
    Table_1404bb110 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1404bb110(Owner_1404bb110* table, const uint32_t& key)
{
    void* value = 0;
    Entry_1404bb110* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1404bb110

// @f4 0x1404bb1a0
namespace f4m_1404bb1a0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMusicTrackFormWrapper factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMusicTrackFormWrapperFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x78);
}
}   // namespace f4m_1404bb1a0

// @f4 0x1404bb1b0
namespace f4m_1404bb1b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404bb1b0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bb1b0

// @f4 0x1404bb1c0
namespace f4m_1404bb1c0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMusicTrackFormWrapper factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMusicTrackFormWrapperFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1404bb1c0

// @f4 0x1404bb1d0
namespace f4m_1404bb1d0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404bb1d0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bb1d0

// @f4 0x1404bb1e0
namespace f4m_1404bb1e0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSMusicTrackFormWrapper factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSMusicTrackFormWrapperFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x4d);
}
}   // namespace f4m_1404bb1e0

// @f4 0x1404bb1f0
namespace f4m_1404bb1f0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void FUN_1404bb1f0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s6();
    return;
}
}   // namespace f4m_1404bb1f0

// @f4 0x1404bb200
namespace f4m_1404bb200 {
extern "C" uint64_t FUN_1404bb200(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404bb200

// @f4 0x1404bb220
namespace f4m_1404bb220 {
enum MusicStatus
{
    MusicIdle = 0,
    MusicStopping = 3,
    MusicStopped = 4
};

struct MusicTrack
{
    virtual void ReservedSlot0();
    virtual void Update();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual MusicStatus GetStatus();
};

struct MusicType
{
    void* dispatch;
    uint32_t flags;
    uint32_t priority;
    float fadeTime;
    uint32_t currentTrack;
    uint8_t trackSettings[24];
    MusicTrack** tracks;
    uint32_t trackCapacity;
    uint32_t trackOrder;
    uint32_t trackCount;
    uint32_t trackPosition;
    MusicStatus status;

    void FUN_1404bb220();
};

void MusicType::FUN_1404bb220()
{
    const uint32_t repeatFlag = 1;
    const uint32_t completedFlag = 0x10;

    if (trackCount == 0)
    {
        status = MusicStopped;
        return;
    }

    if (status != MusicStopping && status != MusicStopped &&
        tracks[currentTrack]->GetStatus() == MusicStopped)
    {
        if ((reinterpret_cast<const uint8_t&>(flags) & repeatFlag) == 0)
        {
            status = MusicIdle;
        }
        else
        {
            flags |= completedFlag;
            status = MusicStopped;
        }
    }
    else if (status == MusicStopping)
    {
        status = tracks[currentTrack]->GetStatus();
    }

    tracks[currentTrack]->Update();
}
}   // namespace f4m_1404bb220

// @f4 0x1404bb700
namespace f4m_1404bb700 {
// Pauses the music type: its current track pauses when the index is in range, and its status becomes paused (2).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// A BSTArray's layout over the shared headers: its heap block, then its element count.
template <class T>
class BSTArray
{
public:
    uint32_t size() const { return base.size; }
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: CommonLibF4 FormComponents.h (slots 00-03)
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
};

// src: CommonLibF4 FormComponents.h (slots 00-07 and members)
class BSIMusicType
{
public:
    virtual void DoUpdate() = 0;
    virtual void DoPlay() = 0;
    virtual void DoPause() = 0;
    virtual void DoFinish(bool immediate) = 0;
    virtual void DoApplyDuckingAttenuation(uint16_t ducking);
    virtual void DoClearDucking();
    virtual void DoPrepare();
    virtual ~BSIMusicType();

    uint32_t flags;                     // 08
    int8_t priority;                    // 0C
    int8_t padding;                     // 0D
    uint16_t ducksOtherMusicBy;         // 0E
    float fadeTime;                     // 10
    uint32_t currentTrackIndex;         // 14
    BSTArray<uint32_t> trackHistory;    // 18
    BSTArray<BSIMusicTrack*> tracks;    // 30
    int32_t typeStatus;                 // 48 (MUSIC_STATUS)
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSMusicType; BSIMusicType at +0x20)
class BGSMusicType : public TESForm, public BSIMusicType
{
public:
    void DoPause();   // src: CommonLibF4 FormComponents.h (BSIMusicType slot 02; vtable from the f4decomp symbol map)
};

void BGSMusicType::DoPause()
{
    if (currentTrackIndex < tracks.size())
        tracks[currentTrackIndex]->DoPause();
    typeStatus = 2;
}
}   // namespace f4m_1404bb700

// @f4 0x1404bb750
namespace f4m_1404bb750 {
// addr: 0x1404bb750
// src: public symbol (BGSMusicType::DoFinish)

class MusicTrack_1404bb750 {
public:
    virtual ~MusicTrack_1404bb750();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool abImmediate, float afFadeTime);
    virtual float GetDurationImpl();
    virtual uint32_t GetType();
    virtual bool TestCanPlay();
    virtual int32_t GetMusicStatus();

    int32_t eTrackStatus;
};

struct TrackArray_1404bb750 : BSTArrayHeapAllocator, BSTArrayBase {
};

class MusicType_1404bb750 {
public:
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void FUN_1404bb750(bool abImmediate);
    virtual void DoApplyDuckingAttenuation(uint16_t ausDuck);
    virtual void DoClearDucking();
    virtual void DoPrepare();
    virtual ~MusicType_1404bb750();

    uint32_t uiFlags;
    uint8_t ucPriority;
    uint8_t ucPadding;
    uint16_t usDucksOtherMusicBy;
    float fFadeTime;
    uint32_t uiCurrentTrackIndex;
    TrackArray_1404bb750 TrackHistoryA;
    TrackArray_1404bb750 TracksA;
    int32_t eTypeStatus;
};

void MusicType_1404bb750::FUN_1404bb750(bool abImmediate)
{
    if (uiCurrentTrackIndex < TracksA.size) {
        MusicTrack_1404bb750* pTrack = ((MusicTrack_1404bb750**)TracksA.data)[uiCurrentTrackIndex];
        pTrack->DoFinish(abImmediate, fFadeTime);

        if (abImmediate) {
            eTypeStatus = 4;
            return;
        }

        MusicTrack_1404bb750* pPlaying = ((MusicTrack_1404bb750**)TracksA.data)[uiCurrentTrackIndex];
        eTypeStatus = pPlaying->GetMusicStatus();
    } else {
        eTypeStatus = 4;
    }
}
}   // namespace f4m_1404bb750

// @f4 0x1404bb7d0
namespace f4m_1404bb7d0 {
class FUN_1404bb7d0_Item
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Run(void* value); // 0x48
};

// Reasoned: runs the item at the cursor (0x14) when it is in range (items at 0x30, count at 0x40).
struct FUN_1404bb7d0_List
{
    void FUN_1404bb7d0(void* value);

    uint8_t               unk00[0x14];
    uint32_t              cursor; // 0x14
    uint8_t               unk18[0x18];
    FUN_1404bb7d0_Item** items;  // 0x30
    uint64_t              unk38;
    uint32_t              count;  // 0x40
};

void FUN_1404bb7d0_List::FUN_1404bb7d0(void* value)
{
    if (cursor < count)
        items[cursor]->Run(value);
}
}   // namespace f4m_1404bb7d0

// @f4 0x1404bb800
namespace f4m_1404bb800 {
class FUN_1404bb800_Item
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();    virtual void Run(); // 0x50
};

// Reasoned: runs the item at the cursor (0x14) when it is in range (items at 0x30, count at 0x40).
struct FUN_1404bb800_List
{
    void FUN_1404bb800();

    uint8_t               unk00[0x14];
    uint32_t              cursor; // 0x14
    uint8_t               unk18[0x18];
    FUN_1404bb800_Item** items;  // 0x30
    uint64_t              unk38;
    uint32_t              count;  // 0x40
};

void FUN_1404bb800_List::FUN_1404bb800()
{
    if (cursor < count)
        items[cursor]->Run();
}
}   // namespace f4m_1404bb800

// @f4 0x1404bb830
namespace f4m_1404bb830 {
// BGSMusicType constructor.  src: RTTI (??_7BGSMusicType@@6B@ and the BSIMusicType RTTI base)
extern char DAT_142c91588[];   // BGSMusicType primary vtable
extern char DAT_142c917e8[];   // BGSMusicType secondary (BSIMusicType) vtable

void FUN_140151e30(void* object);
void FUN_1404bc060(void* object);
void FUN_141b41ca0(void* object);

struct BGSMusicType
{
    void* vftable;      // 0x00
    uint64_t unk08;     // 0x08
    uint64_t unk10;     // 0x10
    uint16_t unk18;     // 0x18
    uint8_t formType;   // 0x1a
    uint8_t unk1B;      // 0x1b
    uint32_t unk1C;     // 0x1c
    void* musicVftable; // 0x20
    uint64_t unk28;     // 0x28
    uint64_t unk30;     // 0x30
    uint64_t unk38;     // 0x38
    uint64_t unk40;     // 0x40
    uint64_t unk48;     // 0x48
    uint64_t unk50;     // 0x50
    uint64_t unk58;     // 0x58
    uint64_t unk60;     // 0x60
    uint64_t unk68;     // 0x68
    void* unk70;        // 0x70

    BGSMusicType();
};

BGSMusicType::BGSMusicType()
{
    FUN_140151e30(this);
    FUN_1404bc060(&musicVftable);
    vftable = DAT_142c91588;
    musicVftable = DAT_142c917e8;
    FUN_141b41ca0(&unk70);
    formType = 0x71;
}
}   // namespace f4m_1404bb830

// @f4 0x1404bb890
namespace f4m_1404bb890 {
struct HeapArray_1404bb890
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct MusicType_1404bb890
{
    void* vtable;                      
    uint8_t unk08[0x18];
    void* vtable20;                    
    uint32_t unk28;                    
    uint8_t unk2c;                     
    uint16_t unk2e;                    
    void* unk30;                       
    HeapArray_1404bb890 array38;       
    HeapArray_1404bb890 array50;       
    void* unk68;                       
    void* string70;                    
};

extern void* DAT_142c91588[];
extern void* DAT_142c917e8[];

void FUN_141b41e60(void* string);
void FUN_1404bc130(void* musicType);
void FUN_140152030(void* form);

static inline void ClearArray_1404bb890(HeapArray_1404bb890* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

void FUN_1404bb890(MusicType_1404bb890* music)
{
    music->vtable = DAT_142c91588;
    music->vtable20 = DAT_142c917e8;

    ClearArray_1404bb890(&music->array50);
    ClearArray_1404bb890(&music->array38);

    music->unk30 = 0;
    music->unk28 = 0;
    music->unk2c = 0x32;
    music->unk2e = 0;

    FUN_141b41e60(&music->string70);
    FUN_1404bc130(&music->vtable20);
    FUN_140152030(music);
}
}   // namespace f4m_1404bb890

// @f4 0x1404bb930
namespace f4m_1404bb930 {
struct Array_1404bb930
{
    void Clear()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

// src: RTTI
class BGSMusicType
{
public:
    void FUN_1404bb930();

    uint8_t         unk00[0x28];
    uint32_t        unk28;    // 0x28
    uint8_t         unk2C;    // 0x2C
    uint8_t         unk2D;
    uint16_t        unk2E;    // 0x2E
    uint64_t        unk30;    // 0x30
    Array_1404bb930 first;    // 0x38
    Array_1404bb930 second;   // 0x50
};

// Resets the music type to its defaults.
void BGSMusicType::FUN_1404bb930()
{
    second.Clear();
    first.Clear();
    unk30 = 0;
    unk28 = 0;
    unk2E = 0;
    unk2C = 50;
}
}   // namespace f4m_1404bb930

// @f4 0x1404bb990
namespace f4m_1404bb990 {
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
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_WNAM = 0x4D414E57,
    CHUNK_TNAM = 0x4D414E54,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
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
    void FUN_141b0ecc0(size_t size, uint32_t alignment);       // constructor: allocates the buffer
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

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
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


class BSIMusicTrack;

// stand-in: BSTArray<BSIMusicTrack*> (the template is not in include/ yet)
class MusicTrackArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void FUN_1404bc610(uint32_t count);         // resizes the array to count elements

    BSIMusicTrack** data_() const { return static_cast<BSIMusicTrack**>(data); }
};

// The engine-side music type.  src: modding community (BSIMusicType)
class BSIMusicType
{
public:
    virtual ~BSIMusicType();

    uint32_t m_flags;                   // 08
    uint8_t m_priority;                 // 0c
    uint8_t pad0d;
    uint16_t m_duckingDecibels;         // 0e
    float m_fadeDuration;               // 10
    uint8_t pad14[0x30 - 0x14];
    MusicTrackArray m_tracks;           // 30
};

class BGSMusicType : public TESForm, public BSIMusicType
{
public:
    bool Load(TESFile* file);
};

// src: RTTI (BGSMusicType vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSMusicType::Load(TESFile* file)
{
    FUN_140154520(file);
    FUN_140153d70(false);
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
        case CHUNK_FNAM:
            file->FUN_1401317f0(&m_flags, 4);
            break;
        case CHUNK_PNAM: {
            uint32_t value = 0;
            file->FUN_1401317f0(&value, 4);
            m_priority = (uint8_t)value;
            m_duckingDecibels = (uint16_t)(value >> 16);
            break;
        }
        case CHUNK_WNAM:
            file->FUN_1401317f0(&m_fadeDuration, 4);
            break;
        case CHUNK_TNAM: {
            const uint32_t size = file->m_chunkSize;
            const uint32_t count = size >> 2;
            m_tracks.FUN_1404bc610(count);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(size, 8);
            uint32_t* formIDs = (uint32_t*)buffer.m_data;
            file->FUN_1401317f0(formIDs, size);
            for (uint32_t i = 0; i < count; ++i)
                m_tracks.data_()[i] = (BSIMusicTrack*)(uintptr_t)formIDs[i];
            buffer.FUN_141b0ed40();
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
    return true;
}
}   // namespace f4m_1404bb990

// @f4 0x1404bbc70
namespace f4m_1404bbc70 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();
    virtual void InitItemImpl();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& id, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t id);

    uint8_t GetFormType() const { return formType; }

protected:
    bool IsInitialized() const { return (formFlags >> 3) & 1; }

private:
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void SetDwordBitAt10Mask8(uint32_t* form, bool initialized);

class BSIMusicTrack {
public:
    virtual ~BSIMusicTrack();
};

class BGSMusicTrackFormWrapper : public TESForm, public BSIMusicTrack {};

enum FormType { kMusicTrackForm = 0x78 };

// The loader stores numeric form IDs in the track entries until initialization resolves them.
union MusicTrackEntry {
    BGSMusicTrackFormWrapper* unresolvedTrack;
    BSIMusicTrack* track;
};

class MusicTrackArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    MusicTrackEntry* Data() { return static_cast<MusicTrackEntry*>(data); }
    MusicTrackEntry& operator[](uint32_t index) { return static_cast<MusicTrackEntry*>(data)[index]; }

    void Remove(uint32_t index, uint32_t count) {
        if (count == size) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, index, index + count, size - count - index, sizeof(MusicTrackEntry));
            size -= count;
        }
    }
};

class BSIMusicType {
public:
    virtual ~BSIMusicType();

protected:
    char playbackState[0x28];
    MusicTrackArray tracks;
};

class BGSMusicType : public TESForm, public BSIMusicType {
public:
    virtual void InitItemImpl();

private:
    BGSMusicTrackFormWrapper* ResolveTrack(uint32_t& id) {
        AddCompileIndex(id, GetFile(-1));
        return dynamic_cast<BGSMusicTrackFormWrapper*>(GetFormByNumericID(id));
    }
};

// src: PC_PDB_2019 0x1404bbc70
void BGSMusicType::InitItemImpl() {
    if (!IsInitialized()) {
        uint32_t trackID = 0;
        uint32_t retained = 0;
        uint32_t discarded = 0;
        MusicTrackEntry* entry = nullptr;
        MusicTrackEntry* end;
        if (tracks.size)
            entry = tracks.Data();
        if (!tracks.size)
            end = nullptr;
        else
            end = tracks.Data() + tracks.size;

        for (; entry != end; ++entry) {
            BGSMusicTrackFormWrapper* track = entry->unresolvedTrack;
            trackID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(track));
            if ((!trackID || (track = ResolveTrack(trackID))) &&
                track->GetFormType() == kMusicTrackForm) {
                tracks[retained].track = track;
                ++retained;
            } else {
                ++discarded;
            }
        }
        if (discarded)
            tracks.Remove(retained, discarded);
        SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(static_cast<TESForm*>(this)), true);
    }
}
}   // namespace f4m_1404bbc70

// @f4 0x1404bbdc0
namespace f4m_1404bbdc0 {
extern "C" {
    void* FUN_141b41fe0(void* param_rcx);
    extern void* DAT_142c4bb83;
}

void* FUN_1404bbdc0(void* param_rcx)
{
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x70);
    void* param_rax = FUN_141b41fe0(param_rcx_adj);

    void* result = &DAT_142c4bb83;
    if (param_rax != nullptr)
    {
        result = param_rax;
    }

    return result;
}
}   // namespace f4m_1404bbdc0

// @f4 0x1404bbdf0
namespace f4m_1404bbdf0 {
// FUN_1404bbdf0: 20 bytes.
// Forwarder on BGSMusicType (src: RTTI): steps the incoming pointer 0x70
// bytes forward to the subobject the callee works on. Always returns true.

struct BGSMusicType;

void FUN_141b41e70(BGSMusicType* object);

bool FUN_1404bbdf0(BGSMusicType* object)
{
    FUN_141b41e70(reinterpret_cast<BGSMusicType*>(reinterpret_cast<char*>(object) + 0x70));
    return true;
}
}   // namespace f4m_1404bbdf0

// @f4 0x1404bbe30
namespace f4m_1404bbe30 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSMusicTrackFormWrapper : public TESForm
{
public:
    virtual ~BGSMusicTrackFormWrapper();
};

TESForm* FUN_140152c90(unsigned int aFormID);

bool FUN_1404bbe30(BGSMusicTrackFormWrapper** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = FUN_140152c90(aFormID);
        *apSlot = dynamic_cast<BGSMusicTrackFormWrapper*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_1404bbe30

// @f4 0x1404bbeb0
namespace f4m_1404bbeb0 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool FUN_1404bbeb0(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_1404bbeb0

// @f4 0x1404bbf10
namespace f4m_1404bbf10 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool FUN_1404bbf10(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_1404bbf10

// @f4 0x1404bbff0
namespace f4m_1404bbff0 {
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
ConcreteFormFactory<BGSMusicType, 113>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(113, this);
}
}   // namespace f4m_1404bbff0
