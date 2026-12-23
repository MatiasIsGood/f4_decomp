// src/f4staging/f4blk_1426d0000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xutility>

// @f4 0x1426d0740
namespace f4m_1426d0740 {
extern void (*DAT_1465a34c0)(void*);   // bnet free hook

namespace bnet {

class ElementNode;

namespace _impl {

template <class T>
class StdAllocator
{
public:
    void deallocate(T* apData) { DAT_1465a34c0(apData); }
};

// A vector with N inline elements (raw storage); the heap vector (begin, end, capacity end) is used once it grows.
template <class T, int N, int GROW, class A>
class FixedVector
{
public:
    ~FixedVector()
    {
        if (m_pBegin)
            A().deallocate(m_pBegin);
    }

    size_t size() const { return m_uiCount; }
    size_t capacity() const { return m_pBegin != m_pEnd ? (size_t)(m_pCapacityEnd - m_pBegin) : N; }
    T* begin() { return m_pBegin != m_pEnd ? m_pBegin : (T*)m_aStorage; }
    T* end() { return m_pBegin != m_pEnd ? m_pBegin + m_uiCount : (T*)m_aStorage + m_uiCount; }

    T* m_pBegin;
    T* m_pEnd;
    T* m_pCapacityEnd;
    size_t m_uiCount;
    unsigned char m_aStorage[sizeof(T) * N];
};

}  // namespace _impl

class ElementNode
{
public:
    enum ErrorCode
    {
        kErrorNone = 0
    };

    // A header template in the game, so its unit sees that it keeps no pointer to arOut; noalias states that
    // here (the game never reloads the node array after later calls).
    template <class V>
    __declspec(noalias) ErrorCode GetElementNodeArray(const char* apName, V& arOut) const;
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 1, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > NodeArray_1426d0740;

// One element of the target array (0x4F8 bytes).
struct Element_1426d0740
{
    uint8_t aData[0x4F8];
};

typedef bnet::_impl::FixedVector<Element_1426d0740, 1, 1, bnet::_impl::StdAllocator<Element_1426d0740> > ElementArray_1426d0740;

void FUN_1426d3750(ElementArray_1426d0740* apArray, size_t auiCount);       // heap vector reserve
void FUN_1426d2f30(ElementArray_1426d0740* apArray);                        // emplace_back
Element_1426d0740* FUN_1426d2c20(ElementArray_1426d0740* apArray);          // back
void FUN_142694bc0(void* apLogger, const char* apFormat, ...);

// Parse state handed to every element reader.
struct JsonContext_1426d0740
{
    const char* pTypeName;               // 00
    const bnet::ElementNode* pNode;      // 08
    uint64_t* pError;                    // 10
    void* pLogger;                       // 18
};

typedef void (*ElementReader_1426d0740)(const bnet::ElementNode* apNode, Element_1426d0740* apOut, uint64_t* apError, void* apLogger);

bool FUN_1426d0740(JsonContext_1426d0740* apContext, const char* apName, ElementReader_1426d0740 apReader, ElementArray_1426d0740* apOut, bool abOptional)
{
    NodeArray_1426d0740 nodes;
    nodes.m_pBegin = 0;
    nodes.m_pEnd = 0;
    nodes.m_pCapacityEnd = 0;
    nodes.m_uiCount = 0;
    if (apContext->pNode->GetElementNodeArray(apName, nodes) == bnet::ElementNode::kErrorNone)
    {
        size_t uiCount = nodes.size();
        if (uiCount > apOut->capacity())
            FUN_1426d3750(apOut, uiCount);

        for (const bnet::ElementNode** it = nodes.begin(), **itEnd = nodes.end(); it != itEnd; ++it)
        {
            FUN_1426d2f30(apOut);
            apReader(*it, FUN_1426d2c20(apOut), apContext->pError, apContext->pLogger);
            if (*apContext->pError != 0)
                return false;
        }
    }
    else if (!abOptional)
    {
        FUN_142694bc0(apContext->pLogger, "%s: \"%s\" not found in JSON", apContext->pTypeName, apName);
        *apContext->pError = 0x2000000000005ULL;
        return false;
    }
    return true;
}
}   // namespace f4m_1426d0740

// @f4 0x1426d08d0
namespace f4m_1426d08d0 {
extern void* (__cdecl* DAT_1465a34b8)(uint64_t);
extern void (__cdecl* DAT_1465a34c0)(void*);

void FUN_1426254b0(const void* apFirst, const void* apLast, void* apDest);

namespace bnet
{
    class ElementNode;

