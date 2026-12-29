// Fuzzes the low-level parser: sdf::readString on an arbitrary XML string. This covers XML parsing,
// the version Converter (documents declaring an older sdf version are upgraded), required-element
// and attribute checks, Param value parsing and <include> handling.
#include <cstddef>
#include <cstdint>
#include <string>

#include <sdf/Root.hh>
#include <sdf/SDFImpl.hh>
#include <sdf/parser.hh>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
  sdf::SDFPtr sdfParsed(new sdf::SDF());
  sdf::init(sdfParsed);
  sdf::Errors errors;
  if (!sdf::readString(
        std::string(reinterpret_cast<const char *>(data), size),
        sdfParsed, errors))
    return 0;

  (void)sdfParsed->Root()->ToString("");
  sdf::Root root;
  (void)root.Load(sdfParsed);
  return 0;
}
