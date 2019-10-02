#include "physical_device.hpp"
#include "device.hpp"

namespace ngal_impl {
namespace opengl {

ngal::Device* PhysicalDevice::create_device()
{
	return new Device();
}

}}