    namespace _impl
    {
        template <class T> class StdAllocator {};

        template <class T, unsigned N, bool B, class A>
        class FixedVector
        {
        public:
            T* pFirst;
            T* pLast;
            T* pEnd;
            uint64_t uiSize;
            char aStorage[N * sizeof(T)];   // inline storage for the first N items

            FixedVector() : pFirst(0), pLast(0), pEnd(0), uiSize(0) {}
            ~FixedVector()
            {
                if (pFirst)
                    DAT_1465a34c0(pFirst);
            }

            bool UsesHeap() const { return pFirst != pLast; }
            T* begin() { return UsesHeap() ? pFirst : (T*)aStorage; }
            T* end() { return UsesHeap() ? pFirst + uiSize : (T*)aStorage + uiSize; }
            uint64_t capacity() const { return UsesHeap() ? (uint64_t)(pEnd - pFirst) : N; }

            void clear()
            {
                if (UsesHeap())
                    pLast = pFirst;
                uiSize = 0;
            }

            void reserve(uint64_t auiCount)
            {
                if (auiCount > capacity())
                {
                    if ((uint64_t)(pEnd - pFirst) < auiCount)
                    {
                        if (auiCount > (uint64_t)-1 / sizeof(T))
                            std::_Xlength_error("vector<T> too long");
                        Reallocate(auiCount);
                    }
                }
            }

            void Reallocate(uint64_t auiCount)
            {
                T* pNew = (T*)DAT_1465a34b8(auiCount * sizeof(T));
                FUN_1426254b0(pFirst, pLast, pNew);
                uint64_t uiOld = pLast - pFirst;
                if (pFirst)
                    DAT_1465a34c0(pFirst);
                pEnd = pNew + auiCount;
                pLast = pNew + uiOld;
                pFirst = pNew;
            }
            void HeapReserve(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pFirst) < auiCount)
                {
                    if (auiCount > (uint64_t)-1 / sizeof(T))
                        std::_Xlength_error("vector<T> too long");
                    Reallocate(auiCount);
                }
            }
            void GrowBy(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pLast) < auiCount)
                {
                    if ((uint64_t)-1 / sizeof(T) - (uint64_t)(pLast - pFirst) < auiCount)
                        std::_Xlength_error("vector<T> too long");
                    uint64_t uiWanted = (pLast - pFirst) + auiCount;
                    uint64_t uiCapacity = pEnd - pFirst;
                    uiCapacity = ((uint64_t)-1 / sizeof(T) - uiCapacity / 2 < uiCapacity) ? 0 : uiCapacity + uiCapacity / 2;
                    if (uiCapacity < uiWanted)
                        uiCapacity = uiWanted;
                    Reallocate(uiCapacity);
                }
            }
            void ReserveAndCopy(uint64_t auiCount)
            {
                HeapReserve(auiCount);
                for (uint64_t i = 0; i < uiSize; ++i)
                    HeapPushBack(((T*)aStorage)[i]);
            }
            void HeapPushBack(const T& arValue)
            {
                if (&arValue < pLast && pFirst <= &arValue)
                {
                    uint64_t uiIndex = &arValue - pFirst;
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new ((void*)pLast) T(pFirst[uiIndex]);
                    ++pLast;
                }
                else
                {
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new ((void*)pLast) T(arValue);
                    ++pLast;
                }
            }

