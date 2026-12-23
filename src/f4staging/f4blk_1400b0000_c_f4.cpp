// src/f4staging/f4blk_1400b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1400bcae0
namespace f4m_1400bcae0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
inline void Free(void* p) { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); DAT_1438cc980.Deallocate(p, false); }
struct Holder { void* p; ~Holder() { Free(p); p = 0; } };
// src: RTTI
struct BSExtraData { virtual ~BSExtraData() {} BSExtraData* next; unsigned short flags; unsigned char type; };
// src: RTTI
struct ExtraSavedAnimation : BSExtraData { Holder data; virtual ~ExtraSavedAnimation(); };
// src: RTTI
ExtraSavedAnimation::~ExtraSavedAnimation() {}
}   // namespace f4m_1400bcae0

// @f4 0x1400bcbe0
namespace f4m_1400bcbe0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
inline void Free(void* p) { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); DAT_1438cc980.Deallocate(p, false); }
struct Holder { void* p; ~Holder() { Free(p); p = 0; } };
// src: RTTI
struct BSExtraData { virtual ~BSExtraData() {} BSExtraData* next; unsigned short flags; unsigned char type; };
// src: RTTI
struct ExtraSavedHavokData : BSExtraData { Holder data; virtual ~ExtraSavedHavokData(); };
// src: RTTI
ExtraSavedHavokData::~ExtraSavedHavokData() {}
}   // namespace f4m_1400bcbe0

// @f4 0x1400bccb0
namespace f4m_1400bccb0 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraFriendHits : BSExtraData { Arr arr; ExtraFriendHits(); virtual ~ExtraFriendHits(); };
ExtraFriendHits::ExtraFriendHits() : BSExtraData(0x44) {}
}   // namespace f4m_1400bccb0

// @f4 0x1400bcd00
namespace f4m_1400bcd00 {
// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Current game time stamp (bss, runtime-initialized).
extern float DAT_145ac7a08;

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

struct AITimeStamp {
    float fTime;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
    void push_back(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            T* p = &static_cast<T*>(this->data)[index];
            if (p) {
                *p = item;
            }
        }
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    uint32_t uiType;
};

class ExtraFriendHits : public BSExtraData {
public:
    void RemoveOldHits();
    void AddHit();

    BSTArray<AITimeStamp, BSTArrayHeapAllocator> Hits;
};

// src: PC_PDB_2019 0x1400bcd00
void ExtraFriendHits::AddHit() {
    ScopedMemoryContext kContext(0x5e);
    RemoveOldHits();
    float fNow = DAT_145ac7a08;
    int iCount = Hits.GetSize();
    if (iCount > 0) {
        AITimeStamp frecentHitTimeStamp = Hits[iCount - 1];
        if (!(fNow - frecentHitTimeStamp.fTime >= 0.5f)) {
            return;
        }
    }
    AITimeStamp ftimeStamp;
    ftimeStamp.fTime = fNow;
    Hits.push_back(ftimeStamp);
}
}   // namespace f4m_1400bcd00
