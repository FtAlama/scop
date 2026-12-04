#ifndef DEPTHRESOURCES_HPP

#define DEPTHRESOURCES_HPP

#include "0_creationBuffers.hpp"
#include "vk_context.hpp"
#include <cstdint>
#include <vulkan/vulkan_core.h>
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "setup/6_imageViews.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class DepthResources {
public:
  DepthResources(vk_context &, uint32_t const, uint32_t const);
	void create(uint32_t const, uint32_t const);
  ~DepthResources();
  ImageView &getImageView() { return depthImageView; }
  static VkFormat findDepthFormat(vk_context &);
	void destroy();

private:
  vk_context &ctx;
  BufferMemory depthImageMemory;
  Image depthImage;
  ImageView depthImageView;
};

VkFormat findSupportedFormat(const std::vector<VkFormat> &, VkImageTiling,
                             VkFormatFeatureFlags, vk_context &);

bool hasStencilComponent(VkFormat);

#endif
