// src/f4staging/f4blk_142100000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14210b7a0
namespace f4m_14210b7a0 {
// RefCountImpl::Release.  src: traced callee 0x14210ec90
extern "C" void FUN_14210ec90(void* apObject);

namespace Scaleform {

// The accelerometer state interface.  src: reasoned from the v-table slots
// (slot 0 = deleting dtor, +0x08 Register, +0x10 Unregister, +0x18 ?,
// +0x20 IsAccelerometerSupported)
class State {
public:
    virtual ~State();                                 // slot 0

    virtual bool RegisterAccelerometer(int aiId);     // v-table +0x08
    virtual bool UnregisterAccelerometer(int aiId);   // v-table +0x10
    virtual void Unk18();                             // v-table +0x18
    virtual bool IsAccelerometerSupported();          // v-table +0x20
};

// The intrusive smart pointer.  src: Scaleform::Ptr
template <class T>
class Ptr {
public:
    T* pObject;   // +0x00

    Ptr(T* apObject = 0) : pObject(apObject) {}
    ~Ptr()
    {
        if (pObject)
            FUN_14210ec90(pObject);
    }

    T* operator->() const { return pObject; }
};

// src: reasoned from the v-table slot used here
class StateBag {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual State* GetState(int aeState);   // v-table +0x18
};

// src: PC_PDB_2019 (Scaleform::GFX::Movie)
class Movie {
public:
    virtual void Unk00();
    uint8_t m_pad008[8];   // to +0x10
};

// src: PC_PDB_2019 0x14210b7a0 (Scaleform::GFX::MovieImpl)
class MovieImpl : public Movie, public StateBag {
public:
    bool UnregisterAccelerometer(int accelerometerId);
};

}

// Unregisters an accelerometer with the movie's accelerometer state (state
// type 10, the unregister slot at +0x10).  Sibling of 0x142106fe0.
// The Ptr destructor makes this an /EHsc-less build, and the positive guard
// keeps the false-return block after the epilogue.
bool Scaleform::MovieImpl::UnregisterAccelerometer(int accelerometerId)
{
    Ptr<State> pState = GetState(10);
    if (pState.pObject)
        return pState->UnregisterAccelerometer(accelerometerId);

    return false;
}
}   // namespace f4m_14210b7a0