            void push_back(const T& arValue)
            {
                if (UsesHeap())
                {
                    HeapPushBack(arValue);
                    uiSize = pLast - pFirst;
                }
                else
                {
                    uint64_t uiNewSize = uiSize + 1;
                    if (uiNewSize > N)
                    {
                        ReserveAndCopy(uiNewSize);
                        HeapPushBack(arValue);
                        uiSize = pLast - pFirst;
                    }
                    else
                    {
                        ::new ((void*)((T*)aStorage + uiNewSize - 1)) T(arValue);
                        ++uiSize;
                    }
                }
            }
        };
    }

    class ElementNode
    {
    public:
        enum ErrorCode { kOk = 0 };
        enum Type { kArray = 2 };   // guess: the type FUN_14269fb20 must find

        uint32_t eType;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiChildCount;
        ElementNode* pChildren;
        uint64_t uiUnknown40;   // meaning unknown

        template <class V>
        ErrorCode GetElementNodeArray(const char* apName, V& arResult) const;
    };

    ElementNode::ErrorCode FUN_14269fb20(const ElementNode* apNode, const char* apName, const ElementNode** appResult, ElementNode::Type aeType);

    template <class V>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, V& arResult) const
    {
        arResult.clear();
        const ElementNode* pArray;
        ErrorCode eError = FUN_14269fb20(this, apName, &pArray, kArray);
        if (eError == kOk)
        {
            const ElementNode* pChild = pArray->pChildren;
            arResult.reserve(pArray->uiChildCount);
            for (; pChild != pArray->pChildren + pArray->uiChildCount; ++pChild)
                arResult.push_back(pChild);
        }
        return eError;
    }

    typedef _impl::FixedVector<const ElementNode*, 1, true, _impl::StdAllocator<const ElementNode*> > ElementNodeVector;

}

struct ParseContext_1426d08d0
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

// Growable array of 0x298-byte records, the first one stored inline.
struct RecordArray_1426d08d0
{
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCapacityEnd;
    uint64_t uiCount;
};

typedef void (*RecordFn_1426d08d0)(const bnet::ElementNode* apNode, uint64_t* apRecord, uint64_t* apErrorOut, void* apLog);

void FUN_1426d3810(RecordArray_1426d08d0* apArray, uint64_t auiCount);
void FUN_1426d2fe0(RecordArray_1426d08d0* apArray);
void FUN_142694bc0(void* apLog, const char* apFormat, const char* apA, const char* apB);
uint64_t LastSlotAddressStride298(const uint64_t* apFirst);

bool FUN_1426d08d0(ParseContext_1426d08d0* apCtx, const char* apName, RecordFn_1426d08d0 apFn, RecordArray_1426d08d0* apArray, bool abQuiet)
{
    bnet::ElementNodeVector kNodes;
    if (apCtx->pNode->GetElementNodeArray(apName, kNodes) == bnet::ElementNode::kOk)
    {
        uint64_t uiCapacity = (apArray->pBegin != apArray->pEnd) ? (uint64_t)((apArray->pCapacityEnd - apArray->pBegin) / 0x298) : 1;
        if (kNodes.uiSize > uiCapacity)
            FUN_1426d3810(apArray, kNodes.uiSize);

        const bnet::ElementNode** ppIt = kNodes.begin();
        const bnet::ElementNode** ppEnd = kNodes.end();
        for (; ppIt != ppEnd; ++ppIt)
        {
            FUN_1426d2fe0(apArray);
            apFn(*ppIt, (uint64_t*)LastSlotAddressStride298((const uint64_t*)apArray), apCtx->pErrorOut, apCtx->pLog);
            if (*apCtx->pErrorOut != 0)
                return false;
        }
        return true;
    }

    if (!abQuiet)
    {
        FUN_142694bc0(apCtx->pLog, "%s: \"%s\" not found in JSON", apCtx->pName, apName);
        *apCtx->pErrorOut = 0x2000000000005ull;
        return false;
    }
    return true;
}
}   // namespace f4m_1426d08d0

