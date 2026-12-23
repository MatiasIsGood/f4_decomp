// src/f4staging/f4blk_140f30000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140f3eee0
namespace f4m_140f3eee0 {
extern const uint32_t DAT_1438cce04;

class MovementAgent {
public:
    virtual ~MovementAgent();

private:
    void* controller;
    void* agentData;
};

struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerAgentOutputData;

struct IMovementTweenerAgent {
    virtual void Update(const MovementHandlerOutputDataSmallDelta&, MovementTweenerAgentOutputData&) = 0;
};

class MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent {
public:
    MovementTweenerAgent();
    virtual ~MovementTweenerAgent();
};

class NodeFollowerSetupSource;

class ITweenerNodeFollowerSetup {
public:
    virtual ~ITweenerNodeFollowerSetup();

protected:
    ITweenerNodeFollowerSetup() : setupSource(nullptr) {}

private:
    NodeFollowerSetupSource* setupSource;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

class NiNode;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : bits(DAT_1438cce04) {}

private:
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle {
    Handle handle;
};

template <class T> class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}
    ~NiPointer();

private:
    T* pointer;
};

class TESObjectREFR;

class MovementTweenerAgentNodeFollower : public MovementTweenerAgent, public ITweenerNodeFollowerSetup {
public:
    MovementTweenerAgentNodeFollower();
    virtual ~MovementTweenerAgentNodeFollower();
    virtual void Update(const MovementHandlerOutputDataSmallDelta&, MovementTweenerAgentOutputData&);

private:
    uint32_t followerFlags;
    BSPointerHandle<TESObjectREFR> targetHandle;
    NiPointer<NiNode> targetNode;
    BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x140f3eee0
MovementTweenerAgentNodeFollower::MovementTweenerAgentNodeFollower()
    : followerFlags(0), targetHandle(), targetNode(), lock(BSReadWriteLock()) {}
}   // namespace f4m_140f3eee0
