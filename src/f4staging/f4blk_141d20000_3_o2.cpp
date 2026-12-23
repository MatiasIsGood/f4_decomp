// src/f4staging/f4blk_141d20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <DirectXMath.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include "NiPoint2.h"

// @f4 0x141d23130
namespace f4m_141d23130 {
namespace BSGraphics {

struct Matrix4 {
    Matrix4& operator=(const Matrix4& m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; return *this; }
    __m128 r[4];
};

struct ViewData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    Matrix4 ViewProjMat;                     // 110
    Matrix4 ViewProjMatrixUnjittered;        // 150
    Matrix4 PreviousViewProjMatrixUnjittered;   // 190
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
};

struct CameraStateData {
    ViewData CamViewData;          // 000
    NiPoint3 PosAdjust;            // 210
    NiPoint3 CurrentPosAdjust;     // 21c
    NiPoint3 PreviousPosAdjust;    // 228
    const void* pReferenceCamera;  // 238
    bool UseJitter;                // 240
};

class State {
public:
    void UpdatePreviousFrameCameraData(CameraStateData& arCameraStateData);
};

}

// src: PC_PDB_2019 0x141d23130
void BSGraphics::State::UpdatePreviousFrameCameraData(CameraStateData& arCameraStateData) {
    arCameraStateData.CamViewData.PreviousViewProjMatrixUnjittered = arCameraStateData.CamViewData.ViewProjMatrixUnjittered;
    arCameraStateData.CamViewData.ViewProjMatrixUnjittered = arCameraStateData.CamViewData.ViewProjMat;
    arCameraStateData.PreviousPosAdjust = arCameraStateData.CurrentPosAdjust;
    arCameraStateData.CurrentPosAdjust = arCameraStateData.PosAdjust;
}
}   // namespace f4m_141d23130

// @f4 0x141d231f0
namespace f4m_141d231f0 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : current(item) {}
    T* get() const { return current; }
private:
    T* current;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin();
    BSTArrayIterator<T> end();
};

class NiCamera;
namespace BSGraphics {
    struct __declspec(align(16)) CameraStateData {
        unsigned char unk000[0x238];
        const NiCamera* pReferenceCamera;
        bool UseJitter;
    };
    class State {
    private:
        CameraStateData* FindCameraStateData(const NiCamera* apCamera, bool aAddJitter);
        unsigned char unk000[0x140];
        BSTArray<CameraStateData, BSTArrayHeapAllocator> kCameraDataCacheA;
    };
}

// src: PC_PDB_2019 0x141d231f0
BSGraphics::CameraStateData* BSGraphics::State::FindCameraStateData(const NiCamera* apCamera, bool aAddJitter)
{
    const auto first = kCameraDataCacheA.begin();
    const auto end = kCameraDataCacheA.end();
    auto current = first.get();
    const auto last = end.get();
    for (; current != last; ++current) {
        CameraStateData& data = *current;
        if (data.pReferenceCamera == apCamera && data.UseJitter == aAddJitter)
            return &data;
    }
    return 0;
}
}   // namespace f4m_141d231f0

// @f4 0x141d23290
namespace f4m_141d23290 {
void FUN_141d23130(void* target);

int32_t FUN_141d23290(void** owner)
{
    FUN_141d23130(*owner);
    return true;
}
}   // namespace f4m_141d23290

// @f4 0x141d23310
namespace f4m_141d23310 {
// Creates a small texture filled with a solid colour, random grey noise or caller-supplied values.

// src: PC_PDB_2019
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41d40
    BSFixedString(const char* text);
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019
class MemoryManager
{
public:
    // src: PC_PDB_2019
    class AutoScrapBuffer
    {
    public:
        // src: PC_PDB_2019 0x141b0ecc0
        AutoScrapBuffer(size_t size, size_t alignment);
        // src: PC_PDB_2019 0x141b0ed40
        ~AutoScrapBuffer();

