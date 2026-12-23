// src/f4staging/f4blk_141bb0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141bb2520
namespace f4m_141bb2520 {
uint64_t FUN_141b8f960();
class DispatchInterface141bb2520_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141bb2520(uint64_t arg1, uint64_t arg2)
{
    FUN_141b8f960();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bb2520_2c*>(value2)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141bb2520

// @f4 0x141bb2570
namespace f4m_141bb2570 {
uint64_t FUN_141b8f9f0();
class DispatchInterface141bb2570_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141bb2570(uint64_t arg1, uint64_t arg2)
{
    FUN_141b8f9f0();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bb2570_2c*>(value2)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141bb2570

// @f4 0x141bb25f0
namespace f4m_141bb25f0 {
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t aiOffset);
    virtual uint64_t GetPosition() const;
    virtual void GetBufferInfo(void* arInfo);

    size_t Read(void* pvBuffer, size_t stBytes) {
        const size_t stRead = DoRead(pvBuffer, stBytes);
        m_uiAbsoluteCurrentPos += stRead;
        return stRead;
    }

private:
    virtual size_t DoRead(void* pvBuffer, size_t stBytes);
    virtual size_t DoWrite(const void* pvBuffer, size_t stBytes);

public:
    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream {
public:
    virtual ~NiStream();

    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    void* pUnknown2F0;
    void* pUnknown2F8;
    void* pUnknown300;
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

class NiObject {
public:
    virtual ~NiObject();

    // Unbound callee at 0x141b94a40 (the pack names it NiObject::LinkObject).
    void FUN_141b94a40(NiStream& arStream);

    long m_uiRefCount;
};

class NiBound {
public:
    void LoadBinary(NiStream& arStream);

    float fCenterX;
    float fCenterY;
    float fCenterZ;
    float fRadius;
};

class NiTransform {
public:
    void LoadBinary(NiStream& arStream);

    float m_pEntry[3][3];
    float fTranslateX;
    float fTranslateY;
    float fTranslateZ;
    float fScale;
};

namespace BSSkin {

struct __declspec(align(16)) BoundTransform {
    NiBound Bound;
    NiTransform Transform;
};

}  // namespace BSSkin

template <unsigned int ALIGN>
struct BSTAlignedHeapArrayAllocator {
    class Allocator {
    public:
        void* data;
        uint32_t capacity;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int auiSize);

    struct Range {
        explicit Range(const BSTArray& arArray) {
            pFirst = pLast = nullptr;
            if (arArray.size) {
                pFirst = static_cast<T*>(arArray.data);
                pLast = pFirst + arArray.size;
            }
        }

        T* pFirst;
        T* pLast;
    };
};

namespace BSSkin {

class BoneData : public NiObject {
public:
    virtual void LoadBinary(NiStream& arStream);

    BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator> DataA;
};

}  // namespace BSSkin

// src: PC_PDB_2019 0x141bb25f0
void BSSkin::BoneData::LoadBinary(NiStream& arStream) {
    NiObject::FUN_141b94a40(arStream);
    unsigned int uibones;
    arStream.m_pkIstr->Read(&uibones, sizeof(uibones));
    DataA.SetSize(uibones);
    BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::Range kRange(DataA);
    for (BoundTransform* pIter = kRange.pFirst; pIter != kRange.pLast; ++pIter) {
        pIter->Bound.LoadBinary(arStream);
        pIter->Transform.LoadBinary(arStream);
    }
}
}   // namespace f4m_141bb25f0

// @f4 0x141bb26a0
namespace f4m_141bb26a0 {
void FUN_141b94a50();

void FUN_141bb26a0(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141bb26a0

// @f4 0x141bb26b0
namespace f4m_141bb26b0 {
void FUN_141b94a60();

void FUN_141bb26b0(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141bb26b0

// @f4 0x141bb26c0
namespace f4m_141bb26c0 {
// Writes a skin's bone data (one bounding sphere and bone-to-skin transform per bone) to a stream.

class NiStream;

// A Gamebryo stream over a file or buffer.  src: PC_PDB_2019 (class name)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual size_t DoWrite(const void* buffer, size_t bytes);  // src: reasoned name

    size_t Write(const void* buffer, size_t bytes)
    {
        size_t written = DoWrite(buffer, bytes);
        absoluteCurrentPos += written;
        return written;
    }

    size_t absoluteCurrentPos;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class NiStream {
public:
    virtual ~NiStream();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;

    NiBinaryStream* output;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class NiObject : public NiRefObject {
public:
    // src: PC_PDB_2019 0x141b94a80
    virtual void SaveBinary(NiStream& stream);
};

// src: PC_PDB_2019 (class name)
class NiBound {
public:
    // src: PC_PDB_2019 0x141bb2570
    void SaveBinary(NiStream& stream);

    NiPoint3 center;
    float radius;
};

// A rotation matrix whose rows are padded to four floats.  src: PC_PDB_2019 (class name)
class NiMatrix3 {
public:
    float entry[3][4];
};

// src: PC_PDB_2019 (class name)
class NiTransform {
public:
    // src: PC_PDB_2019 0x141b900c0
    void SaveBinary(NiStream& stream);

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

namespace BSSkin {

// src: PC_PDB_2019 (class name)
class BoneData : public NiObject {
public:
    // One bone's bounds and transform.  src: reasoned name
    struct BoneTransforms {
        NiBound boundingSphere;
        NiTransform boneToSkin;
    };

    void SaveBinary(NiStream& stream);

    // A BSTArray of BoneTransforms.
    class TransformArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    public:
        class iterator {
        public:
            iterator(BoneTransforms* data, uint32_t size, uint32_t index) : current(size == 0 ? 0 : data + index) {}
            BoneTransforms& operator*() const { return *current; }
            iterator& operator++()
            {
                ++current;
                return *this;
            }
            bool operator!=(const iterator& other) const { return current != other.current; }

            BoneTransforms* current;
        };

        iterator begin() { return iterator(static_cast<BoneTransforms*>(data), size, 0); }
        iterator end() { return iterator(static_cast<BoneTransforms*>(data), size, size); }
    };

    TransformArray transforms;
};

// src: PC_PDB_2019 0x141bb26c0
void BoneData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    uint32_t count = transforms.size;
    stream.output->Write(&count, sizeof(count));
    for (auto& bone : transforms) {
        bone.boundingSphere.SaveBinary(stream);
        bone.boneToSkin.SaveBinary(stream);
    }
}

}
}   // namespace f4m_141bb26c0

// @f4 0x141bb2760
namespace f4m_141bb2760 {
void FUN_141b94a90();

void FUN_141bb2760(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_141bb2760

// @f4 0x141bb2770
namespace f4m_141bb2770 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBoneData = 0x3d
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

protected:
    __declspec(nothrow) NiObject();
};

// Constructors of the aligned array's pieces are bound by address in the symbol map.
extern "C" void FUN_141b114f0(void* allocator);
extern "C" void FUN_141b10d00(void* array);

struct BoneDataArray
{
    BoneDataArray()
    {
        FUN_141b114f0(allocatorState);
        FUN_141b10d00(&base);
    }

    unsigned char allocatorState[16];
    BSTArrayBase base;
    unsigned char tail[4];
};

static_assert(sizeof(BoneDataArray) == 24, "layout");

namespace BSSkin
{

class BoneData : public NiObject
{
public:
    static NiObject* CreateObject();

private:
    BoneData() {}

    BoneDataArray DataA;
};

static_assert(sizeof(BoneData) == 40, "layout");

} // namespace BSSkin

// src: PC_PDB_2019 0x141bb2770
NiObject* BSSkin::BoneData::CreateObject()
{
    AutoMemContext context(kBoneData);
    return new BSSkin::BoneData;
}
}   // namespace f4m_141bb2770

// @f4 0x141bb2840
namespace f4m_141bb2840 {
class BSSkinInstance;

bool FUN_141bb3c10(BSSkinInstance* instance, void* description);
BSSkinInstance* FUN_141bb33a0(BSSkinInstance* instance, void* description);

// BSSkin::Instance, virtual function slot 26.
BSSkinInstance* FUN_141bb2840(BSSkinInstance* instance, void* description)
{
    if (FUN_141bb3c10(instance, description))
        return FUN_141bb33a0(instance, description);
    return instance;
}
}   // namespace f4m_141bb2840

// @f4 0x141bb2890
namespace f4m_141bb2890 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& ptr)
    {
        return operator=(ptr.m_pObject);
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
};

class NiAVObject;
class NiPoint3A;
class NiCloningProcess;

class NiObject : public NiRefObject
{
public:
    void CopyMembers(NiObject* apDest, NiCloningProcess& arProcess);
};

namespace BSSkin
{
    // The bone bounds and transforms, a BSTArray<BoundTransform> on a 16-byte aligned heap allocator. Its
    // allocator's type name cannot be declared here, so SetSize is called through its placeholder.
    class BoundTransformArray
    {
    public:
        bool FUN_141bb5230(unsigned int auiSize);  // BSTArray<BSSkin::BoundTransform, ...>::SetSize

        void* data;
        unsigned int capacity;
        unsigned int size;
    };

    class BoneData : public NiRefObject
    {
    public:
        BoundTransformArray TransformsA;
    };

    class Instance : public NiObject
    {
    public:
        void CopyMembers(Instance* apDest, NiCloningProcess& arProcess);
        void SetScales(const NiPoint3A* apScales, unsigned int auiCount);

        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;
        NiPointer<BoneData> spBoneData;
        const NiAVObject* pRootParent;
        NiPoint3A* pScaleA;
        BSSpinLock ProcessingBonesLock;
        NiTransform kPivotOriginOffset;
    };
}

// src: PC_PDB_2019 0x141bb2890
void BSSkin::Instance::CopyMembers(Instance* apDest, NiCloningProcess& arProcess)
{
    NiObject::CopyMembers(apDest, arProcess);

    apDest->spBoneData = spBoneData;

    unsigned int uiBones = BoneTransA.size;
    apDest->BoneA.SetSize(uiBones);
    apDest->BoneTransA.SetSize(uiBones);
    if (apDest->spBoneData.m_pObject)
        apDest->spBoneData.m_pObject->TransformsA.FUN_141bb5230(uiBones);

    apDest->kPivotOriginOffset = kPivotOriginOffset;

    if (pScaleA)
        apDest->SetScales(pScaleA, BoneTransA.size);
}
}   // namespace f4m_141bb2890

// @f4 0x141bb29f0
namespace f4m_141bb29f0 {
// Forward declarations
class NiStream;
class NiTransform;
class NiPoint3A;

// Callees
void FUN_141b94a40(void* pThis, NiStream& arStream); // NiObject::LoadBinary
unsigned int FUN_141bb9fe0(NiStream& arStream); // NiStream::ReadLinkID
void FUN_141b90070(NiTransform* pkTransform, NiStream& arStream); // NiTransform::LoadBinary
unsigned int FUN_141bba070(NiStream& arStream); // NiStream::ReadMultipleLinkIDs
void FUN_141bb5110(void* pkArray, unsigned int uiSize); // BSTArray::SetSize
void FUN_141bb51a0(void* pkArray, unsigned int uiSize); // BSTArray::SetSize
void FUN_141bb5230(void* pkArray, unsigned int uiSize); // BSTArray::SetSize
void* FUN_141b0f450(void* cbuffer, void* pInitFence); // MemoryManager::UpdateInitState
void* FUN_141b0efd0(void* cbuffer, unsigned __int64 size, unsigned int alignment, bool alignmentRequired); // MemoryManager::Allocate
void FUN_141b8f960(NiPoint3A* pkPoint, NiStream& arStream); // NiPoint3::LoadBinary

extern "C" const float DAT_142c48d60;
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

struct BSStreamHeader {
    unsigned int uiVersion; // offset 0 (0x8 in NiStream)
};

struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned int uiBytes); // slot 5 (offset 0x28)
    unsigned __int64 m_uiAbsoluteCurrentPos; // offset 8
};

class NiStream {
public:
    void** __vftable; // 0
    BSStreamHeader m_BSStreamHeader; // offset 8
    char padC[0x398 - 0xC];
    NiBinaryStream* m_pkIstr; // offset 0x398 (920)
};

class NiTransform {
public:
    char pad0[0x3c];
    float m_fScale; // 0x3c
};

class NiPoint3A {
public:
    void* operator new[](size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
    }
    float x, y, z;
    unsigned int pad;
};

namespace BSSkin {
struct BoneData {
    char pad0[0x10];
    BSTArrayBase DataA; // 0x10
};

class Instance {
public:
    virtual void LoadBinary(NiStream& arStream); // src: PC_PDB_2019 0x141bb29f0

