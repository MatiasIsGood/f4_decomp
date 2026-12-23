// src/f4staging/f4blk_1426c0000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1426ce1b0
namespace f4m_1426ce1b0 {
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

    typedef _impl::FixedVector<const ElementNode*, 1, true, _impl::StdAllocator<const ElementNode*> > ElementNodeVector;

}

struct ParseContext_1426ce1b0
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

// Growable array of 0x730-byte records, one of them stored inline.
struct RecordArray_1426ce1b0
{
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCapacityEnd;
};

typedef void (*RecordFn_1426ce1b0)(const bnet::ElementNode* apNode, uint64_t* apRecord, uint64_t* apErrorOut, void* apLog);

void FUN_1426d0560(RecordArray_1426ce1b0* apArray, uint64_t auiCount);
void FUN_1426d0280(RecordArray_1426ce1b0* apArray);
void FUN_142694bc0(void* apLog, const char* apFormat, const char* apA, const char* apB);
uint64_t LastSlotAddressStride730(const uint64_t* apFirst);

bool FUN_1426ce1b0(ParseContext_1426ce1b0* apCtx, const char* apName, RecordFn_1426ce1b0 apFn, RecordArray_1426ce1b0* apArray, bool abQuiet)
{
    bnet::ElementNodeVector kNodes;
    if (apCtx->pNode->GetElementNodeArray(apName, kNodes) == bnet::ElementNode::kOk)
    {
        uint64_t uiCapacity = (apArray->pBegin != apArray->pEnd) ? (uint64_t)((apArray->pCapacityEnd - apArray->pBegin) / 0x730) : 1;
        if (kNodes.uiSize > uiCapacity)
            FUN_1426d0560(apArray, kNodes.uiSize);

        const bnet::ElementNode** ppIt = kNodes.begin();
        const bnet::ElementNode** ppEnd = kNodes.end();
        for (; ppIt != ppEnd; ++ppIt)
        {
            FUN_1426d0280(apArray);
            apFn(*ppIt, (uint64_t*)LastSlotAddressStride730((const uint64_t*)apArray), apCtx->pErrorOut, apCtx->pLog);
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
}   // namespace f4m_1426ce1b0
