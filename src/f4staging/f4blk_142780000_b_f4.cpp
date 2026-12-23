// src/f4staging/f4blk_142780000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x14278b4e0
namespace f4m_14278b4e0 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (enumeration, the enumerator the code passes)
enum MEM_CONTEXT
{
    MC_VM_TYPES = 0x15
};

// Thread-local memory context has no shared-map name (etMemContextS, src: PDB 1.10.155).
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (class AutoMemContext: member, constructor, destructor, Enter and Leave)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }

    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString and its members)
class BSFixedString
{
public:
    ~BSFixedString();   // src: PC_PDB_2019 0x141b41e60

    BSStringPool::Entry* pData;   // 00
};

// src: PDB 1.10.155 (namespace BSContainer, enumeration ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class ScrapHeap and its members)
class ScrapHeap
{
public:
    void Deallocate(void* apMem);   // src: PC_PDB_2019 0x141b14580

    uint8_t unknown000[0x90];
};

// src: PDB 1.10.155 (class BSBitReader and its members, the constructor and Peek)
class BSBitReader
{
public:
    BSBitReader(const void* apStreamStart, unsigned __int64 aiStartBitOffset)
        : pPtr(const_cast<unsigned __int64*>(static_cast<const unsigned __int64*>(apStreamStart))),
          uiBitOffset(aiStartBitOffset)
    {
    }

    unsigned __int64 Peek(unsigned __int64 auiBitCount) const
    {
        unsigned __int64 uiValue = *pPtr >> uiBitOffset;
        if (uiBitOffset + auiBitCount > 64)
            uiValue += *(pPtr + 1) << (64 - uiBitOffset);
        return uiValue & ((1ui64 << auiBitCount) - 1);
    }

    static const unsigned __int64 uiWordBitSizeC;

    unsigned __int64* pPtr;          // 00
    unsigned __int64 uiBitOffset;    // 08
};

// src: PC_PDB_2019 0x1426f9d30 (the constructor); src: PDB 1.10.155 (base, members Write, Poke and ZeroToAlignment)
class BSBitWriter : public BSBitReader
{
public:
    BSBitWriter(void* apStream, unsigned __int64 aiStartBitOffset)
        : BSBitReader(static_cast<unsigned __int64*>(apStream) + (aiStartBitOffset >> 6), aiStartBitOffset & 63)
    {
    }

    unsigned int GetBitOffset(const void* apStart) const
    {
        return static_cast<unsigned int>(uiBitOffset + (reinterpret_cast<const char*>(pPtr) - static_cast<const char*>(apStart)) * 8);
    }

    void Write(unsigned __int64 auiValue, unsigned __int64 auiBitCount)
    {
        unsigned __int64 uiMask = (1ui64 << auiBitCount) - 1;
        auiValue &= uiMask;
        unsigned __int64 uiTotalBitCount = uiBitOffset + auiBitCount;
        *pPtr = (*pPtr & ~(uiMask << uiBitOffset)) | (auiValue << uiBitOffset);
        if (uiTotalBitCount > 64)
        {
            unsigned __int64 uiShift = 64 - uiBitOffset;
            *(pPtr + 1) = (*(pPtr + 1) & ~(uiMask >> uiShift)) | (auiValue >> uiShift);
        }
        uiBitOffset = uiTotalBitCount & 63;
        pPtr += uiTotalBitCount >> 6;
    }

    void Poke(unsigned __int64 auiValue, unsigned __int64 auiBitCount)
    {
        unsigned __int64 uiMask = (1ui64 << auiBitCount) - 1;
        auiValue &= uiMask;
        *pPtr = (*pPtr & ~(uiMask << uiBitOffset)) | (auiValue << uiBitOffset);
        if (uiBitOffset + auiBitCount > 64)
        {
            unsigned __int64 uiShift = 64 - uiBitOffset;
            *(pPtr + 1) = (*(pPtr + 1) & ~(uiMask >> uiShift)) | (auiValue >> uiShift);
        }
    }

