// src/f4staging/f4blk_142780000_a_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x14278a270
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_14278a270 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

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

// src: PDB 1.10.155 (class BSBitReader and its members, the constructor and Read)
class BSBitReader
{
public:
    BSBitReader(const void* apStreamStart, unsigned __int64 aiStartBitOffset)
        : pPtr(const_cast<unsigned __int64*>(static_cast<const unsigned __int64*>(apStreamStart)) + (aiStartBitOffset >> 6)),
          uiBitOffset(aiStartBitOffset & 63)
    {
    }

    unsigned __int64 Read(unsigned __int64 auiBitCount)
    {
        unsigned __int64 uiValue = *pPtr >> uiBitOffset;
        unsigned __int64 uiTotalBitCount = uiBitOffset + auiBitCount;
        if (uiTotalBitCount > 64)
            uiValue += *(pPtr + 1) << (64 - uiBitOffset);
        uiBitOffset = uiTotalBitCount & 63;
        pPtr += uiTotalBitCount >> 6;
        return uiValue & ((1ui64 << auiBitCount) - 1);
    }

    unsigned int GetBitOffset(const void* apStart) const
    {
        return static_cast<unsigned int>(uiBitOffset + (reinterpret_cast<const char*>(pPtr) - static_cast<const char*>(apStart)) * 8);
    }

    unsigned __int64* pPtr;          // 00
    unsigned __int64 uiBitOffset;    // 08
};

namespace BSScript
{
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

        // src: PDB 1.10.155 (class Argument, its Type enumeration, constructors, destructor, assignment and ReadBitStream)
        class Argument
        {
        public:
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

            Argument()
            {
                memset(this, 0, 8);
                memset(cValBuffer, 0, sizeof(cValBuffer));
            }

            explicit Argument(int aiValue) : kType(IntLit)
            {
                memset(cValBuffer, 0, sizeof(cValBuffer));
                *reinterpret_cast<int*>(cValBuffer) = aiValue;
            }

            ~Argument()
            {
                if (kType == Var || kType == StringLit || kType == TypeName)
                    reinterpret_cast<BSFixedString*>(cValBuffer)->~BSFixedString();
            }

            Argument& operator=(Argument&& aOther)
            {
                Type kTemp = aOther.kType;
                aOther.kType = kType;
                kType = kTemp;
                char cTemp[8];
                memcpy_s(cTemp, sizeof(cTemp), aOther.cValBuffer, sizeof(aOther.cValBuffer));
                memcpy_s(aOther.cValBuffer, sizeof(aOther.cValBuffer), cValBuffer, sizeof(cValBuffer));
                memcpy_s(cValBuffer, sizeof(cValBuffer), cTemp, sizeof(cTemp));
                return *this;
            }

            // Q14: noalias keeps ReadBitStream from invalidating caller's enregistered locals
            __declspec(noalias) static bool ReadBitStream(Argument& arArgument, BSBitReader& arReader, unsigned int auiLocalVarBitCount,
                                      unsigned int auiMemberVarBitCount);   // src: PC_PDB_2019 0x142789120

            Type kType;              // 00
            char cValBuffer[8];      // 04
        };

        // src: PC_PDB_2019 (class PackedInstructionStream, its nested class InstructionFunctor and ForEachInstruction)
        class PackedInstructionStream
        {
        public:
            class InstructionFunctor
            {
            public:
                virtual ~InstructionFunctor() {}
                virtual BSContainer::ForEachResult operator()(Opcode aeOpcode, unsigned int auiBitOffset,
                                                              unsigned int auiNumArguments) = 0;
                virtual BSContainer::ForEachResult operator()(const Argument& arArgument) = 0;
            };

            void ForEachInstruction(InstructionFunctor& apFunctor) const;

            unsigned int uiNumInstructionBits;      // 00
            unsigned short usJumpTargetBitCount;    // 04
            unsigned char ubLocalVariableBitCount;  // 06
            unsigned char ubMemberVariableBitCount; // 07
            void* pkInstructions;                   // 08
        };
    }
}

// src: PC_PDB_2019 0x14278a270
void BSScript::ByteCode::PackedInstructionStream::ForEachInstruction(InstructionFunctor& apFunctor) const
{
    const void* pStart = pkInstructions;
    BSBitReader stream(pStart, 0);
    bool bOK = true;
    bool bContinue = true;
    for (unsigned int uiBitOffset = 0; bOK && bContinue && uiBitOffset < uiNumInstructionBits; uiBitOffset = stream.GetBitOffset(pStart))
    {
        Opcode eOpcode = static_cast<Opcode>(stream.Read(OPCODE_BITS));
        unsigned int uiExtra = 0;
        unsigned int uiJumpArg = 0xFFFFFFFF;
        unsigned int uiNumArgs;
        switch (eOpcode)
        {
        case Noop:
            uiNumArgs = 0;
            break;
        case ArrayFindStruct:
        case ArrayRFindStruct:
            uiNumArgs = 5;
            break;
        case ArrayFindElement:
        case ArrayRFindElement:
            uiNumArgs = 4;
            break;
        case IAdd: case FAdd: case ISubtract: case FSubtract: case IMultiply: case FMultiply: case IDivide:
        case FDivide: case IMod: case CompareEQ: case CompareLT: case CompareLTE: case CompareGT: case CompareGTE:
        case StrCat: case PropGet: case PropSet: case ArrayGetElement: case ArraySetElement: case Is: case StructGet:
        case StructSet: case ArrayAddElements: case ArrayInsertElement: case ArrayRemoveElements:
            uiNumArgs = 3;
            break;
        case Not: case INegate: case FNegate: case Assign: case Cast: case ArrayCreate: case ArrayLength:
            uiNumArgs = 2;
            break;
        case Jump:
            uiJumpArg = 0;
            uiNumArgs = 1;
            break;
        case JumpT:
        case JumpF:
            uiNumArgs = 2;
            uiJumpArg = 1;
            break;
        case CallMethod:
        case CallStatic:
            uiExtra = 1;
        case CallParent:
        {
            unsigned int uiBase = static_cast<unsigned int>(stream.Read(9)) + 2;
            const unsigned int& rBase = uiBase; // Q14: keeps (Read(9) + 2) folded before adding uiExtra
            uiNumArgs = rBase + uiExtra;
            break;
        }
        case Return: case StructCreate: case ArrayRemoveLastElement: case ArrayClearElements:
            uiNumArgs = 1;
            break;
        default:
            bOK = false;
            break;
        }

        if (bOK)
        {
            bContinue = (apFunctor(eOpcode, uiBitOffset, uiNumArgs) == BSContainer::Continue);
            if (bContinue)
            {
                __declspec(align(4)) Argument karg; // Q14: preserves 4-byte stack packing with stream
                bool bArgContinue = true;
                for (unsigned int i = 0; i < uiNumArgs && bOK; ++i)
                {
                    if (i == uiJumpArg)
                        karg = Argument(static_cast<int>(stream.Read(usJumpTargetBitCount)));
                    else
                        bOK = Argument::ReadBitStream(karg, stream, ubLocalVariableBitCount, ubMemberVariableBitCount);
                    if (bOK)
                        bArgContinue = bArgContinue && apFunctor(karg) == BSContainer::Continue;
                }
            }
        }
    }
}
}   // namespace f4m_14278a270
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
