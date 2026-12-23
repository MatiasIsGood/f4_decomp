// src/f4staging/f4blk_141200000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14120e210
namespace f4m_14120e210 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long refCount;
};

template <class T>
struct NiPointer {
    __forceinline NiPointer() : object(0) {}
    __forceinline NiPointer& operator=(T* other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        T* old = object;
        if (old != other) {
            object = other;
            other = old;
        }
        if (other) {
            if (_InterlockedDecrement(&other->refCount) == 0) {
                delete other;
            }
        }
        return *this;
    }
    T* object;
};

class CombatPathingRequest;
void FUN_1424c22b0(NiRefObject* request, void* adapter);

class __declspec(novtable) PathingRequestAdapter {
public:
    __forceinline PathingRequestAdapter() {
        FUN_1411ed6e0();
    }
    virtual ~PathingRequestAdapter();
    void FUN_1411ed6e0();

    uint8_t unk08[0x160];
};

class CombatPathingRequestAdapter : public PathingRequestAdapter {
public:
    CombatPathingRequestAdapter(NiRefObject* request);
    virtual ~CombatPathingRequestAdapter();

    NiPointer<NiRefObject> request;
};

CombatPathingRequestAdapter::CombatPathingRequestAdapter(NiRefObject* request) {
    this->request = request;
    FUN_1424c22b0(this->request.object, this);
}
}   // namespace f4m_14120e210