        void* data;
    };
};

// src: PC_PDB_2019
namespace BSRandom
{
    // src: PC_PDB_2019 0x141b12d20
    uint32_t UnsignedInt(uint32_t low, uint32_t high);
}

// src: PC_PDB_2019
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
        {
            DeleteThis();
        }
    }

    long refCount;
};

// src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other)
        {
            if (other)
            {
                other->IncRefCount();
            }
            object = other;
            if (old)
            {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

class NiTexture;

// src: PC_PDB_2019
namespace BSGraphics
{
    class Texture;

    // src: PC_PDB_2019
    enum Usage
    {
        USAGE_DEFAULT = 0
    };

    // src: PC_PDB_2019
    enum Format
    {
        FORMAT_1C = 0x1C
    };

    // src: PC_PDB_2019
    class Renderer
    {
    public:
        // src: PC_PDB_2019 0x141d0ee30
        Texture* CreateTextureFromBuffer(uint32_t width, uint32_t height, char* buffer, bool unk4, bool unk5, Usage usage,
                                         Format format, bool unk8);
    };

    // src: PC_PDB_2019
    enum CreateDefaultTextureMode
    {
        CREATE_DEFAULT_TEXTURE_MODE_SOLID = 0,
        CREATE_DEFAULT_TEXTURE_MODE_RANDOM = 1,
        CREATE_DEFAULT_TEXTURE_MODE_VALUES = 2
    };

    void CreateDefaultTexture(NiPointer<NiTexture>& texture, const char* name, uint32_t width, uint32_t height,
                              CreateDefaultTextureMode mode, uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha,
                              uint32_t* values);
}

extern BSGraphics::Renderer DAT_1461e0900;

// src: PC_PDB_2019
class NiTexture : public NiRefObject
{
public:
    // src: PC_PDB_2019 0x141ba5220
    static NiTexture* CreateEmpty(const BSFixedString& name, bool unk2, bool unk3);

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    BSGraphics::Texture* rendererTexture;
};

// src: PC_PDB_2019 0x141d23310
void BSGraphics::CreateDefaultTexture(NiPointer<NiTexture>& texture, const char* name, uint32_t width, uint32_t height,
                                      CreateDefaultTextureMode mode, uint32_t red, uint32_t green, uint32_t blue,
                                      uint32_t alpha, uint32_t* values)
{
    NiTexture* newTexture = NiTexture::CreateEmpty(BSFixedString(name), false, false);
    MemoryManager::AutoScrapBuffer buffer(width * height * 4, 8);
    uint8_t* pixel = static_cast<uint8_t*>(buffer.data);
    for (uint32_t y = 0; y < height; ++y)
    {
        for (uint32_t x = 0; x < width; ++x)
        {
            if (mode == CREATE_DEFAULT_TEXTURE_MODE_RANDOM)
            {
                red = green = blue = alpha = BSRandom::UnsignedInt(0, 256);
            }
            else if (mode == CREATE_DEFAULT_TEXTURE_MODE_VALUES)
            {
                red = green = blue = alpha = values[y * width + x];
            }
            pixel[0] = (uint8_t)red;
            pixel[1] = (uint8_t)green;
            pixel[2] = (uint8_t)blue;
            pixel[3] = (uint8_t)alpha;
            pixel += 4;
        }
    }
    newTexture->rendererTexture = DAT_1461e0900.CreateTextureFromBuffer(width, height, static_cast<char*>(buffer.data),
                                                                        false, false, USAGE_DEFAULT, FORMAT_1C, false);
    texture = newTexture;
}
}   // namespace f4m_141d23310

// @f4 0x141d234a0
namespace f4m_141d234a0 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : current(item) {}
    T& operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
private:
    T* current;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin();
    BSTArrayIterator<T> end();
    template<class F> BSContainer::ForEachResult ForEach(const F& functor);
};

class NiCamera;
namespace BSGraphics {
    struct __declspec(align(16)) CameraStateData {
        unsigned char unk000[0x238];
        const NiCamera* pReferenceCamera;
        bool UseJitter;
    };
}

