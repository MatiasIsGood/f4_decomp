// src/f4staging/f4blk_141230000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1412372f0
namespace f4m_1412372f0 {
extern "C" {
void FUN_1408abc70(void* p, void* arg);
void FUN_1411dc6f0(void* p, void* arg);
void FUN_1411dd6f0(void* p, void* arg);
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

void FUN_1412372f0(uint8_t* self, void* arg)
{
    FUN_1408abc70(self, arg);
    FUN_1411dc6f0(self + 120, arg);
    FUN_1411dd6f0(self + 152, arg);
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
}   // namespace f4m_1412372f0

// @f4 0x1412373c0
namespace f4m_1412373c0 {
extern "C" {
void FUN_1408abc70(void* p, void* arg);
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

void FUN_1412373c0(uint8_t* self, void* arg)
{
    FUN_1408abc70(self, arg);
    FUN_1411dc6f0(self + 200, arg);
    FUN_1411de0d0(self + 120, arg);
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
}   // namespace f4m_1412373c0

// @f4 0x141237490
namespace f4m_141237490 {
extern "C" {
void FUN_1411dad90(void* p, void* arg);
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

void FUN_141237490(uint8_t* self, void* arg)
{
    FUN_1411dad90(self, arg);
    FUN_141233eb0(self + 136, arg);
    FUN_1411de660(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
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
}   // namespace f4m_141237490

// @f4 0x141237560
namespace f4m_141237560 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* heap, int* state);

class BSPathingStreamWrite;

class CombatPathRequest {
public:
    virtual ~CombatPathRequest();
    long refCount;
};

struct RequestPointer {
    CombatPathRequest* object;

    void Release()
    {
        CombatPathRequest* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

class PathingSolution {
public:
    long refCount;
    void FUN_14249c4f0();
};

struct SolutionPointer {
    PathingSolution* object;

    void Release()
    {
        PathingSolution* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            current->FUN_14249c4f0();
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(current, false);
        }
    }
};

// Stack image of a PathingStreamSaveGame: built and destroyed by its out-of-line constructor and destructor.
struct PathingStreamSaveGameData {
    const void* const* vtable;
    BSPathingStreamWrite* stream;
};

class PathingStreamSaveGame {
public:
    virtual void Unk00();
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
    virtual void WriteRequest(RequestPointer& request);
    virtual void WriteSolution(SolutionPointer& solution);
};

PathingStreamSaveGame* FUN_140f3fe10(PathingStreamSaveGameData* saver, BSPathingStreamWrite* stream);
void FUN_140f3fe30(PathingStreamSaveGameData* saver);

class CombatPath;

class PathingManager {
public:
    void FUN_1411decc0(CombatPath* path, SolutionPointer& solution);
};

extern PathingManager* DAT_145a5c770;

struct CombatPathDestination {
    void FUN_1411de330(BSPathingStreamWrite* stream);
};

class CombatPath {
public:
    void FUN_1411dad90(BSPathingStreamWrite* stream);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class CombatPathRequestFlight;
class CombatPathDestinationActor;

// src: RTTI (CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor> vtable, slot 3)
template <class PathBase, class Request, class Destination>
class CombatPathT : public PathBase {
public:
    void FUN_141237560(BSPathingStreamWrite* stream);

    CombatPathDestination destination;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    RequestPointer request;
};

template <>
void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::FUN_141237560(BSPathingStreamWrite* stream)
{
    FUN_1411dad90(stream);
    {
        PathingStreamSaveGameData saverData;
        FUN_140f3fe10(&saverData, stream);
        PathingStreamSaveGame* saver = reinterpret_cast<PathingStreamSaveGame*>(&saverData);
        RequestPointer copy;
        copy.object = request.object;
        if (copy.object)
            _InterlockedIncrement(&copy.object->refCount);
        saver->WriteRequest(copy);
        copy.Release();
        FUN_140f3fe30(&saverData);
    }
    destination.FUN_1411de330(stream);
    if (state == 8) {
        PathingStreamSaveGameData saverData;
        FUN_140f3fe10(&saverData, stream);
        PathingStreamSaveGame* saver = reinterpret_cast<PathingStreamSaveGame*>(&saverData);
        SolutionPointer solution;
        solution.object = 0;
        DAT_145a5c770->FUN_1411decc0(this, solution);
        saver->WriteSolution(solution);
        solution.Release();
        FUN_140f3fe30(&saverData);
    }
}
}   // namespace f4m_141237560

// @f4 0x1412378d0
namespace f4m_1412378d0 {
extern "C" {
void FUN_1411dad90(void* p, void* arg);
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

void FUN_1412378d0(uint8_t* self, void* arg)
{
    FUN_1411dad90(self, arg);
    FUN_1411dd380(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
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
}   // namespace f4m_1412378d0

// @f4 0x1412379a0
namespace f4m_1412379a0 {
extern "C" {
void FUN_1411dad90(void* p, void* arg);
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

void FUN_1412379a0(uint8_t* self, void* arg)
{
    FUN_1411dad90(self, arg);
    FUN_1411dd180(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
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
}   // namespace f4m_1412379a0

// @f4 0x141237a70
namespace f4m_141237a70 {
extern "C" {
void FUN_1411dad90(void* p, void* arg);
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

void FUN_141237a70(uint8_t* self, void* arg)
{
    FUN_1411dad90(self, arg);
    FUN_1411dcea0(self + 64, arg);
    FUN_1411dd550(self + 88, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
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
}   // namespace f4m_141237a70

// @f4 0x141237d90
namespace f4m_141237d90 {
extern "C" {
void FUN_1411dad90(void* p, void* arg);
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

void FUN_141237d90(uint8_t* self, void* arg)
{
    FUN_1411dad90(self, arg);
    FUN_1411dcc70(self + 64, arg);
    FUN_1411dd550(self + 80, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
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
}   // namespace f4m_141237d90
