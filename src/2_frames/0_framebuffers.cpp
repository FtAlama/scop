#include "frames/0_framebuffers.hpp"
#include "6_imageViews.hpp"
#include "vk_context.hpp"
#include <array>
#include <cstdint>
#include <stdexcept>
#include <vulkan/vulkan_core.h>

void Framebuffers::createFramebuffers(
    const std::vector<ImageView> &swapChainImageViews,
    const VkRenderPass renderPass, const VkExtent2D swapChainExtent,
    const ImageView &depthView) {
  swapchainFramebuffers.resize(swapChainImageViews.size());
  for (size_t i = 0; i < swapChainImageViews.size(); i++) {
    std::array<VkImageView, 2> attachments = {swapChainImageViews[i].get(),
                                              depthView.get()};
    VkFramebufferCreateInfo framebufferInfo{};
    framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    framebufferInfo.renderPass = renderPass;
    framebufferInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
    framebufferInfo.pAttachments = attachments.data();
    framebufferInfo.width = swapChainExtent.width;
    framebufferInfo.height = swapChainExtent.height;
    framebufferInfo.layers = 1;

    if (vkCreateFramebuffer(ctx.device, &framebufferInfo, nullptr,
                            &swapchainFramebuffers[i]) != VK_SUCCESS)
      throw std::runtime_error("failed to create framebuffers!");
  }
}

Framebuffers::Framebuffers(vk_context &ctx,
                           const std::vector<ImageView> &swapChainImageViews,
                           const VkRenderPass renderPass,
                           const VkExtent2D swapChainExtent,
                           const ImageView &depthView)
    : ctx(ctx) {
  createFramebuffers(swapChainImageViews, renderPass, swapChainExtent,
                     depthView);
}

void Framebuffers::cleanup() {
  for (auto framebuffer : swapchainFramebuffers)
    vkDestroyFramebuffer(ctx.device, framebuffer, nullptr);
}

Framebuffers::~Framebuffers() { cleanup(); }