    void ZeroToAlignment(unsigned __int64 auiBitAlign)
    {
        unsigned __int64 uiRemainder = uiBitOffset & (auiBitAlign - 1);
        if (uiRemainder)
            Write(0, auiBitAlign - uiRemainder);
    }
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAllocBase and its member and constructors)
struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();   // src: PC_PDB_2019 0x141b13830
    BSTObjectArenaScrapAllocBase(ScrapHeap* apScrapHeap);

    ScrapHeap* pScrapHeap;   // 00
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAlloc, its base and Allocate)
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAlloc() : BSTObjectArenaScrapAllocBase() {}

    void* Allocate(unsigned int auiSize) const;   // src: PC_PDB_2019 0x141b138a0
};

// src: PDB 1.10.155 (class template BSTObjectArena: Page and Iterator with their members, the constructor, the
// destructor, Reserve, Add, begin and End, PageEnd and the arena members)
template <class T, class TAllocator, int iCount>
class BSTObjectArena : protected TAllocator
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * iCount];   // 00
        Page* pNext;                        // 80
    };

    struct Iterator
    {
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        bool operator==(const Iterator& arOther) const { return pCurrPos == arOther.pCurrPos; }
        bool operator!=(const Iterator& arOther) const { return pCurrPos != arOther.pCurrPos; }

        T& operator*() { return *pCurrPos; }
        const T& operator*() const { return *pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= PageEndT(pCurrPage))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T*>(pCurrPage);
            }
            return *this;
        }

        T* pCurrPos;        // 00
        Page* pCurrPage;    // 08
    };

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0)
    {
    }

    ~BSTObjectArena();   // src: PC_PDB_2019 0x1416f8520

    static const char* PageEnd(const Page* apPage)
    {
        return reinterpret_cast<const char*>(apPage) + BufferSizeC;
    }

    static const T* PageEndT(const Page* apPage)
    {
        return reinterpret_cast<const T*>(apPage) + iCount;
    }

    T* Reserve()
    {
        if (!pCurr || pCurrAddPos == PageEnd(pCurr))
        {
            Page* pPage;
            if (pAvail)
            {
                pPage = pAvail;
                pAvail = pPage->pNext;
            }
            else
            {
                pPage = static_cast<Page*>(this->TAllocator::Allocate(sizeof(Page)));
            }
            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pCurr = pPage;
            }
            else
                pCurr = 0;
            pCurrAddPos = reinterpret_cast<char*>(pCurr);
            pCurrHeadPos = pCurrHeadPos ? pCurrHeadPos : pCurrAddPos;
        }
        T* pResult = reinterpret_cast<T*>(pCurrAddPos);
        ++Size;
        pCurrAddPos += sizeof(T);
        return pResult;
    }

    unsigned int Add(const T& arElem)
    {
        T* pElem = Reserve();
        if (pElem)
            *pElem = arElem;
        return Size - 1;
    }

    Iterator End() const
    {
        T* pPos = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pCurrAddPos >= PageEnd(pCurr))
        {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = reinterpret_cast<T*>(pNext);
        }
        return Iterator(pPos, 0);
    }

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? End()
                                             : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const { return End(); }

    static const unsigned __int64 BufferSizeC;

    Page* pHead;          // 08
    Page** ppTail;        // 10
    Page* pCurr;          // 18
    Page* pAvail;         // 20
    char* pCurrAddPos;    // 28
    char* pCurrHeadPos;   // 30
    unsigned int Size;    // 38
};

template <class T, class TAllocator, int iCount>
const unsigned __int64 BSTObjectArena<T, TAllocator, iCount>::BufferSizeC = sizeof(T) * iCount;

namespace BSScript
{
    namespace UnlinkedTypes
    {
        class InstructionStream;
    }