    char pad8[8]; // 0x08
    char BoneA[0x18]; // 0x10
    char BoneTransA[0x18]; // 0x28
    BoneData* spBoneData; // 0x40
    void* pRootParent; // 0x48
    NiPoint3A* pScaleA; // 0x50
};
}

// BSSkin::Instance::LoadBinary // src: PC_PDB_2019 0x141bb29f0
void BSSkin::Instance::LoadBinary(NiStream& arStream)
{
    FUN_141b94a40(this, arStream);
    FUN_141bb9fe0(arStream);
    FUN_141bb9fe0(arStream);

    if (arStream.m_BSStreamHeader.uiVersion < 0x71) {
        NiTransform rootParentToSkin;
        rootParentToSkin.m_fScale = DAT_142c48d60;
        FUN_141b90070(&rootParentToSkin, arStream);
    }

    unsigned int multipleLinkIDs = FUN_141bba070(arStream);
    FUN_141bb5110(&this->BoneA, multipleLinkIDs);
    FUN_141bb51a0(&this->BoneTransA, multipleLinkIDs);

    BoneData* pBoneData = this->spBoneData;
    if (pBoneData != nullptr) {
        FUN_141bb5230(&pBoneData->DataA, multipleLinkIDs);
    }

    if (arStream.m_BSStreamHeader.uiVersion >= 0x79) {
        NiBinaryStream* istr = arStream.m_pkIstr;
        unsigned int uiscales = 0;
        istr->m_uiAbsoluteCurrentPos += istr->DoRead(&uiscales, sizeof(uiscales));
        if (uiscales != 0) {
            this->pScaleA = new NiPoint3A[uiscales];
            for (unsigned int i = 0; i < uiscales; ++i) {
                FUN_141b8f960(&this->pScaleA[i], arStream);
            }
        }
    }
}
}   // namespace f4m_141bb29f0

// @f4 0x141bb2b40
namespace f4m_141bb2b40 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator cbegin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator cend() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: Gamebryo (NiObject)
class NiObject : public NiRefObject
{
};

class NiTransform;

// src: PC_PDB_2019 (NiAVObject: its world transform at 0x70)
class NiAVObject : public NiObject
{
public:
    char cData10[0x70 - 0x10];
    char cWorld[0x34];   // NiTransform at 0x70

