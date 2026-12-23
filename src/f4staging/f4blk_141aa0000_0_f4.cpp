// src/f4staging/f4blk_141aa0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa0730
namespace f4m_141aa0730 {
// src: PC_PDB_2019 0x141aa0730

struct hkContainerHeapAllocator;

struct hkMemoryAllocatorVTable
{
    void* m_slots[8];
};

struct hkMemoryAllocatorObject
{
    hkMemoryAllocatorVTable* m_vtable;
};

extern hkMemoryAllocatorObject DAT_14382a4d0;

template <typename T, typename A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacity;

    hkArray() : m_data(0), m_size(0), m_capacity(0x80000000) {}
    ~hkArray()
    {
        m_size = 0;
        if (m_capacity >= 0)
        {
            typedef void (__fastcall* FreeBlock)(void*, void*, int);
            FreeBlock freeBlock = (FreeBlock)((void**)DAT_14382a4d0.m_vtable)[4];
            freeBlock(&DAT_14382a4d0, m_data, m_capacity & 0x3fffffff);
        }
    }
};

class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream(hkArray<char, hkContainerHeapAllocator>& buffer);
    hkOstream& operator<<(char c);
    hkOstream& operator<<(const char* s);
    void printf(const char* fmt, ...);

    unsigned __int64 m_refCount;
    void* m_writer;
};

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        float m_value[12];
        unsigned int m_count[12];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        unsigned int m_userFlags;
        unsigned int m_totalCallCountForChildren;
        unsigned short m_type;
        unsigned short m_flags;
    };

    struct CombinedThreadSummaryOptions
    {
        int m_indentationToFirstTimerValue;
        int m_timerColumnWidth;
        int m_tabSpacingForTimerNames;
        int m_tabSpacingForTimerValues;
        bool m_displayPartialTree;
        unsigned char m_pad[7];
        Node* m_activeNode;
        char m_rightArrowChar;
        char m_downArrowChar;
        bool m_useTabsNotSpacesForColumns;
        bool m_showUnaccountedForTimes;
    };

    static int findMaxTimerNameIndent(Node* node, int start, int tabSpacing, bool displayPartialTree);
    static void showCombinedThreadSummaryRec(hkOstream& os, Node* node, int first, int numThreads, int numSpus, const CombinedThreadSummaryOptions& options);

    static void showCombinedThreadSummaryForSingleFrame(Node* node, int numThreads, int numSpus, hkOstream& os, CombinedThreadSummaryOptions& options);
};

// src: PC_PDB_2019 0x141aa0730
void hkMonitorStreamAnalyzer::showCombinedThreadSummaryForSingleFrame(Node* node, int numThreads, int numSpus, hkOstream& os, CombinedThreadSummaryOptions& options)
{
    options.m_indentationToFirstTimerValue = findMaxTimerNameIndent(node, 0, options.m_tabSpacingForTimerNames, options.m_displayPartialTree);

    hkArray<char, hkContainerHeapAllocator> textLine;
    hkOstream lineOs(textLine);
    lineOs.printf("Timer Name");

    if (numThreads > 1 || numSpus > 0)
    {
        for (int i = 0; i < numThreads; ++i)
        {
            if (options.m_useTabsNotSpacesForColumns)
            {
                lineOs << '\t';
            }
            else
            {
                int spaces = options.m_timerColumnWidth * i - textLine.m_size + options.m_indentationToFirstTimerValue;
                if (spaces > 0)
                {
                    unsigned __int64 k = (unsigned int)spaces;
                    do
                    {
                        lineOs << ' ';
                    } while (--k != 0);
                }
            }
            lineOs.printf("Thread %d", i);
        }

        for (int i = 0; i < numSpus; ++i)
        {
            if (options.m_useTabsNotSpacesForColumns)
            {
                lineOs << '\t';
            }
            else
            {
                int spaces = (i + numThreads) * options.m_timerColumnWidth - textLine.m_size + options.m_indentationToFirstTimerValue;
                if (spaces > 0)
                {
                    unsigned __int64 k = (unsigned int)spaces;
                    do
                    {
                        lineOs << ' ';
                    } while (--k != 0);
                }
            }
            lineOs.printf("Spu %d", i);
        }
    }

    os << textLine.m_data;
    os.printf("\n\n");

    showCombinedThreadSummaryRec(os, node, 0, numThreads, numSpus, options);
}
}   // namespace f4m_141aa0730

// @f4 0x141aa0940
namespace f4m_141aa0940 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkMonitorStreamAnalyzer {
public:
    struct Node {
        enum NodeType { NODE_TYPE_TIMER, NODE_TYPE_DIRECTORY, NODE_TYPE_SINGLE };
        enum { NUM_VALUES = 12 };
        Node(Node* parent, const char* name, NodeType type);
        float m_value[NUM_VALUES];                                // 00
        unsigned m_count[NUM_VALUES];                             // 30
        hkArray<Node*, hkContainerHeapAllocator> m_children;      // 60
        uint64_t m_absoluteStartTime;                             // 70
        Node* m_parent;                                           // 78
        const char* m_name;                                       // 80
        unsigned m_userFlags;                                     // 88
        unsigned m_threadData;                                    // 8c (not set by this ctor)
        uint16_t m_type;                                          // 90
        uint16_t m_threadId;                                      // 92
    };
};

// src: PC_PDB_2019 0x141aa0940
hkMonitorStreamAnalyzer::Node::Node(Node* parent, const char* name, NodeType type)
    : m_parent(parent), m_name(name), m_userFlags(0), m_type(static_cast<uint16_t>(type)) {
    if (parent)
        parent->m_children.pushBack(this);
    for (int i = 0; i < NUM_VALUES; i++) {
        m_value[i] = 0;
        m_count[i] = 0;
    }
    m_absoluteStartTime = 0;
    m_threadId = 0;
}
}   // namespace f4m_141aa0940

// @f4 0x141aa0c80
namespace f4m_141aa0c80 {
struct Node_141aa0c80 {
    char pad[0x60];
    hkArray<Node_141aa0c80*> m_children;
    char pad2[0x98 - 0x70];

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Node_141aa0c80));
        }
    }

    ~Node_141aa0c80();
};

Node_141aa0c80::~Node_141aa0c80() {
    for (int i = 0; i < m_children.getSize(); ++i) {
        delete m_children[i];
    }
}
}   // namespace f4m_141aa0c80
