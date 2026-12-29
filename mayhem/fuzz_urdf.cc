// Fuzzes the URDF -> SDFormat conversion (parser_urdf.cc), reached through the public
// sdf::readString, which converts a document whose root element is <robot>.
#include <cstddef>
#include <cstdint>
#include <string>

#include <sdf/Root.hh>
#include <sdf/SDFImpl.hh>
#include <sdf/parser.hh>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
  std::string str(reinterpret_cast<const char *>(data), size);
  // readString only takes the URDF path when the root element is <robot>; other documents are
  // plain SDFormat, which fuzz_read_string covers.
  if (str.find("<robot") == std::string::npos)
    return -1;

  sdf::SDFPtr sdfParsed(new sdf::SDF());
  sdf::init(sdfParsed);
  sdf::Errors errors;
  if (!sdf::readString(str, sdfParsed, errors))
    return 0;
  sdf::Root root;
  (void)root.Load(sdfParsed);
  return 0;
}