    namespace ByteCode
    {
        // src: PDB 1.10.155 (enumeration Opcode and its enumerators)
        enum Opcode
        {
            Noop = 0,
            IAdd = 1,
            FAdd = 2,
            ISubtract = 3,
            FSubtract = 4,
            IMultiply = 5,
            FMultiply = 6,
            IDivide = 7,
            FDivide = 8,
            IMod = 9,
            Not = 10,
            INegate = 11,
            FNegate = 12,
            Assign = 13,
            Cast = 14,
            CompareEQ = 15,
            CompareLT = 0x10,
            CompareLTE = 0x11,
            CompareGT = 0x12,
            CompareGTE = 0x13,
            Jump = 0x14,
            JumpT = 0x15,
            JumpF = 0x16,
            CallMethod = 0x17,
            CallParent = 0x18,
            CallStatic = 0x19,
            Return = 0x1a,
            StrCat = 0x1b,
            PropGet = 0x1c,
            PropSet = 0x1d,
            ArrayCreate = 0x1e,
            ArrayLength = 0x1f,
            ArrayGetElement = 0x20,
            ArraySetElement = 0x21,
            ArrayFindElement = 0x22,
            ArrayRFindElement = 0x23,
            Is = 0x24,
            StructCreate = 0x25,
            StructGet = 0x26,
            StructSet = 0x27,
            ArrayFindStruct = 0x28,
            ArrayRFindStruct = 0x29,
            ArrayAddElements = 0x2a,
            ArrayInsertElement = 0x2b,
            ArrayRemoveLastElement = 0x2c,
            ArrayRemoveElements = 0x2d,
            ArrayClearElements = 0x2e,
            OPCODE_MAX = 0x2f,
            OPCODE_BITS = 6
        };

        class Argument
        {
        public:
            // src: PDB 1.10.155 (enumeration Type and its enumerators)
            enum Type
            {
                None = 0,
                Var = 1,
                StringLit = 2,
                IntLit = 3,
                FloatLit = 4,
                BoolLit = 5,
                LocalVar = 6,
                MemberVar = 7,
                TypeName = 8,
                TYPE_MAX = 9,
                TYPE_BITS = 4
            };

            BSFixedString& QStr() { return *reinterpret_cast<BSFixedString*>(cValBuffer); }

            void DestructSVal()
            {
                if (kType == Var || kType == StringLit || kType == TypeName)
                    QStr().~BSFixedString();
            }

            // GetIntLiteral has no shared-map name (BSScript::ByteCode::Argument::GetIntLiteral, src: PDB 1.10.155).
            void FUN_142788f50(int& aiVal) const;

            static void WriteBitStream(BSBitWriter& arWriter, const Argument& arArgument, unsigned int auiLocalVarBitCount,
                                       unsigned int auiMemberVarBitCount);   // src: PC_PDB_2019 0x142789360

            Type kType;              // 00
            char cValBuffer[8];      // 04
        };

        // src: PDB 1.10.155 (class PackedInstructionStream, its nested struct InstructionInfo and its members)
        class PackedInstructionStream
        {
        public:
            struct InstructionInfo
            {
                Opcode eOpcode;              // 00
                unsigned short uiNumArguments;   // 04
                unsigned int uiBitStart;     // 08
            };

            ~PackedInstructionStream();   // src: PC_PDB_2019 0x14278a060

        private:
            friend class BSScript::UnlinkedTypes::InstructionStream;

            PackedInstructionStream(void* apInstructionData, unsigned int auiNumInstructionBits,
                                    unsigned int auiJumpTargetBitCount, unsigned int auiLocalVariableBitCount,
                                    unsigned int auiMemberVariableBitCount);   // src: PC_PDB_2019 0x14278a640

        public:

            void Adopt(PackedInstructionStream& arSource);   // src: PC_PDB_2019 0x14278a070

            unsigned int uiNumInstructionBits;      // 00
            unsigned short usJumpTargetBitCount;    // 04
            unsigned char ubLocalVariableBitCount;  // 06
            unsigned char ubMemberVariableBitCount; // 07
            void* pkInstructions;                   // 08
        };
    }

