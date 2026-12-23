// src/f4staging/f4blk_1417f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417f9ef0
namespace f4m_1417f9ef0 {
struct hkResult { int m_enum; };

class hkBool
{
public:
    hkBool(bool b) throw() : m_bool(b ? 1 : 0) {}
    char m_bool;
};

class hkClassMember
{
public:
    const char* getName() const throw() { return m_name; }
    int getOffset() const throw() { return m_offset; }
    const char* m_name;
    char pad08[0x1e - 8];
    unsigned short m_offset;
};

class hkStreamWriter
{
public:
    enum SeekWhence { STREAM_SET = 0, STREAM_CUR, STREAM_END };
    virtual ~hkStreamWriter();
    virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual hkResult seek(int offset, SeekWhence whence);
    char pad08[0x28];
};

class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    hkBufferedStreamWriter(void* buf, int bufSize, hkBool ownBuf) throw();
    virtual ~hkBufferedStreamWriter() throw();
    virtual hkResult seek(int offset, SeekWhence whence);
};

class hkClass
{
public:
    int getObjectSize() const;
    int getNumMembers() const;
    const hkClassMember& getMember(int i) const;
    const hkClassMember* getMemberByName(const char* name) const;
    hkResult getDefault(int memberIndex, hkStreamWriter* writer) const;
};

namespace hkVersionUtil {
void copyDefaults(void* obj, const hkClass& oldClass, const hkClass& newClass);
}

// src: PC_PDB_2019 0x1417f9ef0
void hkVersionUtil::copyDefaults(void* obj, const hkClass& oldClass, const hkClass& newClass)
{
    hkBufferedStreamWriter writer(obj, newClass.getObjectSize(), hkBool(false));
    for (int i = 0; i < newClass.getNumMembers(); i++)
    {
        const hkClassMember& newMember = newClass.getMember(i);
        if (oldClass.getMemberByName(newMember.getName()) == 0)
        {
            writer.seek(newMember.getOffset(), hkStreamWriter::STREAM_SET);
            newClass.getDefault(i, &writer);
        }
    }
}
}   // namespace f4m_1417f9ef0

// @f4 0x1417f9fc0
namespace f4m_1417f9fc0 {
// Havok 2014.1 hkClass.h
class hkClass
{
public:
	static void __cdecl updateMetadataInplace(hkClass** c, int sourceVersion);
};

// Havok 2014.1 hkStructureLayout.h
class hkStructureLayout
{
public:
	struct LayoutRules
	{
		hkUint8 m_bytesInPointer;
		hkUint8 m_littleEndian;
		hkUint8 m_reusePaddingOptimization;
		hkUint8 m_emptyBaseClassOptimization;
	};

	hkStructureLayout();

	void computeMemberOffsetsInplace(hkClass& klass, hkPointerMap<const hkClass*, int>& classesDone, hkBool32 recurse = true) const;

protected:
	LayoutRules m_rules;
};

// Havok 2014.1 hkVersionUtil.h
namespace hkVersionUtil
{
	void __cdecl recomputeClassMemberOffsets(hkClass*const* classes, int classVersion);
}

// src: PC_PDB_2019 0x1417f9fc0
void __cdecl hkVersionUtil::recomputeClassMemberOffsets(hkClass*const* classes, int classVersion)
{
	hkClass::updateMetadataInplace(const_cast<hkClass**>(classes), classVersion);
	hkStructureLayout layout;
	hkPointerMap<const hkClass*, int> done;
	for (int i = 0; classes[i] != 0; ++i)
	{
		layout.computeMemberOffsetsInplace(*classes[i], done);
	}
}
}   // namespace f4m_1417f9fc0
