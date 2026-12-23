// src/f4staging/f4blk_140ce0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ce4090
namespace f4m_140ce4090 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140ce4090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140ce1aa0(HashMap_140ce4090* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140ce3930(HashMap_140ce4090* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140ce4090(HashMap_140ce4090* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140ce1aa0(map, map->entries, hash, key, value, &existed))
    {
        FUN_140ce3930(map);
    }
}
}   // namespace f4m_140ce4090

// @f4 0x140ce4310
namespace f4m_140ce4310 {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void FUN_140ce4310(uint8_t* self, uint32_t edx, uint32_t r8d)
{
    uint32_t count = r8d - edx;
    if (count == 0) {
        return;
    }
    uint32_t eax = edx;
    uint32_t r8d2 = eax;
    uint64_t rdx = static_cast<uint64_t>(count) << 4;
    uint64_t r8 = (static_cast<uint64_t>(r8d2) << 4) + reinterpret_cast<uint64_t>(self);
    memmove_s(reinterpret_cast<void*>(r8 + 0x10), static_cast<size_t>(rdx), reinterpret_cast<const void*>(r8), static_cast<size_t>(rdx));
    uint64_t rdx2 = static_cast<uint64_t>(count) * 8;
    uint64_t r8b = reinterpret_cast<uint64_t>(self) + 0x48 + static_cast<uint64_t>(eax) * 8;
    uint64_t rbx = static_cast<uint64_t>(eax) + 0xa;
    memmove_s(reinterpret_cast<void*>(reinterpret_cast<uint64_t>(self) + rbx * 8), static_cast<size_t>(rdx2), reinterpret_cast<const void*>(r8b), static_cast<size_t>(rdx2));
}
}   // namespace f4m_140ce4310

