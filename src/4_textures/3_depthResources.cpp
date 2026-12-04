#include "texture_image/3_depthResources.hpp"
#include "1_timeCommands.hpp"
#include "vk_context.hpp"
#include <cstdint>
#include <stdexcept>
#include <vulkan/vulkan_core.h>

void DepthResources::create(uint32_t const width, uint32_t height) {
  VkFormat depthFormat = findDepthFormat(ctx);

  depthImage.create(width, height, depthFormat, VK_IMAGE_TILING_OPTIMAL,
                    VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT);
  depthImageMemory.createImage(depthImage.get(),
                               VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
  depthImageView.create(depthImage.get(), depthFormat,
                        VK_IMAGE_ASPECT_DEPTH_BIT);
  transitionImageLayout(depthImage.get(), depthFormat,
                        VK_IMAGE_LAYOUT_UNDEFINED,
                        VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, ctx);

}

DepthResources::DepthResources(vk_context &ctx, uint32_t const width,
                               uint32_t height)
    : ctx(ctx), depthImageMemory(ctx), depthImage(ctx), depthImageView(ctx) {
  create(width, height);
}

void DepthResources::destroy() {
	depthImageView.destroy();
	depthImage.destroy();
	depthImageMemory.deleteBufferMemory();
}

DepthResources::~DepthResources() {}

VkFormat DepthResources::findDepthFormat(vk_context &ctx) {
  return (
      findSupportedFormat({VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT},
                          VK_IMAGE_TILING_OPTIMAL,
                          VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT, ctx));
}

VkFormat findSupportedFormat(const std::vector<VkFormat> &candiates,
                             VkImageTiling tiling,
                             VkFormatFeatureFlags features, vk_context &ctx) {
  for (VkFormat format : candiates) {
    VkFormatProperties props;

    vkGetPhysicalDeviceFormatProperties(ctx.physicalDevice, format, &props);
    if (tiling == VK_IMAGE_TILING_LINEAR &&
        (props.linearTilingFeatures & features) == features)
      return (format);
    else if (tiling == VK_IMAGE_TILING_OPTIMAL &&
             (props.optimalTilingFeatures & features) == features)
      return (format);
  }
  throw std::runtime_error("failed to find supported format!");
}

bool hasStencilComponent(VkFormat format) {
  return (format == VK_FORMAT_D32_SFLOAT_S8_UINT ||
          format == VK_FORMAT_D24_UNORM_S8_UINT);
}
