// src/f4staging/f4blk_1400d0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x1400d51f0
namespace f4m_1400d51f0 {
struct FixedString;
extern FixedString DAT_1458d0750;
extern int DAT_1458d0758;
extern "C" void DAT_142b545f0(void);
extern "C" int atexit(void (*)(void));

FixedString* FUN_141b41d40(void*, const char*);
void* FUN_141b41d70(void*, const void*);
void FUN_141b41e60(void*);

struct FixedString {
    BSStringPool::Entry* pData;

    FixedString() {}
    FixedString(const char* str) {
        FUN_141b41d40(this, str);
    }
    FixedString(const FixedString& other) {
        FUN_141b41d70(this, &other);
    }
    ~FixedString() {
        FUN_141b41e60(this);
    }
    bool operator==(const FixedString& other) const {
        return pData == other.pData;
    }
};

struct Form {
    virtual void vf0();
    virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8();
    virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28();
    virtual void vf29(); virtual void vf30(); virtual void vf31(); virtual void vf32();
    virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36();
    virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40();
    virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48();
    virtual void vf49(); virtual void vf50(); virtual void vf51(); virtual void vf52();
    virtual const char* GetTextForParsedSubTag(const FixedString& subTag);
};

struct TextPair {
    FixedString First;
    Form* Second;
};

class PairArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    const TextPair* begin() const { return empty() ? 0 : static_cast<const TextPair*>(data); }
    const TextPair* end() const { return empty() ? 0 : static_cast<const TextPair*>(data) + size; }
};

struct TextPairParserFunc {
    const PairArray& rPairArray;

    const char* FUN_1400d51f0(const char* apTag, const char* apSubTag, const char* apLabel) const;
};

const char* TextPairParserFunc::FUN_1400d51f0(const char* apTag, const char* apSubTag, const char* apLabel) const
{
    const char* result = 0;
    if (apTag != 0 && apLabel != 0 && !rPairArray.empty()) {
        if ((DAT_1458d0758 & 1) == 0) {
            DAT_1458d0758 |= 1;
            FUN_141b41d40(&DAT_1458d0750, "Token");
            atexit(DAT_142b545f0);
        }
        FixedString tag(apTag);
        if (tag == DAT_1458d0750) {
            FixedString label(apLabel);
            for (const TextPair& item : rPairArray) {
                TextPair pair(item);
                if (pair.First == label) {
                    if (pair.Second != 0) {
                        FixedString tmp;
                        result = pair.Second->GetTextForParsedSubTag(*FUN_141b41d40(&tmp, apSubTag));
                    }
                    break;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d51f0
