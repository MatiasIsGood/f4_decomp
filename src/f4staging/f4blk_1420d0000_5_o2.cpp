// src/f4staging/f4blk_1420d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420d5b90
namespace f4m_1420d5b90 {
bool* FUN_1420d5b90(void* self, bool* obj)
{
    *obj = true;
    return obj;
}
}   // namespace f4m_1420d5b90

// @f4 0x1420d5ba0
namespace f4m_1420d5ba0 {
void FUN_142083be0();

void FUN_1420d5ba0(void)
{
    FUN_142083be0();
    return;
}
}   // namespace f4m_1420d5ba0

// @f4 0x1420d5bb0
namespace f4m_1420d5bb0 {
extern "C" void FUN_142069680(void*);
extern "C" void FUN_142083be0(void*);
extern "C" void FUN_142084af0(void*);
extern "C" void FUN_1420c6890(void*);
extern "C" void FUN_1420cb980(void*, void*, int);
extern "C" void FUN_1420da740(void*);
extern "C" void FUN_1420fea70(void*);
extern "C" void FUN_14210ecb0(void*);
extern "C" unsigned __int64 DAT_146577eb0;

namespace Scaleform {

template <class T>
class Ptr {
public:
    Ptr& operator=(T* p) {
        if (p) {}
        if (pObject) FUN_14210ecb0(pObject);
        pObject = p;
        return *this;
    }
    T* pObject;
};

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
    void* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
};

namespace GFx {
class InteractiveObject {};

namespace AS3 {

struct MovieDefRootNode {
    char padding[0x10];
    MovieDefRootNode* pNext;
    char arrayPadding[0x28];
    char abcFiles[8];
};

struct MovieImpl {
    char initialPadding[0x68];
    struct {
        struct {
            char Policy;
        } Data;
    } MovieLevels;
    char padding[0x0F];
    struct {
        struct {
            MovieDefRootNode* pNext;
        } Root;
    } RootMovieDefNodes;
};

struct WeakProxyLayout {
    int RefCount;
};

struct ValueLayout {
    void SetUndefined() {
        unsigned int flags = Flags;
        if (static_cast<int>(flags & 0x1F) > 9) {
            if (((unsigned char)(flags >> 9) & 1) != 0) {
                WeakProxyLayout* pWeakProxy = Bonus.pWeakProxy;
                if (--pWeakProxy->RefCount == 0)
                    (*reinterpret_cast<void (***)(void*, void*)>(DAT_146577eb0))[12](reinterpret_cast<void*>(DAT_146577eb0), pWeakProxy);
                Flags &= 0xFFFFFDE0u;
                Bonus.pWeakProxy = 0;
                objectValue = 0;
                reserved = 0;
            } else {
                FUN_1420c6890(this);
            }
        }
        Flags &= 0xFFFFFFE0u;
    }
    unsigned int Flags;
    unsigned int padding;
    union {
        WeakProxyLayout* pWeakProxy;
        void* stringValue;
    } Bonus;
    void* objectValue;
    void* reserved;
};

struct StageLayout {
};

struct ASVMLayout {
    virtual void Destroy(int) = 0;
};

struct MovieRootBaseLayout {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void ForceCollect(unsigned int) = 0;
    char basePadding[8];
    MovieImpl* pMovieImpl;
    char trailingBasePadding[0x10];
};

struct FlashUILayout {
    char data[0x10];
};

struct KeyboardListenerLayout {
    char data[8];
};

struct MemoryHeapLayout {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Free(void*) = 0;
};

struct MovieRoot : MovieRootBaseLayout, FlashUILayout, KeyboardListenerLayout {
    struct AutoVM {
        ASVMLayout* pObject;
        bool Owner;
        char padding[7];
    };

    struct MouseState {
        struct {
            ArrayDataBase<Ptr<InteractiveObject>, AllocatorLH<Ptr<InteractiveObject>, 323>, ArrayDefaultPolicy> Data;
        } RolloverStack;
        Ptr<InteractiveObject> LastMouseOverObj;

        void Clear() {
            RolloverStack.Data.ResizeNoConstruct(this, 0);
            if (LastMouseOverObj.pObject != nullptr)
                FUN_14210ecb0(LastMouseOverObj.pObject);
            LastMouseOverObj.pObject = nullptr;
        }
    };

    void* MemContext;
    AutoVM pAVM;
    ValueLayout ExternalIntfRetVal;
    unsigned int NumAdvancesSinceCollection;
    unsigned int LastCollectionFrame;
    void* pInvokeAliases;
    char ActionQueue[0xC8];
    char mEventChains[8];
    Ptr<StageLayout> pStage;
    char BuiltinsMgr[0x218];
    unsigned int ASFramesToExecute;
    char padding2[4];
    MouseState mMouseState[1];

