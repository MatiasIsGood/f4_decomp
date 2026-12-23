// src/f4staging/f4blk_1417f0000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417fa4b0
namespace f4m_1417fa4b0 {
struct hkStructureLayout {
    struct LayoutRules {
        hkUint8 m_bytesInPointer;
        hkUint8 m_littleEndian;
        hkUint8 m_reusePaddingOptimization;
        hkUint8 m_emptyBaseClassOptimization;
    };
};

class hkClass {
public:
    int getNumMembers() const;
    hkClassMember& getMember(int i);
    int getNumDeclaredInterfaces() const;
    const hkClassMember& getDeclaredMember(int i) const;
    int getObjectSize() const;
};

extern "C" hkClass* FUN_1417c4cb0(const hkClassMember* m);
extern "C" hkClass* FUN_1414ff420(hkClass* c);
extern "C" int FUN_1414ffa70(const hkClass* c);
extern "C" int FUN_1417fa330(const hkClassMember* m, int type, int bytesInPtr);
extern "C" void FUN_1417fa4a0(const hkClassMember* m, int offset);
extern "C" void FUN_1414ffa90(hkClass* c, int size);

int getMemberSize(const hkClassMember& member, const hkStructureLayout::LayoutRules& rules, hkClassMember::Type type);

static inline void alignOffset(int& offset, int align) {
    int rem = offset % align;
    if (rem) {
        offset += align - rem;
    }
}

extern "C" void FUN_1417fa4b0(hkClass* klass, const hkStructureLayout::LayoutRules* rules, hkPointerMap<const hkClass*, int>* classesDone, hkBool32 recurse) {
    classesDone->insert(klass, 0);
    if (recurse) {
        int numMembers = klass->getNumMembers();
        for (int i = 0; i < numMembers; ++i) {
            hkClassMember& m = klass->getMember(i);
            if (*(void**)((char*)&m + 8) != 0) {
                if (!classesDone->hasKey(FUN_1417c4cb0(&m))) {
                    FUN_1417fa4b0(FUN_1417c4cb0(&m), rules, classesDone, recurse);
                }
            }
        }
    }

    hkArray<hkClass*, hkContainerTempAllocator> hierarchy;
    hierarchy.reserve(16);
    for (hkClass* c = klass; c != 0; c = FUN_1414ff420(c)) {
        hkClass* tmp = c;
        hierarchy.insertAt(0, tmp);
    }

    int ptrBytes = rules->m_bytesInPointer;
    int offset = 0;
    int maxAlign = 1;
    for (int hi = 0; hi < hierarchy.getSize(); ++hi) {
        hkClass* c = hierarchy[hi];
        for (int i = 0; i < c->getNumDeclaredInterfaces(); ++i) {
            alignOffset(offset, ptrBytes);
            offset += ptrBytes;
            if (ptrBytes > maxAlign) {
                maxAlign = ptrBytes;
            }
        }
        for (int i = 0; i < FUN_1414ffa70(c); ++i) {
            const hkClassMember& m = c->getDeclaredMember(i);
            if (offset == 0 && hi != 0 && rules->m_emptyBaseClassOptimization == 0) {
                offset = 1;
            }
            int align = FUN_1417fa330(&m, m.getType(), rules->m_bytesInPointer);
            if (align > maxAlign) {
                maxAlign = align;
            }
            alignOffset(offset, align);
            hkUint16 curOff = *(const hkUint16*)((const char*)&m + 0x1e);
            if (curOff != offset) {
                FUN_1417fa4a0(&m, offset);
            }
            offset += getMemberSize(m, *rules, (hkClassMember::Type)*(const hkUint8*)((const char*)&m + 0x18));
        }

        int padded = offset;
        alignOffset(padded, maxAlign);
        int objSize = padded ? padded : 1;
        if (c->getObjectSize() != objSize) {
            FUN_1414ffa90(c, objSize);
        }
        if (rules->m_reusePaddingOptimization == 0) {
            offset = padded;
        }
    }
}
}   // namespace f4m_1417fa4b0
