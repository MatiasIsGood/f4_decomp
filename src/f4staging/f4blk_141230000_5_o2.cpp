// src/f4staging/f4blk_141230000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141235040
namespace f4m_141235040 {
extern "C" {
void FUN_14087bfb0(void* p, void* arg);
void FUN_1411dc6f0(void* p, void* arg);
void FUN_1411de0d0(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141235040(uint8_t* self, void* arg)
{
    FUN_14087bfb0(self, arg);
    FUN_1411dc6f0(self + 288, arg);
    FUN_1411de0d0(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141235040

// @f4 0x141235120
namespace f4m_141235120 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_141233eb0(void* p, void* arg);
void FUN_1411de660(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141235120(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_141233eb0(self + 224, arg);
    FUN_1411de660(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141235120

// @f4 0x141235590
namespace f4m_141235590 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_1411dd380(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141235590(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_1411dd380(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141235590

// @f4 0x141235660
namespace f4m_141235660 {
struct SaveBuffer;
struct PathRegistry;
struct MemoryManager;
struct ActorPath;
struct PathRoot;
struct PathEntry;

struct PathSnapshot {
    PathRoot* root;
    PathEntry* entries;
    uint64_t capacity;
    uint32_t count;
};

struct SavedPath {
    volatile long referenceCount;
};

struct SavedPathPtr {
    SavedPath* path;
};

struct PathSaveStream {
    typedef void (*WritePath)(PathSaveStream*, SavedPathPtr*);
    const WritePath* dispatch;
    SaveBuffer* buffer;

    void Write(SavedPathPtr& path)
    {
        const size_t savedPathSlot = 13;
        dispatch[savedPathSlot](this, &path);
    }
};

struct ActorPath {
    unsigned char basePathState[0x80];
    uint32_t status;
    unsigned char requestState[0x14];
    PathSnapshot snapshot;
};

extern "C" {
    extern PathRegistry* DAT_145a5c770;
    extern MemoryManager DAT_1438cc980;
    extern int32_t DAT_1438cce00;
    void FUN_14087c1b0(ActorPath*, SaveBuffer*);
    void FUN_1411dd180(const PathSnapshot* snapshot, SaveBuffer* buffer);

    void FUN_140f3fe10(PathSaveStream*, SaveBuffer*);
    void FUN_140f3fe30(PathSaveStream*);
    void FUN_1411decc0(PathRegistry*, ActorPath*, SavedPathPtr*);
    void FUN_14249c4f0(SavedPath*);
    void FUN_141b0f450(MemoryManager*, int32_t*);
    void FUN_141b0f2e0(MemoryManager*, void*, bool);
}

void FUN_141235660(ActorPath* path, SaveBuffer* buffer)
{
    FUN_14087c1b0(path, buffer);
    FUN_1411dd180(&path->snapshot, buffer);

    if (path->status == 8) {
        PathSaveStream stream;
        FUN_140f3fe10(&stream, buffer);
        SavedPathPtr saved = { 0 };
        FUN_1411decc0(DAT_145a5c770, path, &saved);
        stream.Write(saved);

        SavedPath* retained = saved.path;
        if (retained && _InterlockedDecrement(&retained->referenceCount) == 0) {
            FUN_14249c4f0(retained);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, retained, false);
        }
        FUN_140f3fe30(&stream);
    }
}
}   // namespace f4m_141235660

// @f4 0x141235730
namespace f4m_141235730 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_1411dcea0(void* p, void* arg);
void FUN_1411dd550(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141235730(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_1411dcea0(self + 152, arg);
    FUN_1411dd550(self + 176, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141235730

// @f4 0x141235a70
namespace f4m_141235a70 {
class BGSSaveFormBuffer;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestOrbit;
class CombatPathManager;
class MemoryManager;

template <class Path>
class CombatSharedPathT;

template <class Base, class Request, class Destination>
class CombatPathT {
public:
    void Save(BGSSaveFormBuffer* buffer);
};

typedef CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation> SharedOrbitPath;

struct SerializedPath {
    volatile long referenceCount;
};

struct PathingStreamSaveGame {
    typedef void (*WritePath)(PathingStreamSaveGame*, SerializedPath**);

    const WritePath* dispatch;
    BGSSaveFormBuffer* buffer;
};

extern CombatPathManager* DAT_145a5c770;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_14087c1b0(SharedOrbitPath* path, BGSSaveFormBuffer* buffer);
void FUN_1411dcc70(CombatPathRequestOrbit* request, BGSSaveFormBuffer* buffer);
void FUN_1411dd550(CombatPathDestinationLocation* destination, BGSSaveFormBuffer* buffer);
void FUN_140f3fe10(PathingStreamSaveGame* stream, BGSSaveFormBuffer* buffer);
void FUN_140f3fe30(PathingStreamSaveGame* stream);
void FUN_1411decc0(CombatPathManager* manager, SharedOrbitPath* path, SerializedPath** result);
void FUN_14249c4f0(SerializedPath* path);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: RTTI (owning path specialization) and the PathingStreamSaveGame writer.
template <>
void SharedOrbitPath::Save(BGSSaveFormBuffer* buffer)
{
    unsigned char* path = reinterpret_cast<unsigned char*>(this);
    FUN_14087c1b0(this, buffer);
    FUN_1411dcc70(reinterpret_cast<CombatPathRequestOrbit*>(path + 0x98), buffer);
    FUN_1411dd550(reinterpret_cast<CombatPathDestinationLocation*>(path + 0xa8), buffer);

    const uint32_t condition = *reinterpret_cast<const uint32_t*>(path + 0x80);
    if (condition == 8) {
        PathingStreamSaveGame stream;
        FUN_140f3fe10(&stream, buffer);

        SerializedPath* serialized = nullptr;
        FUN_1411decc0(DAT_145a5c770, this, &serialized);
        stream.dispatch[13](&stream, &serialized);

        SerializedPath* retained = serialized;
        if (retained && _InterlockedDecrement(&retained->referenceCount) == 0) {
            FUN_14249c4f0(retained);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, retained, false);
        }

        FUN_140f3fe30(&stream);
    }
}
}   // namespace f4m_141235a70