    NiTransform* GetWorldTransform() { return reinterpret_cast<NiTransform*>(cWorld); }
};

// src: Gamebryo (NiStream)
class NiStream
{
public:
    NiObject* GetObjectFromLinkID();
    unsigned int GetNumberOfLinkIDs();
};

namespace BSSkin
{
    // src: PC_PDB_2019 (BSSkin::BoneData)
    class BoneData : public NiObject
    {
    };

    // src: PC_PDB_2019 (BSSkin::Instance: the bones at 0x10, their world transforms at 0x28, the bone data at 0x40 and the
    // skeleton root at 0x48)
    class Instance : public NiObject
    {
    public:
        virtual void LinkObject(NiStream& arStream);

        void FUN_141b94a50(NiStream& arStream);   // NiObject::LinkObject

        BSTArray<NiAVObject*> Bones;                   // 0x10
        BSTArray<NiTransform*> BoneWorldTransforms;    // 0x28
        NiPointer<BoneData> spBoneData;                // 0x40
        NiAVObject* pRootParent;                       // 0x48
    };

    // Resolves the stream links: the skeleton root, the bone data and each bone, then caches the bones' world transforms.
    // src: PC_PDB_2019 0x141bb2b40
    void Instance::LinkObject(NiStream& arStream)
    {
        FUN_141b94a50(arStream);
        pRootParent = static_cast<NiAVObject*>(arStream.GetObjectFromLinkID());
        spBoneData = static_cast<BoneData*>(arStream.GetObjectFromLinkID());
        arStream.GetNumberOfLinkIDs();
        for (NiAVObject **ppBone = Bones.begin(), **ppEnd = Bones.end(); ppBone != ppEnd; ++ppBone)
            *ppBone = static_cast<NiAVObject*>(arStream.GetObjectFromLinkID());
        uint32_t uiIndex = 0;
        for (BSTArray<NiAVObject*>::const_iterator it = Bones.cbegin(), itEnd = Bones.cend(); it != itEnd; ++it)
        {
            BoneWorldTransforms[uiIndex] = *it ? (*it)->GetWorldTransform() : 0;
            ++uiIndex;
        }
    }
}
}   // namespace f4m_141bb2b40

// @f4 0x141bb2c50
namespace f4m_141bb2c50 {
class Child_141bb2c50
{
public:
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Visit(void* context);      // slot 29
};

bool FUN_141b94a60(void* self);

struct Instance_141bb2c50
{
    char pad00[0x10];
    Child_141bb2c50** data;         // 0x10
    uint32_t capacity;              // 0x18
    uint32_t pad1c;
    uint32_t size;                  // 0x20
    char pad24[0x1c];
    Child_141bb2c50* child40;       // 0x40
    Child_141bb2c50* child48;       // 0x48

