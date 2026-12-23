// src/f4staging/f4blk_141a50000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <stdint.h>

// @f4 0x141a540c0
namespace f4m_141a540c0 {
namespace hkbInternal {
namespace hks {
typedef struct { int type; void* value; } HksObject;
typedef struct { HksObject* top; HksObject* base; } ApiStack;
typedef struct { char pad[0x1c8]; HksObject registry; } HksGlobal;
typedef struct { char pad[0x18]; void* m_func; } HksCallFrame;
}
typedef struct {
    char pad0[0x10]; hks::HksGlobal* m_global; char pad1[0x30];
    hks::ApiStack m_apistack; char pad2[0x18];
    hks::HksObject globals; hks::HksObject m_cEnv; char pad3[0x70];
} lua_State;
// src: PC_PDB_2019 0x141a540c0
int hksi_lua_type(lua_State* s, int index)
{
    hks::HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base - 1 + index;
            if (o >= s->m_apistack.top) { goto invalid; }
        } else {
            if (index >= 0) { goto invalid; }
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) { goto invalid; }
        }
    } else if (index == -10000) {
        o = &s->m_global->registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        hks::HksObject* frame = *(hks::HksObject**)((char*)s->m_apistack.base - 8);
        void* env = ((hks::HksCallFrame*)frame)->m_func;
        o = &s->m_cEnv;
        o->type = 5;
        s->m_cEnv.value = env;
    } else {
        int n = -10003 - index;
        hks::HksObject* frame = *(hks::HksObject**)((char*)s->m_apistack.base - 8);
        o = frame + n + 3;
    }
    int t = o->type & 0xf;
    return ((unsigned)(t - 9) > 1) ? t : 6;
invalid:
    return -1;
}
}
}   // namespace f4m_141a540c0

// @f4 0x141a54180
namespace f4m_141a54180 {
struct Container_141a54180
{
    uint8_t unk00[0x48];
    uint8_t* end;                
};

void FUN_141a54180(Container_141a54180* dest, Container_141a54180* src, int count)
{
    if (dest == src)
        return;

    uint8_t* destEnd = dest->end;
    uint8_t* srcEnd = src->end;
    int64_t n = count;
    uint64_t bytes = (uint64_t)n << 4;

    uint8_t* source = destEnd - bytes;
    uint8_t* target = srcEnd;

    for (int64_t i = n; i != 0; --i)
    {
        *(uint64_t*)target = *(uint64_t*)source;
        *(uint64_t*)(target + 8) = *(uint64_t*)(source + 8);
        source += 0x10;
        target += 0x10;
    }

    src->end += bytes;
    dest->end -= bytes;
}
}   // namespace f4m_141a54180

// @f4 0x141a541e0
namespace f4m_141a541e0 {
// src: PC_PDB_2019 0x141a541e0
// hkbInternal::hkss_memoryCopy
// Copies numBytes from source to destination.

namespace hkbInternal
{

void hkss_memoryCopy(char* __restrict destination, char const* __restrict source, unsigned __int64 numBytes)
{
	memcpy(destination, source, numBytes);
}

}   // namespace hkbInternal
}   // namespace f4m_141a541e0

// @f4 0x141a54200
namespace f4m_141a54200 {
// src: PC_PDB_2019 0x141a54200
// hkbInternal::hkss_objectCopy (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): copies script objects.

namespace hkbInternal
{
    // src: PC_PDB_2019 (hkbInternal::HksValue)
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes)
    struct HksObject
    {
        unsigned int t;    // 00
        HksValue v;        // 08
    };

    void hkss_objectCopy(HksObject* __restrict destination, const HksObject* __restrict source, unsigned __int64 numObjects)
    {
        for (unsigned __int64 i = 0; i < numObjects; ++i)
            destination[i] = source[i];
    }
}
}   // namespace f4m_141a54200

// @f4 0x141a54260
namespace f4m_141a54260 {
namespace hkbInternal {

struct HksGlobal
{
    void* (*m_alloc)(void* ud, void* ptr, size_t osize, size_t nsize);     // 0x00
    void* m_ud;                                                           // 0x08
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
};

namespace hks {

struct GettableProfiler
{
    struct NodeC
    {
        NodeC() throw() { for (int i = 0; i < 14; ++i) m_counts[i] = 0; }
        uint64_t m_counts[14];
    };