    namespace UnlinkedTypes
    {
        // src: PDB 1.10.155 (class InstructionStream, its nested class InstructionFunctor with virtual slots 0 to 2,
        // its nested struct ArgumentSeqElem, its members and the members ForEachInstruction, Clear and
        // BuildLinkedStreamAndClearSelf)
        class InstructionStream
        {
        public:
            class InstructionFunctor
            {
            public:
                virtual ~InstructionFunctor() {}
                virtual BSContainer::ForEachResult operator()(const ByteCode::Argument& arArgument) = 0;
                virtual BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int auiArgument) = 0;
            };

            struct ArgumentSeqElem
            {
                ArgumentSeqElem* pPrev;          // 00
                ArgumentSeqElem* pNext;          // 08
                unsigned int uiNumUsed;          // 10
                uint8_t unknown014[0x4];
                ByteCode::Argument* pArgumentsA; // 18
            };

            void Clear();   // src: PC_PDB_2019 0x14278ad40
            void ForEachInstruction(InstructionFunctor& arFunctor) const;   // src: PC_PDB_2019 0x14278bed0
            void BuildLinkedStreamAndClearSelf(ByteCode::PackedInstructionStream& arDestStream);

            ScrapHeap* pScrapHeap;                                                   // 00
            unsigned int uiNumInstructions;                                          // 08
            unsigned int uiNumArguments;                                             // 0c
            unsigned int uiLocalVarBitCount;                                         // 10
            unsigned int uiMemberVarBitCount;                                        // 14
            MemoryManager::AutoScrapBuffer ScrapBuffer;                              // 18
            ByteCode::PackedInstructionStream::InstructionInfo* pBaseIntruction;     // 20
            ByteCode::PackedInstructionStream::InstructionInfo* pCurrentInstruction; // 28
            ArgumentSeqElem* pHead;                                                  // 30
            ArgumentSeqElem* pCurrent;                                               // 38
            ArgumentSeqElem** ppTail;                                                // 40
        };

        // src: PDB 1.10.155 (class CountInstructionInfo, its base, members, constructor, GetNumJumpBits and
        // GetNumInstructionBits; its call operators and destructor are declared only)
        namespace
        {
            class CountInstructionInfo : public InstructionStream::InstructionFunctor
            {
            public:
                CountInstructionInfo(unsigned int auiLocalVarBitCount, unsigned int auiMemberVarBitCount)
                    : uiNumInstructionBits(0),
                      uiNumJumps(0),
                      uiNumOutputArgs(0),
                      uiLocalVarBitCount(auiLocalVarBitCount),
                      uiMemberVarBitCount(auiMemberVarBitCount)
                {
                }

                unsigned int GetNumJumpBits() const
                {
                    unsigned int uiBits = 1;
                    while ((1u << uiBits) <= uiNumInstructionBits + uiNumJumps * uiBits)
                        ++uiBits;
                    return uiBits;
                }

                unsigned int GetNumInstructionBits() const
                {
                    return uiNumInstructionBits + GetNumJumpBits() * uiNumJumps;
                }

                ~CountInstructionInfo() {}

                BSContainer::ForEachResult operator()(const ByteCode::Argument& arArgument);
                BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int auiArgument);

