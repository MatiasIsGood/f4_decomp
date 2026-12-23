// src/f4staging/f4blk_140110000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <functional>
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x140113520
namespace f4m_140113520 {
// src: RTTI (TESDataHandler, TESFile), string "%sCOCInfo.dat". Lists the cells for the
// "center on cell" list: first the lines of COCInfo.dat beside the exe, else (or also
// when asked) the editor IDs of every cell record found in the plugin files.

extern const char DAT_142c4bb83[];

class FixedStringBuffer260
{
public:
    char buffer[0x108];
    const char* text;
    uint32_t length;

    FixedStringBuffer260() : text(0), length(0) {}
    const char* c_str() const { return text ? text : DAT_142c4bb83; }
};

int FormatFixedString260(FixedStringBuffer260* out, const char* format, ...);
bool GetExecutableDirectory(char* out, size_t size);
void FUN_141b3e3b0(char* path);

class BSFile_FUN_140113520
{
public:
    BSFile_FUN_140113520(const char* path, uint32_t mode, uint32_t bufferSize, bool flag) { FUN_141b54c50(path, mode, bufferSize, flag); }
    ~BSFile_FUN_140113520() { FUN_141b54da0(); }
    void FUN_141b54c50(const char* path, uint32_t mode, uint32_t bufferSize, bool flag);
    void FUN_141b54da0();
    bool FUN_141b55170(void* a, void* b);
    void* FUN_141b55620(char* out, uint32_t size, uint32_t delimiter);
    void FUN_141b54f60();

    uint8_t data[0x1b0];
};

struct ScrapBuffer
{
    char* data;
};

struct RecordHeader
{
    uint32_t type;
    uint32_t size;
    uint32_t label;
    uint32_t id;
};

struct TESFile
{
    uint8_t unk000[0x70];
    char filename[0x22c];        // +0x70
    RecordHeader current;        // +0x29c
    uint8_t unk2ac[0x2b8 - 0x2ac];
    uint32_t chunkSize;          // +0x2b8

    RecordHeader* GetCurrent() { return &current; }
};

extern uint32_t DAT_1436d6810;
extern uint32_t DAT_1436d6ed0;
extern uint32_t DAT_1436d6dc8;

bool FUN_140132000(TESFile* file);
bool FUN_14012e470(TESFile* file, void* a, void* b);
bool FUN_14012e8b0(TESFile* file, void* a);
bool FUN_140130b90(TESFile* file);
bool FUN_140130f70(TESFile* file, bool a);
TESFile* FUN_14012f980(TESFile* file, uint32_t index);
void FUN_140131fa0(TESFile* file, uint32_t* formID);
uint32_t FUN_1401316e0(TESFile* file);
bool FUN_140131a50(TESFile* file, char* out);
void FUN_141b0ecc0(ScrapBuffer* buffer, size_t size, uint32_t align);
void FUN_141b0ed40(ScrapBuffer* buffer);
void FUN_1401537f0(uint32_t type);

class TESDataHandler_FUN_140113520
{
public:
    struct FileArray
    {
        TESFile** data;
        uint32_t capacity;
        uint32_t pad0c;
        uint32_t size;

        TESFile* GetAt(uint32_t index) const
        {
            TESFile* result = 0;
            if (index < size)
                result = data[index];
            return result;
        }
    };

    uint8_t unk000[0xfc0];
    FileArray files;                 // +0xfc0
    uint32_t filesSize() const { return files.size; }