    struct NodeB
    {
        void inc(lua_State* s, unsigned int b, bool hasMt, unsigned int c);

        NodeC* m_children[14];
        uint64_t m_mtFreq[14];
    };
};

// src: PC_PDB_2019 0x141a54260
void GettableProfiler::NodeB::inc(lua_State* s, unsigned int b, bool hasMt, unsigned int c)
{
    if (!m_children[b])
    {
        NodeC* memory = (NodeC*)s->m_global->m_alloc(s->m_global->m_ud, 0, 0, sizeof(NodeC));
        NodeC* node = memory ? new (memory) NodeC() : 0;
        m_children[b] = node;
    }
    if (hasMt)
        ++m_mtFreq[b];
    ++m_children[b]->m_counts[c];
}

}
}
}   // namespace f4m_141a54260

// @f4 0x141a542f0
namespace f4m_141a542f0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a542f0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template unsigned short& HksDynamicVector<unsigned short, 16, 2>::increment();
    }
}
}   // namespace f4m_141a542f0

// @f4 0x141a54390
namespace f4m_141a54390 {
namespace hkbInternal
{
    struct lua_State;


    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54390
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template unsigned int& HksDynamicVector<unsigned int, 256, 2>::increment();
    }
}
}   // namespace f4m_141a54390

// @f4 0x141a54470
namespace f4m_141a54470 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { struct Method; }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54470
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::Method*& HksDynamicVector<hks::Method*, 8, 2>::increment();
    }
}
}   // namespace f4m_141a54470

// @f4 0x141a54510
namespace f4m_141a54510 {
namespace hkbInternal {
struct lua_State;
namespace hks {
enum AllocTypes {};
void* getMemoryNoHeader(lua_State* state, size_t size, AllocTypes type);
namespace Preprocessor {
struct Action { char data[48]; };
}
template <typename T, int N, int M>
class HksDynamicVector {
public:
    struct Node {
        char buffer[N * 48];
        T* begin;
        Node* next;
        Node* prev;
    };
    T& FUN_141a54510();
    lua_State* m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;
};

// src: PC_PDB_2019 0x141a54510
template <typename T, int N, int M>
T& HksDynamicVector<T, N, M>::FUN_141a54510()
{
    T* current = m_bufferNextPlace;
    m_bufferCurrentPlace = current;
    m_bufferNextPlace = current + 1;
    Node* node = m_currentNode;
    if (m_bufferNextPlace >= (T*)((char*)node->begin + N * 48)) {
        if (node->next) {
            m_currentNode = node->next;
        } else {
            Node* fresh = (Node*)getMemoryNoHeader(m_state, sizeof(Node), (AllocTypes)33);
            Node* result;
            if (fresh) {
                Node* last = m_currentNode;
                fresh->begin = (T*)fresh;
                fresh->next = 0;
                fresh->prev = last;
                last->next = fresh;
                result = fresh;
            } else {
                result = 0;
            }
            m_storageSize += N;
            m_currentNode = result;
        }
        m_bufferNextPlace = m_currentNode->begin;
    }
    ++m_size;
    return *current;
}
template class HksDynamicVector<Preprocessor::Action, 32, 2>;
}
}
}   // namespace f4m_141a54510

// @f4 0x141a545f0
namespace f4m_141a545f0 {
namespace hkbInternal
{
    struct lua_State;

    struct HksObject { uint64_t unk00; uint64_t unk08; };

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a545f0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template HksObject& HksDynamicVector<HksObject, 32, 2>::increment();
    }
}
}   // namespace f4m_141a545f0

// @f4 0x141a546d0
namespace f4m_141a546d0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace Method { struct LocalInfo { uint64_t unk00; uint64_t unk08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a546d0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::Method::LocalInfo& HksDynamicVector<hks::Method::LocalInfo, 16, 2>::increment();
    }
}
}   // namespace f4m_141a546d0

// @f4 0x141a547b0
namespace f4m_141a547b0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { struct NamePart { uint64_t unk00; uint64_t unk08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a547b0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::NamePart& HksDynamicVector<hks::CodeGenerator::NamePart, 4, 2>::increment();
    }
}
}   // namespace f4m_141a547b0