struct FindCameraState {
    const NiCamera* const& camera;
    const bool& addJitter;
    BSGraphics::CameraStateData*& found;

    BSContainer::ForEachResult operator()(BSGraphics::CameraStateData& data) const
    {
        if (data.pReferenceCamera == camera && data.UseJitter == addJitter) {
            found = &data;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x141d234a0
template<class T, class Allocator>
template<class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor)
{
    auto& range = *this;
    const auto first = range.begin();
    const auto last = range.end();
    for (auto item = first; item != last; ++item) {
        if (functor(*item) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}





template BSContainer::ForEachResult BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::ForEach(const FindCameraState&);
}   // namespace f4m_141d234a0

// @f4 0x141d23530
namespace f4m_141d23530 {
class NiCamera;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace BSGraphics {
typedef DirectX::XMMATRIX CameraMatrix;

struct CameraStateData
{
    unsigned char RenderTransforms[0x110];
    CameraMatrix ViewProjection;
    CameraMatrix PreviousViewProjection;
    CameraMatrix OlderViewProjection;
    unsigned char FrustumState[0x40];
    NiPoint3 Position;
    NiPoint3 PreviousPosition;
    NiPoint3 OlderPosition;
    const NiCamera* pCamera;
    bool bJittered;
};
}

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* item) : pItem(item) {}
    bool operator!=(const BSTArrayIterator& other) const { return pItem != other.pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }

private:
    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __declspec(noalias) BSTArrayIterator<T> begin();
    __declspec(noalias) BSTArrayIterator<T> end();

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct AdvanceCameraHistory
{
    void operator()(BSGraphics::CameraStateData& camera) const
    {
        camera.OlderViewProjection = camera.PreviousViewProjection;
        camera.PreviousViewProjection = camera.ViewProjection;
        // Q14: Copy the position components in order to retain the original loop cursor.
        camera.OlderPosition.x = camera.PreviousPosition.x;
        camera.OlderPosition.y = camera.PreviousPosition.y;
        camera.OlderPosition.z = camera.PreviousPosition.z;
        camera.PreviousPosition.x = camera.Position.x;
        camera.PreviousPosition.y = camera.Position.y;
        camera.PreviousPosition.z = camera.Position.z;
    }
};

// src: PC_PDB_2019 0x141d23530
template <>
template <>
BSContainer::ForEachResult BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::ForEach(
    const AdvanceCameraHistory& functor)
{
    for (BSGraphics::CameraStateData& camera : *this)
        functor(camera);

    return BSContainer::kContinue;
}
}   // namespace f4m_141d23530

// @f4 0x141d23650
namespace f4m_141d23650 {
struct BSTArrayHeapAllocator_FUN_141b10fd0 : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocator_FUN_141b10fd0();
    ~BSTArrayHeapAllocator_FUN_141b10fd0();
};

struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00();
};

namespace BSGraphics
{
    struct CameraStateData;
}

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray();
};

// src: PC_PDB_2019 0x141d23650
template <>
BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::BSTArray()
{
}
}   // namespace f4m_141d23650

// @f4 0x141d236d0
namespace f4m_141d236d0 {
// src: PC_PDB_2019 0x141d236d0


// BSTArray<T, BSTArrayHeapAllocator>::~BSTArray(): free the heap block (clearing the element
// count), destroy the shared element-count base, then destroy the allocator base.

void FUN_141b111f0(void* apAllocator);   // BSTArrayHeapAllocator::Deallocate
void FUN_141b10fc0(void* apBase);        // BSTArrayBase destructor
void FUN_141b11250(void* apAllocator);   // BSTArrayHeapAllocator destructor

struct HeapAllocStub_141d236d0
{
	void FUN_141b111f0();
	void FUN_141b11250();

	void*        m_pData;       // +0x00
	unsigned int m_iCapacity;   // +0x08
	unsigned int m_uiPad;       // +0x0c

