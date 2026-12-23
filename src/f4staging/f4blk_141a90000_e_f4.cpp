// src/f4staging/f4blk_141a90000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141a9e170
namespace f4m_141a9e170 {
// src: PC_PDB_2019 0x141a9e170
// Minimal stand-ins for the Havok types used by hkVdbCommandWriter::writeCommand.
class hkBool {
public:
    hkBool() : m_bool(0) {}
    operator unsigned char() const { return m_bool != 0; }
    char m_bool;
};

class hkStreamWriter {
public:
    virtual ~hkStreamWriter() {}
    virtual void hkUnused0() {}
    virtual void hkUnused1() {}
    virtual void hkUnused2() {}
    virtual void hkUnused4() {}
    virtual int write(const void* buffer, int length) { (void)buffer; return length; }
    virtual void hkUnused3() {}
    int m_refCount;
};

class hkOArchive {
public:
    hkOArchive(hkStreamWriter* writer, hkBool byteSwap);
    virtual ~hkOArchive();
    char m_reserved[0x18];
};

// src: PC_PDB_2019 0x141a9e170
void FUN_1417c5950(hkOArchive* archive, unsigned char value);
// src: PC_PDB_2019 0x141a9e170
void FUN_1417c5a10(hkOArchive* archive, unsigned int value);

class hkArrayChar {
public:
    char* m_data;
    int m_size;
    int m_capacity;
};

class hkVdbCommandWriter : public hkStreamWriter {
public:
    hkArrayChar m_buffer;
    hkStreamWriter* m_writer;
    int m_writePos;
    unsigned char m_command;
protected:
    // src: PC_PDB_2019 0x141a9e170
    void writeCommand(hkBool final);
};

void hkVdbCommandWriter::writeCommand(hkBool final)
{
    {
        hkOArchive os(m_writer, hkBool());
        FUN_1417c5a10(&os, static_cast<unsigned int>(m_writePos + 2));
        FUN_1417c5950(&os, m_command);
        FUN_1417c5950(&os, final);
    }
    m_writer->write(m_buffer.m_data, m_writePos);
    m_writePos = 0;
}
}   // namespace f4m_141a9e170

// @f4 0x141a9e570
namespace f4m_141a9e570 {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator DAT_14382a4d0;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkStringPtr {
public:
    hkStringPtr(const char* string);
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator {};

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
        new (m_data + m_size) T(e);
        m_size++;
    }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

struct hkMonitorStreamColorTable : public hkReferencedObject
{
    struct ColorPair
    {
        ColorPair(const char* name, uint32_t c) : colorName(name), color(c) {}
        ColorPair(const ColorPair& o) : colorName(o.colorName), color(o.color) {}
        hkStringPtr colorName;
        uint32_t color;
    };

    void addColor(const char* name, unsigned int color);

    hkArray<ColorPair, hkContainerHeapAllocator> m_colorPairs;      // 0x10
    unsigned int m_defaultColor;                                    // 0x20
};

// src: PC_PDB_2019 0x141a9e570
void hkMonitorStreamColorTable::addColor(const char* name, unsigned int color)
{
    ColorPair pair(name, color);
    m_colorPairs.pushBack(pair);
}
}   // namespace f4m_141a9e570