// @f4 0x140ce4470
namespace f4m_140ce4470 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ce4470(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce4470

// @f4 0x140ce44c0
namespace f4m_140ce44c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ce44c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ce44c0

// @f4 0x140ce4510
namespace f4m_140ce4510 {
// src: string "Unknown global data type %u in SaveGlobalData()" (the step it calls): writes the global data of each
// type in [first, last) to the save file and returns how many types were written.

struct SaveFile;

struct SaveBuffer {
    void* vtbl;
    char* data;
    uint32_t capacity;
    uint32_t position;
    uint64_t unk18;
};
void FUN_140d098b0(SaveBuffer* buffer);
void FUN_140d098d0(SaveBuffer* buffer);
void FUN_140d09960(SaveBuffer* buffer, SaveFile* file);

bool FUN_140ce4660(uint32_t type, SaveBuffer* buffer);
void FUN_140ce4a80(uint32_t type, SaveFile* file);
void FUN_140cd9e00(SaveFile* file, const void* value, uint32_t size);
uint32_t FUN_140cda4c0(SaveFile* file);
void FUN_140cda530(SaveFile* file, uint32_t offset);

uint32_t FUN_140ce4510(SaveFile* file, uint32_t first, uint32_t last)
{
    uint32_t written = 0;
    SaveBuffer buffer;
    FUN_140d098b0(&buffer);
    for (uint32_t type = first; type < last; ++type) {
        if (FUN_140ce4660(type, &buffer)) {
            FUN_140cd9e00(file, &type, 4);
            FUN_140d09960(&buffer, file);
            buffer.position = 0;
        } else if (type == 1001 || type == 9) {
            FUN_140cd9e00(file, &type, 4);
            uint32_t size = 0;
            FUN_140cd9e00(file, &size, 4);
            uint32_t start = FUN_140cda4c0(file);
            FUN_140ce4a80(type, file);
            size = FUN_140cda4c0(file) - start;
            FUN_140cda530(file, start - 4);
            FUN_140cd9e00(file, &size, 4);
            FUN_140cda530(file, start + size);
        } else {
            continue;
        }
        ++written;
    }
    FUN_140d098d0(&buffer);
    return written;
}
}   // namespace f4m_140ce4510

// @f4 0x140ce4660
namespace f4m_140ce4660 {
// SaveGlobalData: writes one block of global game data by its type, through that system's own handler.
// Returns false for a type with no handler in this build, and reports an unknown type.

class BGSSaveFormBuffer;

extern void* DAT_145aa4288;
extern void* DAT_1458cee98;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0788;
extern void* DAT_1458d0778;
extern void* DAT_1459d75c0;
extern void* DAT_1459da218;
extern void* DAT_1458ceb30;
extern void* DAT_145a057e0;
extern void* DAT_1458ceb20;
extern void* DAT_1458e2a30;
extern void* DAT_1459d7608;
extern void* DAT_145aa4278;
extern void* DAT_145a6ad70;

void FUN_140ce5d50(BGSSaveFormBuffer* buffer);
void FUN_1400fc380(void* manager, BGSSaveFormBuffer* buffer);
void FUN_140ce6480(BGSSaveFormBuffer* buffer);
void FUN_140f0f750(void* manager, BGSSaveFormBuffer* buffer);
void FUN_141086350(void* manager, BGSSaveFormBuffer* buffer);
void FUN_1412bdb60(BGSSaveFormBuffer* buffer);
void FUN_140d13d30(void* manager, BGSSaveFormBuffer* buffer);
void FUN_140ce68d0(BGSSaveFormBuffer* buffer);
void FUN_140d55870(BGSSaveFormBuffer* buffer);
void* FUN_140128cb0();
void FUN_140654a90(void* manager, BGSSaveFormBuffer* buffer);
void FUN_14069a0e0(BGSSaveFormBuffer* buffer);
void FUN_140c8e9d0(BGSSaveFormBuffer* buffer);
void FUN_140496a30(BGSSaveFormBuffer* buffer);
void FUN_140381960(BGSSaveFormBuffer* buffer);
void FUN_1405d94d0(BGSSaveFormBuffer* buffer);
void FUN_1407f9d40(void* manager, BGSSaveFormBuffer* buffer);
void FUN_140153120(BGSSaveFormBuffer* buffer);
void FUN_140f8df20(void* manager, BGSSaveFormBuffer* buffer);
bool FUN_140f90670(BGSSaveFormBuffer* buffer);
void FUN_140f43e60(void* manager, BGSSaveFormBuffer* buffer);
void FUN_140ca4270(void* manager, BGSSaveFormBuffer* buffer);
void* FUN_14038ad70();
void FUN_1407ed6e0(void* manager, BGSSaveFormBuffer* buffer);
void FUN_140075790(BGSSaveFormBuffer* buffer);
void FUN_14002a210(void* manager, BGSSaveFormBuffer* buffer);
void FUN_14001a710(void* manager, BGSSaveFormBuffer* buffer);
void FUN_140cc0e80(BGSSaveFormBuffer* buffer);
void FUN_140f0fc20(void* manager, BGSSaveFormBuffer* buffer);
void FUN_140f8e370(void* manager, BGSSaveFormBuffer* buffer);
void FUN_140fe5c40(void* manager, BGSSaveFormBuffer* buffer);
void FUN_140812280(void* manager, BGSSaveFormBuffer* buffer);
void FUN_140d3cb80(void* manager, BGSSaveFormBuffer* buffer);
void FUN_140623960(BGSSaveFormBuffer* buffer);
void FUN_140faa520(void* manager, BGSSaveFormBuffer* buffer);
void FUN_140cd9da0(const char* format, ...);

bool FUN_140ce4660(uint32_t type, BGSSaveFormBuffer* buffer)
{
    switch (type) {
    case 1:
        FUN_140ce5d50(buffer);
        return true;
    case 2:
        FUN_1400fc380(DAT_145aa4288, buffer);
        return true;
    case 3:
        FUN_140ce6480(buffer);
        return true;
    case 100:
        FUN_140f0f750(DAT_1458cee98, buffer);
        return true;
    case 101:
        FUN_141086350(DAT_1459d9dc8, buffer);
        return true;
    case 102:
        FUN_1412bdb60(buffer);
        return true;
    case 4:
        FUN_140d13d30(DAT_1458d0788, buffer);
        return true;
    case 5:
        FUN_140ce68d0(buffer);
        return true;
    case 0:
        FUN_140d55870(buffer);
        return true;
    case 6:
        FUN_140654a90(FUN_140128cb0(), buffer);
        return true;
    case 103:
        FUN_14069a0e0(buffer);
        return true;
    case 7:
        FUN_140c8e9d0(buffer);
        return true;
    case 8:
        FUN_140496a30(buffer);
        return true;
    case 105:
        FUN_140381960(buffer);
        return true;
    case 106:
        FUN_1405d94d0(buffer);
        return true;
    case 10:
        FUN_1407f9d40(DAT_1458d0778, buffer);
        return true;
    case 11:
        FUN_140153120(buffer);
        return true;
    case 116:
        FUN_140f8df20(DAT_1459d75c0, buffer);
        return true;
    case 108:
        return FUN_140f90670(buffer);
    case 109:
        FUN_140f43e60(DAT_1459da218, buffer);
        return true;
    case 113:
        FUN_140ca4270(DAT_1458ceb30, buffer);
        return true;
    case 110:
        FUN_1407ed6e0(FUN_14038ad70(), buffer);
        return true;
    case 111:
        FUN_140075790(buffer);
        return true;
    case 114:
        FUN_14002a210(DAT_145a057e0, buffer);
        return true;
    case 115:
        FUN_14001a710(DAT_1458ceb20, buffer);
        return true;
    case 117:
        FUN_140cc0e80(buffer);
        return true;
    case 1000:
        FUN_140f0fc20(DAT_1458cee98, buffer);
        return true;
    case 1002:
        FUN_140f8e370(DAT_1459d75c0, buffer);
        return true;
    case 1003:
        FUN_140fe5c40(DAT_1458e2a30, buffer);
        return true;
    case 1004:
        FUN_140812280(DAT_1459d7608, buffer);
        return true;
    case 1005:
        FUN_140d3cb80(DAT_145aa4278, buffer);
        return true;
    case 1006:
        FUN_140623960(buffer);
        return true;
    case 1007:
        FUN_140faa520(DAT_145a6ad70, buffer);
        return true;
    default:
        FUN_140cd9da0("Unknown global data type %u in SaveGlobalData()", type);
    case 9:
    case 104:
    case 107:
    case 112:
    case 1001:
        break;
    }
    return false;
}
}   // namespace f4m_140ce4660

// @f4 0x140ce4a80
namespace f4m_140ce4a80 {
// src: string "Unknown global data type %u in SaveGlobalData()": saves global data types 9 and 1001 through a sized
// sub-stream of the save file; returns whether the data was written.

struct SaveFile;

struct SaveStream {
    char pad00[0x30];
};
void FUN_140d0a370(SaveStream* stream, SaveFile* file);
void FUN_140d0a4a0(SaveStream* stream);

bool FUN_141b21020(void* system, SaveStream* stream);
void FUN_141373ab0(void* system, SaveStream* stream);
void FUN_140cd9da0(const char* format, ...);

extern void* DAT_1458d3308;
extern void* DAT_1458d0780;
extern "C" const char DAT_142d37438[];

bool FUN_140ce4a80(uint32_t type, SaveFile* file)
{
    SaveStream stream;
    FUN_140d0a370(&stream, file);
    bool saved;
    switch (type) {
    case 9:
        saved = FUN_141b21020(DAT_1458d0780, &stream);
        break;
    case 1001:
        FUN_141373ab0(DAT_1458d3308, &stream);
        saved = true;
        break;
    default:
        FUN_140cd9da0(DAT_142d37438, type);
        saved = false;
        break;
    }
    FUN_140d0a4a0(&stream);
    return saved;
}
}   // namespace f4m_140ce4a80

// @f4 0x140ce4b20
namespace f4m_140ce4b20 {
// src: string "Unknown global data type %u in LoadGlobalData()": reads count global data records from the save file;
// most types load through a work context, types 9 and 1001 through a sized sub-stream.

struct SaveFile;

struct LoadContext {
    char pad00[0x28];
};
void FUN_140d069a0(LoadContext* context);
void FUN_140d069d0(LoadContext* context);
void FUN_140d06a10(LoadContext* context, SaveFile* file);

struct LoadStream {
    char pad00[0x38];
};
void FUN_140d0a620(LoadStream* stream, SaveFile* file);
void FUN_141b58ea0(LoadStream* stream);

void FUN_140ce4c90(uint32_t type, LoadContext* context);
void FUN_140cd9e10(SaveFile* file, void* value, uint32_t size);
uint32_t FUN_140cda4c0(SaveFile* file);
void FUN_140cda530(SaveFile* file, uint32_t offset);
void FUN_140cd9da0(const char* format, ...);
void FUN_141373c50(void* system, LoadStream* stream);
void FUN_141b212f0(void* system, LoadStream* stream);

extern void* DAT_1458d3308;
extern void* DAT_1458d0780;
extern "C" const char DAT_142d37468[];

static inline void LoadSizedData(uint32_t type, SaveFile* file)
{
    LoadStream stream;
    FUN_140d0a620(&stream, file);
    switch (type) {
    case 9:
        FUN_141b212f0(DAT_1458d0780, &stream);
        break;
    case 1001:
        FUN_141373c50(DAT_1458d3308, &stream);
        break;
    default:
        FUN_140cd9da0(DAT_142d37468, type);
        break;
    }
    FUN_141b58ea0(&stream);
}

void FUN_140ce4b20(SaveFile* file, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i) {
        LoadContext context;
        FUN_140d069a0(&context);
        uint32_t type = 0;
        FUN_140cd9e10(file, &type, 4);
        if (type != 1001 && type != 9) {
            FUN_140d06a10(&context, file);
            FUN_140ce4c90(type, &context);
        } else {
            uint32_t size = 0;
            FUN_140cd9e10(file, &size, 4);
            uint32_t start = FUN_140cda4c0(file);
            LoadSizedData(type, file);
            FUN_140cda530(file, start + size);
        }
        FUN_140d069d0(&context);
    }
}
}   // namespace f4m_140ce4b20