	~HeapAllocStub_141d236d0() { FUN_141b11250(); }
};

struct ArrayCountStub_141d236d0
{
	void FUN_141b10fc0();

	int m_iSize;      // +0x10
	int m_iCapacity;  // +0x14

	~ArrayCountStub_141d236d0() { FUN_141b10fc0(); }
};

class BSTArray_141d236d0
{
public:
	~BSTArray_141d236d0();

	HeapAllocStub_141d236d0  m_alloc;   // +0x00
	ArrayCountStub_141d236d0 m_base;    // +0x10
};

BSTArray_141d236d0::~BSTArray_141d236d0()
{
	if (m_alloc.m_pData)
	{
		m_alloc.FUN_141b111f0();
		m_base.m_iSize = 0;
	}
}
}   // namespace f4m_141d236d0

// @f4 0x141d23770
namespace f4m_141d23770 {
extern unsigned char g_142c4a948[];
extern unsigned char g_145c08fd8[];
int FUN_141b10d80(__int64, __int64, int, int);
extern unsigned char g_142c496c8[];

inline __int64 ehdtor_14001fcf0(__int64 a0)
{
    __int64 v1001;
    v1001 = (__int64)((__int64)g_142c496c8);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1001);
    return (__int64)(v1001);
}
struct LFrame { __int64 q[3]; ~LFrame() { ehdtor_14001fcf0((__int64)this); } };

int FUN_141d23770(__int64 a0)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    __int64 v1007;
    unsigned int v1012;
    unsigned int v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;
    v1002 = (__int64)((__int64)(a0));
    v1003 = (__int64)((__int64)g_142c4a948);
    {
        LFrame lframe;
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1003);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)((__int64)(a0));
        v1004 = (__int64)((__int64)(a0) + (__int64)16);
        v1005 = (unsigned int)((int)592);
        v1006 = (unsigned int)(*(int*)((char*)(v1002) + 8));
        v1007 = (__int64)((__int64)&lframe);
        v1012 = (int)FUN_141b10d80((__int64)(v1004), (__int64)(v1007), (int)((int)(v1006)), (int)((int)(v1005)));
        v1021 = (unsigned int)(v1012);
    }
    if (v1012 != (unsigned int)(-1)) {
        v1022 = (unsigned int)(v1021);
        v1023 = (__int64)(v1022 * (__int64)592);
        v1024 = (__int64)(v1023 + (__int64)*(__int64*)((char*)(v1002)));
        if (v1024 != (__int64)0) {
            v1025 = (unsigned int)((unsigned int)0);
            *(int*)((char*)(v1024)) = (int)((unsigned int)(v1025));
            *(int*)((char*)(v1024) + 4) = (int)((int)1065353216);
            *(__int64*)((char*)(v1024) + 8) = (__int64)((__int64)1065353216);
            v1026 = (__int64)((__int64)(*(__int64*)g_145c08fd8));
            *(__int64*)((char*)(v1024) + 16) = (__int64)(v1026);
            *(__int64*)((char*)(v1024) + 568) = (__int64)(v1025);
            *(unsigned char*)((char*)(v1024) + 576) = (unsigned char)((unsigned char)1);
        }
    }
    v1027 = (unsigned int)(v1021);
    return (int)((int)(v1027));
}
}   // namespace f4m_141d23770

// @f4 0x141d23800
namespace f4m_141d23800 {
// src: PC_PDB_2019 0x141d23800
namespace BSGraphics { struct CameraStateData { char data[0x250]; }; }

extern void* DAT_142c496c8[]; // ??_7IAllocatorFunctor@BSTArrayBase@@6B@

template <class A> struct FunctorScope_141d23800
{
    FunctorScope_141d23800(A* apAllocator) : kFunctor(apAllocator) {}
    ~FunctorScope_141d23800() { *(void***)&kFunctor = DAT_142c496c8; }
    BSTArrayAllocatorFunctor<A> kFunctor;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int AddUninitialized()
    {
        FunctorScope_141d23800<Allocator> kScope(this);
        return BSTArrayBase::AddUninitialized(kScope.kFunctor, capacity, sizeof(T));
    }
};

template unsigned int BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::AddUninitialized();
}   // namespace f4m_141d23800

