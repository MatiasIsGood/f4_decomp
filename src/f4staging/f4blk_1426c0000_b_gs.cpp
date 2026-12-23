// src/f4staging/f4blk_1426c0000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426cb910
namespace f4m_1426cb910 {
namespace bnet {
namespace _impl {

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}
    StringRef(const StringRef& arOther) : pText(arOther.pText), uiLength(arOther.uiLength) {}
    void clear()
    {
        pText = 0;
        uiLength = 0;
    }

    // Copies into the in-game id or the annotation.
    void FUN_1426c9530(_impl::TextBuffer<0x100>* apText) const;
    // Copies into the name.
    void FUN_1426a1120(_impl::TextBuffer<0x48>* apText) const;
    // Copies into the description.
    void FUN_1426c97c0(_impl::TextBuffer<0xd8>* apText) const;
    // Copies into the business id.
    void FUN_1426c9710(_impl::TextBuffer<0x60>* apText) const;
    // Copies into the buid.
    void FUN_1426629d0(_impl::TextBuffer<0x38>* apText) const;
    // Reads the creation date.
    void FUN_1426a1070(_impl::TextBuffer<0x38>* apDate) const;

    const char* pText;
    size_t uiLength;
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named string child.
    ErrorCode FUN_1426a0030(const char* apName, StringRef* apValue) const;
};

// A value that may be unset, kept in raw storage.  src: f4decomp_symbols.json (mangled names)
template <class T, int N>
class __declspec(align(16)) Optional {
public:
    bool IsSet() const { return m_bSet; }
    const T& Get() const { return *reinterpret_cast<const T*>(m_acStorage); }

private:
    char m_acStorage[sizeof(T)];
    bool m_bSet;
};

namespace EntitlementsType {

// An entitlement's status.  src: f4decomp_symbols.json (mangled names)
enum Status {
};

}  // namespace EntitlementsType

typedef _impl::TextBuffer<0x200> ErrorText;

namespace ConversionUtil {

// Reads an enum child through its parse function, reporting a missing one in the caller's name.
// src: f4decomp_symbols.json (mangled names)
struct ConvertEnumT {
    template <class T>
    bool operator()(const char* apName, Optional<T, 1> (*apParse)(const char*), T& arValue, bool abOptional) const;

    const char* pFunction;
    const ElementNode* pNode;
    uint64_t* pError;
    ErrorText* pErrorText;
};

}  // namespace ConversionUtil
}  // namespace bnet

// Reads an int child.
struct Unknown1426cb910ConvertInt {
    bool FUN_1426de910(const char* apName, int& arValue, bool abOptional) const;
    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// Reads a bool child.
struct Unknown1426cb910ConvertBool {
    bool FUN_1426de750(const char* apName, bool& arValue, bool abOptional) const;
    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// Reads a 64-bit child.
struct Unknown1426cb910ConvertUInt64 {
    bool FUN_1426de890(const char* apName, uint64_t& arValue, bool abOptional) const;
    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// The platform ids of an item.
struct Unknown1426cb910PlatformIds {
    void* apHeader[4];
    int aiFixed[8];
};

// A platform id, parsed from its name.
struct Unknown1426cb910PlatformId;

// Reads an array of enum children.
struct Unknown1426cb910ConvertEnumArray {
    bool FUN_1426c87e0(const char* apName, bnet::Optional<int, 1> (*apParse)(const char*),
        Unknown1426cb910PlatformIds* apValues, bool abOptional) const;
    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// Reads the not-yet-valid and expired flags into a validity state.
struct Unknown1426cb910ConvertValidity {
    bnet::Optional<int, 1> FUN_1426caee0(const char* apNotYetValid, const char* apExpired) const;

