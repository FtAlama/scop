#ifndef FRAMEBUFFERS_HPP

#define FRAMEBUFFERS_HPP

#include "vk_context.hpp"
#include <vector>
#include <vulkan/vulkan_core.h>
#include "setup/6_imageViews.hpp"

class Framebuffers {
public:
  Framebuffers(vk_context &, const std::vector<ImageView> &,
               const VkRenderPass, const VkExtent2D, const ImageView &);
  void createFramebuffers(const std::vector<ImageView> &, const VkRenderPass,
                          const VkExtent2D, const ImageView &);
  const std::vector<VkFramebuffer> &get() const {
    return swapchainFramebuffers;
  }
  void cleanup();
  ~Framebuffers();

private:
  vk_context &ctx;
  std::vector<VkFramebuffer> swapchainFramebuffers;
};

#endif
