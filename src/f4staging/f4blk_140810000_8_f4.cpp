// src/f4staging/f4blk_140810000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x1408189d0
namespace f4m_1408189d0 {
// src: PC_PDB_2019 0x1408189d0
// BSTObjectArena<BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>>::Add: reserves
// a slot, copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};


struct SubgraphIdentifier
{
    unsigned __int64 uiID;
};

struct __declspec(align(16)) NiTransform
{
    // The rotation rows are copied first; the translate/scale block is default-initialised (scale 1) and then
    // assigned.
    NiTransform(const NiTransform& arSrc)
    {
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[0]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[0])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[1]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[1])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[2]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[2])));
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[3]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[3])));
    }

    union
    {
        __m128 m_Block[4];
        struct
        {
            float m_afPad[15];
            float m_fScale;
        };
    };
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        NiTransform kTransform;
        unsigned int uiValue;
        BSFixedString kName;
    };
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arRHS) : first(arRHS.first), second(arRHS.second) {}

    T1 first;
    T2 second;
};

template <unsigned int Align>
struct BSTObjectArenaScrapAlignAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(const BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>(arElem);
    return uiSize - 1;
}
}   // namespace f4m_1408189d0

// @f4 0x140818a40
namespace f4m_140818a40 {
// src: PC_PDB_2019 0x140818a40
// BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>>::Add: reserves
// a slot, copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    BSFixedString(BSFixedString&& arString);

    const char* pData;
};


struct SubgraphIdentifier
{
    unsigned __int64 uiID;
};

struct __declspec(align(16)) NiTransform
{
    // The rotation rows are copied first; the translate/scale block is default-initialised (scale 1) and then
    // assigned.
    NiTransform(const NiTransform& arSrc)
    {
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[0]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[0])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[1]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[1])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[2]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[2])));
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[3]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[3])));
    }

    union
    {
        __m128 m_Block[4];
        struct
        {
            float m_afPad[15];
            float m_fScale;
        };
    };
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        NiTransform kTransform;
        unsigned int uiValue;
        BSFixedString kName;
    };
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(BSTTuple&& arRHS) : first(static_cast<T1&&>(arRHS.first)), second(static_cast<T2&&>(arRHS.second)) {}

    T1 first;
    T2 second;
};

template <unsigned int Align>
struct BSTObjectArenaHeapAlignAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(T&& amValue);

private:
    void* Reserve();

    uint8_t unk00[0x30];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32>::Add(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&& amValue)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>(static_cast<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&&>(amValue));
    return uiSize - 1;
}
}   // namespace f4m_140818a40

// @f4 0x140818b40
namespace f4m_140818b40 {
// src: PC_PDB_2019 0x140818b40
// BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>>::Add: reserves
// a slot, copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    BSFixedString(BSFixedString&& arString);

    const char* pData;
};


struct SubgraphIdentifier
{
    unsigned __int64 uiID;
};

struct __declspec(align(16)) NiTransform
{
    // The rotation rows are copied first; the translate/scale block is default-initialised (scale 1) and then
    // assigned.
    NiTransform(const NiTransform& arSrc)
    {
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[0]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[0])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[1]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[1])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[2]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[2])));
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[3]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[3])));
    }

    union
    {
        __m128 m_Block[4];
        struct
        {
            float m_afPad[15];
            float m_fScale;
        };
    };
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        NiTransform kTransform;
        unsigned int uiValue;
        BSFixedString kName;
    };
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(BSTTuple&& arRHS) : first(static_cast<T1&&>(arRHS.first)), second(static_cast<T2&&>(arRHS.second)) {}

    T1 first;
    T2 second;
};

template <unsigned int Align>
struct BSTObjectArenaScrapAlignAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(T&& amValue);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&& amValue)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>(static_cast<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&&>(amValue));
    return uiSize - 1;
}
}   // namespace f4m_140818b40
