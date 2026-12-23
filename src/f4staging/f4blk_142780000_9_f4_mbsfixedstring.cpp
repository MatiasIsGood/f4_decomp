// src/f4staging/f4blk_142780000_9_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <string.h>

// @f4 0x142789b40
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_142789b40 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142789b40

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int Read(unsigned __int64 auiSize, void* apBuffer) const;   // +0x20

    template <class T>
    __forceinline int ReadVal(T& arOut) const
    {
        T tmp;
        int iErr = Read(sizeof(T), &tmp);
        if (iErr == 0)
            arOut = tmp;
        return iErr;
    }
};

namespace BSScript
{
    namespace Internal
    {
        class ReadableStringTable
        {
        public:
            bool ReadString(const BSStorage& akInput, BSFixedString& arString) const;

            void* spScrapPages;
            void* spEntries;
            int IndexSize;
        };
    }

    namespace ByteCode
    {
        class Argument
        {
        public:
            enum Type
            {
                kNone = 0,
                kIdentifier = 1,
                kString = 2,
                kInt = 3,
                kFloat = 4,
                kBool = 5,
                kLocalVar = 6,
                kMemberVar = 7,
                kStackSelf = 8,
                kTypeCount = 9
            };

            Argument()
            {
                kType = kNone; memset(cValBuffer, 0, sizeof(cValBuffer));
            }
            ~Argument()
            {
                if (kType == kIdentifier || kType == kString || kType == kStackSelf)
                    reinterpret_cast<BSFixedString*>(cValBuffer)->~BSFixedString();
            }

            Argument& operator=(const Argument& arOther);
            __forceinline Argument& operator=(Argument&& arOther)
            {
                Swap(arOther);
                return *this;
            }
            __forceinline void Swap(Argument& arOther)
            {
                if (&arOther != this)
                {
                    Type eTmp = arOther.kType;
                    arOther.kType = kType;
                    kType = eTmp;
                    char cTmp[8];
                    memcpy_s(cTmp, sizeof(cTmp), arOther.cValBuffer, sizeof(cTmp));
                    memcpy_s(arOther.cValBuffer, sizeof(cTmp), cValBuffer, sizeof(cTmp));
                    memcpy_s(cValBuffer, sizeof(cTmp), cTmp, sizeof(cTmp));
                }
            }

            static Argument CreateStr(Type aeType, const BSFixedString& arString)
            {
                Argument kArg;
                *reinterpret_cast<unsigned int*>(kArg.cValBuffer) = 0;
                kArg.kType = aeType;
                *reinterpret_cast<BSFixedString*>(kArg.cValBuffer) = arString;
                return kArg;
            }
            static Argument CreateIntLiteral(int aiVal)
            {
                Argument kArg;
                kArg.kType = kInt;
                *reinterpret_cast<int*>(kArg.cValBuffer) = aiVal;
                return kArg;
            }
            static Argument CreateFloatLiteral(float afVal)
            {
                Argument kArg;
                kArg.kType = kFloat;
                *reinterpret_cast<float*>(kArg.cValBuffer) = afVal;
                return kArg;
            }
            static Argument CreateBoolLiteral(bool abVal)
            {
                Argument kArg;
                kArg.kType = kBool;
                *reinterpret_cast<unsigned int*>(kArg.cValBuffer) = abVal ? 1 : 0;
                return kArg;
            }

            bool ReadFromStorage(const Internal::ReadableStringTable& akStringTable, const BSStorage& akInput);

            Type kType;            // +0x00
            char cValBuffer[8];    // +0x04
        };
    }
}

extern BSScript::ByteCode::Argument DAT_14671eae0;

bool BSScript::ByteCode::Argument::ReadFromStorage(const Internal::ReadableStringTable& akStringTable, const BSStorage& akInput)
{
    *this = DAT_14671eae0;
    bool bResult;
    unsigned char ucType;
    if (akInput.ReadVal(ucType) == 0 && ucType < kTypeCount)
    {
        bResult = true;
        switch (ucType)
        {
        case kNone:
            break;
        case kIdentifier:
            {
                BSFixedString svarName;
                bResult = akStringTable.ReadString(akInput, svarName);
                *this = CreateStr(kIdentifier, svarName);
            }
            break;
        case kString:
            {
                BSFixedString sstringVal;
                bResult = akStringTable.ReadString(akInput, sstringVal);
                *this = CreateStr(kString, sstringVal);
            }
            break;
        case kStackSelf:
            {
                BSFixedString svarName;
                bResult = akStringTable.ReadString(akInput, svarName);
                *this = CreateStr(kStackSelf, svarName);
            }
            break;
        case kInt:
            {
                int iVal = 0;
                bResult = akInput.ReadVal(iVal) == 0;
                *this = CreateIntLiteral(iVal);
            }
            break;
        case kFloat:
            {
                float fVal = 0.0f;
                bResult = akInput.ReadVal(fVal) == 0;
                *this = CreateFloatLiteral(fVal);
            }
            break;
        case kBool:
            {
                bool bVal = false;
                bResult = akInput.ReadVal(bVal) == 0;
                *this = CreateBoolLiteral(bVal);
            }
            break;
        default:
            bResult = false;
            break;
        }
    }
    else
        bResult = false;
    return bResult;
}
}   // namespace f4m_142789b40
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
