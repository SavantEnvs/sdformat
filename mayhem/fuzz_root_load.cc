// Fuzzes the DOM loader: XML -> SDFormat tree -> sdf::Root, including model/joint/link/world
// semantics, frame graphs and required-element checks (upstream fix a9c928d86a, joint required
// elements). Public entry point: sdf::Root::LoadSdfString.
#include <cstddef>
#include <cstdint>
#include <string>

#include <sdf/Joint.hh>
#include <sdf/Model.hh>
#include <sdf/Root.hh>
#include <sdf/World.hh>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
  sdf::Root root;
  sdf::Errors errors = root.LoadSdfString(
      std::string(reinterpret_cast<const char *>(data), size));
  if (!errors.empty())
    return 0;

  // Walk what a consumer would read from a successfully loaded document.
  if (const sdf::Model *model = root.Model())
  {
    (void)model->LinkCount();
    (void)model->JointCount();
    for (uint64_t i = 0; i < model->JointCount(); ++i)
      (void)model->JointByIndex(i)->Name();
  }
  for (uint64_t i = 0; i < root.WorldCount(); ++i)
  {
    const sdf::World *world = root.WorldByIndex(i);
    (void)world->ModelCount();
    (void)world->Name();
  }
  (void)root.ToElement();
  return 0;
}
