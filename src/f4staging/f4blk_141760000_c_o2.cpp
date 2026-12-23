// src/f4staging/f4blk_141760000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14176c000
namespace f4m_14176c000 {
// Minimal declarations needed for the target's signature. Only the target is defined.
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCollisionCache;
class hknpCollisionCacheStream;
struct hknpCdBodyBase;
struct hknpCollisionCacheDestructReason {
	enum Enum {
		INVALID = -1,
		REMOVED,
		DESTROYED,
		SHAPE_CHANGED,
		NUM_TYPES
	};
};

class hknpShapeKeyArrayCacheCdDetector {
public:
	virtual void destructCollisionCache(hknpSimulationThreadContext const& tl,
		hknpModifierSharedData const& sharedData,
		hknpCollisionCache* cacheToDestruct,
		hknpCollisionCacheStream* childCdCacheStream,
		hknpCollisionCacheStream* childCdCacheStreamPpu,
		hknpCdBodyBase* __restrict cdBodyA,
		hknpCdBodyBase* __restrict cdBodyB,
		hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x14176c000
void hknpShapeKeyArrayCacheCdDetector::destructCollisionCache(
	hknpSimulationThreadContext const& tl,
	hknpModifierSharedData const& sharedData,
	hknpCollisionCache* cacheToDestruct,
	hknpCollisionCacheStream* childCdCacheStream,
	hknpCollisionCacheStream* childCdCacheStreamPpu,
	hknpCdBodyBase* __restrict cdBodyA,
	hknpCdBodyBase* __restrict cdBodyB,
	hknpCollisionCacheDestructReason::Enum reason)
{
}
}   // namespace f4m_14176c000

// @f4 0x14176c010
namespace f4m_14176c010 {
void FUN_14176c010(uint32_t *argument1,uint32_t *argument2,uint32_t *argument3)
{
  if (*(char *)(argument1 + 2) == '\x01') {
    *argument3 = *argument1;
    return;
  }
  if (*(char *)(argument1 + 2) == '\x02') {
    *argument2 = *argument1;
  }
  return;
}
}   // namespace f4m_14176c010

// @f4 0x14176c030
namespace f4m_14176c030 {
// src: PC_PDB_2019 0x14176c030  hknpCollisionCacheConsumer::hknpCollisionCacheConsumer()
struct FUN_14176c030
{
    FUN_14176c030();
};

FUN_14176c030::FUN_14176c030()
{
}
}   // namespace f4m_14176c030

// @f4 0x14176c040
namespace f4m_14176c040 {
// src: PC_PDB_2019 0x14176c040  hkBlockStreamBase::Consumer::Consumer()
struct FUN_14176c040
{
    FUN_14176c040();
};

FUN_14176c040::FUN_14176c040()
{
}
}   // namespace f4m_14176c040

// @f4 0x14176c050
namespace f4m_14176c050 {
// src: PC_PDB_2019 0x14176c050  hknpCollisionCacheConsumer::hknpCollisionCacheConsumer()
struct FUN_14176c050
{
    FUN_14176c050();
};

FUN_14176c050::FUN_14176c050()
{
}
}   // namespace f4m_14176c050

// @f4 0x14176c060
namespace f4m_14176c060 {
// src: PC_PDB_2019 0x14176c060
// Trivial destructor of the 48-byte collision cache consumer; the class name
// is bound to a different address, so this keeps the address name.
void FUN_14176c060()
{
}
}   // namespace f4m_14176c060

// @f4 0x14176c070
namespace f4m_14176c070 {
// src: PC_PDB_2019 (hkBlockStreamBase::Consumer), 48 bytes
class hkBlockStreamBase {
public:
    class Consumer {
    public:
        ~Consumer();
    };
};

// Nothing owned by the base consumer.
// src: PC_PDB_2019 0x14176c070
hkBlockStreamBase::Consumer::~Consumer()
{
}
}   // namespace f4m_14176c070

// @f4 0x14176c080
namespace f4m_14176c080 {
// src: PC_PDB_2019 (hknpCollisionCacheConsumer), 48 bytes
class hknpCollisionCacheConsumer {
public:
    ~hknpCollisionCacheConsumer();
};

// Nothing owned by the base consumer.
// src: PC_PDB_2019 0x14176c080
hknpCollisionCacheConsumer::~hknpCollisionCacheConsumer()
{
}
}   // namespace f4m_14176c080

// @f4 0x14176c090
namespace f4m_14176c090 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14176c090();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14176c090()
{
    return form;
}
}   // namespace f4m_14176c090

// @f4 0x14176c0a0
namespace f4m_14176c0a0 {
class Reader
{
public:
    uint8_t     m_pad000[0x08];  // 0x00
    const char* m_current;       // 0x08
    uint8_t     m_pad010[0x04];  // 0x10
    int         m_counter;       // 0x14
};

const void* FUN_14175e5b0(void* pThis);

const void* FUN_14176c0a0(Reader* pThis, const unsigned char* pData)
{
    if (--pThis->m_counter > 0)
    {
        const char* pNew = pThis->m_current + (pData[9] << 4);
        pThis->m_current = pNew;
        return pNew;
    }
    return FUN_14175e5b0(pThis);
}
}   // namespace f4m_14176c0a0

// @f4 0x14176c0c0
namespace f4m_14176c0c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkBlockStreamBase { class Consumer; }

void const* FUN_14176c0c0(hkBlockStreamBase::Consumer* consumer, uint32_t index);

namespace hkBlockStreamBase
{
class Consumer
{
public:
    uint8_t unknown000[8];
    void const* block;
    uint8_t unknown010[4];
    int32_t count;

protected:
    void const* freeAndAdvanceToNewBlock();
    friend void const* f4m_14176c0c0::FUN_14176c0c0(Consumer*, uint32_t);
};
}

void const* FUN_14176c0c0(hkBlockStreamBase::Consumer* consumer, uint32_t index)
{
    int32_t remaining = consumer->count - 1;
    void const* next = (void const*)((uintptr_t)consumer->block + (uint64_t)(int64_t)(int32_t)index);
    consumer->count = remaining;
    if (remaining > 0)
    {
        consumer->block = next;
        return next;
    }
    return consumer->freeAndAdvanceToNewBlock();
}
}   // namespace f4m_14176c0c0