// @f4 0x1426d0a60
namespace f4m_1426d0a60 {
extern void* (__cdecl* DAT_1465a34b8)(uint64_t);
extern void (__cdecl* DAT_1465a34c0)(void*);

void FUN_1426254b0(const void* apFirst, const void* apLast, void* apDest);

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*); }

namespace bnet
{
    class ElementNode;

    namespace _impl
    {
        template <class T> class StdAllocator {};

        template <class T, unsigned N, bool B, class A>
        class FixedVector
        {
        public:
            T* pFirst;
            T* pLast;
            T* pEnd;
            uint64_t uiSize;
            char aStorage[N * sizeof(T)];   // inline storage for the first N items

            FixedVector() : pFirst(0), pLast(0), pEnd(0), uiSize(0) {}
            ~FixedVector()
            {
                if (pFirst)
                    DAT_1465a34c0(pFirst);
            }

            bool UsesHeap() const { return pFirst != pLast; }
            T* begin() { return UsesHeap() ? pFirst : (T*)aStorage; }
            T* end() { return UsesHeap() ? pFirst + uiSize : (T*)aStorage + uiSize; }
            uint64_t capacity() const { return UsesHeap() ? (uint64_t)(pEnd - pFirst) : N; }

            void clear()
            {
                if (UsesHeap())
                    pLast = pFirst;
                uiSize = 0;
            }

            void reserve(uint64_t auiCount)
            {
                if (auiCount > capacity())
                {
                    if ((uint64_t)(pEnd - pFirst) < auiCount)
                    {
                        if (auiCount > (uint64_t)-1 / sizeof(T))
                            std::_Xlength_error("vector<T> too long");
                        Reallocate(auiCount);
                    }
                }
            }

            void Reallocate(uint64_t auiCount)
            {
                T* pNew = (T*)DAT_1465a34b8(auiCount * sizeof(T));
                FUN_1426254b0(pFirst, pLast, pNew);
                uint64_t uiOld = pLast - pFirst;
                if (pFirst)
                    DAT_1465a34c0(pFirst);
                pEnd = pNew + auiCount;
                pLast = pNew + uiOld;
                pFirst = pNew;
            }
            void HeapReserve(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pFirst) < auiCount)
                {
                    if (auiCount > (uint64_t)-1 / sizeof(T))
                        std::_Xlength_error("vector<T> too long");
                    Reallocate(auiCount);
                }
            }
            void GrowBy(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pLast) < auiCount)
                {
                    if ((uint64_t)-1 / sizeof(T) - (uint64_t)(pLast - pFirst) < auiCount)
                        std::_Xlength_error("vector<T> too long");
                    uint64_t uiWanted = (pLast - pFirst) + auiCount;
                    uint64_t uiCapacity = pEnd - pFirst;
                    uiCapacity = ((uint64_t)-1 / sizeof(T) - uiCapacity / 2 < uiCapacity) ? 0 : uiCapacity + uiCapacity / 2;
                    if (uiCapacity < uiWanted)
                        uiCapacity = uiWanted;
                    Reallocate(uiCapacity);
                }
            }
            void ReserveAndCopy(uint64_t auiCount)
            {
                HeapReserve(auiCount);
                for (uint64_t i = 0; i < uiSize; ++i)
                    HeapPushBack(((T*)aStorage)[i]);
            }
            void HeapPushBack(const T& arValue)
            {
                if (&arValue < pLast && pFirst <= &arValue)
                {
                    uint64_t uiIndex = &arValue - pFirst;
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new ((void*)pLast) T(pFirst[uiIndex]);
                    ++pLast;
                }
                else
                {
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new ((void*)pLast) T(arValue);
                    ++pLast;
                }
            }

            void push_back(const T& arValue)
            {
                if (UsesHeap())
                {
                    HeapPushBack(arValue);
                    uiSize = pLast - pFirst;
                }
                else
                {
                    uint64_t uiNewSize = uiSize + 1;
                    if (uiNewSize > N)
                    {
                        ReserveAndCopy(uiNewSize);
                        HeapPushBack(arValue);
                        uiSize = pLast - pFirst;
                    }
                    else
                    {
                        ::new ((void*)((T*)aStorage + uiNewSize - 1)) T(arValue);
                        ++uiSize;
                    }
                }
            }
        };
    }

    class ElementNode
    {
    public:
        enum ErrorCode { kOk = 0 };
        enum Type { kObject = 1, kArray = 2 };   // guess

        uint32_t eType;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiChildCount;
        ElementNode* pChildren;
        uint64_t uiUnknown40;   // meaning unknown

        template <class V>
        ErrorCode GetElementNodeArray(const char* apName, V& arResult) const;
    };

    ElementNode::ErrorCode FUN_14269fb20(const ElementNode* apNode, const char* apName, const ElementNode** appResult, ElementNode::Type aeType);

    template <class V>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, V& arResult) const
    {
        arResult.clear();
        const ElementNode* pArray;
        ErrorCode eError = FUN_14269fb20(this, apName, &pArray, kArray);
        if (eError == kOk)
        {
            const ElementNode* pChild = pArray->pChildren;
            arResult.reserve(pArray->uiChildCount);
            for (; pChild != pArray->pChildren + pArray->uiChildCount; ++pChild)
                arResult.push_back(pChild);
        }
        return eError;
    }

    typedef _impl::FixedVector<const ElementNode*, 8, true, _impl::StdAllocator<const ElementNode*> > ElementNodeVector;

}

