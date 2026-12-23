// src/f4staging/f4blk_140cf0000_9_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <string.h>
#include <new>

// @f4 0x140cf97d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140cf97d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct _FILETIME
{
    uint32_t dwLowDateTime;
    uint32_t dwHighDateTime;
};

// src: PC_PDB_2019 (class layout)
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (class layout)
template <typename CharType, int MaxLength, typename MemoryPolicy>
class BSStringT : private MemoryPolicy
{
public:
    BSStringT()
        : pString(0)
        , sLen(0)
        , sMaxLen(0)
    {
    }

    BSStringT(const CharType* string, uint64_t length = 0)
        : pString(0)
        , sLen(0)
        , sMaxLen(0)
    {
        Set(string, length);
    }

    BSStringT(const BSStringT& other)
        : pString(0)
        , sLen(0)
        , sMaxLen(0)
    {
        Set(other.QString(), 0);
    }

    ~BSStringT()
    {
        CharType* p = pString;
        if (p)
        {
            MemoryManager::Instance().Deallocate(p, false);
            pString = 0;
        }
    }

    __declspec(noalias) bool Set(const CharType* string, uint64_t length);
    BSStringT& operator+=(const CharType* string);

    const CharType* QString() const { return pString ? pString : ""; }
    uint32_t QLength() const { return sLen == 0xffff ? static_cast<uint32_t>(strlen(pString)) : sLen; }
    void SetLength(uint64_t length) { sLen = static_cast<uint16_t>(length <= 0xffff ? length : 0xffff); }
    void SetChar(uint64_t index, const CharType& value)
    {
        if (pString && index < QLength())
        {
            pString[index] = value;
            if (value == 0)
                SetLength(index);
        }
    }

    CharType* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (class layout)
template <typename ElementType, typename AllocatorType>
class BSTArray : public AllocatorType, public BSTArrayBase
{
public:
    ElementType& operator[](uint32_t index)
    {
        return static_cast<ElementType*>(AllocatorType::data)[index];
    }

    uint32_t QSize() const { return BSTArrayBase::size; }

    void InitialReserve(uint32_t count)
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        BSTArrayBase::InitialReserve(functor, count, sizeof(ElementType));
    }

    void Insert(uint32_t index, const ElementType& element)
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        if (BSTArrayBase::InsertUninitialized(functor, AllocatorType::data, AllocatorType::QAllocSize(), index, sizeof(ElementType)))
            new (&operator[](index)) ElementType(element);
    }

    void RemoveLast()
    {
        operator[](QSize() - 1).~ElementType();
        --BSTArrayBase::size;
    }

    ~BSTArray()
    {
        ElementType* elements = static_cast<ElementType*>(AllocatorType::data);
        if (elements)
        {
            uint32_t count = QSize();
            for (uint32_t i = 0; i < count; ++i)
            {
                elements[i].~ElementType();
            }
            AllocatorType::Deallocate();
            BSTArrayBase::size = 0;
        }
    }
};

typedef BSTArray<BSString, BSScrapArrayAllocator> BSScrapArray;

namespace BSStringUtilities
{
    template <typename StringType, typename AllocatorType>
    void Split(const char* string, const char* delimiters, BSTArray<StringType, AllocatorType>& array, bool allowEmpty);
}

bool FUN_140cefbb0(const char* saveName);
uint64_t FUN_140cf3350(const char* fileID);

extern uint32_t DAT_143789b1c;
extern uint32_t DAT_143789b18;

// src: PC_PDB_2019 (class layout)
struct SavefileMetadata
{
    char FileNameA[260];
    _FILETIME CreationTimestamp;
    uint64_t PlayerLevel;
    uint32_t FilenameVersion;
    uint32_t SaveGameNumber;
    uint64_t PlayerID;
    BSString PlayerName;
    BSString PlayerLocID;
    BSString PlayTime;
    bool IsValid;
    bool HasSaveNumber;
    bool NeedsSync;
    bool Modded;
    bool Survival;

    void FillDataFromFileName(const char* apSaveName);
};