// @f4 0x141d23840
namespace f4m_141d23840 {
struct BSGraphics_CameraStateData;  // BSGraphics::CameraStateData

// BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>
struct BSGraphics_CameraStateDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGraphics_CameraStateDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d23840

// @f4 0x141d238e0
namespace f4m_141d238e0 {
// bool BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)
// src: PC_PDB_2019 0x141d238e0
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t allocSize, uint32_t itemSize); // BSTArrayBase::SetAllocSize

// The functor as a scoped object. The game keeps an unwind state for it (probably its unmodelled virtual destructor,
// see BSTArray.h); a destructor whose only store is dead reproduces that without emitting any code.
struct Functor_141d238e0
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor;
    Functor_141d238e0(BSTArrayHeapAllocator* allocator) : functor(allocator) {}
    ~Functor_141d238e0() { functor.allocator = 0; }
};

struct Array_141d238e0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool FUN_141d238e0(uint32_t allocSize);
};

bool Array_141d238e0::FUN_141d238e0(uint32_t allocSize)
{
    Functor_141d238e0 f(&allocator);
    return FUN_141b10f40(&base, f.functor, allocator.capacity, allocSize, 0x250);
}
}   // namespace f4m_141d238e0

// @f4 0x141d239d0
namespace f4m_141d239d0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_141d239d0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_141d239d0(Source_141d239d0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_141d239d0

// @f4 0x141d239f0
namespace f4m_141d239f0 {
uint64_t FUN_141d239f0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) * 0x250) + value2);
    return arg2;
}
}   // namespace f4m_141d239f0

// @f4 0x141d23a20
namespace f4m_141d23a20 {
class NiTransform;
class NiPoint3A;
namespace BSSkin { class BoneData; }

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace BSSkin {
    class Instance {
    public:
        unsigned char unk000[0x28];
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> worldTransforms;
        BoneData* boneData;
        unsigned char unk048[8];
        NiPoint3A* scales;
        BSSpinLock lock;
        unsigned char unk060[0x40];
        float* currentPalette;
        float* previousPalette;
        unsigned int numMatrices, rowsPerMatrix, capacityBytes, lastFrame;
    };
}
class BSGeometry {
public:
    unsigned char unk000[0x140];
    BSSkin::Instance* spSkinInstance;
};
extern unsigned int DAT_146541f88;
void* _NiAlignedMalloc(size_t, size_t);
void _NiAlignedFree(void*);

struct BoneMatrixWriter {
    NiPoint3A*& scales;
    unsigned int& boneIndex;
    const BSSkin::BoneData* boneData;
    float*& matrices;
    unsigned int& outputIndex;
};

extern "C" int FUN_141d2e7f0(const BSTArray<const NiTransform*, BSTArrayHeapAllocator>*, BoneMatrixWriter);

namespace BSGraphics { namespace Utility {
    void CalculateBoneMatrices(const BSGeometry& arGeometry);
} }

// src: PC_PDB_2019 0x141d23a20
void BSGraphics::Utility::CalculateBoneMatrices(const BSGeometry& arGeometry)
{
    BSSkin::Instance* skin = arGeometry.spSkinInstance;
    { BSAutoLock<BSSpinLock> guard(skin->lock); }
    if (skin->lastFrame != DAT_146541f88) {

        bool resized = false;
        const unsigned int count = skin->worldTransforms.size;
        float* pfBoneMatrices = skin->currentPalette;
        float* history = skin->previousPalette;
        const unsigned int bytes = count * 3 * 16;
        if (bytes > skin->capacityBytes) {
            _NiAlignedFree(pfBoneMatrices);
            pfBoneMatrices = static_cast<float*>(_NiAlignedMalloc(count * 12 * sizeof(float), 16));
            skin->capacityBytes = bytes;
            skin->currentPalette = pfBoneMatrices;
            _NiAlignedFree(history);
            skin->previousPalette = history = static_cast<float*>(_NiAlignedMalloc(count * 12 * sizeof(float), 16));
            resized = true;
        } else {
            memcpy_s(history, count * 3 * (4 * sizeof(float)), pfBoneMatrices, count * 3 * (4 * sizeof(float)));
        }
        NiPoint3A* pscaleA = skin->scales;
        skin->numMatrices = count;
        skin->rowsPerMatrix = 3;
        unsigned int I = 0, uiIndex = 0;
        const BoneMatrixWriter writer = { pscaleA, I, skin->boneData, pfBoneMatrices, uiIndex };
        FUN_141d2e7f0(&skin->worldTransforms, writer);
        if (resized)
            memcpy_s(history, count * 3 * (4 * sizeof(float)), pfBoneMatrices, count * 3 * (4 * sizeof(float)));
        skin->lastFrame = DAT_146541f88;
    }
}
}   // namespace f4m_141d23a20