    TESFile* GetFile(uint32_t index) { return files.GetAt(index); }
    void ListCells(std::function<void(const char*, const char*)>& callback, bool scanFiles);
};

void TESDataHandler_FUN_140113520::ListCells(std::function<void(const char*, const char*)>& callback, bool scanFiles)
{
    if (!filesSize() || FUN_140132000(GetFile(0)))
    {
        char dir[0x104] = {0};
        GetExecutableDirectory(dir, sizeof(dir));
        FUN_141b3e3b0(dir);
        FixedStringBuffer260 path;
        FormatFixedString260(&path, "%sCOCInfo.dat", dir);
        BSFile_FUN_140113520 file(path.c_str(), 0, 0x2800, false);
        if (file.FUN_141b55170(0, 0))
        {
            scanFiles = false;
            char line[0x400];
            while (file.FUN_141b55620(line, 0x400, '\n'))
            {
                char* tab = strchr(line, '\t');
                if (tab)
                    *tab = 0;
                callback(line, 0);
            }
            file.FUN_141b54f60();
        }
    }

    if (!scanFiles)
        return;

    for (uint32_t i = 0; i < filesSize(); ++i)
    {
        TESFile* file = GetFile(i);
        if (!file || !FUN_14012e470(file, 0, 0))
            continue;

        bool found = false;
        RecordHeader* header;
        while ((header = file->GetCurrent()) != 0 && !found)
        {
            bool ok;
            if (header->type == DAT_1436d6810)
            {
                if (header->id == 0 && header->label == DAT_1436d6ed0)
                {
                    found = true;
                    ok = FUN_140130f70(file, found);
                }
                else
                    ok = FUN_140130b90(file);
            }
            else
                ok = FUN_140130f70(file, true);
            if (!ok)
                break;
        }

        if (!found)
            continue;

        while ((header = file->GetCurrent()) != 0)
        {
            bool ok;
            uint32_t type = header->type;
            if (type == DAT_1436d6ed0)
            {
                uint32_t formID = header->id;
                TESFile* owner = FUN_14012f980(file, (formID >> 24) + 1);
                if (!owner)
                    owner = file;
                FUN_140131fa0(owner, &formID);
                ok = FUN_140130f70(file, true);
            }
            else if (type == DAT_1436d6dc8)
            {
                if (FUN_1401316e0(file) == 0x44494445)
                {
                    int size = file->chunkSize + 1;
                    ScrapBuffer buffer;
                    FUN_141b0ecc0(&buffer, size, 8);
                    char* text = buffer.data;
                    memset(text, 0, size);
                    FUN_140131a50(file, text);
                    callback(text, file->filename);
                    FUN_141b0ed40(&buffer);
                }
                ok = FUN_140130f70(file, true);
            }
            else if (type == DAT_1436d6810)
            {
                switch (header->id)
                {
                case 0:
                    if (header->label != DAT_1436d6ed0)
                    {
                        FUN_1401537f0(header->label);
                        goto next;
                    }
                    ok = FUN_140130f70(file, true);
                    break;
                case 1:
                case 4:
                case 5:
                    ok = FUN_140130f70(file, true);
                    break;
                case 6:
                    ok = FUN_140130b90(file);
                    break;
                default:
                    goto next;
                }
            }
            else
                break;
            if (!ok)
                break;
        }
next:
        FUN_14012e8b0(file, 0);
    }
}
}   // namespace f4m_140113520

// @f4 0x140113b30
namespace f4m_140113b30 {
// src: RTTI for TES. LoadCell is named for its cell state changes.
class TESObjectCELL;
class TES {
public:
    void LoadCell(TESObjectCELL* cell);
};
class TESWorldSpace;  // src: RTTI

// src: RTTI for TESObjectCELL. The two state bytes track completion of cell loading.
class TESObjectCELL {
public:
    enum CellFlag {
        kInterior = 1
    };

    std::aligned_storage<0x10, 8>::type formIdentity;
    enum FormFlagBit {
        kDeletedBit = 5,
        kSkipWorldUpdateBit = 13
    };
    uint32_t formFlags;
    std::aligned_storage<0x1C, 4>::type formAndName;
    BSSpinLock cellLock;
    uint64_t cellStateData;
    uint32_t cellFlags;
    bool loaded;
    bool loading;
    std::aligned_storage<0x82, 2>::type cellData;
    TESWorldSpace* worldSpace;
};

// src: reasoned names based on their use during cell loading.
struct ExteriorCellServices {
    std::aligned_storage<0x18, 8>::type serviceState;
    void* loadManager;
};

struct CellLoadSettings {
    std::aligned_storage<0x360, 8>::type settingsState;
    uint32_t flags;
    enum FlagBit {
        kThreadLoadFlagBit = 1
    };
};

struct CellLoadState {
    std::aligned_storage<0x100D, 1>::type loadState;
    bool deferLoadUpdate;
};

struct CellExtraDataQuery {
    bool* keepExtraData;
};

extern bool DAT_145fff080;
extern ExteriorCellServices* DAT_145aa4288;
extern CellLoadSettings* DAT_145a73360;
extern void* DAT_1458cee98;
extern CellLoadState* DAT_1458cf080;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern __declspec(thread) uint32_t DAT_146a8c8bc;

// src: reasoned name for the thread memory context saved during cell loading.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~ScopedMemoryContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    uint32_t previousContext;
};