// src: PC_PDB_2019 0x140cf97d0
void SavefileMetadata::FillDataFromFileName(const char* apSaveName)
{
    strcpy_s(FileNameA, sizeof(FileNameA), apSaveName);

    BSScrapArray stringA;
    stringA.InitialReserve(16);
    BSStringUtilities::Split(apSaveName, "_", stringA, true);

    IsValid = false;
    if (stringA.QSize() != 0)
    {
        FilenameVersion = static_cast<uint32_t>(_strtoui64(stringA[stringA.QSize() - 1].QString(), NULL, 10));
        switch (FilenameVersion)
        {
        case 1:
            IsValid = stringA.QSize() >= 8;
            break;
        case 2:
            IsValid = stringA.QSize() >= 7 && stringA.QSize() <= 8;
            break;
        default:
            IsValid = false;
            break;
        }
        stringA.RemoveLast();
    }

    if (IsValid)
    {
        HasSaveNumber = true;

        const char* saveName = stringA[0].QString();
        if (_strnicmp(saveName, "Autosave", 8) == 0)
            SaveGameNumber = static_cast<uint32_t>(_strtoui64(saveName + 8, NULL, 10));
        else if (saveName && _strnicmp(saveName, "Save", 4) == 0)
            SaveGameNumber = static_cast<uint32_t>(_strtoui64(saveName + 4, NULL, 10));
        else if (saveName && _strnicmp(saveName, "Quicksave", 9) == 0)
            SaveGameNumber = static_cast<uint32_t>(_strtoui64(saveName + 9, NULL, 10));
        else if (FUN_140cefbb0(saveName))
            SaveGameNumber = static_cast<uint32_t>(_strtoui64(saveName + 8, NULL, 10));
        else
            IsValid = false;
    }

    if (IsValid)
    {
        PlayerID = FUN_140cf3350(stringA[1].QString());
        if (stringA[1].QLength() > 8)
        {
            if ((PlayerID >> 32) & DAT_143789b1c)
                Survival = true;
            if ((PlayerID >> 32) & DAT_143789b18)
                Modded = true;
            BSString playername(stringA[1].QString() + ((Survival && Modded) ? 10u : 9u), 0);
            stringA.Insert(2, playername);
        }

        PlayerLevel = _strtoui64(stringA[stringA.QSize() - 1].QString(), NULL, 10);
        stringA.RemoveLast();

        if (stringA[stringA.QSize() - 1].QLength() == 14)
        {
            BSString workString(stringA[stringA.QSize() - 1].QString(), 4);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 4, 2);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 6, 2);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 8, 2);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 10, 2);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 12, 2);
            _strtoui64(workString.QString(), NULL, 10);
        }
        stringA.RemoveLast();

        PlayTime.Set(stringA[stringA.QSize() - 1].QString(), 0);
        stringA.RemoveLast();

        PlayerLocID.Set(stringA[stringA.QSize() - 1].QString(), 0);
        stringA.RemoveLast();

        switch (FilenameVersion)
        {
        case 1:
        {
            PlayerName.Set(stringA[2].QString(), 0);
            for (uint32_t i = 3; i < stringA.QSize(); ++i)
            {
                PlayerName += "_";
                PlayerName += stringA[i].QString();
            }
            break;
        }
        case 2:
        {
            PlayerName.Set(stringA[2].QString(), 0);

            const char* encodedName = stringA[2].pString;
            uint64_t decodedLength = 0;
            if (encodedName && encodedName[0] != '\0')
            {
                char encodedByteString[3];
                while (encodedName[0] != '\0' && encodedName[1] != '\0')
                {
                    for (int64_t i = 0; i < 2; ++i)
                    {
                        char encodedChar = *encodedName++;
                        if ((encodedChar >= '0' && encodedChar <= '9') || (encodedChar >= 'A' && encodedChar <= 'F'))
                            encodedByteString[i] = encodedChar;
                        else
                        {
                            IsValid = false;
                            break;
                        }
                    }
                    if (!IsValid)
                        break;

                    encodedByteString[2] = '\0';
                    PlayerName.SetChar(decodedLength, static_cast<char>(_strtoui64(encodedByteString, NULL, 16)));
                    ++decodedLength;
                }
                if (decodedLength)
                    PlayerName.SetChar(decodedLength, '\0');
            }
            break;
        }
        default:
            IsValid = false;
            break;
        }
    }
}
}   // namespace f4m_140cf97d0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