                unsigned int uiNumInstructionBits;              // 08
                unsigned int uiNumJumps;                        // 0c
                unsigned int uiNumOutputArgs;                   // 10
                unsigned int uiCurArg;                          // 14
                const unsigned int uiLocalVarBitCount;          // 18
                const unsigned int uiMemberVarBitCount;         // 1c
            };
        }

        // src: PC_PDB_2019 0x14278b4e0
        void InstructionStream::BuildLinkedStreamAndClearSelf(ByteCode::PackedInstructionStream& arDestStream)
        {
            AutoMemContext memContext(MC_VM_TYPES, false, __FILE__, __LINE__);
            CountInstructionInfo functor(uiLocalVarBitCount, uiMemberVarBitCount);
            ForEachInstruction(functor);

            unsigned int uiJumpTargetBitCount = functor.GetNumJumpBits();
            unsigned int uiNumInstructionBits = functor.GetNumInstructionBits();
            unsigned int uiBufferSize = ((uiNumInstructionBits + 31) >> 5) << 2;
            void* pkBuffer = MemoryManager::Instance().Allocate(uiBufferSize, 0, false);
            memset(pkBuffer, 0, uiBufferSize);

            BSBitWriter writer(pkBuffer, 0);
            BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> jumpOffsetsA;

            ByteCode::PackedInstructionStream::InstructionInfo* pInstruction = pBaseIntruction;
            ByteCode::Argument* pArgumentsA = 0;
            unsigned int uiNumUsed = 0;
            InstructionStream::ArgumentSeqElem* pCurrentElem = 0;

            for (unsigned int uiInst = 0; uiInst < uiNumInstructions; ++pInstruction, ++uiInst)
            {
                pInstruction->uiBitStart = writer.GetBitOffset(pkBuffer);
                unsigned int uiNumArgs = pInstruction->uiNumArguments;
                writer.Write(pInstruction->eOpcode, ByteCode::OPCODE_BITS);
                if (pInstruction->eOpcode == ByteCode::CallMethod || pInstruction->eOpcode == ByteCode::CallStatic)
                {
                    writer.Write(uiNumArgs - 3, 9);
                }
                else if (pInstruction->eOpcode == ByteCode::CallParent)
                {
                    writer.Write(uiNumArgs - 2, 9);
                }

                while (uiNumArgs > 0)
                {
                    if (uiNumUsed == 0)
                    {
                        if (pCurrentElem)
                            pScrapHeap->Deallocate(pCurrentElem);
                        pCurrentElem = pHead;
                        pHead = pCurrentElem->pNext;
                        pArgumentsA = pCurrentElem->pArgumentsA;
                        uiNumUsed = pCurrentElem->uiNumUsed;
                    }

                    unsigned int uiChunk = uiNumArgs < uiNumUsed ? uiNumArgs : uiNumUsed;
                    for (unsigned int uiArg = 0; uiArg < uiChunk; ++uiArg)
                    {
                        ByteCode::Argument& rArg = pArgumentsA[uiArg];
                        if (uiArg == uiNumArgs - 1 &&
                            (pInstruction->eOpcode == ByteCode::Jump || pInstruction->eOpcode == ByteCode::JumpT ||
                             pInstruction->eOpcode == ByteCode::JumpF))
                        {
                            int ijumpTargetOffset = 0;
                            rArg.FUN_142788f50(ijumpTargetOffset);
                            unsigned int uiTarget = ijumpTargetOffset + uiInst;
                            jumpOffsetsA.Add(writer.GetBitOffset(pkBuffer));
                            writer.Write(uiTarget, uiJumpTargetBitCount);
                        }
                        else
                        {
                            ByteCode::Argument::WriteBitStream(writer, rArg, uiLocalVarBitCount, uiMemberVarBitCount);
                        }
                        rArg.DestructSVal();
                    }

                    uiNumArgs -= uiChunk;
                    uiNumUsed -= uiChunk;
                    pArgumentsA += uiChunk;
                }
            }

            writer.ZeroToAlignment(32);
            if (pCurrentElem)
                pScrapHeap->Deallocate(pCurrentElem);

            for (unsigned int& uiJumpOffset : jumpOffsetsA)
            {
                BSBitWriter jumpWriter(pkBuffer, uiJumpOffset);
                unsigned __int64 uiTargetInstruction = jumpWriter.Peek(uiJumpTargetBitCount);
                jumpWriter.Poke(uiTargetInstruction < uiNumInstructions ? pBaseIntruction[uiTargetInstruction].uiBitStart
                                                                        : uiNumInstructionBits,
                                uiJumpTargetBitCount);
            }

            ByteCode::PackedInstructionStream newStream(pkBuffer, uiNumInstructionBits, uiJumpTargetBitCount,
                                                        uiLocalVarBitCount, uiMemberVarBitCount);
            arDestStream.Adopt(newStream);
            Clear();
        }
    }
}
}   // namespace f4m_14278b4e0