struct ParseContext_1426d0a60
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

// Growable array of 0x710-byte records, eight of them stored inline.
struct RecordArray_1426d0a60
{
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCapacityEnd;
    uint64_t uiCount;
};

typedef void (*RecordFn_1426d0a60)(const bnet::ElementNode* apNode, uint64_t* apRecord, uint64_t* apErrorOut, void* apLog);

void FUN_1426b4730(RecordArray_1426d0a60* apArray, uint64_t auiCount);
void FUN_1426d30c0(RecordArray_1426d0a60* apArray);
void FUN_142694bc0(void* apLog, const char* apFormat, const char* apA, const char* apB);
uint64_t LastSlotAddressStride710(const uint64_t* apFirst);

bool FUN_1426d0a60(ParseContext_1426d0a60* apCtx, const char* apName, RecordFn_1426d0a60 apFn, RecordArray_1426d0a60* apArray, bool abQuiet)
{
    bnet::ElementNodeVector kNodes;
    if (apCtx->pNode->GetElementNodeArray(apName, kNodes) == bnet::ElementNode::kOk)
    {
        uint64_t uiCapacity = (apArray->pBegin != apArray->pEnd) ? (uint64_t)((apArray->pCapacityEnd - apArray->pBegin) / 0x710) : 8;
        if (kNodes.uiSize > uiCapacity)
            FUN_1426b4730(apArray, kNodes.uiSize);

        const bnet::ElementNode** ppIt = kNodes.begin();
        const bnet::ElementNode** ppEnd = kNodes.end();
        for (; ppIt != ppEnd; ++ppIt)
        {
            FUN_1426d30c0(apArray);
            apFn(*ppIt, (uint64_t*)LastSlotAddressStride710((const uint64_t*)apArray), apCtx->pErrorOut, apCtx->pLog);
            if (*apCtx->pErrorOut != 0)
                return false;
        }
        return true;
    }

    if (!abQuiet)
    {
        FUN_142694bc0(apCtx->pLog, "%s: \"%s\" not found in JSON", apCtx->pName, apName);
        *apCtx->pErrorOut = 0x2000000000005ull;
        return false;
    }
    return true;
}
}   // namespace f4m_1426d0a60
