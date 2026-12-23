// src/f4staging/f4blk_140170000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140173d50
namespace f4m_140173d50 {
void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b11250(BSTArrayHeapAllocator*);

class BSPSysArrayEmitter;

struct LocalAllocator : BSTArrayHeapAllocator {
    ~LocalAllocator() {
        FUN_141b11250(this);
    }
};

struct LocalBase : BSTArrayBase {
    ~LocalBase() {
        FUN_141b10fc0(this);
    }
};

template <class T>
class LocalBSTArray : public LocalAllocator, public LocalBase {
public:
    ~LocalBSTArray() {
        Clear();
    }

    void Clear() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BGSParticleArrayAttach {

class EmitterPolicy {
public:
    virtual ~EmitterPolicy() {}
};

class CollectEmitterPolicy : public EmitterPolicy {
public:
    virtual ~CollectEmitterPolicy();
    LocalBSTArray<BSPSysArrayEmitter*> EmittersA;
};

// src: PC_PDB_2019 0x140173d50
CollectEmitterPolicy::~CollectEmitterPolicy() {
    for (uint32_t i = 0; i < EmittersA.size; ++i) {
        static_cast<BSPSysArrayEmitter**>(EmittersA.data)[i] = 0;
    }
    EmittersA.Clear();
}

} // namespace BGSParticleArrayAttach
}   // namespace f4m_140173d50