// @f4 0x141a54850
namespace f4m_141a54850 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace Preprocessor { struct Statement { uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8; uint64_t unkC0; uint64_t unkC8; uint64_t unkD0; uint64_t unkD8; uint64_t unkE0; uint64_t unkE8; uint64_t unkF0; uint64_t unkF8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8; uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8; uint64_t unk3F0; uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4A0; uint64_t unk4A8; uint64_t unk4B0; uint64_t unk4B8; uint64_t unk4C0; uint64_t unk4C8; uint64_t unk4D0; uint64_t unk4D8; uint64_t unk4E0; uint64_t unk4E8; uint64_t unk4F0; uint64_t unk4F8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598; uint64_t unk5A0; uint64_t unk5A8; uint64_t unk5B0; uint64_t unk5B8; uint64_t unk5C0; uint64_t unk5C8; uint64_t unk5D0; uint64_t unk5D8; uint64_t unk5E0; uint64_t unk5E8; uint64_t unk5F0; uint64_t unk5F8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54850
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::Preprocessor::Statement& HksDynamicVector<hks::Preprocessor::Statement, 4, 1>::increment();
    }
}
}   // namespace f4m_141a54850

// @f4 0x141a54930
namespace f4m_141a54930 {
namespace hkbInternal
{
    struct lua_State;

    struct hksInstruction { uint32_t unk00; };

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54930
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hksInstruction& HksDynamicVector<hksInstruction, 256, 2>::increment();
    }
}
}   // namespace f4m_141a54930

// @f4 0x141a54a10
namespace f4m_141a54a10 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class BlockState { public: uint64_t unk00; uint64_t unk08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54a10
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::BlockState& HksDynamicVector<hks::CodeGenerator::BlockState, 16, 2>::increment();
    }
}
}   // namespace f4m_141a54a10

// @f4 0x141a54af0
namespace f4m_141a54af0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class ConstructorState { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8; uint64_t unkC0; uint64_t unkC8; uint64_t unkD0; uint64_t unkD8; uint64_t unkE0; uint64_t unkE8; uint64_t unkF0; uint64_t unkF8; uint64_t unk100; uint64_t unk108; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54af0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::ConstructorState& HksDynamicVector<hks::CodeGenerator::ConstructorState, 4, 2>::increment();
    }
}
}   // namespace f4m_141a54af0

// @f4 0x141a54bd0
namespace f4m_141a54bd0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class ExpDescription { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54bd0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::ExpDescription& HksDynamicVector<hks::CodeGenerator::ExpDescription, 4, 2>::increment();
    }
}
}   // namespace f4m_141a54bd0

// @f4 0x141a54cb0
namespace f4m_141a54cb0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class ExpDescription { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54cb0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::ExpDescription& HksDynamicVector<hks::CodeGenerator::ExpDescription, 8, 2>::increment();
    }
}
}   // namespace f4m_141a54cb0

// @f4 0x141a54d90
namespace f4m_141a54d90 {
namespace hkbInternal {

struct lua_State;

namespace hks {

enum AllocTypes {
    ALLOC_TYPE_CODEGEN = 0x21
};

void* getMemoryNoHeader(hkbInternal::lua_State* state, size_t size, AllocTypes type);

class CodeGenerator {
public:
    class FunctionGenerationState {
    public:
        class ExpListEntry {
        public:
            char m_storage[344];
        };
    };
};

template <typename T, int N, int Growth>
class HksDynamicVector {
public:
    struct Node {
        T m_data[N];
        T* m_buffer;
        Node* m_next;
        Node* m_prev;

        explicit Node(Node* prev)
            : m_buffer(m_data), m_next(nullptr), m_prev(prev) {
            prev->m_next = this;
        }
    };

    hkbInternal::lua_State* m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;

