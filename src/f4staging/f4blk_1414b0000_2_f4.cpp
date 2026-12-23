// src/f4staging/f4blk_1414b0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1414b2160
namespace f4m_1414b2160 {
// Havok: free-list array of physics materials; grow() enlarges the storage and threads the new slots onto the free list.

// src: Havok (class name)
struct hkResult {
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;  // src: Havok
};

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserveExactly(int n)
    {
        if (getCapacity() < n) {
            hkArrayUtil::_reserve(Allocator::get(), this, n, int(sizeof(T)));
        }
    }

    void expandByUnchecked(int n) { m_size += n; }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
struct hknpMaterialId {
    explicit hknpMaterialId(int value) : m_value(static_cast<uint16_t>(value)) {}
    int value() const { return m_value; }

    uint16_t m_value;  // src: Havok
};

// src: Havok (class name)
class hknpMaterial {
public:
    // src: PC_PDB_2019 0x1414b0880
    hknpMaterial();

    // src: Havok (nested type name)
    struct FreeListArrayOperations {
        static void setEmpty(hknpMaterial& material, uint32_t next)
        {
            material.unk1C = -1.0f;
            material.unk08 = next;
        }
    };

    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    float unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

// src: Havok (class name)
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
class hkFreeListArray {
public:
    void grow(int growth);

    hkArray<ELEMENT> m_elements;  // src: Havok
    int m_firstFree;              // src: Havok
};

// src: PC_PDB_2019 0x1414b2160
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
void hkFreeListArray<ELEMENT, INDEX, GROWTH, OPERATIONS>::grow(int growth)
{
    const int oldCapacity = m_elements.getSize();
    int newCapacity = oldCapacity ? oldCapacity * 2 : 1;
    if (oldCapacity + growth > newCapacity) {
        newCapacity = oldCapacity + growth;
    }
    const int numAdded = newCapacity - oldCapacity;
    m_elements.reserveExactly(newCapacity);
    m_elements.expandByUnchecked(numAdded);

    // Link the new slots into the free list, the last one onto the old head.
    const int lastIndex = newCapacity - 1;
    for (int i = oldCapacity; i <= lastIndex; ++i) {
        ELEMENT* element = &m_elements[INDEX(i).value()];
        const int next = (i < lastIndex) ? i + 1 : m_firstFree;
        new (element) ELEMENT();
        OPERATIONS::setEmpty(*element, next);
    }
    m_firstFree = oldCapacity;
}

template void hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::grow(int);
}   // namespace f4m_1414b2160

// @f4 0x1414b2460
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414b2460 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0hknpThreadSafetyCheck@@QEAA@XZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Base/ThreadSafetyCheck/hknpThreadSafetyCheck.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
extern const char DAT_142dba240[];
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkCriticalSection;
class hknpThreadSafetyCheck;
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	hkCriticalSection(int spinCount);
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	hknpThreadSafetyCheck();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
hknpThreadSafetyCheck::hknpThreadSafetyCheck()
:	m_criticalSection(0)
{
	(void)sizeof(hkCriticalSection);
	m_enabled = true;
	m_state.m_numReaders = 0; m_state.m_numWriters = 0; m_state.m_writerThreadId = 0xffffff;
	if (((*(unsigned int*)&m_state) & 0xffffff00) != 0xffffff00)
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "Thread safety check packing error.";
		if (hkError::messageError(0x3abd4369, assertBuf, DAT_142dba240, 28))
		{
			__debugbreak();
		}
	}
}
}   // namespace f4m_1414b2460
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414b2640
namespace f4m_1414b2640 {
class hkCriticalSection
{
public:
    CRITICAL_SECTION section;               // the Windows lock (name is a guess)
};

class hknpThreadSafetyCheck
{
public:
    struct State
    {
        union
        {
            struct
            {
                hkUint32 numReaders : 5;    // read locks held (name is a guess)
                hkUint32 uiUnknownBits : 3; // meaning unknown
                hkUint32 threadId : 24;     // thread id checked by acquireReadAccess (name is a guess)
            };
            hkUint32 uiValue;               // the whole state word (name is a guess)
        };

        // the game's own State::operator=, a single word copy
        State& operator=(const volatile State& other) { uiValue = other.uiValue; return *this; }
    };

    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void releaseReadAccess();
};

// src: PC_PDB_2019 0x1414b2640
void hknpThreadSafetyCheck::releaseReadAccess()
{
    if (m_enabled)
    {
        EnterCriticalSection(&m_criticalSection.section);
        State oldState;
        oldState = m_state;
        m_state.numReaders--;
        if (m_state.numReaders >= oldState.numReaders)
        {
            char assertBuf[512];            // message buffer the error stream writes into
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Reader underflow. Mismatched acquireReadAccess()/releaseReadAccess()?";
            if (hkError::messageError(0x731c1473, assertBuf, "Base\\ThreadSafetyCheck\\hknpThreadSafetyCheck.cpp", 75))
            {
                __debugbreak();
            }
        }
        LeaveCriticalSection(&m_criticalSection.section);
    }
}
}   // namespace f4m_1414b2640
