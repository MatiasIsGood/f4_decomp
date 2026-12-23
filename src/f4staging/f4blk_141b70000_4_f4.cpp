// src/f4staging/f4blk_141b70000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x141b74500
namespace f4m_141b74500 {
class BSFixedString {public:const char* data;BSFixedString();BSFixedString(BSFixedString&&);~BSFixedString();BSFixedString& operator=(const BSFixedString&);};
namespace BSResource {
struct FileID {unsigned uiFile,uiExt;};struct ID:FileID {unsigned uiDir;ID(const ID& other){uiFile=other.uiFile;uiExt=other.uiExt;uiDir=other.uiDir;}};class Location;
namespace Archive2 {class Index {public:
 struct EntryHeader {ID NameID;unsigned char DataFileIndex,ChunkCount;unsigned short ChunkOffsetOrType;EntryHeader(const ID& id):NameID(id),DataFileIndex(0),ChunkCount(0),ChunkOffsetOrType(0){}};
 struct Loose {Location* pLocation;BSFixedString NameText;Loose(Loose&& other):pLocation(other.pLocation),NameText(static_cast<BSFixedString&&>(other.NameText)){other.pLocation=0;}};
 class Entry:public EntryHeader {public:char Buffer[16];BSFixedString StringName;Entry(const ID&,Loose&&);};
};
// src: PC_PDB_2019 0x141b74500
Index::Entry::Entry(const ID& arNameID,Loose&& amLoose):EntryHeader(arNameID){new(Buffer)Loose(static_cast<Loose&&>(amLoose));StringName=reinterpret_cast<Loose*>(Buffer)->NameText;}
}}


}   // namespace f4m_141b74500

// @f4 0x141b74db0
namespace f4m_141b74db0 {
extern "C" {
    void FUN_141b10d00(BSTArrayBase* self);
    void FUN_141b10fd0(BSTArrayHeapAllocator* self);
    bool FUN_141b10d50(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
    void FUN_141b1d060(void* sink);

}

extern const void* const DAT_142e137f0[];
extern void* DAT_145c05ff0;
extern const void* const DAT_142e13808[];
extern const void* const DAT_142c4a948[];
extern uint32_t (*DAT_142c17528)();

namespace BSThreadEvent
{
    struct ThreadEvent;
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const Event* event, void* source) = 0;
};

namespace BSResource
{
    class SDirectory2
    {
    public:
        class Cursor;
        class ThreadCursor;
    };
}

namespace BSResource
{
    class SDirectory2::ThreadCursor : public BSTEventSink<BSThreadEvent::ThreadEvent>
    {
    public:
        ThreadCursor();
        virtual void ProcessEvent(const BSThreadEvent::ThreadEvent* event, void* source);

        uint8_t pad08[4];
        uint32_t Lock;
        BSTArrayHeapAllocator CursorAAlloc;
        BSTArrayBase CursorABase;
        uint8_t pad24[4];
        uint32_t TlsSlot;
    };

    // src: PC_PDB_2019 0x141b74db0
    SDirectory2::ThreadCursor::ThreadCursor()
    {
        reinterpret_cast<const void**>(this)[0] = DAT_142e137f0;
        void* singleton = reinterpret_cast<uint8_t*>(this) + 8;
        if (singleton) {
            DAT_145c05ff0 = reinterpret_cast<uint8_t*>(singleton) - 8;
        } else {
            DAT_145c05ff0 = nullptr;
        }
        reinterpret_cast<const void**>(this)[0] = DAT_142e13808;
        Lock = 0;
        BSTArrayHeapAllocator* alloc = reinterpret_cast<BSTArrayHeapAllocator*>(reinterpret_cast<uint8_t*>(this) + 0x10);
        FUN_141b10fd0(alloc);
        BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<uint8_t*>(alloc) + 0x10);
        FUN_141b10d00(array);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(alloc);
        FUN_141b10d50(array, functor, 0x40, 8);
        TlsSlot = DAT_142c17528();
        FUN_141b1d060(this);
    }
}
}   // namespace f4m_141b74db0