    T& increment();
};

// src: PC_PDB_2019 0x141a54d90
template <>
CodeGenerator::FunctionGenerationState::ExpListEntry&
HksDynamicVector<CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::increment() {
    CodeGenerator::FunctionGenerationState::ExpListEntry* ret = m_bufferNextPlace;
    m_bufferCurrentPlace = ret;
    m_bufferNextPlace = ret + 1;
    if (m_bufferNextPlace >= m_currentNode->m_buffer + 4) {
        if (m_currentNode->m_next != nullptr) {
            m_currentNode = m_currentNode->m_next;
        } else {
            void* mem = getMemoryNoHeader(m_state, sizeof(Node), ALLOC_TYPE_CODEGEN);
            Node* newNode = mem ? new (mem) Node(m_currentNode) : nullptr;
            m_storageSize += 4;
            m_currentNode = newNode;
        }
        m_bufferNextPlace = m_currentNode->m_buffer;
    }
    ++m_size;
    return *ret;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a54d90

// @f4 0x141a54e70
namespace f4m_141a54e70 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class FunctionGenerationState { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8; uint64_t unkC0; uint64_t unkC8; uint64_t unkD0; uint64_t unkD8; uint64_t unkE0; uint64_t unkE8; uint64_t unkF0; uint64_t unkF8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8; uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8; uint64_t unk3F0; uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4A0; uint64_t unk4A8; uint64_t unk4B0; uint64_t unk4B8; uint64_t unk4C0; uint64_t unk4C8; uint64_t unk4D0; uint64_t unk4D8; uint64_t unk4E0; uint64_t unk4E8; uint64_t unk4F0; uint64_t unk4F8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598; uint64_t unk5A0; uint64_t unk5A8; uint64_t unk5B0; uint64_t unk5B8; uint64_t unk5C0; uint64_t unk5C8; uint64_t unk5D0; uint64_t unk5D8; uint64_t unk5E0; uint64_t unk5E8; uint64_t unk5F0; uint64_t unk5F8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688; uint64_t unk690; uint64_t unk698; uint64_t unk6A0; uint64_t unk6A8; uint64_t unk6B0; uint64_t unk6B8; uint64_t unk6C0; uint64_t unk6C8; uint64_t unk6D0; uint64_t unk6D8; uint64_t unk6E0; uint64_t unk6E8; uint64_t unk6F0; uint64_t unk6F8; uint64_t unk700; uint64_t unk708; uint64_t unk710; uint64_t unk718; uint64_t unk720; uint64_t unk728; uint64_t unk730; uint64_t unk738; uint64_t unk740; uint64_t unk748; uint64_t unk750; uint64_t unk758; uint64_t unk760; uint64_t unk768; uint64_t unk770; uint64_t unk778; uint64_t unk780; uint64_t unk788; uint64_t unk790; uint64_t unk798; uint64_t unk7A0; uint64_t unk7A8; uint64_t unk7B0; uint64_t unk7B8; uint64_t unk7C0; uint64_t unk7C8; uint64_t unk7D0; uint64_t unk7D8; uint64_t unk7E0; uint64_t unk7E8; uint64_t unk7F0; uint64_t unk7F8; uint64_t unk800; uint64_t unk808; uint64_t unk810; uint64_t unk818; uint64_t unk820; uint64_t unk828; uint64_t unk830; uint64_t unk838; uint64_t unk840; uint64_t unk848; uint64_t unk850; uint64_t unk858; uint64_t unk860; uint64_t unk868; uint64_t unk870; uint64_t unk878; uint64_t unk880; uint64_t unk888; uint64_t unk890; uint64_t unk898; uint64_t unk8A0; uint64_t unk8A8; uint64_t unk8B0; uint64_t unk8B8; uint64_t unk8C0; uint64_t unk8C8; uint64_t unk8D0; uint64_t unk8D8; uint64_t unk8E0; uint64_t unk8E8; uint64_t unk8F0; uint64_t unk8F8; uint64_t unk900; uint64_t unk908; uint64_t unk910; uint64_t unk918; uint64_t unk920; uint64_t unk928; uint64_t unk930; uint64_t unk938; uint64_t unk940; uint64_t unk948; uint64_t unk950; uint64_t unk958; uint64_t unk960; uint64_t unk968; uint64_t unk970; uint64_t unk978; uint64_t unk980; uint64_t unk988; uint64_t unk990; uint64_t unk998; uint64_t unk9A0; uint64_t unk9A8; uint64_t unk9B0; uint64_t unk9B8; uint64_t unk9C0; uint64_t unk9C8; uint64_t unk9D0; uint64_t unk9D8; uint64_t unk9E0; uint64_t unk9E8; uint64_t unk9F0; uint64_t unk9F8; uint64_t unkA00; uint64_t unkA08; uint64_t unkA10; uint64_t unkA18; uint64_t unkA20; uint64_t unkA28; uint64_t unkA30; uint64_t unkA38; uint64_t unkA40; uint64_t unkA48; uint64_t unkA50; uint64_t unkA58; uint64_t unkA60; uint64_t unkA68; uint64_t unkA70; uint64_t unkA78; uint64_t unkA80; uint64_t unkA88; uint64_t unkA90; uint64_t unkA98; uint64_t unkAA0; uint64_t unkAA8; uint64_t unkAB0; uint64_t unkAB8; uint64_t unkAC0; uint64_t unkAC8; uint64_t unkAD0; uint64_t unkAD8; uint64_t unkAE0; uint64_t unkAE8; uint64_t unkAF0; uint64_t unkAF8; uint64_t unkB00; uint64_t unkB08; uint64_t unkB10; uint64_t unkB18; uint64_t unkB20; uint64_t unkB28; uint64_t unkB30; uint64_t unkB38; uint64_t unkB40; uint64_t unkB48; uint64_t unkB50; uint64_t unkB58; uint64_t unkB60; uint64_t unkB68; uint64_t unkB70; uint64_t unkB78; uint64_t unkB80; uint64_t unkB88; uint64_t unkB90; uint64_t unkB98; uint64_t unkBA0; uint64_t unkBA8; uint64_t unkBB0; uint64_t unkBB8; uint64_t unkBC0; uint64_t unkBC8; uint64_t unkBD0; uint64_t unkBD8; uint64_t unkBE0; uint64_t unkBE8; uint64_t unkBF0; uint64_t unkBF8; uint64_t unkC00; uint64_t unkC08; uint64_t unkC10; uint64_t unkC18; uint64_t unkC20; uint64_t unkC28; uint64_t unkC30; uint64_t unkC38; uint64_t unkC40; uint64_t unkC48; uint64_t unkC50; uint64_t unkC58; uint64_t unkC60; uint64_t unkC68; uint64_t unkC70; uint64_t unkC78; uint64_t unkC80; uint64_t unkC88; uint64_t unkC90; uint64_t unkC98; uint64_t unkCA0; uint64_t unkCA8; uint64_t unkCB0; uint64_t unkCB8; uint64_t unkCC0; uint64_t unkCC8; uint64_t unkCD0; uint64_t unkCD8; uint64_t unkCE0; uint64_t unkCE8; uint64_t unkCF0; uint64_t unkCF8; uint64_t unkD00; uint64_t unkD08; uint64_t unkD10; uint64_t unkD18; uint64_t unkD20; uint64_t unkD28; uint64_t unkD30; uint64_t unkD38; uint64_t unkD40; uint64_t unkD48; uint64_t unkD50; uint64_t unkD58; uint64_t unkD60; uint64_t unkD68; uint64_t unkD70; uint64_t unkD78; uint64_t unkD80; uint64_t unkD88; uint64_t unkD90; uint64_t unkD98; uint64_t unkDA0; uint64_t unkDA8; uint64_t unkDB0; uint64_t unkDB8; uint64_t unkDC0; uint64_t unkDC8; uint64_t unkDD0; uint64_t unkDD8; uint64_t unkDE0; uint64_t unkDE8; uint64_t unkDF0; uint64_t unkDF8; uint64_t unkE00; uint64_t unkE08; uint64_t unkE10; uint64_t unkE18; uint64_t unkE20; uint64_t unkE28; uint64_t unkE30; uint64_t unkE38; uint64_t unkE40; uint64_t unkE48; uint64_t unkE50; uint64_t unkE58; uint64_t unkE60; uint64_t unkE68; uint64_t unkE70; uint64_t unkE78; uint64_t unkE80; uint64_t unkE88; uint64_t unkE90; uint64_t unkE98; uint64_t unkEA0; uint64_t unkEA8; uint64_t unkEB0; uint64_t unkEB8; uint64_t unkEC0; uint64_t unkEC8; uint64_t unkED0; uint64_t unkED8; uint64_t unkEE0; uint64_t unkEE8; uint64_t unkEF0; uint64_t unkEF8; uint64_t unkF00; uint64_t unkF08; uint64_t unkF10; uint64_t unkF18; uint64_t unkF20; uint64_t unkF28; uint64_t unkF30; uint64_t unkF38; uint64_t unkF40; uint64_t unkF48; uint64_t unkF50; uint64_t unkF58; uint64_t unkF60; uint64_t unkF68; uint64_t unkF70; uint64_t unkF78; uint64_t unkF80; uint64_t unkF88; uint64_t unkF90; uint64_t unkF98; uint64_t unkFA0; uint64_t unkFA8; uint64_t unkFB0; uint64_t unkFB8; uint64_t unkFC0; uint64_t unkFC8; uint64_t unkFD0; uint64_t unkFD8; uint64_t unkFE0; uint64_t unkFE8; uint64_t unkFF0; uint64_t unkFF8; uint64_t unk1000; uint64_t unk1008; uint64_t unk1010; uint64_t unk1018; uint64_t unk1020; uint64_t unk1028; uint64_t unk1030; uint64_t unk1038; uint64_t unk1040; uint64_t unk1048; uint64_t unk1050; uint64_t unk1058; uint64_t unk1060; uint64_t unk1068; uint64_t unk1070; uint64_t unk1078; uint64_t unk1080; uint64_t unk1088; uint64_t unk1090; uint64_t unk1098; uint64_t unk10A0; uint64_t unk10A8; uint64_t unk10B0; uint64_t unk10B8; uint64_t unk10C0; uint64_t unk10C8; uint64_t unk10D0; uint64_t unk10D8; uint64_t unk10E0; uint64_t unk10E8; uint64_t unk10F0; uint64_t unk10F8; uint64_t unk1100; uint64_t unk1108; uint64_t unk1110; uint64_t unk1118; uint64_t unk1120; uint64_t unk1128; uint64_t unk1130; uint64_t unk1138; uint64_t unk1140; uint64_t unk1148; uint64_t unk1150; uint64_t unk1158; uint64_t unk1160; uint64_t unk1168; uint64_t unk1170; uint64_t unk1178; uint64_t unk1180; uint64_t unk1188; uint64_t unk1190; uint64_t unk1198; uint64_t unk11A0; uint64_t unk11A8; uint64_t unk11B0; uint64_t unk11B8; uint64_t unk11C0; uint64_t unk11C8; uint64_t unk11D0; uint64_t unk11D8; uint64_t unk11E0; uint64_t unk11E8; uint64_t unk11F0; uint64_t unk11F8; uint64_t unk1200; uint64_t unk1208; uint64_t unk1210; uint64_t unk1218; uint64_t unk1220; uint64_t unk1228; uint64_t unk1230; uint64_t unk1238; uint64_t unk1240; uint64_t unk1248; uint64_t unk1250; uint64_t unk1258; uint64_t unk1260; uint64_t unk1268; uint64_t unk1270; uint64_t unk1278; uint64_t unk1280; uint64_t unk1288; uint64_t unk1290; uint64_t unk1298; uint64_t unk12A0; uint64_t unk12A8; uint64_t unk12B0; uint64_t unk12B8; uint64_t unk12C0; uint64_t unk12C8; uint64_t unk12D0; uint64_t unk12D8; uint64_t unk12E0; uint64_t unk12E8; uint64_t unk12F0; uint64_t unk12F8; uint64_t unk1300; uint64_t unk1308; uint64_t unk1310; uint64_t unk1318; uint64_t unk1320; uint64_t unk1328; uint64_t unk1330; uint64_t unk1338; uint64_t unk1340; uint64_t unk1348; uint64_t unk1350; uint64_t unk1358; uint64_t unk1360; uint64_t unk1368; uint64_t unk1370; uint64_t unk1378; uint64_t unk1380; uint64_t unk1388; uint64_t unk1390; uint64_t unk1398; uint64_t unk13A0; uint64_t unk13A8; uint64_t unk13B0; uint64_t unk13B8; uint64_t unk13C0; uint64_t unk13C8; uint64_t unk13D0; uint64_t unk13D8; uint64_t unk13E0; uint64_t unk13E8; uint64_t unk13F0; uint64_t unk13F8; uint64_t unk1400; uint64_t unk1408; uint64_t unk1410; uint64_t unk1418; uint64_t unk1420; uint64_t unk1428; uint64_t unk1430; uint64_t unk1438; uint64_t unk1440; uint64_t unk1448; uint64_t unk1450; uint64_t unk1458; uint64_t unk1460; uint64_t unk1468; uint64_t unk1470; uint64_t unk1478; uint64_t unk1480; uint64_t unk1488; uint64_t unk1490; uint64_t unk1498; uint64_t unk14A0; uint64_t unk14A8; uint64_t unk14B0; uint64_t unk14B8; uint64_t unk14C0; uint64_t unk14C8; uint64_t unk14D0; uint64_t unk14D8; uint64_t unk14E0; uint64_t unk14E8; uint64_t unk14F0; uint64_t unk14F8; uint64_t unk1500; uint64_t unk1508; uint64_t unk1510; uint64_t unk1518; uint64_t unk1520; uint64_t unk1528; uint64_t unk1530; uint64_t unk1538; uint64_t unk1540; uint64_t unk1548; uint64_t unk1550; uint64_t unk1558; uint64_t unk1560; uint64_t unk1568; uint64_t unk1570; uint64_t unk1578; uint64_t unk1580; uint64_t unk1588; uint64_t unk1590; uint64_t unk1598; uint64_t unk15A0; uint64_t unk15A8; uint64_t unk15B0; uint64_t unk15B8; uint64_t unk15C0; uint64_t unk15C8; uint64_t unk15D0; uint64_t unk15D8; uint64_t unk15E0; uint64_t unk15E8; uint64_t unk15F0; uint64_t unk15F8; uint64_t unk1600; uint64_t unk1608; uint64_t unk1610; uint64_t unk1618; uint64_t unk1620; uint64_t unk1628; uint64_t unk1630; uint64_t unk1638; uint64_t unk1640; uint64_t unk1648; uint64_t unk1650; uint64_t unk1658; uint64_t unk1660; uint64_t unk1668; uint64_t unk1670; uint64_t unk1678; uint64_t unk1680; uint64_t unk1688; uint64_t unk1690; uint64_t unk1698; uint64_t unk16A0; uint64_t unk16A8; uint64_t unk16B0; uint64_t unk16B8; uint64_t unk16C0; uint64_t unk16C8; uint64_t unk16D0; uint64_t unk16D8; uint64_t unk16E0; uint64_t unk16E8; uint64_t unk16F0; uint64_t unk16F8; uint64_t unk1700; uint64_t unk1708; uint64_t unk1710; uint64_t unk1718; uint64_t unk1720; uint64_t unk1728; uint64_t unk1730; uint64_t unk1738; uint64_t unk1740; uint64_t unk1748; uint64_t unk1750; uint64_t unk1758; uint64_t unk1760; uint64_t unk1768; uint64_t unk1770; uint64_t unk1778; uint64_t unk1780; uint64_t unk1788; uint64_t unk1790; uint64_t unk1798; uint64_t unk17A0; uint64_t unk17A8; uint64_t unk17B0; uint64_t unk17B8; uint64_t unk17C0; uint64_t unk17C8; uint64_t unk17D0; uint64_t unk17D8; uint64_t unk17E0; uint64_t unk17E8; uint64_t unk17F0; uint64_t unk17F8; uint64_t unk1800; uint64_t unk1808; uint64_t unk1810; uint64_t unk1818; uint64_t unk1820; uint64_t unk1828; uint64_t unk1830; uint64_t unk1838; uint64_t unk1840; uint64_t unk1848; uint64_t unk1850; uint64_t unk1858; uint64_t unk1860; uint64_t unk1868; uint64_t unk1870; uint64_t unk1878; uint64_t unk1880; uint64_t unk1888; uint64_t unk1890; uint64_t unk1898; uint64_t unk18A0; uint64_t unk18A8; uint64_t unk18B0; uint64_t unk18B8; uint64_t unk18C0; uint64_t unk18C8; uint64_t unk18D0; uint64_t unk18D8; uint64_t unk18E0; uint64_t unk18E8; uint64_t unk18F0; uint64_t unk18F8; uint64_t unk1900; uint64_t unk1908; uint64_t unk1910; uint64_t unk1918; uint64_t unk1920; uint64_t unk1928; uint64_t unk1930; uint64_t unk1938; uint64_t unk1940; uint64_t unk1948; uint64_t unk1950; uint64_t unk1958; uint64_t unk1960; uint64_t unk1968; uint64_t unk1970; uint64_t unk1978; uint64_t unk1980; uint64_t unk1988; uint64_t unk1990; uint64_t unk1998; uint64_t unk19A0; uint64_t unk19A8; uint64_t unk19B0; uint64_t unk19B8; uint64_t unk19C0; uint64_t unk19C8; uint64_t unk19D0; uint64_t unk19D8; uint64_t unk19E0; uint64_t unk19E8; uint64_t unk19F0; uint64_t unk19F8; uint64_t unk1A00; uint64_t unk1A08; uint64_t unk1A10; uint64_t unk1A18; uint64_t unk1A20; uint64_t unk1A28; uint64_t unk1A30; uint64_t unk1A38; uint64_t unk1A40; uint64_t unk1A48; uint64_t unk1A50; uint64_t unk1A58; uint64_t unk1A60; uint64_t unk1A68; uint64_t unk1A70; uint64_t unk1A78; uint64_t unk1A80; uint64_t unk1A88; uint64_t unk1A90; uint64_t unk1A98; uint64_t unk1AA0; uint64_t unk1AA8; uint64_t unk1AB0; uint64_t unk1AB8; uint64_t unk1AC0; uint64_t unk1AC8; uint64_t unk1AD0; uint64_t unk1AD8; uint64_t unk1AE0; uint64_t unk1AE8; uint64_t unk1AF0; uint64_t unk1AF8; uint64_t unk1B00; uint64_t unk1B08; uint64_t unk1B10; uint64_t unk1B18; uint64_t unk1B20; uint64_t unk1B28; uint64_t unk1B30; uint64_t unk1B38; uint64_t unk1B40; uint64_t unk1B48; uint64_t unk1B50; uint64_t unk1B58; uint64_t unk1B60; uint64_t unk1B68; uint64_t unk1B70; uint64_t unk1B78; uint64_t unk1B80; uint64_t unk1B88; uint64_t unk1B90; uint64_t unk1B98; uint64_t unk1BA0; uint64_t unk1BA8; uint64_t unk1BB0; uint64_t unk1BB8; uint64_t unk1BC0; uint64_t unk1BC8; uint64_t unk1BD0; uint64_t unk1BD8; uint64_t unk1BE0; uint64_t unk1BE8; uint64_t unk1BF0; uint64_t unk1BF8; uint64_t unk1C00; uint64_t unk1C08; uint64_t unk1C10; uint64_t unk1C18; uint64_t unk1C20; uint64_t unk1C28; uint64_t unk1C30; uint64_t unk1C38; uint64_t unk1C40; uint64_t unk1C48; uint64_t unk1C50; uint64_t unk1C58; uint64_t unk1C60; uint64_t unk1C68; uint64_t unk1C70; uint64_t unk1C78; uint64_t unk1C80; uint64_t unk1C88; uint64_t unk1C90; uint64_t unk1C98; uint64_t unk1CA0; uint64_t unk1CA8; uint64_t unk1CB0; uint64_t unk1CB8; uint64_t unk1CC0; uint64_t unk1CC8; uint64_t unk1CD0; uint64_t unk1CD8; uint64_t unk1CE0; uint64_t unk1CE8; uint64_t unk1CF0; uint64_t unk1CF8; uint64_t unk1D00; uint64_t unk1D08; uint64_t unk1D10; uint64_t unk1D18; uint64_t unk1D20; uint64_t unk1D28; uint64_t unk1D30; uint64_t unk1D38; uint64_t unk1D40; uint64_t unk1D48; uint64_t unk1D50; uint64_t unk1D58; uint64_t unk1D60; uint64_t unk1D68; uint64_t unk1D70; uint64_t unk1D78; uint64_t unk1D80; uint64_t unk1D88; uint64_t unk1D90; uint64_t unk1D98; uint64_t unk1DA0; uint64_t unk1DA8; uint64_t unk1DB0; uint64_t unk1DB8; uint64_t unk1DC0; uint64_t unk1DC8; uint64_t unk1DD0; uint64_t unk1DD8; uint64_t unk1DE0; uint64_t unk1DE8; uint64_t unk1DF0; uint64_t unk1DF8; uint64_t unk1E00; uint64_t unk1E08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54e70
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::FunctionGenerationState& HksDynamicVector<hks::CodeGenerator::FunctionGenerationState, 4, 4>::increment();
    }
}
}   // namespace f4m_141a54e70

// @f4 0x141a54f50
namespace f4m_141a54f50 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class LoopState { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54f50
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::LoopState& HksDynamicVector<hks::CodeGenerator::LoopState, 4, 2>::increment();
    }
}
}   // namespace f4m_141a54f50