void FUN_1401d3b90(void* manager);
void FUN_1403bfe60(TESObjectCELL* cell, bool load, bool initialize);
void FUN_140f0d960(void* manager, TESObjectCELL* cell);
void FUN_140f0f740(void* manager);
void* FUN_1403b1530(TESObjectCELL* cell);
void FUN_1403a1880(void* cellData);
void FUN_1403b8ee0(TESObjectCELL* cell);
void FUN_1403b8fb0(TESObjectCELL* cell);
void FUN_140121740(TESObjectCELL* cell, CellExtraDataQuery* query);
bool HasLockedExtraDataType9(void* object);
void FUN_1403af540(TESObjectCELL* cell, bool preserve);
void FUN_1403b85e0(TESObjectCELL* cell, bool useThreadLoadFlag, bool defer);
void FUN_1403bdd10(TESObjectCELL* cell);
void FUN_1403b3110(TESObjectCELL* cell);
void FUN_140492870(TESWorldSpace* worldSpace, TESObjectCELL* cell);

void TES::LoadCell(TESObjectCELL* cell)
{
    if (!cell) {
        return;
    }
    const bool deleted = (static_cast<uint8_t>(cell->formFlags >> TESObjectCELL::kDeletedBit) & 1) != 0;
    if (deleted) {
        return;
    }

    DAT_145fff080 = true;
    {
        const uint32_t cellMemoryContext = 103;
        const ScopedMemoryContext memoryContext(cellMemoryContext);

        if (!(cell->cellFlags & TESObjectCELL::kInterior)) {
            FUN_1401d3b90(DAT_145aa4288->loadManager);
        }

        bool clearThreadLoadFlag = false;
        const uint32_t threadLoadFlag = 1;
        if ((static_cast<uint8_t>(DAT_145a73360->flags >> CellLoadSettings::kThreadLoadFlagBit) & 1)) {
            clearThreadLoadFlag = (DAT_146a8c8bc & threadLoadFlag) == 0;
            DAT_146a8c8bc |= threadLoadFlag;
        }

        FUN_1403bfe60(cell, true, true);
        FUN_140f0d960(DAT_1458cee98, cell);
        FUN_140f0f740(DAT_1458cee98);

        cell->loaded = true;
        if (!(cell->cellFlags & TESObjectCELL::kInterior) &&
            !(static_cast<uint8_t>(cell->formFlags >> TESObjectCELL::kSkipWorldUpdateBit) & 1)) {
            FUN_1403a1880(FUN_1403b1530(cell));
        }

        FUN_1403b8ee0(cell);
        FUN_1403b8fb0(cell);

        bool keepExtraData = false;
        CellExtraDataQuery query = { &keepExtraData };
        FUN_140121740(cell, &query);
        if (!keepExtraData) {
            while (HasLockedExtraDataType9(cell)) {
                FUN_1403af540(cell, false);
            }
        }

        if (!DAT_1458cf080->deferLoadUpdate) {
            FUN_1403b85e0(cell, (static_cast<uint8_t>(DAT_145a73360->flags >> CellLoadSettings::kThreadLoadFlagBit) & 1) != 0, false);
        }

        FUN_1403bdd10(cell);
        FUN_1403b3110(cell);

        cell->loading = false;
        if (!(cell->cellFlags & TESObjectCELL::kInterior) &&
            !(static_cast<uint8_t>(cell->formFlags >> TESObjectCELL::kSkipWorldUpdateBit) & 1)) {
            FUN_140492870(cell->worldSpace, cell);
        }

        if ((static_cast<uint8_t>(DAT_145a73360->flags >> CellLoadSettings::kThreadLoadFlagBit) & 1)) {
            if (!clearThreadLoadFlag) {
                DAT_146a8c8bc |= threadLoadFlag;
            } else {
                DAT_146a8c8bc &= ~threadLoadFlag;
            }
        }

    }
    DAT_145fff080 = false;
}
}   // namespace f4m_140113b30