    virtual void Shutdown();
};

// src: PC_PDB_2019 0x1420d5bb0
void MovieRoot::Shutdown()
{
    FUN_1420fea70(pMovieImpl);
    FUN_142084af0(&ActionQueue);

    pStage = nullptr;
    ForceCollect(2u);

    if (this->pInvokeAliases != nullptr) {
        void* aliases = this->pInvokeAliases;
        FUN_142069680(aliases);
        reinterpret_cast<MemoryHeapLayout*>(DAT_146577eb0)->Free(aliases);
    }
    this->pInvokeAliases = nullptr;

    ExternalIntfRetVal.SetUndefined();

    FUN_142083be0(&mEventChains);
    mMouseState[0].Clear();

    MovieDefRootNode* node = pMovieImpl->RootMovieDefNodes.Root.pNext;
    for (;;) {
        char* policyAddress = reinterpret_cast<char*>(&pMovieImpl->MovieLevels.Data.Policy) + 8;
        MovieDefRootNode* end;
        if (policyAddress != nullptr)
            end = reinterpret_cast<MovieDefRootNode*>(policyAddress - 8);
        else
            end = nullptr;
        if (node == end)
            break;
        FUN_1420cb980(node->abcFiles, node->abcFiles, 0);
        node = node->pNext;
    }

    ForceCollect(2u);
    FUN_1420da740(pAVM.pObject);
    ForceCollect(2u);
    ASVMLayout* pAVMObject = pAVM.pObject;
    if (pAVMObject != nullptr) {
        if (pAVM.Owner) {
            pAVM.Owner = false;
            pAVMObject->Destroy(1);
        }
        pAVM.pObject = nullptr;
    }
    pAVM.Owner = false;
}

}
}
}
}   // namespace f4m_1420d5bb0

// @f4 0x1420d5ee0
namespace f4m_1420d5ee0 {
extern void FUN_1420c1bb0(uint64_t);

void FUN_1420d5ee0(int64_t argument1,uint64_t *argument2,uint64_t argument3)
{
  if (*argument2 < *(uint64_t *)(argument1 + 0x50)) {
    FUN_1420c1bb0((uint64_t)(argument1 + 0x68));
    *(uint64_t *)(*(int64_t *)(argument1 + 200) + *argument2 * 8) =
         *(uint64_t *)(*(int64_t *)(argument1 + 0x28) + 0x10);
    *argument2 = argument3;
    return;
  }
  *argument2 = argument3;
  return;
}
}   // namespace f4m_1420d5ee0

// @f4 0x1420d5fa0
namespace f4m_1420d5fa0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class MovieImpl
{
public:
    uint8_t unknown000[0x250];
    uint64_t time;
};

namespace AS3 {

class IntervalTimer
{
public:
    uint8_t unknown000[0x58];
    uint32_t interval;
    uint8_t unknown05c[4];
    uint64_t startTime;
};

}
}
}

void FUN_1420d5fa0(Scaleform::GFx::AS3::IntervalTimer* object, Scaleform::GFx::MovieImpl* movie)
{
    object->startTime = object->interval + movie->time;
}
}   // namespace f4m_1420d5fa0

// @f4 0x1420d5fb0
namespace f4m_1420d5fb0 {
namespace Scaleform {

struct ArrayDefaultPolicy {
  unsigned __int64 Capacity;
};

struct ArrayDataBase_unsigned_char {
  unsigned char *Data;
  unsigned __int64 Size;
  ArrayDefaultPolicy Policy;
};

struct Array_unsigned_char {
  ArrayDataBase_unsigned_char Data;
};

namespace Render {

enum ShapeDataFloatStatus {
  Status_Clean = 0x0,
  Status_StartLayer = 0x1,
  Status_StartPath = 0x2,
  Status_MoveTo = 0x3,
  Status_EdgeTo = 0x4,
  Status_EndPath = 0x5,
  Status_EndShape = 0x6,
};

struct __declspec(align(8)) ShapeDataFloatTempl_unsigned_char {
  void *__vftable;
  int RefCount;
  char pad10[4];
  ShapeDataFloatStatus Status;
  char pad14[4];
  char Fills[24];
  char Strokes[24];
  Array_unsigned_char *Data;
  unsigned int StartingPos;
  float StartX;
  float StartY;
  float LastX;
  float LastY;
  char pad64[8];

  void StartLayer(void);
};

}
}

extern "C" void __fastcall FUN_1420c7c80(
  Scaleform::ArrayDataBase_unsigned_char *arrayData,
  Scaleform::Array_unsigned_char *allocator,
  unsigned __int64 newSize);

void Scaleform::Render::ShapeDataFloatTempl_unsigned_char::StartLayer(
  void)  // src: PC_PDB_2019 0x1420d5fb0
{
  unsigned __int64 newSize = this->Data->Data.Size;
  Scaleform::Array_unsigned_char *data = this->Data;
  ++newSize;

  if (newSize < data->Data.Size) {
    if (newSize < (data->Data.Policy.Capacity >> 1)) {
      FUN_1420c7c80(&data->Data, data, newSize);
    }
  } else if (newSize > data->Data.Policy.Capacity) {
    FUN_1420c7c80(&data->Data, data, newSize + (newSize >> 2));
  }

  unsigned char *p = data->Data.Data;
  data->Data.Size = newSize;
  unsigned char *last = &p[newSize - 1];
  if (last != nullptr) {
    *last = 0;
  }

  this->Status = Scaleform::Render::Status_StartLayer;
}
}   // namespace f4m_1420d5fb0
