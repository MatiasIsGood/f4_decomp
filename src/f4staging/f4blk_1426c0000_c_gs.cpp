// src/f4staging/f4blk_1426c0000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <type_traits>

// @f4 0x1426cc840
namespace f4m_1426cc840 {
// Bethesda.net client: formats an integer category id ("%d") into a temporary string and stores it in the
// owner's parameter set under the key "categoryID" (string in the executable). The owner type is unknown.

namespace bnet
{
    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow (bnet::_impl::FixedString<16,...>): heap vector, length, local buffer.
    class SmallString
    {
    public:
        SmallString()
        {
            m_pHeapBegin = 0;
            m_pHeapCapacity = 0;
            m_uiLength = 0;
            m_acBuffer[0] = 0;
            m_pHeapEnd = 0;
        }

        ~SmallString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[16];   // 20
    };

    // Formats into a string (printf style) and returns it.
    SmallString& FUN_142696df0(SmallString& arString, const char* apFormat, ...);

    class ParameterSet;

    // Stores a named string value.
    void FUN_1426848d0(ParameterSet* apSet, const char* apName, const char* apValue);

    struct CategoryOwner
    {
        ParameterSet* pParameters;   // 00
    };

    void FUN_1426cc840(CategoryOwner* apOwner, int aiCategoryID)
    {
        SmallString kValue;
        FUN_1426848d0(apOwner->pParameters, "categoryID", FUN_142696df0(kValue, "%d", aiCategoryID).c_str());
    }
}
}   // namespace f4m_1426cc840

// @f4 0x1426cc8d0
namespace f4m_1426cc8d0 {
// The Bethesda.net SDK's free hook (no symbol yet).
extern "C" void (*g_1465a34c0)(void* apMemory);

// The SDK's string with a 16-byte inline buffer: heap storage only once it outgrows it.
class DynFixedString
{
public:
	DynFixedString()
	{
		pHeap = 0;
		pHeapEnd = 0;
		uiCapacity = 0;
		Buffer[0] = 0;
		uiLength = 0;
	}
	~DynFixedString()
	{
		if (pHeap)
		{
			g_1465a34c0(pHeap);
		}
	}

	DynFixedString& FUN_142696df0(const char* apFormat, ...);

	const char* c_str() const { return pHeapEnd != pHeap ? pHeap : Buffer; }

	char* pHeap;
	unsigned __int64 uiLength;
	char* pHeapEnd;
	unsigned __int64 uiCapacity;
	char Buffer[16];
};

class QueryParams
{
public:
	void FUN_1426848d0(const char* apName, const char* apValue);
};

// A request builder holding its query parameters (no symbol yet).
struct PagedRequest
{
	void FUN_1426cc8d0(int aiPage);

	QueryParams* pParams;
};

void PagedRequest::FUN_1426cc8d0(int aiPage)
{
	pParams->FUN_1426848d0("page", DynFixedString().FUN_142696df0("%d", aiPage).c_str());
}
}   // namespace f4m_1426cc8d0

// @f4 0x1426cc960
namespace f4m_1426cc960 {
// Bethesda.net client: formats an integer category id ("%d") into a temporary string and stores it in the
// owner's parameter set under the key "size" (string in the executable). The owner type is unknown.

namespace bnet
{
    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow (bnet::_impl::FixedString<16,...>): heap vector, length, local buffer.
    class SmallString
    {
    public:
        SmallString()
        {
            m_pHeapBegin = 0;
            m_pHeapCapacity = 0;
            m_uiLength = 0;
            m_acBuffer[0] = 0;
            m_pHeapEnd = 0;
        }

        ~SmallString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[16];   // 20
    };

    // Formats into a string (printf style) and returns it.
    SmallString& FUN_142696df0(SmallString& arString, const char* apFormat, ...);

    class ParameterSet;

    // Stores a named string value.
    void FUN_1426848d0(ParameterSet* apSet, const char* apName, const char* apValue);

    struct SizeOwner
    {
        ParameterSet* pParameters;   // 00
    };