// @f4 0x14176c0f0
namespace f4m_14176c0f0 {
// hknpCollisionCache: layout from the build's debug information.
struct hknpCollisionCache
{
    int m_bodyA;                              // 0x00
    int m_bodyB;                              // 0x04
    unsigned char m_type;                     // 0x08
    unsigned char m_sizeDiv16;                // 0x09
    unsigned short m_scratch;                 // 0x0A
    unsigned short m_linearTim;               // 0x0C
    unsigned short m_qualityFlagsOrTriggerFlags; // 0x0E
};

class hkBlockStreamBase
{
public:
    class Consumer
    {
    public:
        // src: PC_PDB_2019 0x14176c0f0
        hknpCollisionCache const* FUN_14176c0f0(hknpCollisionCache const* data);

    protected:
        void const* freeAndAdvanceToNewBlock();

    private:
        int unk00;                                    // 0x00
        int unk04;                                    // 0x04
        hknpCollisionCache const* m_current;          // 0x08
        int unk10;                                    // 0x10
        int m_count;                                  // 0x14
    };
};

hknpCollisionCache const* hkBlockStreamBase::Consumer::FUN_14176c0f0(hknpCollisionCache const* data)
{
    int remaining = m_count - 1;
    int size = data->m_sizeDiv16 << 4;
    hknpCollisionCache const* next = reinterpret_cast<hknpCollisionCache const*>(reinterpret_cast<char const*>(m_current) + size);
    m_count = remaining;
    if (remaining > 0)
    {
        m_current = next;
        return next;
    }
    return static_cast<hknpCollisionCache const*>(freeAndAdvanceToNewBlock());
}
}   // namespace f4m_14176c0f0

// @f4 0x14176c120
namespace f4m_14176c120 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkBlockStreamBase { class Consumer; }

void const* FUN_14176c120(hkBlockStreamBase::Consumer* consumer, uint32_t index);

