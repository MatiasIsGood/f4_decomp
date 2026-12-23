// src/f4staging/f4blk_140d00000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stddef.h>

// @f4 0x140d01d70
namespace f4m_140d01d70 {
// addr: 0x140d01d70
// src: reasoned; PC_PDB_2019 0x140d01d70 (BGSSaveLoadStatsMap::SaveForm; apForm, aiChangeFlags, apSaveFormBuffer)

class BGSSaveFormBuffer_140d01d70;

class BGSChangeFlags_140d01d70 {
public:
    uint32_t uiFlags;
};

class TESForm_140d01d70 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0A();
    virtual void V0B();
    virtual void V0C();
    virtual void V0D();
    virtual void V0E();
    virtual void V0F();
    virtual void V10();
    virtual void SaveGame(BGSSaveFormBuffer_140d01d70* apSaveFormBuffer);
    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

enum ENUM_FORM_ID_140d01d70 {
    FORM_ID_NONE_140d01d70 = 0
};

class BGSSaveFormBuffer_140d01d70 {
public:
    char pad00[0x14];
    uint32_t uiPosition;
    char pad18[0x10];
    TESForm_140d01d70* pForm;
};

class BGSSaveLoadManager_140d01d70;
class BGSSaveLoadStatsMap_140d01d70;

extern BGSSaveLoadManager_140d01d70* DAT_145a735c8;

// BGSSaveLoadManager::GetMinorVersion
uint8_t FUN_140ceea60(BGSSaveLoadManager_140d01d70* apThis);
// BGSSaveFormBuffer::SetHeader
void FUN_140d09510(BGSSaveFormBuffer_140d01d70* apThis, uint32_t aiFormID, BGSChangeFlags_140d01d70 aiChangeFlags, ENUM_FORM_ID_140d01d70 aeFormType, uint8_t acVersion);
// BGSSaveLoadInitialData::SaveInitialData
int FUN_140ceb030(BGSSaveFormBuffer_140d01d70* apSaveFormBuffer, TESForm_140d01d70* apForm, BGSChangeFlags_140d01d70 aiChangeFlags);

void FUN_140d01d70(BGSSaveLoadStatsMap_140d01d70* apThis, TESForm_140d01d70* apForm, BGSChangeFlags_140d01d70 aiChangeFlags, BGSSaveFormBuffer_140d01d70* apSaveFormBuffer)
{
    apSaveFormBuffer->uiPosition = 0;
    ENUM_FORM_ID_140d01d70 eFormType = static_cast<ENUM_FORM_ID_140d01d70>(apForm->cFormType);
    uint32_t iFormID = apForm->iFormID;
    FUN_140d09510(apSaveFormBuffer, iFormID, aiChangeFlags, eFormType, FUN_140ceea60(DAT_145a735c8));
    apSaveFormBuffer->pForm = apForm;
    FUN_140ceb030(apSaveFormBuffer, apForm, aiChangeFlags);
    apForm->SaveGame(apSaveFormBuffer);
}
}   // namespace f4m_140d01d70

// @f4 0x140d01f10
namespace f4m_140d01f10 {
struct Stream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(const char* source, uint32_t length);
    uint64_t total;
};

struct Owner
{
    uint8_t unknown000[0x30];
    Stream* stream;
};

void FUN_140d01f10(Owner* object, const char* source)
{
    Stream* stream = object->stream;
    if (stream == NULL)
        return;
    size_t length = strlen(source);
    uint64_t written = stream->unknown030(source, (uint32_t)length);
    stream->total += written;
}
}   // namespace f4m_140d01f10

// @f4 0x140d01f50
namespace f4m_140d01f50 {
struct Heap {};
extern Heap DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(Heap*, unsigned*);
void* FUN_141b0efd0(Heap*, size_t, unsigned, bool);

static inline void* allocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct FileEntry {
    char path[260];
    unsigned first, second;
    unsigned total() const { return first + second; }
    static int compare(const FileEntry& a, const FileEntry& b) {
        const unsigned left = a.total();
        const unsigned right = b.total();
        if (left > right)
            return -1;
        return left < right;
    }
};

struct EntryNode {
    FileEntry* entry;
    EntryNode* next;
    static void* operator new(size_t size) { return allocate(size); }
    explicit EntryNode(FileEntry* value) : entry(value), next(0) {}
};

struct FileList {
    char header[32];
    EntryNode head;
};

void FUN_140d01f50(FileList* list, const char* name, unsigned first, unsigned second) {
    FileEntry* entry = static_cast<FileEntry*>(allocate(sizeof(FileEntry)));
    strcpy_s(entry->path, sizeof(entry->path), name);
    entry->first = first;
    entry->second = second;
    EntryNode* firstNode = &list->head;
    bool inserted = false;
    EntryNode* node = firstNode;
    EntryNode* previous = 0;
    for (; node && !inserted; previous = node, node = node->next) {
        if (!node->entry) {
            node->entry = entry;
            inserted = true;
        } else if (FileEntry::compare(*entry, *node->entry) > 0) {
            if (!node->next) {
                node->next = new EntryNode(entry);
                inserted = true;
            }
        } else {
            if (!previous) {
                EntryNode& head = *firstNode;
                if (head.entry) {
                    EntryNode* copy = new EntryNode(head.entry);
                    copy->next = head.next;
                    head.next = copy;
                }
                head.entry = entry;
            } else {
                previous->next = new EntryNode(entry);
                previous->next->next = node;
            }
            inserted = true;
        }
    }
}
}   // namespace f4m_140d01f50
