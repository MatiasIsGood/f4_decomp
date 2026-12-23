// src/f4staging/f4blk_1426e0000_5_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x1426e59a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1426e59a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual uint32_t Seek(uint64_t aOffset, uint32_t aMode) const = 0;
    virtual uint32_t Read(uint64_t aNumBytes, void* apBuffer) const = 0;

    template <class T>
    bool Read(T& arValue) const {
        T value;
        if (Read(sizeof(T), &value) == 0) {
            arValue = value;
            return true;
        }
        return false;
    }
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            T* p = static_cast<T*>(this->data);
            uint32_t count = this->size;
            if (count != 0) {
                size_t remaining = count;
                do {
                    p->~T();
                    ++p;
                } while (--remaining != 0);
            }
            this->Deallocate();
            this->size = 0;
        }
    }

    bool SetSize(uint32_t aNewSize);

    T& operator[](uint32_t aIndex) {
        return static_cast<T*>(this->data)[aIndex];
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSScript {

struct IHandleReaderWriter;

class TypeInfo {
public:
    enum RawType {
        kNone = 0
    };
};

namespace BoundScript {

enum DiffType {
    kDiffNone = 0
};

class SimpleValue {
public:
    uint32_t eType : 16;
    DiffType eDiffType : 16;
    int64_t data[2];

    ~SimpleValue();
    void FromArray(const BSScrapArray<SimpleValue>& arArray);
};

}

class ObjectBindPolicy {
protected:
    static bool ReadString(const BSStorage& aStorage, BSFixedString& arsName);

private:
    static bool ReadSingleValue(TypeInfo::RawType aeRawType, const IHandleReaderWriter& aHandleReaderWriter,
                                unsigned short ausHandleVersion, const BSStorage& aStorage,
                                BoundScript::SimpleValue& arValue);
    static bool ReadPropertyValue(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter,
                                  unsigned short ausHandleVersion, BSFixedString& arsName,
                                  BoundScript::SimpleValue& arValue);
};

}

// src: PC_PDB_2019 0x1426e59a0
bool BSScript::ObjectBindPolicy::ReadPropertyValue(const BSStorage& aStorage,
                                                   const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                                                   unsigned short ausHandleVersion,
                                                   BSFixedString& arsName,
                                                   BSScript::BoundScript::SimpleValue& arValue) {
    uint8_t ucType = 0;
    bool bSuccess = ReadString(aStorage, arsName) && aStorage.Read(ucType);

    uint8_t ucDiffType = 0;
    bSuccess = bSuccess && aStorage.Read(ucDiffType);
    arValue.eDiffType = static_cast<BoundScript::DiffType>(ucDiffType);

    bool bRet = false;
    if (bSuccess) {
        if ((ucType >= 8 && ucType <= 10) || ucType >= 18) {
            bRet = false;
        } else {
            uint32_t uiType = ucType;
            if (uiType >= 11 && uiType <= 17) {
                TypeInfo::RawType eElemType = static_cast<TypeInfo::RawType>(uiType - 10);
                uint32_t uiCount = 0;
                bRet = aStorage.Read(uiCount);

                BSScrapArray<BoundScript::SimpleValue> arrayValue;
                arrayValue.SetSize(uiCount);

                for (uint32_t i = 0; bRet && i < uiCount; ++i) {
                    bRet = ReadSingleValue(eElemType,
                                           aHandleReaderWriter, ausHandleVersion, aStorage, arrayValue[i]);
                }

                arValue.FromArray(arrayValue);
            } else {
                bRet = bSuccess && ReadSingleValue(static_cast<TypeInfo::RawType>(uiType),
                                                   aHandleReaderWriter, ausHandleVersion, aStorage, arValue);
            }
        }
    }

    return bRet;
}
}   // namespace f4m_1426e59a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
