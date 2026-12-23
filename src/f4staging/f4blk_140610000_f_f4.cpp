// src/f4staging/f4blk_140610000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x14061fa30
namespace f4m_14061fa30 {
// src: record type 0x4F with TRDA / NAM1 response chunks (dialogue topic info loader).

class TESFile
{
public:
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

static inline void* HeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

struct LocalString
{
    void* data;
};

struct TopicResponse
{
    uint64_t unk00;
    TopicResponse* next;         // +0x08
    uint16_t unk10;              // +0x10
};

struct InfoData
{
    uint16_t unk00;
    uint16_t flags;
    float resetHours;
};

struct IndexPair
{
    uint16_t first;
    uint16_t second;
};

class TopicInfo;
struct TextTable;

struct VoiceTable;
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1406267f0(TextTable* table, void* entries, uint32_t hash, TopicInfo* const* key, const LocalString* value, uint32_t* slot);
void FUN_14062cb10(TextTable* table);
bool FUN_140626960(VoiceTable* table, void* entries, uint32_t hash, TopicInfo* const* key, const BSFixedString* value, uint32_t* slot);
void FUN_14062cc20(VoiceTable* table);

static inline uint32_t HashPointer(void* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

struct TextTable
{
    uint8_t pad00[0x20];
    void* entries;               // +0x20

    void Insert(TopicInfo* key, const LocalString& value, uint32_t& slot)
    {
        uint32_t hash = HashPointer(key);
        while (!FUN_1406267f0(this, entries, hash, &key, &value, &slot))
            FUN_14062cb10(this);
    }
};

struct VoiceTable
{
    uint8_t pad00[0x20];
    void* entries;               // +0x20

    void Insert(TopicInfo* key, const BSFixedString& value, uint32_t& slot)
    {
        uint32_t hash = HashPointer(key);
        while (!FUN_140626960(this, entries, hash, &key, &value, &slot))
            FUN_14062cc20(this);
    }
};
class TESForm
{
public:
    static void AddCompileIndex(uint32_t& id, TESFile* file);

    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08;
    uint32_t formFlags;          // +0x10
    uint32_t formID;
    uint64_t unk18;
};

class TopicInfo : public TESForm
{
public:
    bool FUN_14061fa30(TESFile* file);

    uint64_t unk20;
    uint64_t unk28;              // +0x28
    uint64_t unk30;              // +0x30
    uint8_t  conditions[8];      // +0x38
    uint16_t unk40;
    uint8_t  favorLevel;         // +0x42
    uint8_t  unk43;
    uint16_t infoFlags;          // +0x44
    uint16_t resetHours;         // +0x46
    TopicResponse* responses;    // +0x48
};

extern void* DAT_1459db480;
extern TextTable DAT_143717aa0;
extern VoiceTable DAT_143717bf0;
extern const uint16_t DAT_142cbbbc0;

uint8_t FUN_1401312a0(TESFile* file);
void    FUN_140154520(TopicInfo* form, TESFile* file);
int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_140154230(TopicInfo* form, TESFile* file);
void    FUN_1401544d0(TopicInfo* form, TESFile* file);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_140051400(void* objectTemplate, TESFile* file);
void    FUN_1406218e0(TopicInfo* info, uint32_t value);
void    FUN_14072aa30(void* conditions, TESFile* file);
void    FUN_140612140(TopicResponse* response, TESFile* file);
void    FUN_140621b00(TopicInfo* info, uint32_t value);
void    FUN_140613450(TopicResponse* response, bool value);
void    FUN_1406224a0(TopicInfo* info, uint32_t value);
void    FUN_140622780(TopicInfo* info, uint32_t value);
void    FUN_140612de0(TopicResponse* response, uint32_t value);
void    FUN_140622280(TopicInfo* info, uint32_t value);
void    FUN_1406214a0(TopicInfo* info, uint32_t value);
void    FUN_140612720(TopicResponse* response, uint32_t value);
void    FUN_140612940(TopicResponse* response, uint32_t value);
void    FUN_1401b2cf0(LocalString* text);
void    FUN_1401b30b0(LocalString* text, TESFile* file);
void    FUN_141b427e0(LocalString* text);
void    FUN_140622d30(TopicInfo* info, uint32_t value);
void    FUN_141b41ca0(BSFixedString* text);
void    FUN_140131a60(TESFile* file, BSFixedString* text);
int32_t FUN_141b42170(BSFixedString* text);
void    FUN_140622f80(TopicInfo* info, uint16_t first, uint16_t second);
void    FUN_140622ab0(TopicInfo* info, uint32_t value);
TopicResponse* FUN_140611d80(void* memory);
void    FUN_140611f80(TopicResponse* response, TESFile* file);
void    FUN_140619920(void* manager, TopicInfo* info, uint32_t index);

bool TopicInfo::FUN_14061fa30(TESFile* file)
{
    if (FUN_1401312a0(file) != 0x4f)
        return false;
    if (!DAT_1459db480)
        return false;
    uint32_t previous = 0xFFFFFFFF;
    uint32_t quest = 0;
    TopicResponse* current = 0;
    FUN_140154520(this, file);
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        union { uint32_t value; uint16_t shortValue; };
        switch (chunk) {
        case 0x41464c41:
            {
                value = 0xFFFFFFFF;
                FUN_1401317f0(file, &value, 4);
                FUN_1406218e0(this, value);
            }
            break;
        case 0x41445443:
            FUN_14072aa30(conditions, file);
            break;
        case 0x314d414e:
            if (current)
                FUN_140612140(current, file);
            break;
        case 0x41544144:
            {
                InfoData data;
                if (FUN_1401317f0(file, &data, 8)) {
                    infoFlags = data.flags;
                    resetHours = (uint16_t)(uint32_t)(data.resetHours * 65535.0f);
                }
            }
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                FUN_1401317f0(file, text, file->chunkSize);
                SetFormEditorID(text);
                FUN_141b0ed40(&buffer);
                context.Restore();
            }
            break;
        case 0x44414d56:
            FUN_140154230(this, file);
            break;
        case 0x43434e49:
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                FUN_140621b00(this, value);
            }
            break;
        case 0x444d5a57:
            if (current)
                FUN_140613450(current, true);
            break;
        case 0x45455247:
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                FUN_1406224a0(this, value);
            }
            break;
        case 0x45435354:
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                FUN_140622780(this, value);
            }
            break;
        case 0x444e424f:
            LoadBounds(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    FUN_140051400(objectTemplate, file);
            }
            break;
        case 0x49545351:
            FUN_1401317f0(file, &quest, 4);
            TESForm::AddCompileIndex(quest, file);
            break;
        case 0x46415253:
            if (current) {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                FUN_140612de0(current, value);
            }
            break;
        case 0x4d414e41:
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                FUN_140622280(this, value);
            }
            break;
        case 0x4d414e50:
            FUN_1401317f0(file, &previous, 4);
            if (previous)
                TESForm::AddCompileIndex(previous, file);
            break;
        case 0x4d414e45:
            FUN_1401317f0(file, &infoFlags, 4);
            break;
        case 0x4d414e44:
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                unk30 = value;
            }
            break;
        case 0x4d414e47:
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                FUN_1406214a0(this, value);
            }
            break;
        case 0x4d414e53:
            if (current) {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                FUN_140612720(current, value);
            }
            break;
        case 0x4d414e4c:
            if (current) {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                FUN_140612940(current, value);
            }
            break;
        case 0x4d414e54:
            if (current) {
                shortValue = 0;
                FUN_1401317f0(file, &shortValue, 2);
                current->unk10 = shortValue;
            }
            break;
        case 0x4d414e52:
            {
                LocalString text;
                FUN_1401b2cf0(&text);
                FUN_1401b30b0(&text, file);
                DAT_143717aa0.Insert(this, text, value);
                FUN_141b427e0(&text);
            }
            break;
        case 0x4d414e4f:
            {
                value = 0;
                if (FUN_1401317f0(file, &value, 4))
                    FUN_140622d30(this, value);
            }
            break;
        case 0x4d414e49:
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                favorLevel = (uint8_t)value;
            }
            break;
        case 0x4e525450:
            LoadPattern(file);
            break;
        case 0x52564f49:
            {
                BSFixedString text;
                FUN_141b41ca0(&text);
                FUN_140131a60(file, &text);
                if (FUN_141b42170(&text)) {
                    DAT_143717bf0.Insert(this, text, value);
                }
            }
            break;
        case 0x51444f4d:
            {
                value = 0;
                if (FUN_1401317f0(file, &value, 4))
                    unk28 = value;
            }
            break;
        case 0x50435453:
            FUN_1401544d0(this, file);
            break;
        case 0x53514954:
            {
                IndexPair pair;
                pair.first = DAT_142cbbbc0;
                pair.second = DAT_142cbbbc0;
                FUN_1401317f0(file, &pair, 4);
                FUN_140622f80(this, pair.first, pair.second);
            }
            break;
        case 0x56544e49:
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                FUN_140622ab0(this, value);
            }
            break;
        case 0x41445254:
        case 0x54445254:
            {
                ContextSave context(0x57);
                void* memory = HeapAllocate(0x18);
                if (memory)
                    current = FUN_140611d80(memory);
                else
                    current = 0;
                FUN_140611f80(current, file);
                if (!responses) {
                    responses = current;
                } else {
                    TopicResponse* last = responses;
                    while (last->next)
                        last = last->next;
                    last->next = current;
                }
                context.Restore();
            }
            break;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }
    infoFlags &= 0xBFFF;
    uint32_t flags = formFlags;
    if ((bool)((flags >> 6) & 1) && !(bool)((infoFlags >> 8) & 1) && unk28 == 0 && resetHours == 0)
        infoFlags |= 0x100;
    if (!(bool)((flags >> 5) & 1))
        FUN_140619920(DAT_1459db480, this, previous);
    if (!(bool)((formFlags >> 6) & 1) && (infoFlags & 0x200))
        favorLevel = 3;
    return true;
}
}   // namespace f4m_14061fa30