namespace hkBlockStreamBase
{
class Consumer
{
public:
    uint8_t unknown000[8];
    void const* block;
    uint8_t unknown010[4];
    int32_t count;

protected:
    void const* freeAndAdvanceToNewBlock();
    friend void const* f4m_14176c120::FUN_14176c120(Consumer*, uint32_t);
};
}

void const* FUN_14176c120(hkBlockStreamBase::Consumer* consumer, uint32_t index)
{
    int32_t remaining = consumer->count - 1;
    void const* next = (void const*)((uintptr_t)consumer->block + (uint64_t)(int64_t)(int32_t)index);
    consumer->count = remaining;
    if (remaining > 0)
    {
        consumer->block = next;
        return next;
    }
    return consumer->freeAndAdvanceToNewBlock();
}
}   // namespace f4m_14176c120

// @f4 0x14176c150
namespace f4m_14176c150 {
void FUN_14175e860();

void FUN_14176c150(void)
{
    FUN_14175e860();
    return;
}
}   // namespace f4m_14176c150

// @f4 0x14176c160
namespace f4m_14176c160 {
struct hknpCollisionCache
{
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned char m_type;
    unsigned char m_sizeDiv16;
    unsigned short m_scratch;
    unsigned short m_linearTim;
    unsigned short m_qualityFlagsOrTriggerFlags;
};

struct hkBlockStreamBase
{
    struct Block
    {
        char header[0x20];
        char data[1];
    };

    class Writer
    {
    protected:
        void* allocateAndAccessNewBlock();

    public:
        void* vtbl_unused;
        Block* m_currentBlock;      // 0x08
        int m_currentByteLocation;  // 0x10
        int m_numElementsWritten;   // 0x14
    };
};

template <typename T>
struct hkBlockStream
{
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        T* write16(const T* data);
    };
};

// src: PC_PDB_2019 0x14176c160
template <>
hknpCollisionCache* hkBlockStream<hknpCollisionCache>::Writer::write16(const hknpCollisionCache* data)
{
    const int numBytes = data->m_sizeDiv16 << 4;
    char* dest;
    if (m_currentByteLocation + numBytes <= 0xfe0)
        dest = m_currentBlock->data + m_currentByteLocation;
    else
        dest = (char*)allocateAndAccessNewBlock();

    {
        const __m128* s = (const __m128*)data;
        __m128* d = (__m128*)dest;
        int numQuads = numBytes >> 4;
        do
        {
            *d++ = *s++;
        } while (--numQuads > 0);
    }

    m_currentByteLocation += numBytes;
    m_numElementsWritten++;
    return (hknpCollisionCache*)dest;
}
}   // namespace f4m_14176c160

// @f4 0x14176c1e0
namespace f4m_14176c1e0 {
struct hknpCollisionCache
{
    char m_data[0x10];
};

class Writer
{
public:
    hknpCollisionCache* write16(const hknpCollisionCache* src, int size);

    char m_pad8[8];
    char* m_buffer;
    int m_offset;
    int m_blocks;
};

extern "C" void* FUN_14175e7b0(Writer* writer);

// src: PC_PDB_2019 0x14176c1e0
hknpCollisionCache* Writer::write16(const hknpCollisionCache* src, int size)
{
    int offset = m_offset;
    char* dest;
    if (offset + size <= 0xfe0)
        dest = m_buffer + 0x20 + offset;
    else
        dest = (char*)FUN_14175e7b0(this);

    int count = size >> 4;
    const __m128* s = (const __m128*)src;
    __m128* d = (__m128*)dest;
    int i = count;
    do
    {
        *d++ = *s++;
    } while (--i > 0);

    m_offset += size;
    ++m_blocks;
    return (hknpCollisionCache*)dest;
}
}   // namespace f4m_14176c1e0

// @f4 0x14176c2b0
namespace f4m_14176c2b0 {
// Base implementation: the detector keeps no collision cache of its own.
// src: PC_PDB_2019 0x14176c2b0
extern "C" void FUN_14176c2b0()
{
}
}   // namespace f4m_14176c2b0