// @f4 0x141d23c10
namespace f4m_141d23c10 {
class NiColorA {
public:
    float r,g,b,a;
    void GetRGBA(unsigned int* apDest) const {
        unsigned int uiR = (unsigned int)(r * 255.0f);
        unsigned int uiG = (unsigned int)(g * 255.0f);
        unsigned int uiB = (unsigned int)(b * 255.0f);
        unsigned int uiA = (unsigned int)(a * 255.0f);
        *apDest = (uiR & 0xFF);
        *apDest |= ((uiG & 0xFF) << 8);
        *apDest |= ((uiB & 0xFF) << 16);
        *apDest |= ((uiA & 0xFF) << 24);
    }
};
static_assert(sizeof(NiColorA)==16 && sizeof(NiPoint2)==8 && sizeof(NiPoint3)==12,"vertex channels");

namespace BSGraphics {
    enum VertexDescEntry { Position, TexCoord0, TexCoord1, Normal, Binormal, Color, Skin, Landscape, Eye };
}

namespace DirectX
{
namespace PackedVector
{
// DirectX::PackedVector::XMConvertFloatToHalfStream (src: PC_PDB_2019 0x141bc40c0)
unsigned short* XMConvertFloatToHalfStream(unsigned short* apOut, uint64_t auiOutStride, const float* apIn, uint64_t auiInStride, uint64_t auiCount);
}
}

namespace BSGraphics
{
namespace Utility
{
// BSGraphics::Utility::ConvertFloatToHalfStream (src: PC_PDB_2019 0x141d27a40)
void ConvertFloatToHalfStream(unsigned short* apOut, unsigned int auiOutStride, float* apIn, unsigned int auiInStride, unsigned int auiCount, unsigned short* apVertexMap);
// BSGraphics::Utility::ConvertFloatToUByteStream (src: PC_PDB_2019 0x141d27dc0)
void ConvertFloatToUByteStream(unsigned char* apOut, unsigned int auiOutStride, float* apIn, unsigned int auiInStride, unsigned int auiCount, float afMin, float afMax, unsigned short* apVertexMap);

// @f4-second-body 0x141d2d280
// src: PC_PDB_2019 0x141d2d280 (BSGraphics::Utility::PackVertexData_ProcessAttribute, wasInlined)
void PackVertexData_ProcessAttribute(void* apSourceData,unsigned& auiOffset,
        unsigned* apStride,uint64_t& auiVertexDesc,VertexDescEntry aeEntry,unsigned auiSourceDataSize,unsigned auiDynamicFlags)
{
    const unsigned stream=(auiDynamicFlags >> aeEntry)&1;
    if (apSourceData || stream) {
        auiOffset=apStride[stream];
        if (aeEntry!=Position) {
            auiVertexDesc=(auiVertexDesc & ~(uint64_t(15)<<(4*aeEntry+4))) | (uint64_t(auiOffset)<<(4*aeEntry+2));
        }
        auiVertexDesc |= (uint64_t(1)<<44) << (10*stream+aeEntry);
        apStride[stream]+=auiSourceDataSize;
    }
}

// src: PC_PDB_2019 0x141d23c10
uint64_t PackVertexData(unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1,
                        NiPoint3* apNormals, NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors,
                        NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices, NiColorA* apLandscapeData1,
                        NiColorA* apLandscapeData2, float* apEyeData, char* apBuffer, unsigned int& auiBufferSize,
                        unsigned short* apVertexMap, unsigned int auiDynamicFlags, unsigned short* apTangentXBuffer,
                        unsigned int auiTangentXBufferStride)
{
    uint64_t uiDesc=0;
    unsigned uistride[2];
    unsigned uiPositionsOffset=0;
    unsigned uiTexCoords0Offset=0;
    unsigned uiTexCoords1Offset=0;
    unsigned uiNormalsOffset=0;
    unsigned uiBinormalsOffset=0;
    unsigned uiColorsOffset=0;
    unsigned uiSkinBoneWeightsOffset=0;
    unsigned uiLandscapeDataOffset=0;
    unsigned uiEyeDataOffset=0;
    uistride[0]=0;
    uistride[1]=0;
    PackVertexData_ProcessAttribute(apPositions,uiPositionsOffset,uistride,uiDesc,Position,8,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apTexCoords0,uiTexCoords0Offset,uistride,uiDesc,TexCoord0,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apTexCoords1,uiTexCoords1Offset,uistride,uiDesc,TexCoord1,8,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apNormals,uiNormalsOffset,uistride,uiDesc,Normal,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apBinormals,uiBinormalsOffset,uistride,uiDesc,Binormal,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apColors,uiColorsOffset,uistride,uiDesc,Color,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apSkinBoneWeights,uiSkinBoneWeightsOffset,uistride,uiDesc,Skin,12,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apLandscapeData1,uiLandscapeDataOffset,uistride,uiDesc,Landscape,8,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apEyeData,uiEyeDataOffset,uistride,uiDesc,Eye,4,auiDynamicFlags);
    uiDesc=(uiDesc & ~uint64_t(15)) | (uint64_t(uistride[0])>>2);
    uiDesc=(uiDesc & ~uint64_t(0xf0)) | (uint64_t(uistride[1])<<2);
    const unsigned uiNeededSize=uistride[0]*auiNumVertices;
    if (apBuffer && uiNeededSize <= auiBufferSize)
    {
        if (apPositions && !(auiDynamicFlags & 1))
        {
            ConvertFloatToHalfStream((unsigned short*)apBuffer, uistride[0], (float*)apPositions, 12, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + 2), uistride[0], (float*)apPositions + 1, 12, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + 4), uistride[0], (float*)apPositions + 2, 12, auiNumVertices, apVertexMap);
        }

