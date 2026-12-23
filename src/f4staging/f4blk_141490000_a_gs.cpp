// src/f4staging/f4blk_141490000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <sstream>
#include <memory>

// @f4 0x14149a040
namespace f4m_14149a040 {
namespace Json {
class Value;
class CharReader {
public:
    virtual ~CharReader();
    virtual bool parse(const char*, const char*, Value*, std::string*) = 0;
    class Factory {
    public:
        virtual ~Factory();
        virtual CharReader* newCharReader() const = 0;
    };
};

// src: PC_PDB_2019 0x14149a040
bool parseFromStream(const CharReader::Factory& fact, std::istream& sin, Value* root, std::string* errs) {
    std::ostringstream ssin;
    ssin << sin.rdbuf();
    std::string doc = ssin.str();
    const char* begin = doc.data();
    const char* end = begin + doc.size();
    const std::auto_ptr<CharReader> reader(fact.newCharReader());
    return reader->parse(begin, end, root, errs);
}
}
}   // namespace f4m_14149a040