    Unknown1426cb910ConvertBool kConvert;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// An entitlement item.  src: layout from the code
struct Unknown1426cb910Item {
    int iEntitlementId;                                 // 000
    int iEntitlementValidity;                           // 004
    int iMappingId;                                     // 008
    int iMappingValidity;                               // 00c
    bnet::_impl::TextBuffer<0x100> kInGameId;           // 010
    bnet::_impl::TextBuffer<0x48> kName;                // 120
    bnet::_impl::TextBuffer<0xd8> kDescription;         // 178
    bnet::_impl::TextBuffer<0x60> kBusinessId;          // 260
    bnet::EntitlementsType::Status eStatus;             // 2d0
    int iFranchiseId;                                   // 2d4
    int iProductId;                                     // 2d8
    int iPublisherId;                                   // 2dc
    int iCategoryId;                                    // 2e0
    bnet::_impl::TextBuffer<0x38> kCreationDate;        // 2e8
    bool bConsumable;                                   // 330
    bool bStackable;                                    // 331
    bool bConsumed;                                     // 332
    uint64_t uiQuantity;                                // 338
    bnet::_impl::TextBuffer<0x38> kBuid;                // 340
    bnet::_impl::TextBuffer<0x100> kAnnotation;         // 388
    Unknown1426cb910PlatformIds kPlatformIds;           // 498
    char acPlatforms[0x10];                             // 4d8
};

// Parses an entitlement status name.
bnet::Optional<bnet::EntitlementsType::Status, 1> FUN_1426cc240(const char* apName);
// Parses a platform name.
bnet::Optional<int, 1> FUN_1426cbe20(const char* apName);
// Reads the platforms list.
void FUN_1426c9b60(bnet::StringRef aPlatforms, char* apPlatforms);
// Formats into the error text.
void FUN_142694bc0(bnet::ErrorText* apText, const char* apFormat, ...);

// The reply's field names, the caller's name ("ConvertItem") and the "%s: \"%s\" not found in JSON" format.
extern const char DAT_1430723f8[];
extern const char DAT_142df56c0[];
extern const char DAT_143072408[];
extern const char DAT_143072418[];
extern const char DAT_143072430[];
extern const char DAT_143072448[];
extern const char DAT_143072460[];
extern const char DAT_143072470[];
extern const char DAT_142d1edac[];
extern const char DAT_142d1bce0[];
extern const char DAT_143072488[];
extern const char DAT_1430723c8[];
extern const char DAT_1430723b8[];
extern const char DAT_1430723a8[];
extern const char DAT_143072398[];
extern const char DAT_143072498[];
extern const char DAT_1430605f8[];
extern const char DAT_142ec7020[];
extern const char DAT_1430724a8[];
extern const char DAT_1430724b8[];
extern const char DAT_1430724c8[];
extern const char DAT_1430724d8[];
extern const char DAT_1430682b8[];
extern const char DAT_1430724e8[];
extern const char DAT_1430543c0[];
extern const char DAT_14306a278[];

// Reads an entitlement item: ids, validity, names, flags, quantity and platforms.
// src: reasoned from the code (bnet SDK ConvertItem, named by its own error text)
void FUN_1426cb910(const bnet::ElementNode* apNode, Unknown1426cb910Item* apItem, uint64_t* apError,
    bnet::ErrorText* apErrorText)
{
    const char* const pFunction = DAT_1430723f8;
    Unknown1426cb910ConvertInt kConvertInt = { pFunction, apNode, apError, apErrorText };
    Unknown1426cb910ConvertUInt64 kConvertUInt64 = { pFunction, apNode, apError, apErrorText };
    Unknown1426cb910ConvertBool kConvertBool = { pFunction, apNode, apError, apErrorText };
    Unknown1426cb910ConvertEnumArray kConvertArray;
    {
        bnet::ConversionUtil::ConvertEnumT kConvertEnum = { pFunction, apNode, apError, apErrorText };
        kConvertArray.pFunction = pFunction;
        kConvertArray.pNode = apNode;
        kConvertArray.pError = apError;
        kConvertArray.pErrorText = apErrorText;
        if (!kConvertEnum(DAT_142df56c0, FUN_1426cc240, apItem->eStatus, false)) {
            return;
        }
    }
    if (!kConvertInt.FUN_1426de910(DAT_143072408, apItem->iEntitlementId, false)) {
        return;
    }
    if (!kConvertInt.FUN_1426de910(DAT_143072418, apItem->iMappingId, false)) {
        return;
    }
    Unknown1426cb910ConvertValidity kConvertValidity = { kConvertBool, apError, apErrorText };
    {
        bnet::Optional<int, 1> kValidity = kConvertValidity.FUN_1426caee0(DAT_143072448, DAT_143072430);
        if (!kValidity.IsSet()) {
            return;
        }
        apItem->iEntitlementValidity = kValidity.Get();
    }
    {
        bnet::Optional<int, 1> kValidity = kConvertValidity.FUN_1426caee0(DAT_143072470, DAT_143072460);
        if (!kValidity.IsSet()) {
            return;
        }
        apItem->iMappingValidity = kValidity.Get();
    }
    {
        bnet::StringRef kValue;
        if (apNode->FUN_1426a0030(DAT_142d1edac, &kValue) == bnet::ElementNode::kOK) {
            kValue.FUN_1426a1120(&apItem->kName);
            kValue.clear();
            if (apNode->FUN_1426a0030(DAT_142d1bce0, &kValue) == bnet::ElementNode::kOK) {
                kValue.FUN_1426c97c0(&apItem->kDescription);
                kValue.clear();
                if (apNode->FUN_1426a0030(DAT_143072488, &kValue) == bnet::ElementNode::kOK) {
                    kValue.FUN_1426c9710(&apItem->kBusinessId);
                }
                if (!kConvertInt.FUN_1426de910(DAT_1430723c8, apItem->iFranchiseId, false)) {
                    return;
                }
                if (!kConvertInt.FUN_1426de910(DAT_1430723b8, apItem->iProductId, false)) {
                    return;
                }
                if (!kConvertInt.FUN_1426de910(DAT_1430723a8, apItem->iCategoryId, false)) {
                    return;
                }
                if (!kConvertInt.FUN_1426de910(DAT_143072398, apItem->iPublisherId, false)) {
                    return;
                }
                kValue.clear();
                if (apNode->FUN_1426a0030(DAT_143072498, &kValue) == bnet::ElementNode::kOK) {
                    kValue.FUN_1426c9530(&apItem->kInGameId);
                }
                kValue.clear();
                if (apNode->FUN_1426a0030(DAT_1430605f8, &kValue) == bnet::ElementNode::kOK) {
                    kValue.FUN_1426629d0(&apItem->kBuid);
                    kValue.clear();
                    if (apNode->FUN_1426a0030(DAT_142ec7020, &kValue) == bnet::ElementNode::kOK) {
                        kValue.FUN_1426a1070(&apItem->kCreationDate);
                        if (!kConvertBool.FUN_1426de750(DAT_1430724a8, apItem->bConsumable, false)) {
                            return;
                        }
                        if (!kConvertBool.FUN_1426de750(DAT_1430724b8, apItem->bStackable, false)) {
                            return;
                        }
                        kConvertBool.FUN_1426de750(DAT_1430724c8, apItem->bConsumed, true);
                        kConvertUInt64.FUN_1426de890(DAT_1430724d8, apItem->uiQuantity, true);
                        kValue.clear();
                        if (apNode->FUN_1426a0030(DAT_1430682b8, &kValue) == bnet::ElementNode::kOK) {
                            kValue.FUN_1426c9530(&apItem->kAnnotation);
                        }
                        kConvertArray.FUN_1426c87e0(DAT_1430724e8, FUN_1426cbe20, &apItem->kPlatformIds, true);
                        kValue.clear();
                        if (apNode->FUN_1426a0030(DAT_1430543c0, &kValue) == bnet::ElementNode::kOK) {
                            FUN_1426c9b60(kValue, apItem->acPlatforms);
                        }
                        *apError = 0;
                    } else {
                        FUN_142694bc0(apErrorText, DAT_14306a278, pFunction, DAT_142ec7020);
                        *apError = 0x0002000000000005ull;
                    }
                } else {
                    FUN_142694bc0(apErrorText, DAT_14306a278, pFunction, DAT_1430605f8);
                    *apError = 0x0002000000000005ull;
                }
            } else {
                FUN_142694bc0(apErrorText, DAT_14306a278, pFunction, DAT_142d1bce0);
                *apError = 0x0002000000000005ull;
            }
        } else {
            FUN_142694bc0(apErrorText, DAT_14306a278, pFunction, DAT_142d1edac);
            *apError = 0x0002000000000005ull;
        }
    }
}
}   // namespace f4m_1426cb910