    void FUN_1426cc960(SizeOwner* apOwner, int aiSize)
    {
        SmallString kValue;
        FUN_1426848d0(apOwner->pParameters, "size", FUN_142696df0(kValue, "%d", aiSize).c_str());
    }
}
}   // namespace f4m_1426cc960

// @f4 0x1426cc9f0
namespace f4m_1426cc9f0 {
extern void (*DAT_1465a34c0)(void* p); // bnet free
extern char DAT_142c4c18c; // format text

// bnet fixed-capacity string layout
struct Str_1426cc9f0
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[16];
    Str_1426cc9f0() : first(0), last(0), end(0), length(0) { buffer[0] = 0; last = first; }
    __forceinline ~Str_1426cc9f0()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

Str_1426cc9f0& FUN_142696df0(Str_1426cc9f0* s, const char* fmt, unsigned int v);
void FUN_1426848d0(void* obj, const char* name, const char* value);

void FUN_1426cc9f0(void** self, unsigned int v)
{
    Str_1426cc9f0 s;
    FUN_1426848d0(*self, "platformID", FUN_142696df0(&s, &DAT_142c4c18c, v).c_str());
}
}   // namespace f4m_1426cc9f0

// @f4 0x1426cca80
namespace f4m_1426cca80 {
// src: REASONED - the string helpers and the shared object it feeds are unnamed in the symbol map.

class DynFixedString;

extern void (*DAT_1465a34c0)(void*);

DynFixedString* FUN_142696df0(DynFixedString* self, const char* format, ...);
void FUN_1426848d0(void* container, const char* key, const char* value);

class DynFixedString
{
public:
    DynFixedString()
        : m_data(0), m_allocEnd(0), m_size(0)
    {
        m_inline[0] = 0;
        m_end = m_data;
    }

    ~DynFixedString()
    {
        if (m_data)
            DAT_1465a34c0(m_data);
    }

    const char* c_str() const { return (m_allocEnd == m_data) ? m_inline : m_data; }

    char* m_data;
    char* m_end;
    char* m_allocEnd;
    size_t m_size;
    char m_inline[0x10];
};

void FUN_1426cca80(void** container, unsigned int id)
{
    DynFixedString str;
    const char* value = FUN_142696df0(&str, "%d", id)->c_str();
    FUN_1426848d0(*container, "productID", value);
}
}   // namespace f4m_1426cca80

// @f4 0x1426ccb10
namespace f4m_1426ccb10 {
extern void (*DAT_1465a34c0)(void*);
extern char DAT_142c4c18c[];
extern const char DAT_1430723c8[];

struct Scratch_1426ccb10
{
    void* data;         // 0x00
    char buf[8];        // 0x08
    void* field10;
    void* field18;
    bool flag;          // 0x20
    void* spare;        // 0x28
    Scratch_1426ccb10() throw() : data(0), field10(0), field18(0), flag(false) { for (int i = 0; i < 8; ++i) buf[i] = 0; }
    ~Scratch_1426ccb10()
    {
        if (data)
            DAT_1465a34c0(data);
    }
};

struct Entry_1426ccb10
{
    char* begin;        // 0x00
    char* pad08;
    char* end;          // 0x10
    char* pad18;
    char inlineBuf[1];  // 0x20
};

struct Sink_1426ccb10;
struct Writer_1426ccb10
{
    Sink_1426ccb10* sink;
};

Entry_1426ccb10* FUN_142696df0(Scratch_1426ccb10* scratch, const char* name, int id);
void FUN_1426848d0(Sink_1426ccb10* sink, const char* key, const char* value);

void FUN_1426ccb10(Writer_1426ccb10* writer, int id)
{
    Scratch_1426ccb10 scratch;
    Entry_1426ccb10* entry = FUN_142696df0(&scratch, DAT_142c4c18c, id);
    const char* value = entry->begin;
    if (entry->end == value)
        value = entry->inlineBuf;
    FUN_1426848d0(writer->sink, DAT_1430723c8, value);
}
}   // namespace f4m_1426ccb10