        const unsigned tangentDynamic=(auiDynamicFlags>>4)&1;
        if (apTangents && !tangentDynamic)
        {
            if (auiDynamicFlags & 1)
                ConvertFloatToHalfStream(apTangentXBuffer, auiTangentXBufferStride, (float*)apTangents, 12, auiNumVertices, apVertexMap);
            else
                ConvertFloatToHalfStream((unsigned short*)(apBuffer + 6), uistride[0], (float*)apTangents, 12, auiNumVertices, apVertexMap);
        }

        if (apTexCoords0 && !((auiDynamicFlags >> 1) & 1))
        {
            unsigned short* pDst = (unsigned short*)(apBuffer + uiTexCoords0Offset);
            ConvertFloatToHalfStream(pDst, uistride[0], (float*)apTexCoords0, 8, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream(pDst + 1, uistride[0], (float*)apTexCoords0 + 1, 8, auiNumVertices, apVertexMap);
        }

        if (apTexCoords1 && !((auiDynamicFlags >> 2) & 1))
        {
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset), uistride[0], (float*)apTexCoords1, 16, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset + 2), uistride[0], (float*)apTexCoords1 + 1, 16, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset + 4), uistride[0], (float*)apTexCoords1 + 2, 16, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset + 6), uistride[0], (float*)apTexCoords1 + 3, 16, auiNumVertices, apVertexMap);
        }

        const float maximum=1.0f;
        const float minimum=-1.0f;
        if (apNormals && !((auiDynamicFlags >> 3) & 1))
        {
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset), uistride[0], (float*)apNormals, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset + 1), uistride[0], (float*)apNormals + 1, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset + 2), uistride[0], (float*)apNormals + 2, 12, auiNumVertices, minimum, maximum, apVertexMap);
            if (apTangents)
                ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset + 3), uistride[0], (float*)apTangents + 1, 12, auiNumVertices, minimum, maximum, apVertexMap);
        }

        if (apBinormals && !tangentDynamic)
        {
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset), uistride[0], (float*)apBinormals, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset + 1), uistride[0], (float*)apBinormals + 1, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset + 2), uistride[0], (float*)apBinormals + 2, 12, auiNumVertices, minimum, maximum, apVertexMap);
            if (apTangents)
                ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset + 3), uistride[0], (float*)apTangents + 2, 12, auiNumVertices, minimum, maximum, apVertexMap);
        }

        if (apColors && !((auiDynamicFlags >> 5) & 1))
        {
            uint32_t* pDst=reinterpret_cast<uint32_t*>(apBuffer+uiColorsOffset);
            unsigned step=uistride[0]/4;
            for (unsigned i=0; i<auiNumVertices; ++i) {
                const NiColorA& c=apColors[apVertexMap ? apVertexMap[i] : i];
                c.GetRGBA(pDst);
                pDst+=step;
            }
        }

        if (apSkinBoneWeights && !((auiDynamicFlags >> 6) & 1))
        {
            unsigned short* pDst = (unsigned short*)(apBuffer + uiSkinBoneWeightsOffset);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst, uistride[0], (float*)apSkinBoneWeights, 16, auiNumVertices);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst + 1, uistride[0], (float*)apSkinBoneWeights + 1, 16, auiNumVertices);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst + 2, uistride[0], (float*)apSkinBoneWeights + 2, 16, auiNumVertices);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst + 3, uistride[0], (float*)apSkinBoneWeights + 3, 16, auiNumVertices);

            const unsigned indexStride=uistride[0]>>2;
            uint32_t* pIndicesDst = (uint32_t*)(pDst + 4);
            uint32_t* pIndicesSrc = (uint32_t*)apSkinBoneIndices;
            for (unsigned int i = 0; i < auiNumVertices; ++i)
            {
                *pIndicesDst = *pIndicesSrc;
                ++pIndicesSrc;
                pIndicesDst += indexStride;
            }
        }

        if (apLandscapeData1 && !((auiDynamicFlags >> 7) & 1))
        {
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset), uistride[0], (float*)apLandscapeData1, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 1), uistride[0], (float*)apLandscapeData1 + 1, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 2), uistride[0], (float*)apLandscapeData1 + 2, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 3), uistride[0], (float*)apLandscapeData1 + 3, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 4), uistride[0], (float*)apLandscapeData2, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 5), uistride[0], (float*)apLandscapeData2 + 1, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 6), uistride[0], (float*)apLandscapeData2 + 2, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 7), uistride[0], (float*)apLandscapeData2 + 3, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
        }

        if (apEyeData && !((auiDynamicFlags >> 8) & 1))
        {
            const unsigned eyeStride=uistride[0]>>2;
            float* pDst = reinterpret_cast<float*>(apBuffer + uiEyeDataOffset);
            for (unsigned int i = 0; i < auiNumVertices; ++i)
            {
                unsigned int uiIndex = apVertexMap ? apVertexMap[i] : i;
                *pDst = apEyeData[uiIndex];
                pDst += eyeStride;
            }
        }
    }

    auiBufferSize = uiNeededSize;
    return uiDesc;
}
}
}
}   // namespace f4m_141d23c10
