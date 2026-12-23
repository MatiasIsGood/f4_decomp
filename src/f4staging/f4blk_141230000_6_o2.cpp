// src/f4staging/f4blk_141230000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141236140
namespace f4m_141236140 {
struct SaveBuffer;
struct PathRegistry;
struct MemoryManager;
struct ActorPath;
struct PathNode;
struct PathEntry;

struct PathGoal {
    PathNode* node;
    unsigned char destinationState[0x18];
};

struct PathSettings {
    PathEntry* entries;
    uint32_t capacity;
    uint32_t growth;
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
    PathGoal goal;
    PathSettings settings;
};

extern "C" {
    extern PathRegistry* DAT_145a5c770;
    extern MemoryManager DAT_1438cc980;
    extern int32_t DAT_1438cce00;
    void FUN_14087c1b0(ActorPath*, SaveBuffer*);
    void FUN_1411dc6f0(PathGoal*, SaveBuffer*);
    void FUN_1411dd6f0(PathSettings*, SaveBuffer*);
    void FUN_140f3fe10(PathSaveStream*, SaveBuffer*);
    void FUN_140f3fe30(PathSaveStream*);
    void FUN_1411decc0(PathRegistry*, ActorPath*, SavedPathPtr*);
    void FUN_14249c4f0(SavedPath*);
    void FUN_141b0f450(MemoryManager*, int32_t*);
    void FUN_141b0f2e0(MemoryManager*, void*, bool);
}

void FUN_141236140(ActorPath* path, SaveBuffer* buffer)
{
    FUN_14087c1b0(path, buffer);
    FUN_1411dc6f0(&path->goal, buffer);
    FUN_1411dd6f0(&path->settings, buffer);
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
}   // namespace f4m_141236140

// @f4 0x141236220
namespace f4m_141236220 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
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

void FUN_141236220(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_1411dc6f0(self + 232, arg);
    FUN_1411de0d0(self + 152, arg);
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
}   // namespace f4m_141236220

// @f4 0x141236300
namespace f4m_141236300 {
extern "C" {
void FUN_1408abc70(void* p, void* arg);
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

void FUN_141236300(uint8_t* self, void* arg)
{
    FUN_1408abc70(self, arg);
    FUN_141233eb0(self + 192, arg);
    FUN_1411de660(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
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
}   // namespace f4m_141236300

// @f4 0x141236760
namespace f4m_141236760 {
extern "C" {
void FUN_1408abc70(void* p, void* arg);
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

void FUN_141236760(uint8_t* self, void* arg)
{
    FUN_1408abc70(self, arg);
    FUN_1411dd380(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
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
}   // namespace f4m_141236760

// @f4 0x141236830
namespace f4m_141236830 {
extern "C" {
void FUN_1408abc70(void* p, void* arg);
void FUN_1411dd180(void* p, void* arg);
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

void FUN_141236830(uint8_t* self, void* arg)
{
    FUN_1408abc70(self, arg);
    FUN_1411dd180(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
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
}   // namespace f4m_141236830

// @f4 0x141236900
namespace f4m_141236900 {
extern "C" {
void FUN_1408abc70(void* p, void* arg);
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

void FUN_141236900(uint8_t* self, void* arg)
{
    FUN_1408abc70(self, arg);
    FUN_1411dcea0(self + 120, arg);
    FUN_1411dd550(self + 144, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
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
}   // namespace f4m_141236900

// @f4 0x141236c30
namespace f4m_141236c30 {
extern "C" {
void FUN_1408abc70(void* p, void* arg);
void FUN_1411dcc70(void* p, void* arg);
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

void FUN_141236c30(uint8_t* self, void* arg)
{
    FUN_1408abc70(self, arg);
    FUN_1411dcc70(self + 120, arg);
    FUN_1411dd550(self + 136, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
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
}   // namespace f4m_141236c30