// @f4 0x140ce4c90
namespace f4m_140ce4c90 {
// LoadGlobalData: reads one block of global game data by its type, through that system's own handler.
// Returns false for a type with no handler in this build, and reports an unknown type.

class BGSLoadFormBuffer;

extern void* DAT_145aa4288;
extern void* DAT_1458cee98;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0788;
extern void* DAT_1458d0778;
extern void* DAT_1459d75c0;
extern void* DAT_1459da218;
extern void* DAT_1458ceb30;
extern void* DAT_145a057e0;
extern void* DAT_1458ceb20;
extern void* DAT_1458e2a30;
extern void* DAT_1459d7608;
extern void* DAT_145aa4278;
extern void* DAT_145a6ad70;

void FUN_140ce5ee0(BGSLoadFormBuffer* buffer);
void FUN_1400fc5f0(void* manager, BGSLoadFormBuffer* buffer);
void FUN_140ce64e0(BGSLoadFormBuffer* buffer);
void FUN_140f0f8a0(void* manager, BGSLoadFormBuffer* buffer);
void FUN_1410866a0(void* manager, BGSLoadFormBuffer* buffer);
void FUN_1412bdbe0(BGSLoadFormBuffer* buffer);
void FUN_140d14030(void* manager, BGSLoadFormBuffer* buffer);
void FUN_140ce6a90(BGSLoadFormBuffer* buffer);
void FUN_140d558e0(BGSLoadFormBuffer* buffer);
void* FUN_140128cb0();
void FUN_140654d70(void* manager, BGSLoadFormBuffer* buffer);
void FUN_14069a1b0(BGSLoadFormBuffer* buffer);
void FUN_140c8ea30(BGSLoadFormBuffer* buffer);
void FUN_140496c20(BGSLoadFormBuffer* buffer);
void FUN_140381ae0(BGSLoadFormBuffer* buffer);
void FUN_1405d9520(BGSLoadFormBuffer* buffer);
void FUN_1407fa000(void* manager, BGSLoadFormBuffer* buffer);
void FUN_140153200(BGSLoadFormBuffer* buffer);
void FUN_140f8e0f0(void* manager, BGSLoadFormBuffer* buffer);
bool FUN_140f90680(BGSLoadFormBuffer* buffer);
void FUN_140f43f30(void* manager, BGSLoadFormBuffer* buffer);
void FUN_140ca4510(void* manager, BGSLoadFormBuffer* buffer);
void* FUN_14038ad70();
void FUN_1407ed790(void* manager, BGSLoadFormBuffer* buffer);
void FUN_140075800(BGSLoadFormBuffer* buffer);
void FUN_14002a290(void* manager, BGSLoadFormBuffer* buffer);
void FUN_14001a930(void* manager, BGSLoadFormBuffer* buffer);
void FUN_140cc0ed0(BGSLoadFormBuffer* buffer);
void FUN_140f0fdb0(void* manager, BGSLoadFormBuffer* buffer);
void FUN_140f8e510(void* manager, BGSLoadFormBuffer* buffer);
void FUN_140fe5ce0(void* manager, BGSLoadFormBuffer* buffer);
void FUN_140812110(void* manager, BGSLoadFormBuffer* buffer);
void FUN_140d3cb90(void* manager, BGSLoadFormBuffer* buffer);
void FUN_1406239a0(BGSLoadFormBuffer* buffer);
void FUN_140faa620(void* manager, BGSLoadFormBuffer* buffer);
void FUN_140cd9da0(const char* format, ...);

bool FUN_140ce4c90(uint32_t type, BGSLoadFormBuffer* buffer)
{
    switch (type) {
    case 1:
        FUN_140ce5ee0(buffer);
        return true;
    case 2:
        FUN_1400fc5f0(DAT_145aa4288, buffer);
        return true;
    case 3:
        FUN_140ce64e0(buffer);
        return true;
    case 100:
        FUN_140f0f8a0(DAT_1458cee98, buffer);
        return true;
    case 101:
        FUN_1410866a0(DAT_1459d9dc8, buffer);
        return true;
    case 102:
        FUN_1412bdbe0(buffer);
        return true;
    case 4:
        FUN_140d14030(DAT_1458d0788, buffer);
        return true;
    case 5:
        FUN_140ce6a90(buffer);
        return true;
    case 0:
        FUN_140d558e0(buffer);
        return true;
    case 6:
        FUN_140654d70(FUN_140128cb0(), buffer);
        return true;
    case 103:
        FUN_14069a1b0(buffer);
        return true;
    case 7:
        FUN_140c8ea30(buffer);
        return true;
    case 8:
        FUN_140496c20(buffer);
        return true;
    case 105:
        FUN_140381ae0(buffer);
        return true;
    case 106:
        FUN_1405d9520(buffer);
        return true;
    case 10:
        FUN_1407fa000(DAT_1458d0778, buffer);
        return true;
    case 11:
        FUN_140153200(buffer);
        return true;
    case 116:
        FUN_140f8e0f0(DAT_1459d75c0, buffer);
        return true;
    case 108:
        return FUN_140f90680(buffer);
    case 109:
        FUN_140f43f30(DAT_1459da218, buffer);
        return true;
    case 113:
        FUN_140ca4510(DAT_1458ceb30, buffer);
        return true;
    case 110:
        FUN_1407ed790(FUN_14038ad70(), buffer);
        return true;
    case 111:
        FUN_140075800(buffer);
        return true;
    case 114:
        FUN_14002a290(DAT_145a057e0, buffer);
        return true;
    case 115:
        FUN_14001a930(DAT_1458ceb20, buffer);
        return true;
    case 117:
        FUN_140cc0ed0(buffer);
        return true;
    case 1000:
        FUN_140f0fdb0(DAT_1458cee98, buffer);
        return true;
    case 1002:
        FUN_140f8e510(DAT_1459d75c0, buffer);
        return true;
    case 1003:
        FUN_140fe5ce0(DAT_1458e2a30, buffer);
        return true;
    case 1004:
        FUN_140812110(DAT_1459d7608, buffer);
        return true;
    case 1005:
        FUN_140d3cb90(DAT_145aa4278, buffer);
        return true;
    case 1006:
        FUN_1406239a0(buffer);
        return true;
    case 1007:
        FUN_140faa620(DAT_145a6ad70, buffer);
        return true;
    default:
        FUN_140cd9da0("Unknown global data type %u in LoadGlobalData()", type);
    case 9:
    case 104:
    case 107:
    case 112:
    case 1001:
        break;
    }
    return false;
}
}   // namespace f4m_140ce4c90