// @f4 0x1426ccba0
namespace f4m_1426ccba0 {
namespace bnet {
extern void (*DAT_1465a34c0)(void *);
class Url;
extern void FUN_1426848d0(Url *, const char *, const char *);
class SmallString {
public:
  SmallString() {
    m_pHeapBegin = 0;
    m_pHeapCapacity = 0;
    m_uiLength = 0;
    m_acBuffer[0] = 0;
    m_pHeapEnd = 0;
  }

  ~SmallString() {
    if (m_pHeapBegin) {
      DAT_1465a34c0(m_pHeapBegin);
      m_pHeapBegin = 0;
      m_pHeapEnd = 0;
      m_pHeapCapacity = 0;
    }
  }

  const char *c_str() const {
    return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin;
  }

  char *m_pHeapBegin;
  char *m_pHeapEnd;
  char *m_pHeapCapacity;
  uint64_t m_uiLength;
  char m_acBuffer[16];
};

SmallString &FUN_142696df0(SmallString &arString, const char *apFormat, ...);

namespace Entitlements {
template <class T> struct OptionalStorage {
  std::_Align_type<T, sizeof(T)> m_data;
  bool present;
  T &get() { return *reinterpret_cast<T *>(&m_data); }
  const T &get() const { return *reinterpret_cast<const T *>(&m_data); }
  OptionalStorage() : present(false) {}
  OptionalStorage(const OptionalStorage &rhs) : present(rhs.present) {
    if (present)
      new (&m_data) T(rhs.get());
  }
  ~OptionalStorage() {
    if (present) {
      get().~T();
      present = false;
    }
  }
};
class OptionalInt : public OptionalStorage<int> {};
class SearchParameters {
public:
  template <size_t N> struct Text {
    char *first, *last, *limit;
    size_t length;
    char local[N];
    const char *data() const {
      if (limit != first)
        return first;
      return local;
    }
  };
  OptionalInt m_productId, m_categoryId, m_franchiseId, m_platformId;
  Text<128> m_productName;
  Text<40> m_categoryName;
  Text<40> m_franchiseName;
  struct IngameId {
    size_t length, metadata;
    char text[256];
  } m_ingameId;
  OptionalInt m_page, m_pageSize;
  OptionalInt FUN_1426cd1b0() const;
  OptionalInt FUN_1426cd060() const;
  OptionalInt FUN_1426cd0c0() const;
  OptionalInt FUN_1426cd180() const;
  OptionalInt FUN_1426cd120() const;
  OptionalInt FUN_1426cd150() const;
};

// src: PC_PDB_2019 0x1426ccba0
void AppendSearchParams(Url &url, const SearchParameters &params) {
  auto addOptional = [&url](const char *key, const OptionalInt &opt) {
    if (opt.present) {
      SmallString value;
      FUN_1426848d0(&url, key, FUN_142696df0(value, "%d", opt.get()).c_str());
    }
  };

  addOptional("productID", params.FUN_1426cd1b0());
  addOptional("categoryID", params.FUN_1426cd060());
  addOptional("franchiseID", params.FUN_1426cd0c0());
  addOptional("platformID", params.FUN_1426cd180());
  {
    const char *text = params.m_productName.data();
    if (strlen(text))
      FUN_1426848d0(&url, "productName", text);
  }
  {
    const char *text = params.m_categoryName.data();
    if (strlen(text))
      FUN_1426848d0(&url, "categoryName", text);
  }
  {
    const char *text = params.m_franchiseName.data();
    if (strlen(text))
      FUN_1426848d0(&url, "franchiseName", text);
  }
  {
    const char *text = params.m_ingameId.text;
    if (strlen(text))
      FUN_1426848d0(&url, "inGameId", text);
  }
  addOptional("page", params.FUN_1426cd120());
  addOptional("size", params.FUN_1426cd150());
}
} // namespace Entitlements
} // namespace bnet
}   // namespace f4m_1426ccba0
