// src/f4staging/f4blk_142780000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <memory>

// @f4 0x14278dd80
namespace f4m_14278dd80 {
namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString and its members)
class BSFixedString
{
public:
    BSFixedString();                                                     // src: PC_PDB_2019 0x141b41ca0
    ~BSFixedString();                                                    // src: PC_PDB_2019 0x141b41e60
    BSFixedString& operator=(const BSFixedString& arOther);              // src: PC_PDB_2019 0x141b41ed0

    BSStringPool::Entry* pData;                                          // 00
};

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    unsigned int QSize() const { return size; }
};

// src: PDB 1.10.155 (class template BSScrapArray over the scrap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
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

// src: PDB 1.10.155 (namespace BSStorageDefs, enumerations ErrorCode and SeekMode, class StreamBuffer and its members)
namespace BSStorageDefs
{
    enum ErrorCode
    {
        NONE = 0,
        FAILED = 1,
        NOTSUPPORTED = 2
    };

    enum SeekMode
    {
        BEGIN = 0,
        CUR = 1,
        END = 2
    };

    class StreamBuffer
    {
    public:
        unsigned __int64 QAvailableSize() const { return Capacity - (pHead - static_cast<unsigned char*>(Buffer.pPtr)); }
        const unsigned char* QBuffer() const { return static_cast<const unsigned char*>(Buffer.pPtr); }
        unsigned __int64 QPosition() const { return pHead - static_cast<unsigned char*>(Buffer.pPtr); }
        void Reset() { pHead = static_cast<unsigned char*>(Buffer.pPtr); }

        unsigned __int64 Capacity;                                       // 00
        MemoryManager::AutoScrapBuffer Buffer;                           // 08
        unsigned char* pHead;                                            // 10
    };
}

// src: PDB 1.10.155 (class BSIntrusiveRefCounted and its member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;                                             // 00
};

// src: PDB 1.10.155 (class BSStorage, its base, virtual slots 0 to 5, the member template Write and its members upStreamBuffer and UseStreamBuffer)
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aOffset, BSStorageDefs::SeekMode aeMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, unsigned char* apData) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const unsigned char* apData) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(T akValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::NONE)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(pBuffer->pHead) = akValue;
                pBuffer->pHead += sizeof(T);
            }
        }
        else
        {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&akValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize)   // src: PC_PDB_2019 0x140466520
    {
        BSStorageDefs::ErrorCode eResult = BSStorageDefs::NONE;
        if (upStreamBuffer->QAvailableSize() < auiSize)
        {
            eResult = FlushStreamBuffer();
            if (eResult == BSStorageDefs::NONE && upStreamBuffer->QAvailableSize() < auiSize)
                eResult = BSStorageDefs::FAILED;
        }
        return eResult;
    }

    BSStorageDefs::ErrorCode FlushStreamBuffer()                             // src: PC_PDB_2019 0x140455910
    {
        BSStorageDefs::ErrorCode eResult = BSStorageDefs::NONE;
        if (UseStreamBuffer && upStreamBuffer && upStreamBuffer->QPosition() > 0)
        {
            UseStreamBuffer = false;
            eResult = Write(upStreamBuffer->QPosition(), upStreamBuffer->QBuffer());
            UseStreamBuffer = true;
            upStreamBuffer->Reset();
        }
        return eResult;
    }

public:
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;              // 10
    bool UseStreamBuffer;                                                     // 18
};

namespace BSScript
{
    // src: PDB 1.10.155 (class IFunction and its nested enumeration FunctionType)
    class IFunction
    {
    public:
        enum FunctionType
        {
            FT_NORMAL = 0,
            FT_PROPERTY_GETTER = 1,
            FT_PROPERTY_SETTER = 2,
            FT_COUNT = 3
        };
    };

    // src: PDB 1.10.155 (namespace ByteCode, enumeration Opcode, class Argument and class PackedInstructionStream with its nested class InstructionInfo)
    namespace ByteCode
    {
        enum Opcode
        {
            Noop = 0,
            OPCODE_MAX = 0x2f
        };

        class Argument;

        class PackedInstructionStream
        {
        public:
            class InstructionInfo;
        };
    }

    // src: PDB 1.10.155 (namespace Internal, class WritableStringTable and its member WriteString)
    namespace Internal
    {
        class WritableStringTable
        {
        public:
            bool WriteString(BSStorage& arOutput, const BSFixedString& arString) const;   // src: PC_PDB_2019 0x14270e9e0

            uint8_t unknown000[0x18];
        };
    }

    namespace UnlinkedTypes
    {
        // src: PDB 1.10.155 (class InstructionStream, its nested class InstructionFunctor with virtual slots 0 to 2, its nested class ArgumentSeqElem, its members and the members QInstructionCount, ForEachInstruction and WriteToStorage)
        class InstructionStream
        {
        public:
            class ArgumentSeqElem;

            class InstructionFunctor
            {
            public:
                virtual ~InstructionFunctor() {}
                virtual BSContainer::ForEachResult operator()(const ByteCode::Argument& arArgument) = 0;
                virtual BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int auiArgument) = 0;
            };

            unsigned int QInstructionCount() const { return uiNumInstructions; }

            bool WriteToStorage(const Internal::WritableStringTable& aStringTable, BSStorage& arOutput) const;
            void ForEachInstruction(InstructionFunctor& arFunctor) const;    // src: PC_PDB_2019 0x14278bed0

