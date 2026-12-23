// src/f4staging/f4blk_1426b0000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426b50a0
namespace f4m_1426b50a0 {
extern void (*DAT_1465a34c0)(void*);
extern const char DAT_142c4c18c[];

// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_142684860(Url* url, const char* segment);
void FUN_1426848d0(Url* url, const char* key, const char* value);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
class UgcBrowseInfo
{
public:
    char unk0000[0x1258];
    char filterBlock[0x68];
    int page;
    int numberResults;
};

class UgcUtil
{
public:
    static Url GenerateBrowseUrlByAuthor(const char* basePath, const UgcBrowseInfo& info, const char* authorId);
};
}

void FUN_1426b4c70(const bnet::UgcBrowseInfo* info, const void* filters, Url* url);

// A number formatted as text for a query value.
struct NumberText
{
    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[128];

    NumberText() : first(nullptr), limit(nullptr), length(0)
    {
        local[0] = 0;
        last = first;
    }
    ~NumberText()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    void FUN_14262b1f0(const char* format, ...);
    const char* Data() const { return limit - first ? first : local; }
};

// src: PDB 1.10.155 0x1426b50a0
Url bnet::UgcUtil::GenerateBrowseUrlByAuthor(const char* basePath, const UgcBrowseInfo& info, const char* authorId)
{
    Url url(basePath);
    FUN_142684860(&url, "author");
    NumberText number;
    number.FUN_14262b1f0(DAT_142c4c18c, info.page);
    FUN_1426848d0(&url, "page", number.Data());
    number.FUN_14262b1f0(DAT_142c4c18c, info.numberResults);
    FUN_1426848d0(&url, "number_results", number.Data());
    FUN_1426848d0(&url, "author_id", authorId);
    FUN_1426b4c70(&info, &info.filterBlock, &url);
    return url;
}
}   // namespace f4m_1426b50a0
