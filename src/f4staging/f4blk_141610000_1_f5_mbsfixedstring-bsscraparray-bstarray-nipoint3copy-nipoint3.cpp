// src/f4staging/f4blk_141610000_1_f5_mbsfixedstring-bsscraparray-bstarray-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <new>
#include <stdlib.h>
#include <string.h>

// @f4 0x141611860
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141611860 {
// src: PC_PDB_2019 0x141611860
// Reworked from F4Decomp packet nm_9effaf74d08e462e9e43.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
extern const float DAT_145c08da4,DAT_145c08da8;

class NiBinaryStream {
public:
    virtual void unknown00()=0;
    virtual void unknown08()=0;
    virtual void unknown10()=0;
    virtual void unknown18()=0;
    virtual void unknown20()=0;
    virtual size_t DoRead(void*,size_t)=0;
    size_t m_uiAbsoluteCurrentPos;
    template<class T> void Read(T& field) {
        m_uiAbsoluteCurrentPos += DoRead(&field,sizeof(T));
    }
};
namespace BSResource { class Stream; }
class BSResourceNiBinaryStream : public NiBinaryStream {
    struct BufferType;
    BSResource::Stream* spStream;
    BufferType* pBuffer;
    size_t uiStreamPos;
    unsigned eLastError;
};
static_assert(sizeof(BSResourceNiBinaryStream)==48,"stream");

class NiQuaternion {
public:
    float m_fW,m_fX,m_fY,m_fZ;
    NiQuaternion(float w,float x,float y,float z) : m_fW(w),m_fX(x),m_fY(y),m_fZ(z) {}
    NiQuaternion(const NiQuaternion& q) :
        m_fW(q.m_fW),m_fX(q.m_fX),m_fY(q.m_fY),m_fZ(q.m_fZ) {}
};
extern const float DAT_143848c00,DAT_143848c04,DAT_143848c08,DAT_143848c0c;
void FUN_1416ebde0(NiBinaryStream&,BSFixedString&);

template<class A,class B> struct BSTTuple {
    A First;
    B Second;
    BSTTuple(A a,const B& b):First(a),Second(b) {}
};

template<> struct BSTTuple<float,NiQuaternion> {
    float First;
    NiQuaternion Second;
    BSTTuple(float a,const NiQuaternion& b):First(a),Second(b) {}
    BSTTuple(const BSTTuple& t):Second(t.Second) { First=t.First; }
};

template<class T,class A> class BSTArray : public A, public BSTArrayBase {
public:
    BSTArray(unsigned count) {
        BSTArrayAllocatorFunctor<A> allocator(this);
        InitialReserve(allocator,count,sizeof(T));
    }
    void Clear() {
        T* p=static_cast<T*>(this->data);
        if (p) {
            unsigned count=size;
            if (count) {
                size_t n=count;
                do { p->~T(); ++p; } while (--n);
            }
            this->Deallocate();
            size=0;
        }
    }
    ~BSTArray() { Clear(); }
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    unsigned Append() {
        BSTArrayAllocatorFunctor<A> allocator(this);
        return AddUninitialized(allocator,this->capacity,sizeof(T));
    }
    template<class V> void Add(float time,const V& value) {
        T item(time,value);
        unsigned i=Append();
        new (static_cast<T*>(this->data)+i) T(item);
    }
    void AddEvent(float time,const BSFixedString& event) {
        unsigned i=Append();
        if (i!=unsigned(-1))
            new (static_cast<T*>(this->data)+i) T(time,event);
    }
    void AllocateSufficient(unsigned count) {
        unsigned desired=size+count;
        if (desired>this->capacity) {
            BSTArrayAllocatorFunctor<A> allocator(this);
            SetAllocSize(allocator,this->capacity,desired,sizeof(T));
        }
    }
};
template<> void BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::Clear() {
    typedef BSTTuple<float,BSFixedString> T;
    T* p=static_cast<T*>(this->data);
    if (p) {
        unsigned count=size;
        if (count) {
            uintptr_t str=reinterpret_cast<uintptr_t>(&p->Second);
            size_t n=count;
            do { reinterpret_cast<BSFixedString*>(str)->~BSFixedString(); str+=sizeof(T); } while (--n);
        }
        this->Deallocate();
        size=0;
    }
}
template<class T> class BSScrapArray : public BSTArray<T,BSScrapArrayAllocator> {
public:
    BSScrapArray(unsigned count):BSTArray<T,BSScrapArrayAllocator>(count) {}
};
typedef BSScrapArray<BSTTuple<float,NiPoint3> > Translations;
typedef BSScrapArray<BSTTuple<float,NiQuaternion> > Rotations;
typedef BSScrapArray<BSTTuple<float,BSFixedString> > Events;
struct AnimBoundDataTemp {
    BSFixedString animationName;
    float animLength;
    Translations translationArray;
    Rotations quaternionArray;
    Events eventA;
};
typedef BSScrapArray<AnimBoundDataTemp> Animations;
static_assert(sizeof(AnimBoundDataTemp)==112 && sizeof(Animations)==32,"animation");
static_assert(sizeof(BSTTuple<float,NiPoint3>)==16 && sizeof(BSTTuple<float,NiQuaternion>)==20 && sizeof(BSTTuple<float,BSFixedString>)==16,"keys");
void FUN_141613660(Animations*,unsigned,unsigned,const char*,float,Translations&,Rotations&,Events&);

// src: PC_PDB_2019 0x141611860
void ReadBoundAnimDataBinary(unsigned,BSResourceNiBinaryStream& file,Animations& output)
{
    unsigned uinumAnimOffsets=0;
    file.Read(uinumAnimOffsets);
    output.AllocateSufficient(uinumAnimOffsets);
    for (unsigned i=0;i<uinumAnimOffsets;++i) {
        BSFixedString animationName;
        FUN_1416ebde0(file,animationName);
        float animLength=0.0f;
        file.Read(animLength);
        int numTranslations=0;
        file.Read(numTranslations);
        Translations translationArray(numTranslations);
        for (int t=0;t<numTranslations;++t) {
            NiPoint3 vtrans(NiPoint3::ZERO.x,DAT_145c08da4,DAT_145c08da8);
            float time=0.0f;
            file.Read(time);
            file.Read(vtrans.x);
            file.Read(vtrans.y);
            file.Read(vtrans.z);
            translationArray.Add(time,vtrans);
        }
        int numQuaternions=0;
        file.Read(numQuaternions);
        Rotations quaternionArray(numQuaternions);
        for (int q=0;q<numQuaternions;++q) {
            NiQuaternion currentquat(DAT_143848c00,DAT_143848c04,DAT_143848c08,DAT_143848c0c);
            float time=0.0f;
            file.Read(time);
            file.Read(currentquat.m_fX);
            file.Read(currentquat.m_fY);
            file.Read(currentquat.m_fZ);
            file.Read(currentquat.m_fW);
            quaternionArray.Add(time,currentquat);
        }
        int numEvents=0;
        file.Read(numEvents);
        Events eventA(numEvents);
        for (int e=0;e<numEvents;++e) {
            BSFixedString event;
            float time;
            file.Read(time);
            FUN_1416ebde0(file,event);
            eventA.AddEvent(time,event);
        }
        const float length=animLength;
        if (translationArray.size==1) {
            const NiPoint3& v=translationArray[0].Second;
            if (v.x==NiPoint3::ZERO.x && v.y==DAT_145c08da4 && v.z==DAT_145c08da8)
                translationArray.Clear();
        }
        if (quaternionArray.size==1) {
            const NiQuaternion& q=quaternionArray[0].Second;
            if (q.m_fW==DAT_143848c00 && q.m_fX==DAT_143848c04 &&
                q.m_fY==DAT_143848c08 && q.m_fZ==DAT_143848c0c)
                quaternionArray.Clear();
        }
        const char* name=animationName.QString();
        unsigned index=output.Append();
        if (index!=unsigned(-1))
            FUN_141613660(&output,index,1,name,length,translationArray,quaternionArray,eventA);
    }
}
}   // namespace f4m_141611860
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141611fc0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141611fc0 {
// src: PC_PDB_2019 0x141611fc0
// Parsing adapted from F4Decomp nm_0b1be363918f4fa996d9. Shared logic from binary reader.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
extern const float DAT_145c08da4,DAT_145c08da8;
namespace BSStringUtilities { char* Rstrip(char*); }

class NiBinaryStream {
public:
    virtual void unknown00()=0;
    virtual void unknown08()=0;
    virtual void unknown10()=0;
    virtual void unknown18()=0;
    virtual void unknown20()=0;
    virtual size_t DoRead(void*,size_t)=0;
    size_t m_uiAbsoluteCurrentPos;

};
namespace BSResource { class Stream; }
class BSResourceNiBinaryStream : public NiBinaryStream {
    struct BufferType;
    BSResource::Stream* spStream;
    BufferType* pBuffer;
    size_t uiStreamPos;
    unsigned eLastError;
public:
    unsigned GetLine(char*,unsigned,int);
};
static_assert(sizeof(BSResourceNiBinaryStream)==48,"stream");

class NiQuaternion {
public:
    float m_fW,m_fX,m_fY,m_fZ;
    NiQuaternion(float w,float x,float y,float z) : m_fW(w),m_fX(x),m_fY(y),m_fZ(z) {}

};
extern const NiQuaternion DAT_143848c00;
extern const float DAT_143848c04,DAT_143848c08,DAT_143848c0c;


template<class A,class B> struct BSTTuple {
    A First;
    B Second;
    BSTTuple(A a,const B& b):First(a),Second(b) {}
};

template<> struct BSTTuple<float,NiQuaternion> {
    float First;
    NiQuaternion Second;
    BSTTuple(float a,const NiQuaternion& b):First(a),Second(b) {}
    BSTTuple(const BSTTuple& t):Second(t.Second) { First=t.First; }
};

template<class T,class A> class BSTArray : public A, public BSTArrayBase {
public:
    BSTArray(unsigned count) {
        BSTArrayAllocatorFunctor<A> allocator(this);
        InitialReserve(allocator,count,sizeof(T));
    }
    void Clear() {
        T* p=static_cast<T*>(this->data);
        if (p) {
            unsigned count=size;
            if (count) {
                size_t n=count;
                do { p->~T(); ++p; } while (--n);
            }
            this->Deallocate();
            size=0;
        }
    }
    ~BSTArray() { Clear(); }
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    unsigned Append() {
        BSTArrayAllocatorFunctor<A> allocator(this);
        return AddUninitialized(allocator,this->capacity,sizeof(T));
    }
    template<class V> void Add(float time,const V& value) {
        T item(time,value);
        unsigned i=Append();
        new (static_cast<T*>(this->data)+i) T(item);
    }
    void AddEvent(float time,const BSFixedString& event) {
        unsigned i=Append();
        if (i!=unsigned(-1)) {
            T* item=static_cast<T*>(this->data)+i;
            if (item) new (item) T(time,event);
        }
    }
    void AllocateSufficient(unsigned count) {
        unsigned desired=size+count;
        if (desired>this->capacity) {
            BSTArrayAllocatorFunctor<A> allocator(this);
            SetAllocSize(allocator,this->capacity,desired,sizeof(T));
        }
    }
};
template<> void BSTArray<BSTTuple<float,BSFixedString>,BSScrapArrayAllocator>::Clear() {
    typedef BSTTuple<float,BSFixedString> T;
    T* p=static_cast<T*>(this->data);
    if (p) {
        unsigned count=size;
        if (count) {
            uintptr_t str=reinterpret_cast<uintptr_t>(&p->Second);
            size_t n=count;
            do { reinterpret_cast<BSFixedString*>(str)->~BSFixedString(); str+=sizeof(T); } while (--n);
        }
        this->Deallocate();
        size=0;
    }
}
template<class T> class BSScrapArray : public BSTArray<T,BSScrapArrayAllocator> {
public:
    BSScrapArray(unsigned count):BSTArray<T,BSScrapArrayAllocator>(count) {}
};
typedef BSScrapArray<BSTTuple<float,NiPoint3> > Translations;
typedef BSScrapArray<BSTTuple<float,NiQuaternion> > Rotations;
typedef BSScrapArray<BSTTuple<float,BSFixedString> > Events;
struct AnimBoundDataTemp {
    BSFixedString animationName;
    float animLength;
    Translations translationArray;
    Rotations quaternionArray;
    Events eventA;
};
typedef BSScrapArray<AnimBoundDataTemp> Animations;
static_assert(sizeof(AnimBoundDataTemp)==112 && sizeof(Animations)==32,"animation");
static_assert(sizeof(BSTTuple<float,NiPoint3>)==16 && sizeof(BSTTuple<float,NiQuaternion>)==20 && sizeof(BSTTuple<float,BSFixedString>)==16,"keys");
void FUN_141613660(Animations*,unsigned,unsigned,const char*,float,Translations&,Rotations&,Events&);

static __forceinline void addAnimation(const BSFixedString& animName,Animations& output,float length,Translations& translationArray,Rotations& quaternionArray,Events& eventA) {
    if (translationArray.size==1) {
      const NiPoint3& v=translationArray[0].Second;
      if (v.x==NiPoint3::ZERO.x && v.y==DAT_145c08da4 && v.z==DAT_145c08da8)
        translationArray.Clear();
    }
    if (quaternionArray.size==1) {
      const NiQuaternion& q=quaternionArray[0].Second;
      if (q.m_fW==DAT_143848c00.m_fW && q.m_fX==DAT_143848c04 &&
        q.m_fY==DAT_143848c08 && q.m_fZ==DAT_143848c0c)
        quaternionArray.Clear();
    }
    const char* name=animName.QString();
    unsigned index=output.Append();
    if (index!=unsigned(-1))
      FUN_141613660(&output,index,1,name,length,translationArray,quaternionArray,eventA);
}

// src: PC_PDB_2019 0x141611fc0
void ReadBoundAnimDataPlainText(unsigned version, BSResourceNiBinaryStream& file, Animations& output)
{
    char readData[1024],animationName[1024];
    file.GetLine(readData,1024,'\n');
    unsigned count=atoi(readData);
    output.AllocateSufficient(count);
    for (unsigned i=0;i<count;++i) {
        file.GetLine(animationName,1024,'\n');
        BSStringUtilities::Rstrip(animationName);
        file.GetLine(readData,1024,'\n');
        float length=(float)atof(readData);
        file.GetLine(readData,1024,'\n');
        int numTranslations=atoi(readData);
        Translations translationArray(numTranslations);
        for (int t=0;t<numTranslations;++t) {
            file.GetLine(readData,1024,'\n');
            float time=(float)atof(readData);
            char* space=strchr(readData,' ');
            float x=(float)atof(space);
            space=strchr(space+1,' ');
            float y=(float)atof(space);
            space=strrchr(space,' ');
            float z=(float)atof(space);
            translationArray.Add(time,NiPoint3(x,y,z));
        }
        file.GetLine(readData,1024,'\n');
        int numQuaternions=atoi(readData);
        Rotations quaternionArray(numQuaternions);
        for (int q=0;q<numQuaternions;++q) {
            NiQuaternion currentquat=DAT_143848c00;
            file.GetLine(readData,1024,'\n');
            float time=(float)atof(readData);
            char* space=strchr(readData,' ');
            currentquat.m_fX=(float)atof(space);
            space=strchr(space+1,' ');
            currentquat.m_fY=(float)atof(space);
            space=strchr(space+1,' ');
            currentquat.m_fZ=(float)atof(space);
            space=strrchr(space,' ');
            currentquat.m_fW=(float)atof(space);
            quaternionArray.Add(time,currentquat);
        }
        int numEvents=0;
        if (version>1) {
            file.GetLine(readData,1024,'\n');
            numEvents=atoi(readData);
        }
        Events eventA(numEvents);
        for (int e=0;e<numEvents;++e) {
            file.GetLine(readData,1024,'\n');
            BSStringUtilities::Rstrip(readData);
            float time=(float)atof(readData);
            char* space=strchr(readData,' ');
            BSFixedString event(space+1);
            eventA.AddEvent(time,event);
        }
        addAnimation(BSFixedString(animationName),output,length,translationArray,quaternionArray,eventA);
    }
}
}   // namespace f4m_141611fc0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