            ScrapHeap* pScrapHeap;                                           // 00
            unsigned int uiNumInstructions;                                  // 08
            unsigned int uiNumArguments;                                     // 0c
            unsigned int uiLocalVarBitCount;                                 // 10
            unsigned int uiMemberVarBitCount;                                // 14
            MemoryManager::AutoScrapBuffer ScrapBuffer;                      // 18
            ByteCode::PackedInstructionStream::InstructionInfo* pBaseIntruction;   // 20
            ByteCode::PackedInstructionStream::InstructionInfo* pCurrentInstruction;   // 28
            ArgumentSeqElem* pHead;                                          // 30
            ArgumentSeqElem* pCurrent;                                       // 38
            ArgumentSeqElem** ppTail;                                        // 40
        };

        // src: PDB 1.10.155 (class WriteInstructionsFunctor, its base, its members, the constructor and QSuccess; its call operators are declared only)
        namespace
        {
            class WriteInstructionsFunctor : public InstructionStream::InstructionFunctor
            {
            public:
                WriteInstructionsFunctor(const Internal::WritableStringTable& aStringTable, BSStorage& arOutput)
                    : StringTable(aStringTable), rOutput(arOutput), eOpcode(ByteCode::Noop), uiCurArgument(0), uiNumArguments(0), bValid(true)
                {
                }

                bool QSuccess() const { return bValid; }

                BSContainer::ForEachResult operator()(const ByteCode::Argument& arArgument);
                BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int auiArgument);

                const Internal::WritableStringTable& StringTable;            // 08
                BSStorage& rOutput;                                          // 10
                ByteCode::Opcode eOpcode;                                    // 18
                unsigned int uiCurArgument;                                  // 1c
                unsigned int uiNumArguments;                                 // 20
                bool bValid;                                                 // 24
            };
        }

        // src: PC_PDB_2019 0x14278c000
        bool InstructionStream::WriteToStorage(const Internal::WritableStringTable& aStringTable, BSStorage& arOutput) const
        {
            WriteInstructionsFunctor functor(aStringTable, arOutput);
            ForEachInstruction(functor);
            return functor.QSuccess();
        }

        // src: PDB 1.10.155 (class Function, its members, the members QArgumentCount, QLocalCount, GetArgument and GetLocal)
        class Function
        {
        public:
            unsigned int QArgumentCount() const { return ArgumentNamesA.QSize(); }
            unsigned int QLocalCount() const { return LocalNamesA.QSize(); }

            void GetArgument(unsigned int auiIndex, BSFixedString& arsName, BSFixedString& arsType) const
            {
                arsName = ArgumentNamesA[auiIndex];
                arsType = ArgumentTypesA[auiIndex];
            }

            void GetLocal(unsigned int auiIndex, BSFixedString& arsName, BSFixedString& arsType) const
            {
                arsName = LocalNamesA[auiIndex];
                arsType = LocalTypesA[auiIndex];
            }

            bool WriteToStorage(const Internal::WritableStringTable& aStringTable, BSStorage& arOutput) const;

            BSFixedString sReturnType;                                       // 00
            BSFixedString sDocString;                                        // 08
            bool bNative;                                                    // 10
            bool bStatic;                                                    // 11
            IFunction::FunctionType eFunctionType;                           // 14
            unsigned int uiUserFlags;                                        // 18
            BSScrapArray<BSFixedString> ArgumentNamesA;                      // 20
            BSScrapArray<BSFixedString> ArgumentTypesA;                      // 40
            BSScrapArray<BSFixedString> LocalNamesA;                         // 60
            BSScrapArray<BSFixedString> LocalTypesA;                         // 80
            InstructionStream FunctionCode;                                  // a0
        };

        // src: PC_PDB_2019 0x14278dd80
        bool Function::WriteToStorage(const Internal::WritableStringTable& aStringTable, BSStorage& arOutput) const
        {
            bool bResult = aStringTable.WriteString(arOutput, sReturnType) && aStringTable.WriteString(arOutput, sDocString);
            bResult = bResult && arOutput.Write(uiUserFlags) == BSStorageDefs::NONE;
            unsigned char ucFlags = 0;
            if (bStatic)
                ucFlags |= 1;
            if (bNative)
                ucFlags |= 2;
            bResult = bResult && arOutput.Write<unsigned char>(ucFlags) == BSStorageDefs::NONE;
            bResult = bResult && arOutput.Write<unsigned short>(static_cast<unsigned short>(QArgumentCount())) == BSStorageDefs::NONE;
            for (unsigned int uiArg = 0; bResult && uiArg < QArgumentCount(); ++uiArg)
            {
                BSFixedString sname;
                BSFixedString stype;
                GetArgument(uiArg, sname, stype);
                bResult = aStringTable.WriteString(arOutput, sname) && aStringTable.WriteString(arOutput, stype);
            }
            if (bNative)
            {
                bResult = bResult && arOutput.Write<unsigned short>(0) == BSStorageDefs::NONE && arOutput.Write<unsigned short>(0) == BSStorageDefs::NONE;
                return bResult;
            }
            bResult = bResult && arOutput.Write<unsigned short>(static_cast<unsigned short>(QLocalCount())) == BSStorageDefs::NONE;
            for (unsigned int uiLocal = 0; bResult && uiLocal < QLocalCount(); ++uiLocal)
            {
                BSFixedString sname;
                BSFixedString stype;
                GetLocal(uiLocal, sname, stype);
                bResult = aStringTable.WriteString(arOutput, sname) && aStringTable.WriteString(arOutput, stype);
            }
            if (bResult && arOutput.Write<unsigned short>(static_cast<unsigned short>(FunctionCode.QInstructionCount())) == BSStorageDefs::NONE && FunctionCode.WriteToStorage(aStringTable, arOutput))
                return true;
            return false;
        }
    }
}
}   // namespace f4m_14278dd80
