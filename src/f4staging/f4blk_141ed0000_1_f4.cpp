// src/f4staging/f4blk_141ed0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141ed12d0
namespace f4m_141ed12d0 {
// Havok Behavior: checks that every expression of an evaluate-expression modifier compiles.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray() { clearAndDeallocate(); }

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class T, unsigned N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    hkInplaceArray()
    {
        this->m_data = m_storage;
        this->m_size = 0;
        this->m_capacityAndFlags = N | hkArray<T, Allocator>::DONT_DEALLOCATE_FLAG;
    }

    T m_storage[N];
};

// src: Havok (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b01e0
    hkStringPtr& operator=(const char* s);

    const char* m_stringAndFlag;  // src: Havok
};

// src: Havok (class name)
class hkStringBuf {
public:
    hkStringBuf()
    {
        m_string.m_size = 1;
        m_string.m_data[0] = 0;
    }

    // src: PC_PDB_2019 0x14175b8e0
    hkStringBuf(const hkStringPtr& s);

    // src: PC_PDB_2019 0x14175c4a0
    hkStringBuf& operator+=(const char* s);

    const char* cString() const { return m_string.m_data; }

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;  // src: Havok
};

// src: Havok (namespace name)
namespace hkString {
    // src: PC_PDB_2019 0x141654810
    int sprintf(char* buf, const char* fmt, ...);
}

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    uint32_t m_memSizeAndRefCount;  // src: Havok
    uint32_t unk0c;
};

template <class V, class Allocator>
class hkStringMap;

class hkbContext;
class hkbCharacter;

// src: Havok (class name)
class hkbCompiledExpressionSet : public hkReferencedObject {
public:
    // src: Havok (class name)
    struct Token {
        float m_data;      // src: Havok
        int8_t m_type;     // src: Havok
        int8_t m_operator; // src: Havok
        uint16_t unk06;
    };

    // src: PC_PDB_2019 0x141a62df0
    hkbCompiledExpressionSet();

    // src: PC_PDB_2019 0x141a62e30
    bool addExpression(const char* expression, hkStringMap<int, hkContainerHeapAllocator>* variableIndices,
                       hkStringMap<int, hkContainerHeapAllocator>* eventIndices, hkStringBuf& errorString);

    hkArray<Token> m_rpn;                  // src: Havok
    hkArray<int> m_expressionToRpnIndex;   // src: Havok
    int8_t m_numExpressions;               // src: Havok
};

// src: Havok (class name)
struct hkbExpressionData {
    hkStringPtr m_expression;         // src: Havok
    int m_assignmentVariableIndex;    // src: Havok
    int m_assignmentEventIndex;       // src: Havok
    uint64_t unk10;
};

// src: Havok (class name)
class hkbExpressionDataArray : public hkReferencedObject {
public:
    hkArray<hkbExpressionData> m_expressionsData;  // src: Havok
};

// src: Havok (class name)
class hkbEvaluateExpressionModifier {
public:
    // src: PC_PDB_2019 0x141ed12d0
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

private:
    // src: PC_PDB_2019 0x141ed17c0
    static bool parseLHS(hkStringBuf& expression, hkStringBuf& errorString, int& eventIndex, int& variableIndex,
                         const hkbContext* context, const hkStringMap<int, hkContainerHeapAllocator>* variableIndices);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkbExpressionDataArray* m_expressions;  // src: Havok
};

extern const char DAT_142e9e748[];

// src: PC_PDB_2019 0x141ed12d0
bool hkbEvaluateExpressionModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (m_expressions && m_expressions->m_expressionsData.getSize() != 0) {
        hkStringBuf errorBuf;
        bool valid = true;
        hkbCompiledExpressionSet compiledSet;
        for (int i = 0; i < m_expressions->m_expressionsData.getSize(); i++) {
            char prefix[100];
            hkString::sprintf(prefix, DAT_142e9e748, i);
            hkStringBuf message;
            message += prefix;
            hkStringBuf expression(m_expressions->m_expressionsData[i].m_expression);
            hkbExpressionData& data = m_expressions->m_expressionsData[i];
            bool ok = parseLHS(expression, message, data.m_assignmentEventIndex, data.m_assignmentVariableIndex, 0, 0);
            ok &= compiledSet.addExpression(expression.cString(), 0, 0, message);
            if (!ok) {
                errorBuf += message.cString();
                valid = false;
            }
        }
        if (!valid) {
            errorString = errorBuf.cString();
        }
        return valid;
    }
    return true;
}

}   // namespace f4m_141ed12d0

// @f4 0x141ed1e20
namespace f4m_141ed1e20 {
typedef signed char hkBool;

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& other);

private:
    const char* m_string;
};

struct hkbExpressionData
{
    hkStringPtr m_expression;
    int m_assignmentVariableIndex;
    int m_assignmentEventIndex;
    signed char m_eventMode;
    hkBool m_raisedEvent;
    hkBool m_wasTrueInPreviousFrame;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141ed1e20
template <>
void hkArrayUtil::constructWithArray<hkbExpressionData>(
    hkbExpressionData* t, int n, const hkbExpressionData* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkbExpressionData(tcopy[i]);
}
}   // namespace f4m_141ed1e20