    Child_141bb2c50** begin() { return size == 0 ? 0 : data; }
    Child_141bb2c50** end() { return size == 0 ? 0 : data + size; }
};

bool FUN_141bb2c50(Instance_141bb2c50* self, void* context)
{
    if (!FUN_141b94a60(self))
        return false;
    if (self->child48)
        self->child48->Visit(context);
    self->child40->Visit(context);
    Child_141bb2c50** it = self->begin();
    Child_141bb2c50** last = self->end();
    for (; it != last; ++it)
    {
        if (*it)
            (*it)->Visit(context);
    }
    return true;
}
}   // namespace f4m_141bb2c50

// @f4 0x141bb2d00
namespace f4m_141bb2d00 {
class SaveStream {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t Write(const void* buffer, uint64_t size);

    uint64_t position;
};

class SaveObject;

class Saver {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void WriteObject(SaveObject* object);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    SaveStream* stream;  // 3A0
};

struct Entry {
    uint64_t unk00;
    uint64_t unk08;
};

void FUN_141b94a80(void* object, Saver* saver);
void FUN_141b8f9f0(Entry* entry, Saver* saver);

struct ObjectIterator {
    SaveObject** ptr;

    ObjectIterator(SaveObject** p) : ptr(p) {}
    SaveObject* operator*() const { return *ptr; }
    ObjectIterator& operator++() { ++ptr; return *this; }
    bool operator!=(const ObjectIterator& other) const { return ptr != other.ptr; }
};

struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ObjectIterator begin() { return base.size == 0 ? 0 : (SaveObject**)allocator.data; }
    ObjectIterator end() { return base.size == 0 ? 0 : (SaveObject**)allocator.data + base.size; }
};

struct SaveNode {
    uint64_t unk00;
    uint64_t unk08;
    ObjectArray children;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t entryCount;
    uint32_t unk3c;
    SaveObject* first;
    SaveObject* second;
    Entry* entries;

};

// Writes the base data, the two linked objects, the child objects and the entries.
void FUN_141bb2d00(SaveNode* node, Saver* saver)
{
    FUN_141b94a80(node, saver);
    saver->WriteObject(node->second);
    saver->WriteObject(node->first);

    uint32_t count = node->entryCount;
    SaveStream* stream = saver->stream;
    stream->position += stream->Write(&count, 4);

    for (SaveObject* object : node->children)
        saver->WriteObject(object);

    Entry* list = node->entries;
    uint32_t written = list ? count : 0;
    stream = saver->stream;
    stream->position += stream->Write(&written, 4);
    if (written) {
        for (uint32_t i = 0; i < written; ++i)
            FUN_141b8f9f0(&list[i], saver);
    }
}
}   // namespace f4m_141bb2d00

// @f4 0x141bb2e10
namespace f4m_141bb2e10 {
void FUN_141b94a90();

void FUN_141bb2e10(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_141bb2e10

// @f4 0x141bb2f80
namespace f4m_141bb2f80 {
extern volatile long DAT_145c08e70;   // live NiRefObject count
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state) throw();
void FUN_141b0f2e0(void* manager, void* memory, bool aligned) throw();
void FUN_141b3d950(void* handle) throw();

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class SkinArray : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~SkinArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&DAT_145c08e70); }

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    volatile long refCount;   // 0x08
};

class RefCounted_141bb2f80
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    long refCount;
};

struct SharedRef_141bb2f80
{
    ~SharedRef_141bb2f80() throw()
    {
        RefCounted_141bb2f80* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }

    RefCounted_141bb2f80* object;
};

namespace BSSkin
{
// src: RTTI (class name)
class Instance : public NiRefObject
{
public:
    virtual ~Instance() throw();

    SkinArray<void*> nodes;             // 0x10
    SkinArray<void*> transforms;        // 0x28
    SharedRef_141bb2f80 skinData;       // 0x40
    void* unknown48;                    // 0x48
    void* buffer;                       // 0x50
    char unknown58[0x48];               // 0x58
    void* handleA;                      // 0xa0
    void* handleB;                      // 0xa8
};
}

BSSkin::Instance::~Instance() throw()
{
    void* memory = buffer;
    if (memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
        buffer = 0;
    }
    FUN_141b3d950(handleA);
    FUN_141b3d950(handleB);
}
}   // namespace f4m_141bb2f80
