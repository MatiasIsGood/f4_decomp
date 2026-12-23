// src/f4staging/f4blk_142090000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14209a680
namespace f4m_14209a680 {
namespace Scaleform {

struct MemoryHeap
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Free(void* pMem);   // slot 0x60 (placeholders above are unused slots)
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap
typedef unsigned __int64 UPInt;

namespace GFx {

struct ASStringManager;

struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    uint64_t         uiUnknown10;   // meaning unknown
    uint64_t         uiUnknown18;   // meaning unknown
    uint32_t         Size;
};

struct ASStringManager
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    ASStringNode EmptyStringNode;   // shared empty-string node, at 0x68
};

struct ASConstString
{
    ASStringNode* pNode;
};

struct ASString : ASConstString
{
};

namespace AS3 {

namespace Instances { namespace fl_external {
struct ExtensionContext
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    ASString ExtensionID;
    ASString ContextType;
};
} }

} // namespace AS3
} // namespace GFx

// Reduced form of the Scaleform SDK array templates (Kernel/SF_Array.h).
struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template<class T>
struct ArrayDataLH
{
    void Reserve(UPInt newCapacity)
    {
        if (newCapacity == 0) {
            if (Data) {
                DAT_146577eb0->Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
    }

    void Resize(UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(newSize);
        }
        Size = newSize;
    }

    T*                 Data;
    UPInt              Size;
    ArrayDefaultPolicy Policy;
};

template<class T>
struct ArrayLH
{
    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
    void Clear() { Data.Resize(0); }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1) {
            Clear();
        } else {
            memmove(Data.Data + index, Data.Data + index + 1, sizeof(T) * (Data.Size - 1 - index));
            --Data.Size;
        }
    }

    ArrayDataLH<T> Data;
};

template<class C>
struct AutoPtr
{
    C*   GetPtr() const     { return pObject; }
    C*   operator->() const { return pObject; }
    C&   operator*() const  { return *pObject; }

    C*   pObject;
    bool Owner;
};

namespace GFx {
namespace AS3 {

namespace Instances { namespace fl_sensors {
struct Accelerometer;
struct Geolocation;
} }

struct MovieRoot
{
    // Bases ASMovieRootBase, FlashUI, KeyboardState::IListener and the members MemContext .. Flags
    // (pdb offsets 0x40 .. 0x470); none of them is used here.
    uint8_t Base[0x478];
    AutoPtr<ArrayLH<Instances::fl_sensors::Accelerometer*> >         AccelerometerArray;
    AutoPtr<ArrayLH<Instances::fl_sensors::Geolocation*> >           GeolocationArray;
    AutoPtr<ArrayLH<Instances::fl_external::ExtensionContext*> >     ExtensionContextArray;

    unsigned __int64 FindExtensionContexts(ASString const& extensionID, ASString const& contextType);
};

} } }


// src: PC_PDB_2019 0x14209a680
unsigned __int64 Scaleform::GFx::AS3::MovieRoot::FindExtensionContexts(Scaleform::GFx::ASString const& extensionID, Scaleform::GFx::ASString const& contextType)
{
    if (ExtensionContextArray.GetPtr()) {
        for (__int64 i = (__int64)ExtensionContextArray->GetSize() - 1; i >= 0; i--) {
            Instances::fl_external::ExtensionContext* ctx = (*ExtensionContextArray)[i];
            if (!ctx) {
                ExtensionContextArray->RemoveAt(i);
            } else if (extensionID.pNode == ctx->ExtensionID.pNode) {
                ASStringNode* node = ctx->ContextType.pNode;
                if (contextType.pNode == node)
                    return i;
                if (contextType.pNode->Size == 0 && node == &node->pManager->EmptyStringNode)
                    return i;
            }
        }
    }
    return (unsigned __int64)-1;
}
}   // namespace f4m_14209a680
